//---------------------------------------------------------
// Constants, Definitions, Pragmas
//---------------------------------------------------------

//---------------------------------------------------------
// External Classes
//---------------------------------------------------------
#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <ctime>
#include <string>
#include <vector>
#include <curl/curl.h>
#include <openssl/asn1.h>
#include <openssl/bio.h>
#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/ssl.h>
#include <openssl/x509.h>
#include <openssl/x509v3.h>

//---------------------------------------------------------
// Internal Classes
//---------------------------------------------------------
#include "CertificateSupport.h"
#include "CurlCommon.h"
#include <sysmlv2/service/online/ConnectionError.h>
#include <sysmlv2/service/online/ServerCertificate.h>

namespace SysMLv2::API {

    namespace {
        constexpr std::size_t MaxNameBytes = 512;
        constexpr std::size_t MaxAlternativeNameBytes = 255;
        constexpr std::size_t MaxAlternativeNames = 64;

        struct BioDeleter {
            void operator()(BIO* bio) const { BIO_free_all(bio); }
        };
        struct GeneralNamesDeleter {
            void operator()(GENERAL_NAMES* names) const { GENERAL_NAMES_free(names); }
        };

        std::string lowerAscii(std::string text) {
            std::transform(text.begin(), text.end(), text.begin(),
                           [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            return text;
        }

        std::string formatTime(const ASN1_TIME* time) {
            struct tm parsed {};
            if (time == nullptr || ASN1_TIME_to_tm(time, &parsed) != 1)
                return "";
            char buffer[96]; // large enough for any int, so the output can never be truncated
            std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02dT%02d:%02d:%02dZ", parsed.tm_year + 1900,
                          parsed.tm_mon + 1, parsed.tm_mday, parsed.tm_hour, parsed.tm_min, parsed.tm_sec);
            return buffer;
        }

        std::string formatName(const X509_NAME* name) {
            if (name == nullptr)
                return "";
            std::unique_ptr<BIO, BioDeleter> bio(BIO_new(BIO_s_mem()));
            if (!bio)
                return "";
            // RFC 2253 with escaped control characters, but readable (not escaped) UTF-8.
            const unsigned long flags = XN_FLAG_RFC2253 & ~static_cast<unsigned long>(ASN1_STRFLGS_ESC_MSB);
            if (X509_NAME_print_ex(bio.get(), name, 0, flags) < 0)
                return "";
            char* data = nullptr;
            const long length = BIO_get_mem_data(bio.get(), &data);
            if (length <= 0 || data == nullptr)
                return "";
            return detail::sanitizeServerText(std::string(data, static_cast<std::size_t>(length)), MaxNameBytes);
        }

        std::string formatIpAddress(const unsigned char* bytes, int length) {
            char buffer[64];
            if (length == 4) {
                std::snprintf(buffer, sizeof(buffer), "%u.%u.%u.%u", bytes[0], bytes[1], bytes[2], bytes[3]);
                return buffer;
            }
            if (length != 16)
                return "";
            unsigned groups[8];
            for (int i = 0; i < 8; ++i)
                groups[i] = (static_cast<unsigned>(bytes[2 * i]) << 8) | bytes[2 * i + 1];
            // compress the longest run of zero groups (at least two), as RFC 5952 recommends
            int bestStart = -1, bestLength = 0;
            for (int i = 0; i < 8;) {
                if (groups[i] != 0) {
                    ++i;
                    continue;
                }
                int j = i;
                while (j < 8 && groups[j] == 0)
                    ++j;
                if (j - i > bestLength) {
                    bestStart = i;
                    bestLength = j - i;
                }
                i = j;
            }
            if (bestLength < 2)
                bestStart = -1;
            std::string text;
            for (int i = 0; i < 8; ++i) {
                if (i == bestStart) {
                    text += "::";
                    i += bestLength - 1;
                    continue;
                }
                if (!text.empty() && text.back() != ':')
                    text += ':';
                std::snprintf(buffer, sizeof(buffer), "%x", groups[i]);
                text += buffer;
            }
            return text;
        }

        std::vector<std::string> readAlternativeNames(X509* certificate) {
            std::vector<std::string> result;
            std::unique_ptr<GENERAL_NAMES, GeneralNamesDeleter> names(static_cast<GENERAL_NAMES*>(
                    X509_get_ext_d2i(certificate, NID_subject_alt_name, nullptr, nullptr)));
            if (!names)
                return result;
            const int count = sk_GENERAL_NAME_num(names.get());
            for (int i = 0; i < count && result.size() < MaxAlternativeNames; ++i) {
                const GENERAL_NAME* name = sk_GENERAL_NAME_value(names.get(), i);
                if (name == nullptr)
                    continue;
                if (name->type == GEN_DNS && name->d.dNSName != nullptr) {
                    const auto* data = ASN1_STRING_get0_data(name->d.dNSName);
                    const int length = ASN1_STRING_length(name->d.dNSName);
                    if (data != nullptr && length >= 0)
                        result.push_back("DNS:" + detail::sanitizeServerText(
                                std::string(reinterpret_cast<const char*>(data), static_cast<std::size_t>(length)),
                                MaxAlternativeNameBytes));
                } else if (name->type == GEN_IPADD && name->d.iPAddress != nullptr) {
                    const std::string address = formatIpAddress(ASN1_STRING_get0_data(name->d.iPAddress),
                                                                ASN1_STRING_length(name->d.iPAddress));
                    if (!address.empty())
                        result.push_back("IP:" + address);
                }
            }
            return result;
        }

        /**
         * Receives the leaf certificate during the handshake. libcurl cannot hand out the TLS session of a connect only
         * transfer, so the certificate is taken in the certificate verification callback of OpenSSL, which sees the
         * certificate chain exactly once per handshake. libcurl uses the same callbacks for the handshake with an HTTPS
         * proxy, so the handshakes are counted: Leaf is the certificate of the last handshake that presented one.
         * It lives in the Probe, declared before the curl handle.
         */
        struct LeafCapture {
            detail::X509Handle Leaf;
            int Contexts = 0;     ///< TLS handshakes that were started (SSL_CTX function calls)
            int Certificates = 0; ///< TLS handshakes that presented a certificate
        };

        /**
         * The default behaviour of OpenSSL (X509_verify_cert on the prepared store context, its result decides), plus
         * keeping the leaf certificate. No exception leaves this function.
         */
        int captureCertificate(X509_STORE_CTX* storeContext, void* userData) {
            auto* capture = static_cast<LeafCapture*>(userData);
            if (capture == nullptr || storeContext == nullptr)
                return 0;
            X509* leaf = X509_STORE_CTX_get0_cert(storeContext);
            if (leaf != nullptr && X509_up_ref(leaf) == 1) {
                capture->Leaf.reset(leaf);
                ++capture->Certificates;
            }
            return X509_verify_cert(storeContext);
        }

        CURLcode installCapture(CURL*, void* sslContext, void* userData) {
            if (sslContext == nullptr || userData == nullptr)
                return CURLE_ABORTED_BY_CALLBACK;
            ++static_cast<LeafCapture*>(userData)->Contexts;
            SSL_CTX_set_cert_verify_callback(static_cast<SSL_CTX*>(sslContext), captureCertificate, userData);
            return CURLE_OK;
        }

        /**
         * One connect only transfer (TLS handshake with verification, no HTTP request). The constructor sets the options
         * and performs the transfer, the result is in Result. The connection is closed with the transfer, the handle (for
         * the error information) lives as long as the object.
         */
        struct Probe {
            Probe(const std::string& url, const std::string& caFile, const std::function<bool()>& isCancelled) {
                Handle.reset(curl_easy_init());
                if (!Handle)
                    throw EXCEPTIONS::ConnectionError(EXCEPTIONS::FAILED_INIT);
                CURL* handle = Handle.get();
                detail::setCurlOption(handle, CURLOPT_ERRORBUFFER, ErrorBuffer);
                detail::setCurlOption(handle, CURLOPT_URL, url.c_str());
                detail::setCurlOption(handle, CURLOPT_PROTOCOLS_STR, "https");
                detail::setCurlOption(handle, CURLOPT_CONNECT_ONLY, 1L); // no HTTP request, no credentials
                detail::setCurlOption(handle, CURLOPT_SSL_OPTIONS, static_cast<long>(CURLSSLOPT_NATIVE_CA));
                detail::setCurlOption(handle, CURLOPT_SSL_VERIFYPEER, 1L);
                detail::setCurlOption(handle, CURLOPT_SSL_VERIFYHOST, 2L);
                detail::setCurlOption(handle, CURLOPT_SSL_SESSIONID_CACHE, 0L);
                if (!caFile.empty())
                    detail::setCurlOption(handle, CURLOPT_CAINFO, caFile.c_str());
                detail::setCurlOption(handle, CURLOPT_FOLLOWLOCATION, 0L);
                detail::setCurlOption(handle, CURLOPT_CONNECTTIMEOUT, 10L);
                detail::setCurlOption(handle, CURLOPT_TIMEOUT, 30L);
                detail::setCurlOption(handle, CURLOPT_NOSIGNAL, 1L);
                detail::setCurlOption(handle, CURLOPT_SSL_CTX_FUNCTION, installCapture);
                detail::setCurlOption(handle, CURLOPT_SSL_CTX_DATA, &Capture);
                if (isCancelled) {
                    detail::setCurlOption(handle, CURLOPT_NOPROGRESS, 0L);
                    detail::setCurlOption(handle, CURLOPT_XFERINFOFUNCTION, detail::abortIfCancelled);
                    detail::setCurlOption(handle, CURLOPT_XFERINFODATA, &isCancelled);
                }
                Result = detail::performTransfer(handle, isCancelled);
            }
            Probe(const Probe&) = delete;
            Probe& operator=(const Probe&) = delete;

            char ErrorBuffer[CURL_ERROR_SIZE] = {0}; // both must outlive the handle: declared first, destroyed last
            LeafCapture Capture;
            detail::CurlHandle Handle;
            CURLcode Result = CURLE_FAILED_INIT;
        };
    }

    namespace detail {
        bool curlUsesLinkedOpenSsl() {
            static const bool same = []() {
                const curl_version_info_data* info = curl_version_info(CURLVERSION_NOW);
                if (info == nullptr || (info->features & CURL_VERSION_SSL) == 0 || info->ssl_version == nullptr)
                    return false;
                // libcurl: "OpenSSL/3.6.5", OpenSSL: "OpenSSL 3.6.5 7 Apr 2026"
                const std::string curlVersion = info->ssl_version;
                const std::string linkedVersion = OpenSSL_version(OPENSSL_VERSION);
                if (curlVersion.compare(0, 8, "OpenSSL/") != 0 || linkedVersion.compare(0, 8, "OpenSSL ") != 0)
                    return false;
                auto firstWord = [](const std::string& text) {
                    return text.substr(0, text.find(' '));
                };
                const std::string fromCurl = firstWord(curlVersion.substr(8));
                return !fromCurl.empty() && fromCurl == firstWord(linkedVersion.substr(8));
            }();
            return same;
        }

        std::string sanitizeServerText(const std::string& text, std::size_t maxBytes) {
            std::string result;
            std::size_t i = 0;
            while (i < text.size()) {
                const unsigned char first = static_cast<unsigned char>(text[i]);
                std::size_t length = 0;
                char32_t codePoint = 0;
                if (first < 0x80) {
                    length = 1;
                    codePoint = first;
                } else if (first >= 0xC2 && first <= 0xDF) {
                    length = 2;
                    codePoint = first & 0x1Fu;
                } else if (first >= 0xE0 && first <= 0xEF) {
                    length = 3;
                    codePoint = first & 0x0Fu;
                } else if (first >= 0xF0 && first <= 0xF4) {
                    length = 4;
                    codePoint = first & 0x07u;
                }
                bool valid = length != 0 && i + length <= text.size();
                for (std::size_t k = 1; valid && k < length; ++k) {
                    const unsigned char next = static_cast<unsigned char>(text[i + k]);
                    if ((next & 0xC0u) != 0x80u) {
                        valid = false;
                        break;
                    }
                    codePoint = (codePoint << 6) | (next & 0x3Fu);
                }
                if (valid && ((length == 3 && (codePoint < 0x800 || (codePoint >= 0xD800 && codePoint <= 0xDFFF))) ||
                              (length == 4 && (codePoint < 0x10000 || codePoint > 0x10FFFF))))
                    valid = false;

                const bool forbidden = !valid || codePoint < 0x20 || codePoint == 0x7F ||
                                       (codePoint >= 0x80 && codePoint <= 0x9F) || codePoint == 0x061C ||
                                       (codePoint >= 0x200B && codePoint <= 0x200F) ||
                                       (codePoint >= 0x2028 && codePoint <= 0x202E) ||
                                       (codePoint >= 0x2066 && codePoint <= 0x2069) || codePoint == 0xFEFF;
                const std::size_t consumed = valid ? length : 1;
                const std::size_t outputLength = forbidden ? 1 : consumed;
                if (result.size() + outputLength > maxBytes) {
                    result += "...";
                    return result;
                }
                if (forbidden)
                    result += '?';
                else
                    result.append(text, i, consumed);
                i += consumed;
            }
            return result;
        }

        std::string certificateFingerprint(X509* certificate) {
            if (certificate == nullptr)
                return "";
            unsigned char* der = nullptr;
            const int derLength = i2d_X509(certificate, &der);
            if (derLength <= 0 || der == nullptr)
                return "";
            std::array<unsigned char, EVP_MAX_MD_SIZE> digest{};
            unsigned int digestLength = 0;
            const int ok = EVP_Digest(der, static_cast<std::size_t>(derLength), digest.data(), &digestLength,
                                      EVP_sha256(), nullptr);
            OPENSSL_free(der);
            if (ok != 1 || digestLength != 32)
                return "";
            static const char Digits[] = "0123456789ABCDEF";
            std::string text;
            for (unsigned int i = 0; i < digestLength; ++i) {
                if (i != 0)
                    text += ':';
                text += Digits[digest[i] >> 4];
                text += Digits[digest[i] & 0x0F];
            }
            return text;
        }

        CertificateInfo describeCertificate(X509* certificate) {
            CertificateInfo info;
            if (certificate == nullptr)
                return info;
            info.Sha256 = certificateFingerprint(certificate);
            info.Subject = formatName(X509_get_subject_name(certificate));
            info.Issuer = formatName(X509_get_issuer_name(certificate));
            info.ValidFrom = formatTime(X509_get0_notBefore(certificate));
            info.ValidTo = formatTime(X509_get0_notAfter(certificate));
            info.AlternativeNames = readAlternativeNames(certificate);
            return info;
        }

        std::string describeVerificationFailure(CURL* handle, const char* errorBuffer) {
            long verifyResult = 0;
            if (handle != nullptr)
                curl_easy_getinfo(handle, CURLINFO_SSL_VERIFYRESULT, &verifyResult);
            const std::string message = errorBuffer != nullptr ? sanitizeServerText(errorBuffer, 256) : std::string();

            switch (verifyResult) {
                case X509_V_ERR_DEPTH_ZERO_SELF_SIGNED_CERT:
                    return "The certificate is self-signed.";
                case X509_V_ERR_SELF_SIGNED_CERT_IN_CHAIN:
                    return "The certificate chain ends in a self-signed certificate that is not trusted.";
                case X509_V_ERR_UNABLE_TO_GET_ISSUER_CERT:
                case X509_V_ERR_UNABLE_TO_GET_ISSUER_CERT_LOCALLY:
                case X509_V_ERR_UNABLE_TO_VERIFY_LEAF_SIGNATURE:
                    return "The issuer of the certificate is unknown (the certificate was not issued by a trusted authority).";
                case X509_V_ERR_CERT_HAS_EXPIRED:
                    return "The certificate has expired.";
                case X509_V_ERR_CERT_NOT_YET_VALID:
                    return "The certificate is not yet valid.";
                case X509_V_OK:
                case X509_V_ERR_UNSPECIFIED: // libcurl's initial value, still there if the host name check failed first
                    break;
                default:
                    return std::string("The certificate could not be verified: ") +
                           X509_verify_cert_error_string(verifyResult) + ".";
            }

            // libcurl checks the host name first and stops there, so the result of the chain is not available.
            const std::string lower = lowerAscii(message);
            if (lower.find("subject name") != std::string::npos || lower.find("hostname") != std::string::npos)
                return "The certificate is not valid for the host name of the server (host name mismatch).";
            if (message.empty())
                return "The certificate could not be verified.";
            return "The certificate could not be verified: " + message;
        }
    }

    std::string normalizeCertificateFingerprint(const std::string& fingerprint) {
        std::string digits;
        for (const char raw : fingerprint) {
            const unsigned char c = static_cast<unsigned char>(raw);
            if (c == ':' || c == ' ' || c == '\t' || c == '\r' || c == '\n')
                continue;
            if (!std::isxdigit(c))
                return "";
            digits += static_cast<char>(std::toupper(c));
        }
        if (digits.size() != 64)
            return "";
        std::string text;
        for (std::size_t i = 0; i < digits.size(); i += 2) {
            if (i != 0)
                text += ':';
            text.append(digits, i, 2);
        }
        return text;
    }

    CertificateCheck checkServerCertificate(const std::string& serverAddress, const std::string& acceptedSha256,
                                            const std::string& caFile, const std::function<bool()>& isCancelled) {
        CertificateCheck check;

        // The scheme as libcurl judges it. An address without scheme is http: nothing is contacted, there is no
        // certificate to check.
        const std::string scheme = detail::schemeOfAddress(serverAddress);
        if (scheme == "http") {
            check.Trust = CertificateTrust::Trusted;
            return check;
        }
        if (scheme != "https")
            throw EXCEPTIONS::ConnectionError(EXCEPTIONS::UNSUPPORTED_PROTOCOL);
        detail::ensureCurlInitialised();
        if (!detail::curlUsesLinkedOpenSsl())
            throw detail::opensslMismatchError();

        // One handshake with the normal verification, including the host name. The certificate is kept by the callback
        // of the verification, so the certificate that is judged is the one that is reported.
        Probe probe(serverAddress, caFile, isCancelled);
        if (probe.Result == CURLE_OK) {
            check.Trust = CertificateTrust::Trusted;
            check.Certificate = detail::describeCertificate(probe.Capture.Leaf.get());
            return check;
        }
        if (probe.Result != CURLE_PEER_FAILED_VERIFICATION)
            throw EXCEPTIONS::ConnectionError(detail::toConnectionError(probe.Result));

        // libcurl runs the same callbacks for the handshake with an HTTPS proxy. The certificate is only the one of the
        // server if exactly one handshake was started, it presented a certificate and it is not the failed one of an
        // HTTPS proxy. In every other case the certificate of the proxy could be mistaken for the one of the server,
        // so nothing is reported.
        if (probe.Capture.Contexts != 1 || probe.Capture.Certificates != 1 || detail::proxyHandshakeFailed(probe.Handle.get()))
            throw detail::httpsProxyError();
        const auto& leaf = probe.Capture.Leaf;
        if (!leaf)
            throw EXCEPTIONS::ConnectionError(EXCEPTIONS::SSL_CONNECT_ERROR);

        check.Certificate = detail::describeCertificate(leaf.get());
        if (check.Certificate.Sha256.empty())
            throw EXCEPTIONS::ConnectionError(EXCEPTIONS::SSL_CONNECT_ERROR);
        std::string problem = detail::describeVerificationFailure(probe.Handle.get(), probe.ErrorBuffer);

        // Additional findings from the certificate itself, as libcurl reports only the first failure.
        if (X509_cmp_current_time(X509_get0_notAfter(leaf.get())) < 0 &&
            problem.find("expired") == std::string::npos)
            problem += " The certificate has expired.";
        if (X509_cmp_current_time(X509_get0_notBefore(leaf.get())) > 0 &&
            problem.find("not yet valid") == std::string::npos)
            problem += " The certificate is not yet valid.";
        if (problem.find("host name mismatch") != std::string::npos && X509_self_signed(leaf.get(), 0) == 1)
            problem += " The certificate is self-signed.";
        check.Certificate.Problem = problem;

        const std::string accepted = normalizeCertificateFingerprint(acceptedSha256);
        const bool acceptedGiven = !acceptedSha256.empty();
        // A malformed accepted fingerprint is empty here and never equals a real one: fail closed.
        if (!accepted.empty() && accepted == check.Certificate.Sha256) {
            check.Trust = CertificateTrust::Accepted;
            check.Changed = false;
        } else {
            check.Trust = CertificateTrust::Untrusted;
            check.Changed = acceptedGiven;
        }
        return check;
    }
}
