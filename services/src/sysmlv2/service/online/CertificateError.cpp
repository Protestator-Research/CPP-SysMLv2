//---------------------------------------------------------
// External Classes
//---------------------------------------------------------
#include <utility>
//---------------------------------------------------------
// Internal Classes
//---------------------------------------------------------
#include "sysmlv2/service/online/CertificateError.h"

namespace SysMLv2::API::EXCEPTIONS {
    CertificateError::CertificateError(std::string problem, std::string presentedSha256) :
            ConnectionError(PEER_FAILED_VERIFICATION, "The certificate of the server was rejected: " + problem),
            Problem(std::move(problem)),
            PresentedSha256(std::move(presentedSha256)) {
    }

    const std::string& CertificateError::problem() const noexcept {
        return Problem;
    }

    const std::string& CertificateError::presentedSha256() const noexcept {
        return PresentedSha256;
    }
}
