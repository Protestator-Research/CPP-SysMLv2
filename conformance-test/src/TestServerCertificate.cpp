//
// Tests of the handling of server certificates that are not officially valid: checkServerCertificate, the pinned
// certificate of performHttpRequest / SysMLAPIImplementation and CertificateError. The certificates are created at run
// time with the OpenSSL API, the server is a tiny TLS server on 127.0.0.1 that runs inside the test (POSIX only).
// The server counts the bytes it receives after the handshake, so every test can assert that no HTTP request
// (token, password) reached a server whose certificate is not accepted.
//

#include <gtest/gtest.h>
#include <string>
#include <vector>
#include <sysmlv2/service/online/CertificateError.h>
#include <sysmlv2/service/online/ConnectionError.h>
#include <sysmlv2/service/online/HttpException.h>
#include <sysmlv2/service/online/HttpRequest.h>
#include <sysmlv2/service/online/ServerCertificate.h>
#include <sysmlv2/service/online/SysMLAPIImplementation.h>

#ifndef _WIN32
#include <algorithm>
#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <memory>
#include <mutex>
#include <thread>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <tuple>
#include <unistd.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <openssl/ssl.h>
#include <openssl/x509.h>
#include <openssl/x509v3.h>

using namespace SysMLv2::API;
using namespace SysMLv2::API::EXCEPTIONS;

namespace {
    //---------------------------------------------------------
    // Certificates
    //---------------------------------------------------------
    struct KeyDeleter {
        void operator()(EVP_PKEY* key) const { EVP_PKEY_free(key); }
    };
    struct CertDeleter {
        void operator()(X509* certificate) const { X509_free(certificate); }
    };
    using Key = std::shared_ptr<EVP_PKEY>;
    using Cert = std::shared_ptr<X509>;

    Key makeKey() {
        EVP_PKEY* key = EVP_EC_gen("P-256");
        if (key == nullptr)
            throw std::runtime_error("key generation failed");
        return Key(key, KeyDeleter());
    }

    struct CertificateSpecification {
        std::string CommonName = "test server";
        std::string AlternativeNames = "IP:127.0.0.1"; ///< OpenSSL config syntax, empty: no extension
        long NotBeforeOffset = -3600;                  ///< seconds relative to now
        long NotAfterOffset = 3600L * 24 * 30;
        bool IsCa = false;
        Cert Issuer;  ///< empty: self-signed
        Key IssuerKey;
    };

    Cert makeCertificate(const Key& key, const CertificateSpecification& specification) {
        Cert certificate(X509_new(), CertDeleter());
        X509* x509 = certificate.get();
        X509_set_version(x509, 2);
        ASN1_INTEGER_set(X509_get_serialNumber(x509), static_cast<long>(std::rand()) + 1);
        X509_gmtime_adj(X509_getm_notBefore(x509), specification.NotBeforeOffset);
        X509_gmtime_adj(X509_getm_notAfter(x509), specification.NotAfterOffset);
        X509_set_pubkey(x509, key.get());

        X509_NAME* name = X509_get_subject_name(x509);
        X509_NAME_add_entry_by_txt(name, "CN", MBSTRING_UTF8,
                                   reinterpret_cast<const unsigned char*>(specification.CommonName.data()),
                                   static_cast<int>(specification.CommonName.size()), -1, 0);
        X509_set_issuer_name(x509, specification.Issuer ? X509_get_subject_name(specification.Issuer.get()) : name);

        X509V3_CTX context;
        X509V3_set_ctx_nodb(&context);
        X509V3_set_ctx(&context, specification.Issuer ? specification.Issuer.get() : x509, x509, nullptr, nullptr, 0);
        auto addExtension = [&](int nid, const std::string& value) {
            X509_EXTENSION* extension = X509V3_EXT_nconf_nid(nullptr, &context, nid, value.c_str());
            if (extension == nullptr)
                throw std::runtime_error("extension failed: " + value);
            X509_add_ext(x509, extension, -1);
            X509_EXTENSION_free(extension);
        };
        addExtension(NID_basic_constraints, specification.IsCa ? "critical,CA:TRUE" : "critical,CA:FALSE");
        if (!specification.AlternativeNames.empty())
            addExtension(NID_subject_alt_name, specification.AlternativeNames);

        EVP_PKEY* signingKey = specification.IssuerKey ? specification.IssuerKey.get() : key.get();
        if (X509_sign(x509, signingKey, EVP_sha256()) <= 0)
            throw std::runtime_error("signing failed");
        return certificate;
    }

    /// The expected fingerprint, computed independently of the library: SHA-256 of the DER, upper-case hex with colons.
    std::string fingerprintOf(const Cert& certificate) {
        unsigned char digest[EVP_MAX_MD_SIZE];
        unsigned int length = 0;
        X509_digest(certificate.get(), EVP_sha256(), digest, &length);
        std::string text;
        char pair[4];
        for (unsigned int i = 0; i < length; ++i) {
            std::snprintf(pair, sizeof(pair), "%02X", digest[i]);
            text += (i == 0 ? "" : ":") + std::string(pair);
        }
        return text;
    }

    std::string withoutColonsLower(std::string fingerprint) {
        fingerprint.erase(std::remove(fingerprint.begin(), fingerprint.end(), ':'), fingerprint.end());
        std::transform(fingerprint.begin(), fingerprint.end(), fingerprint.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return fingerprint;
    }

    /// A PEM file with the certificate (the trust anchor for caFile), removed at the end.
    class PemFile {
    public:
        explicit PemFile(const Cert& certificate) {
            Path = std::string(std::getenv("TMPDIR") ? std::getenv("TMPDIR") : "/tmp") + "/sysml-test-ca-" +
                   std::to_string(::getpid()) + "-" + std::to_string(Counter++) + ".pem";
            FILE* file = std::fopen(Path.c_str(), "w");
            if (file == nullptr)
                throw std::runtime_error("cannot write " + Path);
            PEM_write_X509(file, certificate.get());
            std::fclose(file);
        }
        ~PemFile() { std::remove(Path.c_str()); }
        PemFile(const PemFile&) = delete;
        PemFile& operator=(const PemFile&) = delete;
        const std::string& path() const { return Path; }

    private:
        static inline int Counter = 0;
        std::string Path;
    };

    //---------------------------------------------------------
    // The server
    //---------------------------------------------------------
    /// What the server does after the TLS handshake (or instead of it).
    enum class ServerMode {
        Respond,        ///< reads the request and answers 200 with a JSON body
        StallRequest,   ///< completes the handshake, reads the request, never answers
        StallHandshake  ///< accepts the TCP connection and does nothing
    };

    /// Minimal TLS server (one connection after the other) on 127.0.0.1 with a free port.
    class TlsServer {
    public:
        TlsServer(Cert certificate, Key key, ServerMode mode = ServerMode::Respond) :
                CertificateOfServer(std::move(certificate)), KeyOfServer(std::move(key)), Mode(mode) {
            std::signal(SIGPIPE, SIG_IGN);
            ListenFd = ::socket(AF_INET, SOCK_STREAM, 0);
            if (ListenFd < 0)
                throw std::runtime_error("socket failed");
            int yes = 1;
            ::setsockopt(ListenFd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
            sockaddr_in address{};
            address.sin_family = AF_INET;
            address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
            address.sin_port = 0;
            if (::bind(ListenFd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0 || ::listen(ListenFd, 16) != 0)
                throw std::runtime_error("bind/listen failed");
            socklen_t length = sizeof(address);
            ::getsockname(ListenFd, reinterpret_cast<sockaddr*>(&address), &length);
            Port = ntohs(address.sin_port);
            Worker = std::thread([this] { run(); });
        }
        ~TlsServer() {
            Stop = true;
            Worker.join();
            ::close(ListenFd);
        }
        TlsServer(const TlsServer&) = delete;
        TlsServer& operator=(const TlsServer&) = delete;

        std::string baseUrl() const { return "https://127.0.0.1:" + std::to_string(Port) + "/"; }

        /// The server presents this certificate from the next connection on.
        void setCertificate(Cert certificate, Key key) {
            std::lock_guard<std::mutex> lock(Mutex);
            CertificateOfServer = std::move(certificate);
            KeyOfServer = std::move(key);
        }

        /// Waits until the server has finished the connection that may still be running.
        void settle() {
            std::this_thread::sleep_for(std::chrono::milliseconds(150));
            for (int i = 0; i < 100 && Busy; ++i)
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        /// All bytes the server received after the TLS handshake (HTTP requests).
        std::string applicationData() {
            settle();
            std::lock_guard<std::mutex> lock(Mutex);
            return Received;
        }
        int handshakes() {
            settle();
            return CompletedHandshakes;
        }

    private:
        void run() {
            while (!Stop) {
                pollfd descriptor{ListenFd, POLLIN, 0};
                if (::poll(&descriptor, 1, 50) <= 0)
                    continue;
                int client = ::accept(ListenFd, nullptr, nullptr);
                if (client < 0)
                    continue;
                Busy = true;
                serve(client);
                ::close(client);
                Busy = false;
            }
        }

        void serve(int client) {
            if (Mode == ServerMode::StallHandshake) {
                while (!Stop)
                    std::this_thread::sleep_for(std::chrono::milliseconds(20));
                return;
            }
            timeval timeout{5, 0};
            ::setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

            std::unique_ptr<SSL_CTX, void (*)(SSL_CTX*)> context(SSL_CTX_new(TLS_server_method()), SSL_CTX_free);
            {
                std::lock_guard<std::mutex> lock(Mutex);
                SSL_CTX_use_certificate(context.get(), CertificateOfServer.get());
                SSL_CTX_use_PrivateKey(context.get(), KeyOfServer.get());
            }
            std::unique_ptr<SSL, void (*)(SSL*)> ssl(SSL_new(context.get()), SSL_free);
            SSL_set_fd(ssl.get(), client);
            if (SSL_accept(ssl.get()) != 1)
                return; // the client did not accept the certificate
            ++CompletedHandshakes;

            std::string data;
            char buffer[2048];
            std::size_t needed = std::string::npos;
            while (true) {
                const int count = SSL_read(ssl.get(), buffer, sizeof(buffer));
                if (count <= 0)
                    break;
                {
                    std::lock_guard<std::mutex> lock(Mutex);
                    Received.append(buffer, static_cast<std::size_t>(count));
                }
                data.append(buffer, static_cast<std::size_t>(count));
                const auto headEnd = data.find("\r\n\r\n");
                if (headEnd == std::string::npos)
                    continue;
                if (needed == std::string::npos) {
                    needed = headEnd + 4;
                    const auto lengthAt = data.find("Content-Length: ");
                    if (lengthAt != std::string::npos && lengthAt < headEnd)
                        needed += static_cast<std::size_t>(std::atol(data.c_str() + lengthAt + 16));
                }
                if (data.size() >= needed)
                    break;
            }
            if (needed == std::string::npos || data.size() < needed)
                return;
            if (Mode == ServerMode::StallRequest) {
                while (!Stop)
                    std::this_thread::sleep_for(std::chrono::milliseconds(20));
                return;
            }
            const std::string body = "{\"answer\": 42}";
            const std::string response = "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: " +
                                         std::to_string(body.size()) + "\r\nConnection: close\r\n\r\n" + body;
            SSL_write(ssl.get(), response.data(), static_cast<int>(response.size()));
            SSL_shutdown(ssl.get());
        }

        Cert CertificateOfServer;
        Key KeyOfServer;
        ServerMode Mode;
        int ListenFd = -1;
        int Port = 0;
        std::atomic<bool> Stop{false};
        std::atomic<bool> Busy{false};
        std::atomic<int> CompletedHandshakes{0};
        std::thread Worker;
        std::mutex Mutex;
        std::string Received;
    };

    /// A port on which nothing listens.
    int closedPort() {
        int descriptor = ::socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        ::bind(descriptor, reinterpret_cast<sockaddr*>(&address), sizeof(address));
        socklen_t length = sizeof(address);
        ::getsockname(descriptor, reinterpret_cast<sockaddr*>(&address), &length);
        const int port = ntohs(address.sin_port);
        ::close(descriptor);
        return port;
    }

    HttpRequestParameters getRequest(const std::string& url, const std::string& accepted = "") {
        HttpRequestParameters parameters;
        parameters.Method = "GET";
        parameters.Url = url + "version";
        parameters.BearerToken = "secret-token";
        parameters.AcceptedCertificateSha256 = accepted;
        return parameters;
    }

    /// A server with a self-signed certificate for 127.0.0.1 and its key.
    struct SelfSignedServer {
        SelfSignedServer() : KeyOfServer(makeKey()), CertificateOfServer(makeCertificate(KeyOfServer, {})),
                             Server(CertificateOfServer, KeyOfServer) {}
        Key KeyOfServer;
        Cert CertificateOfServer;
        TlsServer Server;
        std::string fingerprint() const { return fingerprintOf(CertificateOfServer); }
    };

    /// A test CA and the helper to issue certificates of it.
    struct TestCa {
        TestCa() : CaKey(makeKey()) {
            CertificateSpecification specification;
            specification.CommonName = "Test CA";
            specification.AlternativeNames = "";
            specification.IsCa = true;
            CaCertificate = makeCertificate(CaKey, specification);
        }
        Cert issue(const Key& key, CertificateSpecification specification) const {
            specification.Issuer = CaCertificate;
            specification.IssuerKey = CaKey;
            return makeCertificate(key, specification);
        }
        Key CaKey;
        Cert CaCertificate;
    };
}

//---------------------------------------------------------
// The fingerprint
//---------------------------------------------------------
TEST(ServerCertificate, FingerprintNotationsAreNormalised) {
    const std::string canonical = "00:11:22:33:44:55:66:77:88:99:AA:BB:CC:DD:EE:FF:00:11:22:33:44:55:66:77:88:99:AA:BB:CC:DD:EE:FF";
    EXPECT_EQ(normalizeCertificateFingerprint(canonical), canonical);
    EXPECT_EQ(normalizeCertificateFingerprint(withoutColonsLower(canonical)), canonical);
    EXPECT_EQ(normalizeCertificateFingerprint("  " + withoutColonsLower(canonical) + "\n"), canonical);
    std::string spaced = canonical;
    std::replace(spaced.begin(), spaced.end(), ':', ' ');
    EXPECT_EQ(normalizeCertificateFingerprint(spaced), canonical);
}

TEST(ServerCertificate, MalformedFingerprintsNormaliseToNothing) {
    EXPECT_EQ(normalizeCertificateFingerprint(""), "");
    EXPECT_EQ(normalizeCertificateFingerprint("   "), "");
    EXPECT_EQ(normalizeCertificateFingerprint("not a fingerprint"), "");
    EXPECT_EQ(normalizeCertificateFingerprint(std::string(62, 'a')), "");  // too short
    EXPECT_EQ(normalizeCertificateFingerprint(std::string(66, 'a')), "");  // too long
    EXPECT_EQ(normalizeCertificateFingerprint(std::string(63, 'a') + "g"), "");
    EXPECT_EQ(normalizeCertificateFingerprint(std::string(64, 'a') + "-"), "");
    EXPECT_NE(normalizeCertificateFingerprint(std::string(64, 'a')), "");
}

//---------------------------------------------------------
// checkServerCertificate
//---------------------------------------------------------
TEST(ServerCertificate, SelfSignedCertificateIsUntrustedAndDescribed) {
    CertificateSpecification specification;
    specification.CommonName = "Test Server";
    specification.AlternativeNames = "DNS:localhost,IP:127.0.0.1,IP:::1,IP:2001:db8::1";
    auto key = makeKey();
    auto certificate = makeCertificate(key, specification);
    TlsServer server(certificate, key);

    auto check = checkServerCertificate(server.baseUrl());
    EXPECT_EQ(check.Trust, CertificateTrust::Untrusted);
    EXPECT_FALSE(check.Changed);
    EXPECT_EQ(check.Certificate.Sha256, fingerprintOf(certificate));
    EXPECT_NE(check.Certificate.Subject.find("Test Server"), std::string::npos);
    EXPECT_EQ(check.Certificate.Subject, check.Certificate.Issuer); // self-signed
    EXPECT_NE(check.Certificate.Problem.find("self-signed"), std::string::npos) << check.Certificate.Problem;
    EXPECT_EQ(check.Certificate.ValidFrom.size(), 20u);
    EXPECT_EQ(check.Certificate.ValidTo.size(), 20u);
    EXPECT_EQ(check.Certificate.ValidFrom.back(), 'Z');
    EXPECT_LT(check.Certificate.ValidFrom, check.Certificate.ValidTo);
    EXPECT_EQ(check.Certificate.AlternativeNames,
              (std::vector<std::string>{"DNS:localhost", "IP:127.0.0.1", "IP:::1", "IP:2001:db8::1"}));

    // Nothing but the handshake: the server never received an HTTP request, not even from the second handshake.
    EXPECT_EQ(server.applicationData(), "");
}

TEST(ServerCertificate, AcceptedFingerprintIsAcceptedInAnyNotation) {
    SelfSignedServer server;
    for (const std::string& accepted : {server.fingerprint(), withoutColonsLower(server.fingerprint()),
                                        " " + server.fingerprint() + " "}) {
        auto check = checkServerCertificate(server.Server.baseUrl(), accepted);
        EXPECT_EQ(check.Trust, CertificateTrust::Accepted) << accepted;
        EXPECT_FALSE(check.Changed);
        EXPECT_EQ(check.Certificate.Sha256, server.fingerprint());
        EXPECT_FALSE(check.Certificate.Problem.empty());
    }
    EXPECT_EQ(server.Server.applicationData(), "");
}

TEST(ServerCertificate, ChangedCertificateIsUntrustedAndMarked) {
    SelfSignedServer server;
    auto otherKey = makeKey();
    auto other = makeCertificate(otherKey, {});
    auto check = checkServerCertificate(server.Server.baseUrl(), fingerprintOf(other));
    EXPECT_EQ(check.Trust, CertificateTrust::Untrusted);
    EXPECT_TRUE(check.Changed);
    EXPECT_EQ(check.Certificate.Sha256, server.fingerprint()); // the new one is reported
    EXPECT_EQ(server.Server.applicationData(), "");
}

TEST(ServerCertificate, NewCertificateWithTheSameKeyIsChanged) {
    SelfSignedServer server;
    const std::string accepted = server.fingerprint();
    EXPECT_EQ(checkServerCertificate(server.Server.baseUrl(), accepted).Trust, CertificateTrust::Accepted);

    // renewed certificate, same key pair, same names, only the validity differs
    CertificateSpecification renewed;
    renewed.NotAfterOffset = 3600L * 24 * 60;
    auto renewedCertificate = makeCertificate(server.KeyOfServer, renewed);
    ASSERT_NE(fingerprintOf(renewedCertificate), accepted);
    server.Server.setCertificate(renewedCertificate, server.KeyOfServer);

    auto check = checkServerCertificate(server.Server.baseUrl(), accepted);
    EXPECT_EQ(check.Trust, CertificateTrust::Untrusted);
    EXPECT_TRUE(check.Changed);
    EXPECT_EQ(check.Certificate.Sha256, fingerprintOf(renewedCertificate));

    // and the pinned request refuses it, without sending anything
    EXPECT_THROW(performHttpRequest(getRequest(server.Server.baseUrl(), accepted)), CertificateError);
    EXPECT_EQ(server.Server.applicationData(), "");
}

TEST(ServerCertificate, WrongHostNameIsReported) {
    TestCa ca;
    PemFile caFile(ca.CaCertificate);
    auto key = makeKey();
    CertificateSpecification specification;
    specification.AlternativeNames = "DNS:other.example.org";
    auto certificate = ca.issue(key, specification);
    TlsServer server(certificate, key);

    auto check = checkServerCertificate(server.baseUrl(), "", caFile.path());
    EXPECT_EQ(check.Trust, CertificateTrust::Untrusted);
    EXPECT_NE(check.Certificate.Problem.find("host name"), std::string::npos) << check.Certificate.Problem;
    EXPECT_EQ(check.Certificate.AlternativeNames, std::vector<std::string>{"DNS:other.example.org"});
    EXPECT_EQ(server.applicationData(), "");

    // The user may accept it: the host name is not checked for an accepted fingerprint.
    EXPECT_EQ(checkServerCertificate(server.baseUrl(), fingerprintOf(certificate), caFile.path()).Trust,
              CertificateTrust::Accepted);
    auto response = performHttpRequest(getRequest(server.baseUrl(), fingerprintOf(certificate)));
    EXPECT_EQ(response.Status, 200);
}

TEST(ServerCertificate, ExpiredCertificateIsReported) {
    TestCa ca;
    PemFile caFile(ca.CaCertificate);
    auto key = makeKey();
    CertificateSpecification specification;
    specification.NotBeforeOffset = -3600L * 24 * 30;
    specification.NotAfterOffset = -3600L * 24;
    auto certificate = ca.issue(key, specification);
    TlsServer server(certificate, key);

    auto check = checkServerCertificate(server.baseUrl(), "", caFile.path());
    EXPECT_EQ(check.Trust, CertificateTrust::Untrusted);
    EXPECT_NE(check.Certificate.Problem.find("expired"), std::string::npos) << check.Certificate.Problem;
    EXPECT_EQ(server.applicationData(), "");
}

TEST(ServerCertificate, UnknownIssuerIsReported) {
    TestCa ca;
    auto key = makeKey();
    auto certificate = ca.issue(key, {});
    TlsServer server(certificate, key);

    // the CA is not given: the issuer is unknown (not self-signed)
    auto check = checkServerCertificate(server.baseUrl());
    EXPECT_EQ(check.Trust, CertificateTrust::Untrusted);
    EXPECT_NE(check.Certificate.Problem.find("issuer"), std::string::npos) << check.Certificate.Problem;
    EXPECT_NE(check.Certificate.Issuer.find("Test CA"), std::string::npos);
    EXPECT_EQ(server.applicationData(), "");
}

TEST(ServerCertificate, OfficiallyValidCertificateIsTrustedAndNeedsNoFingerprint) {
    TestCa ca;
    PemFile caFile(ca.CaCertificate);
    auto key = makeKey();
    auto certificate = ca.issue(key, {});
    TlsServer server(certificate, key);

    auto check = checkServerCertificate(server.baseUrl(), "", caFile.path());
    EXPECT_EQ(check.Trust, CertificateTrust::Trusted);
    EXPECT_FALSE(check.Changed);
    EXPECT_EQ(check.Certificate.Sha256, fingerprintOf(certificate));
    EXPECT_TRUE(check.Certificate.Problem.empty());
    // A stored fingerprint that does not match (the server renewed to an official certificate) does not matter.
    auto other = checkServerCertificate(server.baseUrl(), std::string(64, 'A'), caFile.path());
    EXPECT_EQ(other.Trust, CertificateTrust::Trusted);
    EXPECT_FALSE(other.Changed);

    // Without a fingerprint a request works with the normal verification (CaFile as trust anchor).
    auto request = getRequest(server.baseUrl());
    request.CaFile = caFile.path();
    auto response = performHttpRequest(request);
    EXPECT_EQ(response.Status, 200);
    EXPECT_EQ(response.Body, "{\"answer\": 42}");
    EXPECT_NE(response.Headers.find("200 OK"), std::string::npos);
    EXPECT_NE(server.applicationData().find("Authorization: Bearer secret-token"), std::string::npos);
}

TEST(ServerCertificate, PinnedRequestAcceptsOnlyThatCertificateEvenIfAnotherIsOfficiallyValid) {
    TestCa ca;
    PemFile caFile(ca.CaCertificate);
    auto key = makeKey();
    auto officialCertificate = ca.issue(key, {});
    TlsServer server(officialCertificate, key);

    auto otherKey = makeKey();
    auto accepted = makeCertificate(otherKey, {});
    auto request = getRequest(server.baseUrl(), fingerprintOf(accepted));
    request.CaFile = caFile.path(); // makes the server officially valid, but the pin is strict
    EXPECT_THROW(performHttpRequest(request), CertificateError);
    EXPECT_EQ(server.applicationData(), "");
}

TEST(ServerCertificate, UnreachableServerIsAConnectionErrorNotACertificateError) {
    const std::string url = "https://127.0.0.1:" + std::to_string(closedPort()) + "/";
    try {
        checkServerCertificate(url);
        FAIL() << "no exception";
    } catch (const CertificateError&) {
        FAIL() << "a closed port is no certificate problem";
    } catch (const ConnectionError& error) {
        EXPECT_EQ(error.errorType(), COULD_NOT_CONNECT);
    }
    EXPECT_THROW(performHttpRequest(getRequest(url, std::string(64, 'A'))), ConnectionError);
}

TEST(ServerCertificate, PlainHttpAddressesAreTrustedWithoutConnecting) {
    // Nothing listens on these addresses: any attempt to connect would throw.
    for (const std::string& address : {std::string("http://127.0.0.1:1/"), std::string("HTTP://127.0.0.1:1/"),
                                       std::string("Http://127.0.0.1:1"), std::string("127.0.0.1:1"),
                                       std::string("localhost/api")}) {
        auto check = checkServerCertificate(address, "AB");
        EXPECT_EQ(check.Trust, CertificateTrust::Trusted) << address;
        EXPECT_FALSE(check.Changed);
        EXPECT_TRUE(check.Certificate.Sha256.empty());
        EXPECT_TRUE(check.Certificate.Subject.empty());
    }
    try {
        checkServerCertificate("");
        FAIL() << "an empty address is no address";
    } catch (const ConnectionError& error) {
        EXPECT_EQ(error.errorType(), URL_FORMAT);
    }
    try {
        checkServerCertificate("ftp://127.0.0.1:1/");
        FAIL() << "no exception";
    } catch (const ConnectionError& error) {
        EXPECT_EQ(error.errorType(), UNSUPPORTED_PROTOCOL);
    }
}

TEST(ServerCertificate, HttpsSchemeIsRecognisedCaseInsensitive) {
    SelfSignedServer server;
    std::string url = server.Server.baseUrl();
    url.replace(0, 5, "HtTpS");
    EXPECT_EQ(checkServerCertificate(url).Trust, CertificateTrust::Untrusted);
}

TEST(ServerCertificate, CheckCanBeCancelled) {
    // The server accepts the connection but never answers the handshake.
    auto key = makeKey();
    TlsServer server(makeCertificate(key, {}), key, ServerMode::StallHandshake);
    const auto start = std::chrono::steady_clock::now();
    auto cancelled = [&start]() { return std::chrono::steady_clock::now() - start > std::chrono::milliseconds(300); };
    try {
        checkServerCertificate(server.baseUrl(), "", "", cancelled);
        FAIL() << "no exception";
    } catch (const ConnectionError& error) {
        EXPECT_EQ(error.errorType(), ABORTED_BY_CALLBACK);
    }
    EXPECT_LT(std::chrono::steady_clock::now() - start, std::chrono::seconds(8));
}

TEST(ServerCertificate, RequestCanBeCancelledAndNeverThrowsFromTheCallback) {
    auto key = makeKey();
    auto certificate = makeCertificate(key, {});
    TlsServer server(certificate, key, ServerMode::StallRequest);
    const auto start = std::chrono::steady_clock::now();
    auto request = getRequest(server.baseUrl(), fingerprintOf(certificate));
    request.IsCancelled = [&start]() { return std::chrono::steady_clock::now() - start > std::chrono::milliseconds(300); };
    try {
        performHttpRequest(request);
        FAIL() << "no exception";
    } catch (const ConnectionError& error) {
        EXPECT_EQ(error.errorType(), ABORTED_BY_CALLBACK);
    }
    EXPECT_LT(std::chrono::steady_clock::now() - start, std::chrono::seconds(8));

    // an exception in the callback must not reach libcurl (C code): it cancels
    request.IsCancelled = []() -> bool { throw std::runtime_error("callback failed"); };
    EXPECT_THROW(performHttpRequest(request), ConnectionError);
}

TEST(ServerCertificate, MalformedAcceptedFingerprintMatchesNothing) {
    SelfSignedServer server;
    for (const std::string& malformed : {std::string("not-a-fingerprint"), std::string(62, 'A'), std::string(66, 'A'),
                                         std::string("   "), std::string(64, 'Z')}) {
        auto check = checkServerCertificate(server.Server.baseUrl(), malformed);
        EXPECT_EQ(check.Trust, CertificateTrust::Untrusted) << malformed;
        EXPECT_TRUE(check.Changed) << malformed;
        EXPECT_THROW(performHttpRequest(getRequest(server.Server.baseUrl(), malformed)), CertificateError) << malformed;
    }
    EXPECT_EQ(server.Server.applicationData(), "");
}

//---------------------------------------------------------
// The requests
//---------------------------------------------------------
TEST(ServerCertificate, DefaultBehaviourWithoutFingerprintIsUnchanged) {
    SelfSignedServer server;
    try {
        performHttpRequest(getRequest(server.Server.baseUrl()));
        FAIL() << "no exception";
    } catch (const CertificateError& error) {
        EXPECT_EQ(error.errorType(), PEER_FAILED_VERIFICATION);
        EXPECT_FALSE(error.problem().empty());
        EXPECT_NE(std::string(error.what()).find(error.problem()), std::string::npos);
    }
    // existing catch blocks (ConnectionError) still apply
    EXPECT_THROW(performHttpRequest(getRequest(server.Server.baseUrl())), ConnectionError);
    SysMLAPIImplementation api(server.Server.baseUrl());
    EXPECT_THROW(api.getVersionOfBackend("token"), ConnectionError);
    EXPECT_THROW(api.loginUserWithPassword("user", "password"), CertificateError);
    // libcurl finishes the handshake and then refuses the certificate: no HTTP request has been sent.
    EXPECT_EQ(server.Server.applicationData(), "");
}

TEST(ServerCertificate, PinnedRequestSendsTheRequestOnlyToTheAcceptedCertificate) {
    SelfSignedServer server;
    auto request = getRequest(server.Server.baseUrl(), withoutColonsLower(server.fingerprint()));
    auto response = performHttpRequest(request);
    EXPECT_EQ(response.Status, 200);
    EXPECT_EQ(response.Body, "{\"answer\": 42}");
    auto received = server.Server.applicationData();
    EXPECT_EQ(received.compare(0, 16, "GET /version HTT"), 0) << received;
    EXPECT_NE(received.find("Authorization: Bearer secret-token"), std::string::npos);
}

TEST(ServerCertificate, MismatchSendsNothingNotEvenTheToken) {
    SelfSignedServer server;
    auto otherKey = makeKey();
    const std::string other = fingerprintOf(makeCertificate(otherKey, {}));
    try {
        performHttpRequest(getRequest(server.Server.baseUrl(), other));
        FAIL() << "no exception";
    } catch (const CertificateError& error) {
        EXPECT_EQ(error.errorType(), PEER_FAILED_VERIFICATION);
        EXPECT_EQ(error.presentedSha256(), server.fingerprint());
    }
    EXPECT_EQ(server.Server.applicationData(), "");
    EXPECT_EQ(server.Server.handshakes(), 0); // the handshake was aborted by the client
}

TEST(ServerCertificate, PostSendsItsBodyAndStatusOutsideOf2xxIsReturned) {
    SelfSignedServer server;
    auto request = getRequest(server.Server.baseUrl(), server.fingerprint());
    request.Method = "POST";
    request.Url = server.Server.baseUrl() + "login";
    request.Body = "{\"username\":\"u\"}";
    auto response = performHttpRequest(request);
    EXPECT_EQ(response.Status, 200);
    EXPECT_NE(server.Server.applicationData().find("{\"username\":\"u\"}"), std::string::npos);
    EXPECT_NE(server.Server.applicationData().find("POST /login"), std::string::npos);
}

TEST(ServerCertificate, ApiImplementationUsesTheAcceptedCertificate) {
    SelfSignedServer server;
    SysMLAPIImplementation api(server.Server.baseUrl());
    EXPECT_EQ(api.acceptedCertificate(), "");
    EXPECT_THROW(api.getVersionOfBackend("secret-token"), CertificateError);

    api.setAcceptedCertificate(server.fingerprint());
    EXPECT_EQ(api.acceptedCertificate(), server.fingerprint());
    EXPECT_EQ(api.getVersionOfBackend("secret-token"), "{\"answer\": 42}");
    EXPECT_EQ(api.getCustomRequest("anything", "secret-token"), "{\"answer\": 42}");

    // a malformed value accepts nothing, an empty one removes the pin again
    api.setAcceptedCertificate("garbage");
    EXPECT_THROW(api.getVersionOfBackend("secret-token"), CertificateError);
    api.setAcceptedCertificate("");
    EXPECT_THROW(api.getVersionOfBackend("secret-token"), CertificateError);
}

TEST(ServerCertificate, ChangedCertificateStopsApiRequests) {
    SelfSignedServer server;
    SysMLAPIImplementation api(server.Server.baseUrl());
    api.setAcceptedCertificate(server.fingerprint());
    EXPECT_NO_THROW(api.getVersionOfBackend("secret-token"));

    auto newKey = makeKey();
    server.Server.setCertificate(makeCertificate(newKey, {}), newKey);
    const auto before = server.Server.applicationData().size();
    EXPECT_THROW(api.getVersionOfBackend("secret-token"), CertificateError);
    EXPECT_EQ(server.Server.applicationData().size(), before); // nothing was sent to the new certificate
}

//---------------------------------------------------------
// Data of the server is data
//---------------------------------------------------------
TEST(ServerCertificate, TextsOfTheCertificateAreCleanedAndBounded) {
    CertificateSpecification specification;
    specification.CommonName = std::string("evil\nname\x1b[31m\r\t") + std::string(2000, 'x');
    specification.AlternativeNames = "DNS:" + std::string(600, 'a') + ",DNS:b.example.org";
    auto key = makeKey();
    auto certificate = makeCertificate(key, specification);
    TlsServer server(certificate, key);

    auto check = checkServerCertificate(server.baseUrl());
    auto isClean = [](const std::string& text) {
        return std::all_of(text.begin(), text.end(), [](unsigned char c) { return c >= 0x20 && c != 0x7F; });
    };
    EXPECT_TRUE(isClean(check.Certificate.Subject)) << check.Certificate.Subject;
    EXPECT_TRUE(isClean(check.Certificate.Issuer));
    EXPECT_TRUE(isClean(check.Certificate.Problem));
    EXPECT_LE(check.Certificate.Subject.size(), 515u);
    ASSERT_EQ(check.Certificate.AlternativeNames.size(), 2u);
    EXPECT_LE(check.Certificate.AlternativeNames[0].size(), 4u + 255u + 3u);
    EXPECT_EQ(check.Certificate.AlternativeNames[1], "DNS:b.example.org");
    EXPECT_EQ(check.Certificate.Sha256, fingerprintOf(certificate)); // the fingerprint is not affected
}

namespace {
    /// Sets (and removes) environment variables of the proxy configuration of libcurl and restores all of them at the end.
    class ProxyEnvironment {
    public:
        explicit ProxyEnvironment(const std::string& httpsProxy) {
            for (const char* name : Names) {
                const char* value = std::getenv(name);
                Saved.push_back({name, value != nullptr, value != nullptr ? value : ""});
                ::unsetenv(name);
            }
            if (!httpsProxy.empty()) {
                ::setenv("https_proxy", httpsProxy.c_str(), 1);
                ::setenv("HTTPS_PROXY", httpsProxy.c_str(), 1);
            }
        }
        ~ProxyEnvironment() {
            for (const auto& entry : Saved) {
                if (std::get<1>(entry))
                    ::setenv(std::get<0>(entry), std::get<2>(entry).c_str(), 1);
                else
                    ::unsetenv(std::get<0>(entry));
            }
        }
        ProxyEnvironment(const ProxyEnvironment&) = delete;
        ProxyEnvironment& operator=(const ProxyEnvironment&) = delete;

    private:
        static constexpr const char* Names[] = {"https_proxy", "HTTPS_PROXY", "http_proxy", "HTTP_PROXY", "all_proxy",
                                                "ALL_PROXY", "no_proxy", "NO_PROXY"};
        std::vector<std::tuple<const char*, bool, std::string>> Saved;
    };

    int listenOnLoopback() {
        int descriptor = ::socket(AF_INET, SOCK_STREAM, 0);
        int yes = 1;
        ::setsockopt(descriptor, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        if (::bind(descriptor, reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0 || ::listen(descriptor, 16) != 0)
            throw std::runtime_error("bind/listen failed");
        return descriptor;
    }

    int portOf(int descriptor) {
        sockaddr_in address{};
        socklen_t length = sizeof(address);
        ::getsockname(descriptor, reinterpret_cast<sockaddr*>(&address), &length);
        return ntohs(address.sin_port);
    }

    /// A listener that records everything it receives and never answers.
    class PlainListener {
    public:
        PlainListener() : ListenFd(listenOnLoopback()), Port(portOf(ListenFd)) {
            Worker = std::thread([this] {
                while (!Stop) {
                    pollfd descriptor{ListenFd, POLLIN, 0};
                    if (::poll(&descriptor, 1, 50) <= 0)
                        continue;
                    int client = ::accept(ListenFd, nullptr, nullptr);
                    if (client < 0)
                        continue;
                    ++Connections;
                    timeval timeout{1, 0};
                    ::setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
                    char buffer[1024];
                    auto count = ::recv(client, buffer, sizeof(buffer), 0);
                    if (count > 0)
                        Bytes += static_cast<int>(count);
                    ::close(client);
                }
            });
        }
        ~PlainListener() {
            Stop = true;
            Worker.join();
            ::close(ListenFd);
        }
        int port() const { return Port; }
        int bytes() const { std::this_thread::sleep_for(std::chrono::milliseconds(200)); return Bytes; }
        int connections() const { return Connections; }

    private:
        int ListenFd;
        int Port;
        std::atomic<bool> Stop{false};
        std::atomic<int> Bytes{0};
        std::atomic<int> Connections{0};
        std::thread Worker;
    };

    /// A proxy for http CONNECT: forwards the bytes of the tunnel to the target, one connection after the other.
    class ConnectProxy {
    public:
        explicit ConnectProxy(int targetPort) : ListenFd(listenOnLoopback()), Port(portOf(ListenFd)), TargetPort(targetPort) {
            Worker = std::thread([this] {
                while (!Stop) {
                    pollfd descriptor{ListenFd, POLLIN, 0};
                    if (::poll(&descriptor, 1, 50) <= 0)
                        continue;
                    int client = ::accept(ListenFd, nullptr, nullptr);
                    if (client < 0)
                        continue;
                    tunnel(client);
                    ::close(client);
                }
            });
        }
        ~ConnectProxy() {
            Stop = true;
            Worker.join();
            ::close(ListenFd);
        }
        int port() const { return Port; }
        std::string head() {
            std::lock_guard<std::mutex> lock(Mutex);
            return Head;
        }

    private:
        void tunnel(int client) {
            timeval timeout{5, 0};
            ::setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
            std::string data;
            char buffer[4096];
            while (data.find("\r\n\r\n") == std::string::npos) {
                auto count = ::recv(client, buffer, sizeof(buffer), 0);
                if (count <= 0)
                    return;
                data.append(buffer, static_cast<std::size_t>(count));
            }
            {
                std::lock_guard<std::mutex> lock(Mutex);
                Head = data;
            }
            int target = ::socket(AF_INET, SOCK_STREAM, 0);
            sockaddr_in address{};
            address.sin_family = AF_INET;
            address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
            address.sin_port = htons(static_cast<uint16_t>(TargetPort));
            if (::connect(target, reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0) {
                ::close(target);
                return;
            }
            const std::string ok = "HTTP/1.1 200 Connection established\r\n\r\n";
            ::send(client, ok.data(), ok.size(), MSG_NOSIGNAL);
            bool open = true;
            while (open && !Stop) {
                pollfd descriptors[2] = {{client, POLLIN, 0}, {target, POLLIN, 0}};
                if (::poll(descriptors, 2, 5000) <= 0)
                    break;
                for (int i = 0; i < 2 && open; ++i) {
                    if (!(descriptors[i].revents & (POLLIN | POLLHUP)))
                        continue;
                    auto count = ::recv(descriptors[i].fd, buffer, sizeof(buffer), 0);
                    if (count <= 0) {
                        open = false;
                        break;
                    }
                    ::send(descriptors[1 - i].fd, buffer, static_cast<std::size_t>(count), MSG_NOSIGNAL);
                }
            }
            ::close(target);
        }

        int ListenFd;
        int Port;
        int TargetPort;
        std::atomic<bool> Stop{false};
        std::thread Worker;
        std::mutex Mutex;
        std::string Head;
    };

    int portOfUrl(const std::string& url) {
        return std::atoi(url.substr(url.rfind(':') + 1).c_str());
    }
}

//---------------------------------------------------------
// Proxies
//---------------------------------------------------------
TEST(ServerCertificate, HttpsProxyWithSelfSignedCertificateGetsNothingAndIsNeverReportedAsTheServer) {
    SelfSignedServer proxy; // the "proxy" presents a self-signed certificate
    ProxyEnvironment environment("https://user:secretpw@127.0.0.1:" + std::to_string(portOfUrl(proxy.Server.baseUrl())));
    const std::string target = "https://target.example/";

    // the check: never the certificate of the proxy, an ordinary ConnectionError
    try {
        checkServerCertificate(target);
        FAIL() << "no exception";
    } catch (const CertificateError&) {
        FAIL() << "the certificate of the proxy must not become a certificate of the server";
    } catch (const ConnectionError& error) {
        EXPECT_EQ(error.errorType(), PROXY);
        EXPECT_EQ(std::string(error.what()).find(proxy.fingerprint()), std::string::npos);
    }
    try {
        checkServerCertificate(target, proxy.fingerprint()); // even the "accepted" one
        FAIL() << "no exception";
    } catch (const CertificateError&) {
        FAIL() << "CertificateError";
    } catch (const ConnectionError& error) {
        EXPECT_EQ(error.errorType(), PROXY);
    }

    // the pinned request: no certificate comparison with the proxy, no CertificateError
    for (const std::string& accepted : {std::string(64, 'B'), std::string("malformed")}) {
        try {
            performHttpRequest(getRequest(target, accepted));
            FAIL() << "no exception";
        } catch (const CertificateError&) {
            FAIL() << "CertificateError";
        } catch (const ConnectionError& error) {
            EXPECT_EQ(error.errorType(), PROXY) << accepted;
        }
    }

    // the request without a fingerprint: the proxy certificate fails the normal verification
    try {
        performHttpRequest(getRequest(target));
        FAIL() << "no exception";
    } catch (const CertificateError&) {
        FAIL() << "CertificateError";
    } catch (const ConnectionError& error) {
        EXPECT_EQ(error.errorType(), PROXY);
    }

    // nothing arrived at the proxy: no CONNECT, no Proxy-Authorization
    EXPECT_EQ(proxy.Server.applicationData(), "");

    // Only if the accepted fingerprint is the one of the proxy itself, the proxy is the accepted peer: it gets the CONNECT
    // (as it would be the server), but the request never works through an HTTPS proxy and is no CertificateError.
    try {
        performHttpRequest(getRequest(target, proxy.fingerprint()));
        FAIL() << "no exception";
    } catch (const CertificateError&) {
        FAIL() << "CertificateError";
    } catch (const ConnectionError&) {
    }
}

TEST(ServerCertificate, PlainHttpProxyForwardsTheTlsConnectionInBothModes) {
    SelfSignedServer server;
    ConnectProxy proxy(portOfUrl(server.Server.baseUrl()));
    ProxyEnvironment environment("http://127.0.0.1:" + std::to_string(proxy.port()));

    auto check = checkServerCertificate(server.Server.baseUrl());
    EXPECT_EQ(check.Trust, CertificateTrust::Untrusted);
    EXPECT_EQ(check.Certificate.Sha256, server.fingerprint());
    EXPECT_EQ(checkServerCertificate(server.Server.baseUrl(), server.fingerprint()).Trust, CertificateTrust::Accepted);
    EXPECT_EQ(proxy.head().compare(0, 8, "CONNECT "), 0) << proxy.head();

    // pinned request through the tunnel
    auto response = performHttpRequest(getRequest(server.Server.baseUrl(), server.fingerprint()));
    EXPECT_EQ(response.Status, 200);
    EXPECT_NE(server.Server.applicationData().find("Authorization: Bearer secret-token"), std::string::npos);

    // another certificate behind the proxy is a CertificateError, as without proxy
    EXPECT_THROW(performHttpRequest(getRequest(server.Server.baseUrl(), std::string(64, 'C'))), CertificateError);
    // and without a fingerprint the normal verification fails
    EXPECT_THROW(performHttpRequest(getRequest(server.Server.baseUrl())), CertificateError);
}

//---------------------------------------------------------
// Addresses and protocols
//---------------------------------------------------------
TEST(ServerCertificate, UnusualHttpsAddressesAreJudgedAsLibcurlDoes) {
    SelfSignedServer server;
    const std::string hostAndPort = "127.0.0.1:" + std::to_string(portOfUrl(server.Server.baseUrl())) + "/";
    for (const std::string& address : {"https:/" + hostAndPort, "https:///" + hostAndPort, "HTTPS://" + hostAndPort}) {
        try {
            auto check = checkServerCertificate(address);
            // never Trusted without a handshake: what libcurl treats as https is checked
            EXPECT_EQ(check.Trust, CertificateTrust::Untrusted) << address;
            EXPECT_EQ(check.Certificate.Sha256, server.fingerprint()) << address;
        } catch (const ConnectionError& error) {
            EXPECT_EQ(error.errorType(), URL_FORMAT) << address; // refused like the request would
        }
    }
}

TEST(ServerCertificate, PinnedRequestToAnHttpAddressSendsNothing) {
    PlainListener listener;
    auto request = getRequest("http://127.0.0.1:" + std::to_string(listener.port()) + "/", std::string(64, 'A'));
    try {
        performHttpRequest(request);
        FAIL() << "no exception";
    } catch (const ConnectionError& error) {
        EXPECT_EQ(error.errorType(), UNSUPPORTED_PROTOCOL);
    }
    EXPECT_EQ(listener.bytes(), 0);
    EXPECT_EQ(listener.connections(), 0);

    // other protocols are never used for a request
    auto ftp = getRequest("ftp://127.0.0.1:" + std::to_string(listener.port()) + "/");
    EXPECT_THROW(performHttpRequest(ftp), ConnectionError);
    EXPECT_EQ(listener.connections(), 0);
}

//---------------------------------------------------------
// Methods, callbacks, error numbers
//---------------------------------------------------------
TEST(ServerCertificate, MethodsAndBodiesArePassedOn) {
    SelfSignedServer server;
    auto request = getRequest(server.Server.baseUrl(), server.fingerprint());
    request.Url = server.Server.baseUrl() + "thing";

    request.Method = "PUT";
    request.Body = "{\"put\":1}";
    EXPECT_EQ(performHttpRequest(request).Status, 200);
    request.Method = "DELETE";
    request.Body = "ignored";
    EXPECT_EQ(performHttpRequest(request).Status, 200);
    request.Method = "POST";
    request.Body = "";
    EXPECT_EQ(performHttpRequest(request).Status, 200);

    const std::string received = server.Server.applicationData();
    EXPECT_NE(received.find("PUT /thing"), std::string::npos);
    EXPECT_NE(received.find("{\"put\":1}"), std::string::npos);
    EXPECT_NE(received.find("DELETE /thing"), std::string::npos);
    EXPECT_EQ(received.find("ignored"), std::string::npos); // DELETE sends no body
    const auto post = received.find("POST /thing");
    ASSERT_NE(post, std::string::npos);
    EXPECT_NE(received.find("Content-Length: 0", post), std::string::npos);
}

TEST(ServerCertificate, ACallbackThatDoesNotCancelChangesNothing) {
    TestCa ca;
    PemFile caFile(ca.CaCertificate);
    auto key = makeKey();
    auto officialCertificate = ca.issue(key, {});
    TlsServer official(officialCertificate, key);
    int polled = 0;
    auto never = [&polled]() { ++polled; return false; };

    EXPECT_EQ(checkServerCertificate(official.baseUrl(), "", caFile.path(), never).Trust, CertificateTrust::Trusted);
    auto request = getRequest(official.baseUrl());
    request.CaFile = caFile.path();
    request.IsCancelled = never;
    EXPECT_EQ(performHttpRequest(request).Status, 200);

    SelfSignedServer selfSigned;
    EXPECT_EQ(checkServerCertificate(selfSigned.Server.baseUrl(), "", "", never).Trust, CertificateTrust::Untrusted);
    auto pinned = getRequest(selfSigned.Server.baseUrl(), selfSigned.fingerprint());
    pinned.IsCancelled = never;
    EXPECT_EQ(performHttpRequest(pinned).Status, 200);
}

TEST(ServerCertificate, ErrorNumbersAreThoseOfLibcurl) {
    EXPECT_EQ(static_cast<int>(PEER_FAILED_VERIFICATION), 60);
    EXPECT_EQ(static_cast<int>(SSL_CERTPROBLEM), 58);
    EXPECT_EQ(static_cast<int>(EXCEPTIONS::SSL_CIPHER), 59);
    EXPECT_EQ(static_cast<int>(BAD_CONTENT_ENCODING), 61);
    EXPECT_EQ(static_cast<int>(FILE_SIZE_EXCEEDED), 63);
    EXPECT_EQ(static_cast<int>(SSL_CACERT_BADFILE), 77);
    EXPECT_EQ(static_cast<int>(COULD_NOT_CONNECT), 7);
    EXPECT_EQ(static_cast<int>(ABORTED_BY_CALLBACK), 42);
    EXPECT_EQ(static_cast<int>(PROXY), 97);
    SelfSignedServer server;
    try {
        performHttpRequest(getRequest(server.Server.baseUrl()));
        FAIL() << "no exception";
    } catch (const CertificateError& error) {
        EXPECT_EQ(static_cast<int>(error.errorType()), 60);
    }
}

TEST(ServerCertificate, DataOfTheServerIsCleanedOfBidiInvalidUtf8AndNul) {
    auto key = makeKey();
    CertificateSpecification specification;
    specification.CommonName = std::string("a\xE2\x80\xAE") + "b";  // U+202E (right-to-left override)
    specification.AlternativeNames = "";
    auto certificate = makeCertificate(key, specification);

    // a subject alternative name with NUL, invalid UTF-8 and a bidi control, which the configuration syntax cannot express
    GENERAL_NAMES* names = GENERAL_NAMES_new();
    GENERAL_NAME* name = GENERAL_NAME_new();
    name->type = GEN_DNS;
    name->d.dNSName = ASN1_IA5STRING_new();
    const std::string hostile = std::string("x\0y", 3) + "\xC3\x28" + "\xE2\x80\xAE" + "z";
    ASN1_STRING_set(name->d.dNSName, hostile.data(), static_cast<int>(hostile.size()));
    sk_GENERAL_NAME_push(names, name);
    X509_add1_ext_i2d(certificate.get(), NID_subject_alt_name, names, 0, 0);
    GENERAL_NAMES_free(names);
    X509_sign(certificate.get(), key.get(), EVP_sha256());
    TlsServer server(certificate, key);

    auto check = checkServerCertificate(server.baseUrl());
    ASSERT_EQ(check.Certificate.AlternativeNames.size(), 1u);
    const std::string& alt = check.Certificate.AlternativeNames[0];
    EXPECT_EQ(alt.find('\0'), std::string::npos);
    EXPECT_EQ(alt.find("\xE2\x80\xAE"), std::string::npos);
    EXPECT_EQ(alt.find('\xC3'), std::string::npos);
    EXPECT_EQ(alt, "DNS:x?y?(?z") << alt; // NUL, the invalid byte 0xC3 and the bidi control became '?'
    EXPECT_EQ(check.Certificate.Subject.find("\xE2\x80\xAE"), std::string::npos) << check.Certificate.Subject;
    EXPECT_NE(check.Certificate.Subject.find('?'), std::string::npos);
}

#else // _WIN32

// The local TLS server of these tests uses POSIX sockets.
TEST(ServerCertificate, FingerprintNotationsAreNormalised) {
    using namespace SysMLv2::API;
    EXPECT_EQ(normalizeCertificateFingerprint("zz"), "");
    EXPECT_EQ(normalizeCertificateFingerprint(std::string(64, 'a')).size(), 95u);
}

#endif
