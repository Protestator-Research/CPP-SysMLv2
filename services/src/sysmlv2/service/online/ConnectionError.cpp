//
// Created by Moritz Herzog on 05.01.24.
//

#include <string>
#include <curl/curl.h>

#include "sysmlv2/service/online/ConnectionError.h"

/**
 * The values of CONNECTION_ERROR_TYPE are the numbers of CURLcode and are converted by a cast (CurlCommon.h). Every value is
 * checked against curl.h here, so a number that is off (as 58 to 61 once were) cannot be built any more.
 */
namespace {
    using namespace SysMLv2::API::EXCEPTIONS;
    static_assert(static_cast<int>(UNSUPPORTED_PROTOCOL) == static_cast<int>(CURLE_UNSUPPORTED_PROTOCOL), "UNSUPPORTED_PROTOCOL is not CURLE_UNSUPPORTED_PROTOCOL");
    static_assert(static_cast<int>(FAILED_INIT) == static_cast<int>(CURLE_FAILED_INIT), "FAILED_INIT is not CURLE_FAILED_INIT");
    static_assert(static_cast<int>(URL_FORMAT) == static_cast<int>(CURLE_URL_MALFORMAT), "URL_FORMAT is not CURLE_URL_MALFORMAT");
    static_assert(static_cast<int>(UNKNOWN_PROTOCOL) == static_cast<int>(CURLE_NOT_BUILT_IN), "UNKNOWN_PROTOCOL is not CURLE_NOT_BUILT_IN");
    static_assert(static_cast<int>(COULD_NOT_RESOLVE_PROXY) == static_cast<int>(CURLE_COULDNT_RESOLVE_PROXY), "COULD_NOT_RESOLVE_PROXY is not CURLE_COULDNT_RESOLVE_PROXY");
    static_assert(static_cast<int>(COULD_NOT_RESOLVE_HOST) == static_cast<int>(CURLE_COULDNT_RESOLVE_HOST), "COULD_NOT_RESOLVE_HOST is not CURLE_COULDNT_RESOLVE_HOST");
    static_assert(static_cast<int>(COULD_NOT_CONNECT) == static_cast<int>(CURLE_COULDNT_CONNECT), "COULD_NOT_CONNECT is not CURLE_COULDNT_CONNECT");
    static_assert(static_cast<int>(WIRED_SERVER_REPLY) == static_cast<int>(CURLE_WEIRD_SERVER_REPLY), "WIRED_SERVER_REPLY is not CURLE_WEIRD_SERVER_REPLY");
    static_assert(static_cast<int>(REMOTE_ACCESS_DENIED) == static_cast<int>(CURLE_REMOTE_ACCESS_DENIED), "REMOTE_ACCESS_DENIED is not CURLE_REMOTE_ACCESS_DENIED");
    static_assert(static_cast<int>(FTP_ACCESS_FAILED) == static_cast<int>(CURLE_FTP_ACCEPT_FAILED), "FTP_ACCESS_FAILED is not CURLE_FTP_ACCEPT_FAILED");
    static_assert(static_cast<int>(FTP_WEIRED_PASS_REPLY) == static_cast<int>(CURLE_FTP_WEIRD_PASS_REPLY), "FTP_WEIRED_PASS_REPLY is not CURLE_FTP_WEIRD_PASS_REPLY");
    static_assert(static_cast<int>(FTP_ACCEPT_TIMEOUT) == static_cast<int>(CURLE_FTP_ACCEPT_TIMEOUT), "FTP_ACCEPT_TIMEOUT is not CURLE_FTP_ACCEPT_TIMEOUT");
    static_assert(static_cast<int>(FTP_WEIRED_PASV_REPLY) == static_cast<int>(CURLE_FTP_WEIRD_PASV_REPLY), "FTP_WEIRED_PASV_REPLY is not CURLE_FTP_WEIRD_PASV_REPLY");
    static_assert(static_cast<int>(FTP_WEIRED_227_FORMAT) == static_cast<int>(CURLE_FTP_WEIRD_227_FORMAT), "FTP_WEIRED_227_FORMAT is not CURLE_FTP_WEIRD_227_FORMAT");
    static_assert(static_cast<int>(FTP_CANT_GET_HOST) == static_cast<int>(CURLE_FTP_CANT_GET_HOST), "FTP_CANT_GET_HOST is not CURLE_FTP_CANT_GET_HOST");
    static_assert(static_cast<int>(HTTP2) == static_cast<int>(CURLE_HTTP2), "HTTP2 is not CURLE_HTTP2");
    static_assert(static_cast<int>(FTP_COULDNT_SET_TYPE) == static_cast<int>(CURLE_FTP_COULDNT_SET_TYPE), "FTP_COULDNT_SET_TYPE is not CURLE_FTP_COULDNT_SET_TYPE");
    static_assert(static_cast<int>(PARTIAL_FILE) == static_cast<int>(CURLE_PARTIAL_FILE), "PARTIAL_FILE is not CURLE_PARTIAL_FILE");
    static_assert(static_cast<int>(FTP_COULDNT_RETR_FILE) == static_cast<int>(CURLE_FTP_COULDNT_RETR_FILE), "FTP_COULDNT_RETR_FILE is not CURLE_FTP_COULDNT_RETR_FILE");
    static_assert(static_cast<int>(QUOTE_ERROR) == static_cast<int>(CURLE_QUOTE_ERROR), "QUOTE_ERROR is not CURLE_QUOTE_ERROR");
    static_assert(static_cast<int>(HTTP_RETURNED_ERROR) == static_cast<int>(CURLE_HTTP_RETURNED_ERROR), "HTTP_RETURNED_ERROR is not CURLE_HTTP_RETURNED_ERROR");
    static_assert(static_cast<int>(WRITE_ERROR) == static_cast<int>(CURLE_WRITE_ERROR), "WRITE_ERROR is not CURLE_WRITE_ERROR");
    static_assert(static_cast<int>(UPLOAD_FAILED) == static_cast<int>(CURLE_UPLOAD_FAILED), "UPLOAD_FAILED is not CURLE_UPLOAD_FAILED");
    static_assert(static_cast<int>(READ_ERROR) == static_cast<int>(CURLE_READ_ERROR), "READ_ERROR is not CURLE_READ_ERROR");
    static_assert(static_cast<int>(OUT_OF_MEMORY) == static_cast<int>(CURLE_OUT_OF_MEMORY), "OUT_OF_MEMORY is not CURLE_OUT_OF_MEMORY");
    static_assert(static_cast<int>(OPERATION_TIMEDOUT) == static_cast<int>(CURLE_OPERATION_TIMEDOUT), "OPERATION_TIMEDOUT is not CURLE_OPERATION_TIMEDOUT");
    static_assert(static_cast<int>(FTP_PORT_FAILED) == static_cast<int>(CURLE_FTP_PORT_FAILED), "FTP_PORT_FAILED is not CURLE_FTP_PORT_FAILED");
    static_assert(static_cast<int>(FTP_COULDNT_USE_REST) == static_cast<int>(CURLE_FTP_COULDNT_USE_REST), "FTP_COULDNT_USE_REST is not CURLE_FTP_COULDNT_USE_REST");
    static_assert(static_cast<int>(RANGE_ERROR) == static_cast<int>(CURLE_RANGE_ERROR), "RANGE_ERROR is not CURLE_RANGE_ERROR");
    static_assert(static_cast<int>(HTTP_POST_ERROR) == static_cast<int>(CURLE_OBSOLETE34), "HTTP_POST_ERROR is not CURLE_OBSOLETE34");
    static_assert(static_cast<int>(SSL_CONNECT_ERROR) == static_cast<int>(CURLE_SSL_CONNECT_ERROR), "SSL_CONNECT_ERROR is not CURLE_SSL_CONNECT_ERROR");
    static_assert(static_cast<int>(BAD_DOWNLOAD_RESUME) == static_cast<int>(CURLE_BAD_DOWNLOAD_RESUME), "BAD_DOWNLOAD_RESUME is not CURLE_BAD_DOWNLOAD_RESUME");
    static_assert(static_cast<int>(FILE_COUNDNT_READ_FILE) == static_cast<int>(CURLE_FILE_COULDNT_READ_FILE), "FILE_COUNDNT_READ_FILE is not CURLE_FILE_COULDNT_READ_FILE");
    static_assert(static_cast<int>(LDAP_CANNOT_BIND) == static_cast<int>(CURLE_LDAP_CANNOT_BIND), "LDAP_CANNOT_BIND is not CURLE_LDAP_CANNOT_BIND");
    static_assert(static_cast<int>(LDAP_SEARCH_FAILED) == static_cast<int>(CURLE_LDAP_SEARCH_FAILED), "LDAP_SEARCH_FAILED is not CURLE_LDAP_SEARCH_FAILED");
    static_assert(static_cast<int>(FUNCTION_NOT_FOUND) == static_cast<int>(CURLE_OBSOLETE41), "FUNCTION_NOT_FOUND is not CURLE_OBSOLETE41");
    static_assert(static_cast<int>(ABORTED_BY_CALLBACK) == static_cast<int>(CURLE_ABORTED_BY_CALLBACK), "ABORTED_BY_CALLBACK is not CURLE_ABORTED_BY_CALLBACK");
    static_assert(static_cast<int>(BAD_FUNCTION_ARGUMENT) == static_cast<int>(CURLE_BAD_FUNCTION_ARGUMENT), "BAD_FUNCTION_ARGUMENT is not CURLE_BAD_FUNCTION_ARGUMENT");
    static_assert(static_cast<int>(INTERFACE_FAILED) == static_cast<int>(CURLE_INTERFACE_FAILED), "INTERFACE_FAILED is not CURLE_INTERFACE_FAILED");
    static_assert(static_cast<int>(TOO_MANY_REDIRECTS) == static_cast<int>(CURLE_TOO_MANY_REDIRECTS), "TOO_MANY_REDIRECTS is not CURLE_TOO_MANY_REDIRECTS");
    static_assert(static_cast<int>(UNKNOWN_OPTION) == static_cast<int>(CURLE_UNKNOWN_OPTION), "UNKNOWN_OPTION is not CURLE_UNKNOWN_OPTION");
    static_assert(static_cast<int>(GOT_NOTHING) == static_cast<int>(CURLE_GOT_NOTHING), "GOT_NOTHING is not CURLE_GOT_NOTHING");
    static_assert(static_cast<int>(SLL_ENGINE_NOTFOUND) == static_cast<int>(CURLE_SSL_ENGINE_NOTFOUND), "SLL_ENGINE_NOTFOUND is not CURLE_SSL_ENGINE_NOTFOUND");
    static_assert(static_cast<int>(SSL_ENGINE_SETFAILED) == static_cast<int>(CURLE_SSL_ENGINE_SETFAILED), "SSL_ENGINE_SETFAILED is not CURLE_SSL_ENGINE_SETFAILED");
    static_assert(static_cast<int>(SEND_ERROR) == static_cast<int>(CURLE_SEND_ERROR), "SEND_ERROR is not CURLE_SEND_ERROR");
    static_assert(static_cast<int>(RECV_ERROR) == static_cast<int>(CURLE_RECV_ERROR), "RECV_ERROR is not CURLE_RECV_ERROR");
    static_assert(static_cast<int>(OBSOLETE_57) == static_cast<int>(CURLE_OBSOLETE57), "OBSOLETE_57 is not CURLE_OBSOLETE57");
    static_assert(static_cast<int>(SSL_CERTPROBLEM) == static_cast<int>(CURLE_SSL_CERTPROBLEM), "SSL_CERTPROBLEM is not CURLE_SSL_CERTPROBLEM");
    static_assert(static_cast<int>(SSL_CIPHER) == static_cast<int>(CURLE_SSL_CIPHER), "SSL_CIPHER is not CURLE_SSL_CIPHER");
    static_assert(static_cast<int>(PEER_FAILED_VERIFICATION) == static_cast<int>(CURLE_PEER_FAILED_VERIFICATION), "PEER_FAILED_VERIFICATION is not CURLE_PEER_FAILED_VERIFICATION");
    static_assert(static_cast<int>(BAD_CONTENT_ENCODING) == static_cast<int>(CURLE_BAD_CONTENT_ENCODING), "BAD_CONTENT_ENCODING is not CURLE_BAD_CONTENT_ENCODING");
    static_assert(static_cast<int>(FILE_SIZE_EXCEEDED) == static_cast<int>(CURLE_FILESIZE_EXCEEDED), "FILE_SIZE_EXCEEDED is not CURLE_FILESIZE_EXCEEDED");
    static_assert(static_cast<int>(USE_SSL_FAILED) == static_cast<int>(CURLE_USE_SSL_FAILED), "USE_SSL_FAILED is not CURLE_USE_SSL_FAILED");
    static_assert(static_cast<int>(SEND_FAIL_REWIND) == static_cast<int>(CURLE_SEND_FAIL_REWIND), "SEND_FAIL_REWIND is not CURLE_SEND_FAIL_REWIND");
    static_assert(static_cast<int>(SSL_ENGINE_INITFAILED) == static_cast<int>(CURLE_SSL_ENGINE_INITFAILED), "SSL_ENGINE_INITFAILED is not CURLE_SSL_ENGINE_INITFAILED");
    static_assert(static_cast<int>(LOGIN_DENIED) == static_cast<int>(CURLE_LOGIN_DENIED), "LOGIN_DENIED is not CURLE_LOGIN_DENIED");
    static_assert(static_cast<int>(TFTP_NOTFOUND) == static_cast<int>(CURLE_TFTP_NOTFOUND), "TFTP_NOTFOUND is not CURLE_TFTP_NOTFOUND");
    static_assert(static_cast<int>(TFTP_PERM) == static_cast<int>(CURLE_TFTP_PERM), "TFTP_PERM is not CURLE_TFTP_PERM");
    static_assert(static_cast<int>(REMOTE_DISK_FULL) == static_cast<int>(CURLE_REMOTE_DISK_FULL), "REMOTE_DISK_FULL is not CURLE_REMOTE_DISK_FULL");
    static_assert(static_cast<int>(TFTP_ILLEGAL) == static_cast<int>(CURLE_TFTP_ILLEGAL), "TFTP_ILLEGAL is not CURLE_TFTP_ILLEGAL");
    static_assert(static_cast<int>(TFTP_UNKNOWNID) == static_cast<int>(CURLE_TFTP_UNKNOWNID), "TFTP_UNKNOWNID is not CURLE_TFTP_UNKNOWNID");
    static_assert(static_cast<int>(REMOTE_FILE_EXITIS) == static_cast<int>(CURLE_REMOTE_FILE_EXISTS), "REMOTE_FILE_EXITIS is not CURLE_REMOTE_FILE_EXISTS");
    static_assert(static_cast<int>(TFTP_NOSUCHUSER) == static_cast<int>(CURLE_TFTP_NOSUCHUSER), "TFTP_NOSUCHUSER is not CURLE_TFTP_NOSUCHUSER");
    static_assert(static_cast<int>(SSL_CACERT_BADFILE) == static_cast<int>(CURLE_SSL_CACERT_BADFILE), "SSL_CACERT_BADFILE is not CURLE_SSL_CACERT_BADFILE");
    static_assert(static_cast<int>(REMOTE_FILE_NOT_FOUND) == static_cast<int>(CURLE_REMOTE_FILE_NOT_FOUND), "REMOTE_FILE_NOT_FOUND is not CURLE_REMOTE_FILE_NOT_FOUND");
    static_assert(static_cast<int>(SSH) == static_cast<int>(CURLE_SSH), "SSH is not CURLE_SSH");
    static_assert(static_cast<int>(SSL_SHUTDOWN_FAILED) == static_cast<int>(CURLE_SSL_SHUTDOWN_FAILED), "SSL_SHUTDOWN_FAILED is not CURLE_SSL_SHUTDOWN_FAILED");
    static_assert(static_cast<int>(AGAIN) == static_cast<int>(CURLE_AGAIN), "AGAIN is not CURLE_AGAIN");
    static_assert(static_cast<int>(SSL_CRL_BADFILE) == static_cast<int>(CURLE_SSL_CRL_BADFILE), "SSL_CRL_BADFILE is not CURLE_SSL_CRL_BADFILE");
    static_assert(static_cast<int>(SSL_ISSUER_ERROR) == static_cast<int>(CURLE_SSL_ISSUER_ERROR), "SSL_ISSUER_ERROR is not CURLE_SSL_ISSUER_ERROR");
    static_assert(static_cast<int>(FTP_PRET_FAILED) == static_cast<int>(CURLE_FTP_PRET_FAILED), "FTP_PRET_FAILED is not CURLE_FTP_PRET_FAILED");
    static_assert(static_cast<int>(RTSP_CSEQ_ERROR) == static_cast<int>(CURLE_RTSP_CSEQ_ERROR), "RTSP_CSEQ_ERROR is not CURLE_RTSP_CSEQ_ERROR");
    static_assert(static_cast<int>(RTSP_SESSION_ERROR) == static_cast<int>(CURLE_RTSP_SESSION_ERROR), "RTSP_SESSION_ERROR is not CURLE_RTSP_SESSION_ERROR");
    static_assert(static_cast<int>(FTP_BAS_DILE_LIST) == static_cast<int>(CURLE_FTP_BAD_FILE_LIST), "FTP_BAS_DILE_LIST is not CURLE_FTP_BAD_FILE_LIST");
    static_assert(static_cast<int>(CHUNK_FAILED) == static_cast<int>(CURLE_CHUNK_FAILED), "CHUNK_FAILED is not CURLE_CHUNK_FAILED");
    static_assert(static_cast<int>(NO_CONNECTION_AVAILABLE) == static_cast<int>(CURLE_NO_CONNECTION_AVAILABLE), "NO_CONNECTION_AVAILABLE is not CURLE_NO_CONNECTION_AVAILABLE");
    static_assert(static_cast<int>(SSK_PINNEDPUBKEYNOTMATCH) == static_cast<int>(CURLE_SSL_PINNEDPUBKEYNOTMATCH), "SSK_PINNEDPUBKEYNOTMATCH is not CURLE_SSL_PINNEDPUBKEYNOTMATCH");
    static_assert(static_cast<int>(SSL_INVALIDCERTSTATUS) == static_cast<int>(CURLE_SSL_INVALIDCERTSTATUS), "SSL_INVALIDCERTSTATUS is not CURLE_SSL_INVALIDCERTSTATUS");
    static_assert(static_cast<int>(HTTP2_STREAM) == static_cast<int>(CURLE_HTTP2_STREAM), "HTTP2_STREAM is not CURLE_HTTP2_STREAM");
    static_assert(static_cast<int>(RECURSIVE_API_CALL) == static_cast<int>(CURLE_RECURSIVE_API_CALL), "RECURSIVE_API_CALL is not CURLE_RECURSIVE_API_CALL");
    static_assert(static_cast<int>(AUTH_ERROR) == static_cast<int>(CURLE_AUTH_ERROR), "AUTH_ERROR is not CURLE_AUTH_ERROR");
    static_assert(static_cast<int>(HTTP3) == static_cast<int>(CURLE_HTTP3), "HTTP3 is not CURLE_HTTP3");
    static_assert(static_cast<int>(QUIC_CONNECT_ERROR) == static_cast<int>(CURLE_QUIC_CONNECT_ERROR), "QUIC_CONNECT_ERROR is not CURLE_QUIC_CONNECT_ERROR");
    static_assert(static_cast<int>(PROXY) == static_cast<int>(CURLE_PROXY), "PROXY is not CURLE_PROXY");
    static_assert(static_cast<int>(SSL_CLIENTCERT) == static_cast<int>(CURLE_SSL_CLIENTCERT), "SSL_CLIENTCERT is not CURLE_SSL_CLIENTCERT");
#if LIBCURL_VERSION_NUM >= 0x075400
    static_assert(static_cast<int>(UNRECOVERABLE_POLL) == static_cast<int>(CURLE_UNRECOVERABLE_POLL), "UNRECOVERABLE_POLL is not CURLE_UNRECOVERABLE_POLL");
#endif
#if LIBCURL_VERSION_NUM >= 0x080600
    static_assert(static_cast<int>(TOO_LARGE) == static_cast<int>(CURLE_TOO_LARGE), "TOO_LARGE is not CURLE_TOO_LARGE");
#endif
#if LIBCURL_VERSION_NUM >= 0x080800
    static_assert(static_cast<int>(ECH_REQUIRED) == static_cast<int>(CURLE_ECH_REQUIRED), "ECH_REQUIRED is not CURLE_ECH_REQUIRED");
#endif
}

namespace {
    using SysMLv2::API::EXCEPTIONS::CONNECTION_ERROR_TYPE;
    using namespace SysMLv2::API::EXCEPTIONS;

    /**
     * Builds the single line, human readable message for a connection error. Values without an own text fall back
     * to the description of libcurl.
     */
    std::string describeConnectionError(CONNECTION_ERROR_TYPE errorType) {
        std::string text;
        switch (errorType) {
            case UNSUPPORTED_PROTOCOL:
                text = "The used protocol is unsupported.";
                break;
            case FAILED_INIT:
                text = "Communication initialization Failed.";
                break;
            case URL_FORMAT:
                text = "Wrong URL Format.";
                break;
            case UNKNOWN_PROTOCOL:
                text = "Protocol unknown and thus unsupported.";
                break;
            case COULD_NOT_RESOLVE_PROXY:
                text = "Given proxy could not be resolved.";
                break;
            case COULD_NOT_RESOLVE_HOST:
                text = "Given host could not be resolved.";
                break;
            case COULD_NOT_CONNECT:
                text = "Could not connect to host.";
                break;
            case WIRED_SERVER_REPLY:
                text = "Server reply could not be parsed.";
                break;
            case REMOTE_ACCESS_DENIED:
                text = "Remote access was denied.";
                break;
            case FTP_ACCESS_FAILED:
                text = "Access to ftp server failed.";
                break;
            case FTP_WEIRED_PASS_REPLY:
                text = "Ftp server password reply could not be parsed.";
                break;
            case FTP_ACCEPT_TIMEOUT:
                text = "Accept response of the ftp server timed out.";
                break;
            case FTP_WEIRED_PASV_REPLY:
                text = "Could not get sensible result back from the ftp server.";
                break;
            case FTP_WEIRED_227_FORMAT:
                text = "Could not Parse response from server.";
                break;
            case FTP_CANT_GET_HOST:
                text = "Could not receive Host information.";
                break;
            case HTTP2:
                text = "Error within the HTTP2 framing layer.";
                break;
            case FTP_COULDNT_SET_TYPE:
                text = "Could not set FTP transfer mode to ASCII or byte.";
                break;
            case PARTIAL_FILE:
                text = "The reported filesize did not match the ";
                break;
            case FTP_COULDNT_RETR_FILE:
                text = "Error from the ftp server while receiving the file from the server.";
                break;
            case QUOTE_ERROR:
                text = "Retured error from the sever while sending \"QUOTE\" command.";
                break;
            case HTTP_RETURNED_ERROR:
                text = "Received error code >= 400";
                break;
            case WRITE_ERROR:
                text = "Error received while writing local file.";
                break;
            case UPLOAD_FAILED:
                text = "Failed starting the Upload.";
                break;
            case READ_ERROR:
                text = "An issue occurred while reading a local file.";
                break;
            case OUT_OF_MEMORY:
                text = "Out of memory exception occurred while allocating memory.";
                break;
            case OPERATION_TIMEDOUT:
                text = "The requested operation timed out.";
                break;
            case FTP_PORT_FAILED:
                text = "FTP port command returned an error.";
                break;
            case FTP_COULDNT_USE_REST:
                text = "Command sent to the server, resulted in an error from the sever.";
                break;
            case RANGE_ERROR:
                text = "The server does not support or accept range requests.";
                break;
            case HTTP_POST_ERROR:
                text = "This is an odd error that mainly occurs due to internal confusion.";
                break;
            case SSL_CONNECT_ERROR:
                text = "A problem occurred somewhere in the SSL/TLS handshake.";
                break;
            case BAD_DOWNLOAD_RESUME:
                text = "The download could not be resumed because the specified offset was out of the file boundary.";
                break;
            case FILE_COUNDNT_READ_FILE:
                text = "Requested File could not be opened. This could be the case, if the file path is wrong.";
                break;
            case LDAP_CANNOT_BIND:
                text = "LDAP cannot bind. LDAP bind operation failed.";
                break;
            case LDAP_SEARCH_FAILED:
                text = "LDAP search failed.";
                break;
            case FUNCTION_NOT_FOUND:
                text = "A required ZlibFunction was not found.";
                break;
            case ABORTED_BY_CALLBACK:
                text = "A callback returned was aborted by the system.";
                break;
            case BAD_FUNCTION_ARGUMENT:
                text = "A function was called with a bad argument.";
                break;
            case INTERFACE_FAILED:
                text = "Interface Error, where a specified outgoing interface could not be used.";
                break;
            case TOO_MANY_REDIRECTS:
                text = "Too many redirects.";
                break;
            case UNKNOWN_OPTION:
                text = "An option passed to libcurl is not recognized/known.";
                break;
            case GOT_NOTHING:
                text = "Nothing was retuned by the server, in this case it is considered an error.";
                break;
            case SLL_ENGINE_NOTFOUND:
                text = "The specified crypto engine was not found.";
                break;
            case SSL_ENGINE_SETFAILED:
                text = "Failed setting the selected SSL crypto engine as default.";
                break;
            case SEND_ERROR:
                text = "Failed sending network data.";
                break;
            case RECV_ERROR:
                text = "Failure with receiving network data.";
                break;
            case SSL_CERTPROBLEM:
                text = "Problem with the local client certificate.";
                break;
            case SSL_CIPHER:
                text = "Could not use specified cipher.";
                break;
            case PEER_FAILED_VERIFICATION:
                text = "The remote server's SSL certificate or SSH fingerprint was deemed not OK.";
                break;
            case BAD_CONTENT_ENCODING:
                text = "Unrecognized transfer encoding.";
                break;
            case FILE_SIZE_EXCEEDED:
                text = "Maximum file size exceeded.";
                break;
            case USE_SSL_FAILED:
                text = "Requested FTP SSL level failed.";
                break;
            case SEND_FAIL_REWIND:
                text = "When doing a send operation DT-App had to rewind the data to retransmit, but the rewinding operation failed.";
                break;
            case SSL_ENGINE_INITFAILED:
                text = "Initiating the SSL Engine failed.";
                break;
            case LOGIN_DENIED:
                text = "The remote server denied the login.";
                break;
            case TFTP_NOTFOUND:
                text = "File not found on TFTP server.";
                break;
            case TFTP_PERM:
                text = "Permission problem on TFTP server.";
                break;
            case REMOTE_DISK_FULL:
                text = "Out of disk space on the server.";
                break;
            case TFTP_ILLEGAL:
                text = "Illegal TFTP operation.";
                break;
            case TFTP_UNKNOWNID:
                text = "Unknown TFTP transfer ID.";
                break;
            case REMOTE_FILE_EXITIS:
                text = "File already exists and is not overwritten.";
                break;
            case TFTP_NOSUCHUSER:
                text = "This error should never be returned by a properly functioning TFTP server.";
                break;
            case SSL_CACERT_BADFILE:
                text = "";
                break;
            case REMOTE_FILE_NOT_FOUND:
                text = "The resource referenced in the URL does not exist.";
                break;
            case SSH:
                text = "An unspecified error occurred during the SSH session.";
                break;
            case SSL_SHUTDOWN_FAILED:
                text = "Failed to shut down the SSL connection.";
                break;
            case AGAIN:
                text = "Socket is not ready for send/recv wait till it's ready and try again.";
                break;
            case SSL_CRL_BADFILE:
                text = "Failed to load CRL file.";
                break;
            case SSL_ISSUER_ERROR:
                text = "Issuer check failed";
                break;
            case FTP_PRET_FAILED:
                text = "The FTP server does not understand the PRET command at all or does not support the given argument.";
                break;
            case RTSP_CSEQ_ERROR:
                text = "Mismatch of RTSP CSeq numbers.";
                break;
            case RTSP_SESSION_ERROR:
                text = "Mismatch of RTSP Session Identifiers.";
                break;
            case FTP_BAS_DILE_LIST:
                text = "Unable to parse FTP file list (during FTP wildcard downloading).";
                break;
            case CHUNK_FAILED:
                text = "Chunk callback reported error.";
                break;
            case NO_CONNECTION_AVAILABLE:
                text = "";
                break;
            case SSK_PINNEDPUBKEYNOTMATCH:
                text = "Failed to match the pinned key specified with CURLOPT_PINNEDPUBLICKEY.";
                break;
            case SSL_INVALIDCERTSTATUS:
                text = "Status returned failure when asked with CURLOPT_SSL_VERIFYSTATUS.";
                break;
            case HTTP2_STREAM:
                text = "Stream error in the HTTP/2 framing layer.";
                break;
            case RECURSIVE_API_CALL:
                text = "An API function was called from inside a callback.";
                break;
            case AUTH_ERROR:
                text = "An authentication function returned an error.";
                break;
            case HTTP3:
                text = "A problem was detected in the HTTP/3 layer.";
                break;
            case QUIC_CONNECT_ERROR:
                text = "QUIC connection error. This error may be caused by an SSL library error.";
                break;
            case PROXY:
                text = "Proxy handshake error.";
                break;
            case SSL_CLIENTCERT:
                text = "SSL Client Certificate required.";
                break;
            case UNRECOVERABLE_POLL:
                text = "An internal call to poll() or select() returned error that is not recoverable.";
                break;
            case TOO_LARGE:
                text = "A value or data field grew larger than allowed.";
                break;
            default:
                break;
        }

        if (text.empty())
            text = curl_easy_strerror(static_cast<CURLcode>(errorType));
        return "Error in the network stack: " + text + " (error code " + std::to_string(static_cast<int>(errorType)) + ")";
    }
}

namespace SysMLv2::API::EXCEPTIONS {
    ConnectionError::ConnectionError(CONNECTION_ERROR_TYPE errorType)
    : runtime_error(describeConnectionError(errorType)), ErrorType(errorType) {
    }

    ConnectionError::ConnectionError(CONNECTION_ERROR_TYPE errorType, const std::string& message)
    : runtime_error(message), ErrorType(errorType) {
    }

    CONNECTION_ERROR_TYPE ConnectionError::errorType() const noexcept {
        return ErrorType;
    }
}
