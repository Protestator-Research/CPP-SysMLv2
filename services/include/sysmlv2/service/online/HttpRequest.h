//---------------------------------------------------------
// Constants, Definitions, Pragmas
//---------------------------------------------------------
#pragma once
//---------------------------------------------------------
// External Classes
//---------------------------------------------------------
#include <functional>
#include <string>
//---------------------------------------------------------
// Internal Classes
//---------------------------------------------------------
#include <sysmlv2/service/sysmlv2service_global.h>

namespace SysMLv2::API {
    /**
     * The parameters of one HTTP request.
     */
    struct HttpRequestParameters {
        /// "GET", "POST", "PUT", "DELETE", ... (upper case). POST and PUT send Body, all others send no body.
        std::string Method = "GET";
        /// The complete URL. Redirects are never followed, so the token cannot reach another host.
        std::string Url;
        /// The bearer token. The Authorization header is only sent if it is not empty.
        std::string BearerToken;
        /// The body of POST and PUT (JSON).
        std::string Body;
        /// SHA-256 fingerprint of a certificate the user accepted (any notation of normalizeCertificateFingerprint).
        /// Empty: the normal verification applies, exactly as without this field. Non-empty: only a server whose
        /// certificate has exactly this fingerprint is accepted (no host name and no validity check, but no other
        /// certificate either, also not an officially valid one). A malformed value accepts nothing. Only https:// URLs
        /// are possible then (an http:// URL fails with UNSUPPORTED_PROTOCOL before anything is sent) and no HTTPS proxy
        /// (ConnectionError PROXY); a proxy that forwards the connection with CONNECT (http://proxy) is fine.
        std::string AcceptedCertificateSha256;
        /// Optional PEM file with additional trust anchors for the normal verification.
        std::string CaFile;
        /// Optional. Polled during the request, a true aborts it with ABORTED_BY_CALLBACK. Must not throw.
        std::function<bool()> IsCancelled;
    };

    /**
     * The answer to an HTTP request.
     */
    struct HttpResult {
        long Status = 0;
        std::string Body;
        /// The raw response headers (all header sets, if the server sent e.g. "100 Continue" first).
        std::string Headers;
    };

    /**
     * Performs one HTTP request with libcurl. Timeouts: 10 s to connect, 120 s in total. A status outside of 2xx is
     * returned, not thrown.
     * @param parameters The request.
     * @return Status, body and raw headers of the answer.
     * @throws EXCEPTIONS::CertificateError if the certificate of the server is not accepted (normal verification
     *         failed, or the fingerprint is not the accepted one). The handshake is aborted before anything of the
     *         request is sent.
     * @throws EXCEPTIONS::ConnectionError for every other failure (also a problem with the certificate of an HTTPS proxy,
     *         error type PROXY, and a libcurl that does not use the OpenSSL of this library when a certificate is
     *         accepted; the protocols are limited to http and https, to https with an accepted certificate) of the network stack, also if the request was
     *         cancelled (ABORTED_BY_CALLBACK).
     * @throws EXCEPTIONS::NotEnoughMemoryError if libcurl cannot be initialised.
     */
    SYSMLV2SERVICE_EXPORT HttpResult performHttpRequest(const HttpRequestParameters& parameters);
}
