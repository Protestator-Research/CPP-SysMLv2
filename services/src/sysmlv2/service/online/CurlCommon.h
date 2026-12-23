//---------------------------------------------------------
// Constants, Definitions, Pragmas
//---------------------------------------------------------
#pragma once
//---------------------------------------------------------
// External Classes
//---------------------------------------------------------
#include <cctype>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <curl/curl.h>
//---------------------------------------------------------
// Internal Classes
//---------------------------------------------------------
#include <sysmlv2/service/online/ConnectionError.h>

/**
 * Helpers that are shared by the libcurl code of the online part (SysMLAPIImplementation, HttpRequest,
 * ServerCertificate). Private to the library: this header is not installed.
 */
namespace SysMLv2::API::detail {
    struct CurlDeleter {
        void operator()(CURL* handle) const { curl_easy_cleanup(handle); }
    };
    struct CurlSlistDeleter {
        void operator()(curl_slist* list) const { curl_slist_free_all(list); }
    };
    using CurlHandle = std::unique_ptr<CURL, CurlDeleter>;
    using CurlHeaderList = std::unique_ptr<curl_slist, CurlSlistDeleter>;

    /**
     * curl_global_init is not thread safe and must not be paired with curl_global_cleanup per use, since other users
     * of libcurl in the process would be broken. Thus it is done exactly once per process and never cleaned up.
     */
    inline void ensureCurlInitialised() {
        static std::once_flag flag;
        std::call_once(flag, []() { curl_global_init(CURL_GLOBAL_ALL); });
    }

    inline EXCEPTIONS::CONNECTION_ERROR_TYPE toConnectionError(CURLcode code) {
        return static_cast<EXCEPTIONS::CONNECTION_ERROR_TYPE>(code);
    }

    /**
     * Sets an option of the handle and throws ConnectionError if libcurl refuses it. Used for every option, so that
     * a security relevant option (verification, pinning) can never be silently missing.
     */
    template<typename Value>
    void setCurlOption(CURL* handle, CURLoption option, Value value) {
        const CURLcode result = curl_easy_setopt(handle, option, value);
        if (result != CURLE_OK)
            throw EXCEPTIONS::ConnectionError(toConnectionError(result));
    }

    /// CURLOPT_WRITEFUNCTION / CURLOPT_HEADERFUNCTION. No exception (bad_alloc) may pass through the C frames of libcurl:
    /// returning less than was given aborts the transfer with CURLE_WRITE_ERROR.
    inline size_t appendToString(char* contents, size_t size, size_t count, void* target) {
        try {
            static_cast<std::string*>(target)->append(contents, size * count);
            return size * count;
        } catch (...) {
            return 0;
        }
    }

    /**
     * The scheme (lower case) with which libcurl would treat the address: the address is parsed with the flags that
     * libcurl uses for CURLOPT_URL (CURLU_GUESS_SCHEME, CURLU_NON_SUPPORT_SCHEME), so "https:/host" or an address without
     * scheme ("host:8080", http) are judged as in the real request.
     * @throws EXCEPTIONS::ConnectionError URL_FORMAT if libcurl rejects the address.
     */
    inline std::string schemeOfAddress(const std::string& address) {
        std::unique_ptr<CURLU, decltype(&curl_url_cleanup)> url(curl_url(), curl_url_cleanup);
        if (!url)
            throw EXCEPTIONS::ConnectionError(EXCEPTIONS::FAILED_INIT);
        if (curl_url_set(url.get(), CURLUPART_URL, address.c_str(), CURLU_GUESS_SCHEME | CURLU_NON_SUPPORT_SCHEME) != CURLUE_OK)
            throw EXCEPTIONS::ConnectionError(EXCEPTIONS::URL_FORMAT);
        char* scheme = nullptr;
        if (curl_url_get(url.get(), CURLUPART_SCHEME, &scheme, 0) != CURLUE_OK || scheme == nullptr)
            throw EXCEPTIONS::ConnectionError(EXCEPTIONS::URL_FORMAT);
        std::string result(scheme);
        curl_free(scheme);
        for (auto& character : result)
            character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
        return result;
    }

    /**
     * True if the TLS handshake with an HTTPS proxy did not verify (CURLINFO_PROXY_SSL_VERIFYRESULT). libcurl sets the
     * result to "failed" when the handshake with the proxy starts and to "ok" only after it verified, it stays "ok"
     * (0) if no HTTPS proxy is used. Therefore a value other than 0 after a failed transfer means: the failure
     * is the one of the proxy, not of the server.
     */
    inline bool proxyHandshakeFailed(CURL* handle) {
        long result = 0;
        return curl_easy_getinfo(handle, CURLINFO_PROXY_SSL_VERIFYRESULT, &result) == CURLE_OK && result != 0;
    }

    /**
     * @return True if libcurl uses the OpenSSL that is linked into this library (same version). Only then an SSL_CTX that
     *         libcurl hands to the callbacks may be used with the OpenSSL functions of this library. Cached.
     */
    bool curlUsesLinkedOpenSsl();

    /// The error for a libcurl that does not use the linked OpenSSL.
    inline EXCEPTIONS::ConnectionError opensslMismatchError() {
        return EXCEPTIONS::ConnectionError(EXCEPTIONS::SSL_CONNECT_ERROR,
                "Error in the network stack: libcurl does not use the OpenSSL that sysmlv2service is linked with, so "
                "certificates cannot be checked or accepted (a normal verified request is still possible).");
    }

    inline EXCEPTIONS::ConnectionError httpsProxyError() {
        return EXCEPTIONS::ConnectionError(EXCEPTIONS::PROXY,
                "Error in the network stack: the connection goes through an HTTPS proxy. The certificate of a server cannot be "
                "checked or accepted through an HTTPS proxy (the proxy itself may be fine).");
    }

    /**
     * Progress callback (CURLOPT_XFERINFOFUNCTION) that aborts the transfer as soon as the cancel function of the
     * caller (userData: a const std::function<bool()>*) returns true. Exceptions never reach libcurl: an exception
     * counts as a cancellation.
     */
    inline int abortIfCancelled(void* userData, curl_off_t, curl_off_t, curl_off_t, curl_off_t) {
        try {
            const auto* isCancelled = static_cast<const std::function<bool()>*>(userData);
            return (isCancelled != nullptr && *isCancelled && (*isCancelled)()) ? 1 : 0;
        } catch (...) {
            return 1;
        }
    }

    /**
     * Performs the transfer of the handle. Without a cancel function this is curl_easy_perform. With one the transfer
     * runs on a multi handle that is polled every 100 ms, so a cancellation takes effect also while the peer is silent
     * (libcurl calls the progress callback only if something happens, which may be after the connect timeout).
     * @param handle The prepared easy handle.
     * @param isCancelled Optional, polled between the steps. True aborts with CURLE_ABORTED_BY_CALLBACK; an exception
     *                    counts as true.
     * @return The result of the transfer.
     */
    inline CURLcode performTransfer(CURL* handle, const std::function<bool()>& isCancelled) {
        if (!isCancelled)
            return curl_easy_perform(handle);

        auto cancelled = [&isCancelled]() {
            try {
                return isCancelled();
            } catch (...) {
                return true;
            }
        };
        std::unique_ptr<CURLM, decltype(&curl_multi_cleanup)> multi(curl_multi_init(), curl_multi_cleanup);
        if (!multi || curl_multi_add_handle(multi.get(), handle) != CURLM_OK)
            return CURLE_FAILED_INIT;

        CURLcode result = CURLE_FAILED_INIT;
        int running = 1;
        while (true) {
            if (curl_multi_perform(multi.get(), &running) != CURLM_OK)
                break;
            if (running == 0) {
                int pending = 0;
                while (CURLMsg* message = curl_multi_info_read(multi.get(), &pending)) {
                    if (message->msg == CURLMSG_DONE && message->easy_handle == handle)
                        result = message->data.result;
                }
                break;
            }
            if (cancelled()) {
                result = CURLE_ABORTED_BY_CALLBACK;
                break;
            }
            if (curl_multi_poll(multi.get(), nullptr, 0, 100, nullptr) != CURLM_OK)
                break;
        }
        curl_multi_remove_handle(multi.get(), handle);
        return result;
    }

    /**
     * Describes why the verification of the server certificate failed, as one readable sentence. Uses the result of
     * the certificate verification of libcurl (CURLINFO_SSL_VERIFYRESULT) and its error buffer. The text may contain
     * data of the server (host names), it is cleaned of control characters and bounded.
     * @param handle The handle of the failed transfer.
     * @param errorBuffer The buffer given with CURLOPT_ERRORBUFFER, may be null.
     */
    std::string describeVerificationFailure(CURL* handle, const char* errorBuffer);
}
