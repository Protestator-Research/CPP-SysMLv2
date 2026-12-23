//---------------------------------------------------------
// Constants, Definitions, Pragmas
//---------------------------------------------------------

//---------------------------------------------------------
// External Classes
//---------------------------------------------------------
#include <string>
#include <curl/curl.h>
#include <openssl/ssl.h>
#include <openssl/x509.h>
#include <openssl/x509_vfy.h>

//---------------------------------------------------------
// Internal Classes
//---------------------------------------------------------
#include "CertificateSupport.h"
#include "CurlCommon.h"
#include <sysmlv2/service/online/CertificateError.h>
#include <sysmlv2/service/online/ConnectionError.h>
#include <sysmlv2/service/online/HttpRequest.h>
#include <sysmlv2/service/online/NotEnoughMemoryError.h>
#include <sysmlv2/service/online/ServerCertificate.h>

namespace SysMLv2::API {

    namespace {
        /**
         * The data of the certificate callback. It lives on the stack of performHttpRequest, declared before the curl
         * handle, so it outlives every callback of the handle (the handle is cleaned up first). The callbacks run
         * synchronously in the thread of curl_easy_perform.
         */
        struct PinnedCertificate {
            std::string Expected;  ///< canonical fingerprint, empty if the given one is malformed (matches nothing)
            std::string Presented; ///< fingerprint of the certificate the server presented
            bool Called = false;    ///< the certificate callback ran at least once
            bool Rejected = false;
            int Contexts = 0;       ///< TLS handshakes that were started (SSL_CTX function calls)
            bool MultipleHandshakes = false; ///< a second handshake (HTTPS proxy) was refused
        };

        /**
         * Replaces the verification of OpenSSL by the comparison of the fingerprint of the leaf certificate. Returns 1
         * only for the accepted certificate. No exception leaves this function.
         */
        int verifyPinnedCertificate(X509_STORE_CTX* storeContext, void* userData) {
            auto* pin = static_cast<PinnedCertificate*>(userData);
            try {
                if (pin == nullptr || storeContext == nullptr)
                    return 0;
                pin->Called = true;
                pin->Rejected = true; // until the certificate matches
                X509* leaf = X509_STORE_CTX_get0_cert(storeContext);
                if (leaf == nullptr) {
                    X509_STORE_CTX_set_error(storeContext, X509_V_ERR_APPLICATION_VERIFICATION);
                    return 0;
                }
                pin->Presented = detail::certificateFingerprint(leaf);
                if (!pin->Expected.empty() && !pin->Presented.empty() && pin->Presented == pin->Expected) {
                    pin->Rejected = false;
                    X509_STORE_CTX_set_error(storeContext, X509_V_OK);
                    return 1;
                }
            } catch (...) {
            }
            if (storeContext != nullptr)
                X509_STORE_CTX_set_error(storeContext, X509_V_ERR_APPLICATION_VERIFICATION);
            return 0;
        }

        /**
         * CURLOPT_SSL_CTX_FUNCTION: installs the comparison. SSL_VERIFY_PEER makes a rejection abort the handshake
         * itself (certificate_verify_failed), so a different certificate never gets as far as the HTTP request and
         * the verification result of OpenSSL is not evaluated a second time by libcurl (where a platform trust store
         * could still approve it).
         */
        CURLcode configurePinnedContext(CURL*, void* sslContext, void* userData) {
            try {
                auto* context = static_cast<SSL_CTX*>(sslContext);
                if (context == nullptr || userData == nullptr)
                    return CURLE_ABORTED_BY_CALLBACK;
                // libcurl runs this function for the handshake with an HTTPS proxy, too. The accepted certificate is the
                // one of the server: the pinned mode is only for a direct connection or one through a CONNECT tunnel of
                // a plain http proxy, so a second handshake (or a failing first one, see performHttpRequest) is refused.
                auto* pin = static_cast<PinnedCertificate*>(userData);
                if (++pin->Contexts > 1) {
                    pin->MultipleHandshakes = true;
                    return CURLE_ABORTED_BY_CALLBACK;
                }
                SSL_CTX_set_verify(context, SSL_VERIFY_PEER, nullptr);
                SSL_CTX_set_cert_verify_callback(context, verifyPinnedCertificate, userData);
                return CURLE_OK;
            } catch (...) {
                return CURLE_ABORTED_BY_CALLBACK;
            }
        }
    }

    HttpResult performHttpRequest(const HttpRequestParameters& parameters) {
        using namespace detail;

        detail::ensureCurlInitialised();

        const bool pinned = !parameters.AcceptedCertificateSha256.empty();
        // The SSL_CTX of libcurl is only touched if libcurl uses the OpenSSL that is linked here. An ordinary verified
        // request does not depend on it.
        if (pinned && !curlUsesLinkedOpenSsl())
            throw opensslMismatchError();

        HttpResult response;

        // Both are used by callbacks of the handle and therefore declared before it: destroyed after it.
        char errorBuffer[CURL_ERROR_SIZE] = {0};
        PinnedCertificate pin;

        CurlHandle serverConnection(curl_easy_init());
        if (!serverConnection)
            throw EXCEPTIONS::NotEnoughMemoryError();

        CurlHeaderList headerList;
        auto appendHeader = [&headerList](const std::string& header) {
            curl_slist* extended = curl_slist_append(headerList.get(), header.c_str());
            if (!extended)
                throw EXCEPTIONS::NotEnoughMemoryError();
            headerList.release();
            headerList.reset(extended);
        };
        appendHeader("Content-Type: application/json");
        appendHeader("Accept: application/json");
        appendHeader("Expect:"); // no "Expect: 100-continue" stall on larger POST/PUT bodies
        if (!parameters.BearerToken.empty())
            appendHeader("Authorization: Bearer " + parameters.BearerToken);

        CURL* handle = serverConnection.get();
        setCurlOption(handle, CURLOPT_ERRORBUFFER, errorBuffer);
        setCurlOption(handle, CURLOPT_URL, parameters.Url.c_str());
        setCurlOption(handle, CURLOPT_CUSTOMREQUEST, parameters.Method.c_str());
        setCurlOption(handle, CURLOPT_WRITEFUNCTION, appendToString);
        setCurlOption(handle, CURLOPT_WRITEDATA, &response.Body);
        setCurlOption(handle, CURLOPT_HEADERFUNCTION, appendToString);
        setCurlOption(handle, CURLOPT_HEADERDATA, &response.Headers);
        setCurlOption(handle, CURLOPT_HTTPHEADER, headerList.get());
        setCurlOption(handle, CURLOPT_SSL_OPTIONS, static_cast<long>(CURLSSLOPT_NATIVE_CA));
        setCurlOption(handle, CURLOPT_FOLLOWLOCATION, 0L); // the token must not follow a redirect to another host
        setCurlOption(handle, CURLOPT_CONNECTTIMEOUT, 10L);
        setCurlOption(handle, CURLOPT_TIMEOUT, 120L);
        setCurlOption(handle, CURLOPT_NOSIGNAL, 1L);
        if (!parameters.CaFile.empty())
            setCurlOption(handle, CURLOPT_CAINFO, parameters.CaFile.c_str());

        if (parameters.Method == "POST" || parameters.Method == "PUT") {
            setCurlOption(handle, CURLOPT_POSTFIELDSIZE_LARGE, static_cast<curl_off_t>(parameters.Body.size()));
            setCurlOption(handle, CURLOPT_POSTFIELDS, parameters.Body.c_str());
        }

        if (parameters.IsCancelled) {
            setCurlOption(handle, CURLOPT_NOPROGRESS, 0L);
            setCurlOption(handle, CURLOPT_XFERINFOFUNCTION, abortIfCancelled);
            setCurlOption(handle, CURLOPT_XFERINFODATA, &parameters.IsCancelled);
        }

        // A pinned request must be https (an http address would send the token in clear text), otherwise the transfer
        // is limited to http and https.
        setCurlOption(handle, CURLOPT_PROTOCOLS_STR, pinned ? "https" : "http,https");
        if (pinned) {
            // Only the accepted certificate passes. libcurl's own verification stays on (VERIFYPEER), the comparison
            // replaces the chain verification of OpenSSL. The host name is not checked in this mode only.
            pin.Expected = normalizeCertificateFingerprint(parameters.AcceptedCertificateSha256);
            setCurlOption(handle, CURLOPT_SSL_VERIFYPEER, 1L);
            setCurlOption(handle, CURLOPT_SSL_VERIFYHOST, 0L);
            setCurlOption(handle, CURLOPT_SSL_SESSIONID_CACHE, 0L); // no session that was not checked by this comparison
            setCurlOption(handle, CURLOPT_SSL_CTX_FUNCTION, configurePinnedContext);
            setCurlOption(handle, CURLOPT_SSL_CTX_DATA, &pin);
        } else {
            setCurlOption(handle, CURLOPT_SSL_VERIFYPEER, 1L);
            setCurlOption(handle, CURLOPT_SSL_VERIFYHOST, 2L);
        }

        const CURLcode serverResult = performTransfer(handle, parameters.IsCancelled);
        // The handshake with an HTTPS proxy failed (pinned: its certificate is not the accepted one, which says nothing
        // about the server): a proxy problem, no certificate of the server.
        if (pinned && (pin.MultipleHandshakes || proxyHandshakeFailed(handle)))
            throw httpsProxyError();
        if (serverResult == CURLE_PEER_FAILED_VERIFICATION && !pinned && proxyHandshakeFailed(handle)) {
            throw EXCEPTIONS::ConnectionError(EXCEPTIONS::PROXY,
                    "Error in the network stack: the certificate of the HTTPS proxy was rejected.");
        }
        if (pin.Rejected) {
            throw EXCEPTIONS::CertificateError(
                    pin.Expected.empty()
                            ? "The accepted certificate fingerprint is malformed, so no certificate matches it."
                            : "The server presents another certificate than the accepted one.",
                    pin.Presented);
        }
        if (serverResult == CURLE_PEER_FAILED_VERIFICATION)
            throw EXCEPTIONS::CertificateError(describeVerificationFailure(handle, errorBuffer));
        if (serverResult != CURLE_OK)
            throw EXCEPTIONS::ConnectionError(toConnectionError(serverResult));

        // A pinned transfer that was not checked by the comparison must not be trusted.
        if (pinned && !pin.Called)
            throw EXCEPTIONS::ConnectionError(EXCEPTIONS::SSL_CONNECT_ERROR,
                    "Error in the network stack: the accepted certificate could not be checked.");

        curl_easy_getinfo(handle, CURLINFO_RESPONSE_CODE, &response.Status);
        return response;
    }
}
