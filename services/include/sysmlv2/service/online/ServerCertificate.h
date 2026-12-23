//---------------------------------------------------------
// Constants, Definitions, Pragmas
//---------------------------------------------------------
#pragma once
//---------------------------------------------------------
// External Classes
//---------------------------------------------------------
#include <functional>
#include <string>
#include <vector>
//---------------------------------------------------------
// Internal Classes
//---------------------------------------------------------
#include <sysmlv2/service/sysmlv2service_global.h>

namespace SysMLv2::API {
    /**
     * The certificate a server presented. All texts come from the server and are data, not instructions: control
     * characters are replaced, lengths are bounded (subject and issuer 512, alternative names 255 bytes each, at most
     * 64 names).
     */
    struct CertificateInfo {
        /// SHA-256 over the DER encoding of the whole certificate in the canonical form of
        /// normalizeCertificateFingerprint (e.g. "AB:CD:...", 95 characters). Empty if no certificate was read.
        std::string Sha256;
        /// Subject as one line (RFC 2253, UTF-8).
        std::string Subject;
        /// Issuer as one line (RFC 2253, UTF-8).
        std::string Issuer;
        /// Start of the validity as UTC "YYYY-MM-DDTHH:MM:SSZ".
        std::string ValidFrom;
        /// End of the validity as UTC "YYYY-MM-DDTHH:MM:SSZ".
        std::string ValidTo;
        /// The subject alternative names of the types DNS and IP address, written "DNS:example.org" or "IP:127.0.0.1".
        std::vector<std::string> AlternativeNames;
        /// Why the normal verification failed, as a readable sentence. Empty if the certificate is trusted.
        std::string Problem;
    };

    /**
     * How far a server certificate is trusted.
     */
    enum class CertificateTrust {
        /// Valid by the normal verification (trust store, host name, validity). Also the result for http:// addresses.
        Trusted,
        /// Not valid by the normal verification, but its fingerprint is the accepted one.
        Accepted,
        /// Not valid by the normal verification and not accepted. The user has to decide.
        Untrusted
    };

    /**
     * The result of checkServerCertificate.
     */
    struct CertificateCheck {
        CertificateTrust Trust = CertificateTrust::Untrusted;
        /// True if an accepted fingerprint was given, the certificate is not officially valid and the server
        /// presents a certificate with another fingerprint (also if the accepted fingerprint is malformed).
        bool Changed = false;
        /// The certificate of the server. Empty for http:// addresses.
        CertificateInfo Certificate;
    };

    /**
     * Brings a SHA-256 fingerprint into the canonical form: 64 upper-case hexadecimal digits in 32 pairs separated by
     * colons ("AB:CD:..."). Upper and lower case, colons and white space are ignored on input, so
     * "ab cd ..." and "AB:CD:..." are the same fingerprint.
     * @param fingerprint The fingerprint in any of these notations.
     * @return The canonical form, or an empty string if the input is empty or no SHA-256 fingerprint (not exactly
     *         64 hexadecimal digits). A malformed fingerprint is never equal to a certificate.
     */
    SYSMLV2SERVICE_EXPORT std::string normalizeCertificateFingerprint(const std::string& fingerprint);

    /**
     * Checks the certificate of a server without sending anything of an HTTP request (no credentials, no token):
     * only a TLS handshake takes place (CURLOPT_CONNECT_ONLY).
     *
     * One handshake with the normal verification (trust store of the system plus caFile, host name, validity) is made.
     * If it succeeds the result is Trusted. If it fails because of the certificate (CURLE_PEER_FAILED_VERIFICATION)
     * the certificate of this very handshake is read and its SHA-256 fingerprint is compared with the accepted one:
     * equal gives Accepted, otherwise Untrusted (Changed if a fingerprint was given).
     *
     * The scheme is judged as libcurl does (so "https:/host" is https, "host:8080" is http). For http, with any case
     * of the scheme or without one, nothing is contacted and the result is Trusted with an empty CertificateInfo.
     *
     * An HTTPS proxy (environment variable https_proxy or all_proxy with an https:// address) is not supported for an
     * untrusted certificate: libcurl uses the same TLS callbacks for the proxy, and the certificate of the proxy must
     * never be offered to the user as the one of the server. A plain http proxy (CONNECT tunnel) is fine.
     *
     * @param serverAddress The address of the server, e.g. "https://host:8443/".
     * @param acceptedSha256 The fingerprint the user accepted earlier (any notation of
     *                       normalizeCertificateFingerprint), empty if none. A non-empty but malformed value matches
     *                       nothing.
     * @param caFile Optional PEM file with additional trust anchors (CURLOPT_CAINFO), empty for the system store only.
     * @param isCancelled Optional. Polled during the connection, a true aborts it with ABORTED_BY_CALLBACK.
     * @return The result.
     * @throws EXCEPTIONS::ConnectionError for every failure that is not a certificate problem of the server (host not
     *         reachable, timeout, no TLS, cancelled, unsupported scheme, malformed address (URL_FORMAT), a problem with
     *         an HTTPS proxy (PROXY), a libcurl that does not use the OpenSSL of this library, ...).
     */
    SYSMLV2SERVICE_EXPORT CertificateCheck checkServerCertificate(const std::string& serverAddress,
                                                                  const std::string& acceptedSha256 = "",
                                                                  const std::string& caFile = "",
                                                                  const std::function<bool()>& isCancelled = {});
}
