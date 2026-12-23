//---------------------------------------------------------
// Constants, Definitions, Pragmas
//---------------------------------------------------------
#pragma once
//---------------------------------------------------------
// External Classes
//---------------------------------------------------------
#include <string>
//---------------------------------------------------------
// Internal Classes
//---------------------------------------------------------
#include <sysmlv2/service/online/ConnectionError.h>
#include <sysmlv2/service/sysmlv2service_global.h>

namespace SysMLv2::API::EXCEPTIONS {
    /**
     * Thrown if the certificate of a server is not accepted: the normal verification failed (self-signed, expired,
     * unknown issuer, wrong host name, ...) or a certificate was accepted by its fingerprint and the server presents
     * another one. The request was aborted during the TLS handshake, so nothing of the HTTP request (and thus no
     * token or password) has been sent.
     *
     * It is a ConnectionError with errorType() PEER_FAILED_VERIFICATION, so existing catch blocks keep working.
     */
    class SYSMLV2SERVICE_EXPORT CertificateError : public ConnectionError {
    public:
        CertificateError() = delete;

        /**
         * @param problem A readable sentence about the reason. It may contain data of the server, but never control
         *                characters.
         * @param presentedSha256 SHA-256 fingerprint (canonical form, see normalizeCertificateFingerprint) of the
         *                        certificate the server presented, empty if it is not known.
         */
        explicit CertificateError(std::string problem, std::string presentedSha256 = "");

        /**
         * @return The reason why the certificate was rejected.
         */
        const std::string& problem() const noexcept;

        /**
         * @return The fingerprint of the certificate the server presented, empty if it is not known.
         */
        const std::string& presentedSha256() const noexcept;

    private:
        std::string Problem;
        std::string PresentedSha256;
    };
}
