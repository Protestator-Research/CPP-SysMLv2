//---------------------------------------------------------
// Constants, Definitions, Pragmas
//---------------------------------------------------------
#pragma once
//---------------------------------------------------------
// External Classes
//---------------------------------------------------------
#include <memory>
#include <string>
#include <openssl/x509.h>
//---------------------------------------------------------
// Internal Classes
//---------------------------------------------------------
#include <sysmlv2/service/online/ServerCertificate.h>

/**
 * OpenSSL helpers shared by ServerCertificate.cpp and HttpRequest.cpp. Private to the library: this header is not
 * installed, so no OpenSSL header reaches the public API.
 */
namespace SysMLv2::API::detail {
    struct X509Deleter {
        void operator()(X509* certificate) const { X509_free(certificate); }
    };
    using X509Handle = std::unique_ptr<X509, X509Deleter>;

    /**
     * @return The SHA-256 over the DER encoding of the whole certificate in the canonical form
     *         (normalizeCertificateFingerprint), or an empty string if the certificate could not be encoded.
     */
    std::string certificateFingerprint(X509* certificate);

    /**
     * Reads the displayed data of a certificate (everything except CertificateInfo::Problem). The texts are
     * sanitised and bounded.
     */
    CertificateInfo describeCertificate(X509* certificate);

    /**
     * Replaces everything that must not reach a dialog or a log from a text of a server: control characters
     * (also C1), characters that reorder text (bidirectional controls), the line and paragraph separators and
     * invalid UTF-8 become '?'. The text is cut at a character boundary after maxBytes bytes and "..." is appended.
     */
    std::string sanitizeServerText(const std::string& text, std::size_t maxBytes);
}
