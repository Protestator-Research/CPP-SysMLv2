cmake_minimum_required(VERSION 3.15)

project(sysmlv2service CXX C)

set(GLOBAL_HEADER
        include/sysmlv2/service/sysmlv2service_global.h
        include/sysmlv2/service/StandardLibraryResources.h)

set(API_HEADER
        include/sysmlv2/service/implementation/ElementNavigationService.h
        include/sysmlv2/service/implementation/ProjectService.h
        include/sysmlv2/service/implementation/ProjectUsageService.h
        include/sysmlv2/service/implementation/ProjectVersioningService.h
        include/sysmlv2/service/implementation/InstanceManager.h)

set(ONLINE_HEADER
        include/sysmlv2/service/online/CertificateError.h
        include/sysmlv2/service/online/ConnectionError.h
        include/sysmlv2/service/online/HttpException.h
        include/sysmlv2/service/online/HttpRequest.h
        include/sysmlv2/service/online/NotEnoughMemoryError.h
        include/sysmlv2/service/online/HttpReturnCodes.h
        include/sysmlv2/service/online/LinkHeader.h
        include/sysmlv2/service/online/ServerCertificate.h
        include/sysmlv2/service/online/StatusCode.h
        include/sysmlv2/service/online/SysMLAPIImplementation.h)

# Private to the library (not installed): helpers that are shared by the libcurl / OpenSSL code.
set(ONLINE_PRIVATE_HEADER
        src/sysmlv2/service/online/CertificateSupport.h
        src/sysmlv2/service/online/CurlCommon.h)

set(ONLINE_SOURCE
        src/sysmlv2/service/online/CertificateError.cpp
        src/sysmlv2/service/online/ConnectionError.cpp
        src/sysmlv2/service/online/HttpException.cpp
        src/sysmlv2/service/online/HttpRequest.cpp
        src/sysmlv2/service/online/ServerCertificate.cpp
        src/sysmlv2/service/online/NotEnoughMemoryError.cpp
        src/sysmlv2/service/online/SysMLAPIImplementation.cpp)

add_library(sysmlv2service
        ${GLOBAL_HEADER}
        ${API_HEADER}
        ${INTERFACE_HEADER}
        src/sysmlv2/service/implementation/ElementNavigationService.cpp
        src/sysmlv2/service/implementation/ProjectService.cpp
        src/sysmlv2/service/implementation/ProjectUsageService.cpp
        src/sysmlv2/service/implementation/ProjectVersioningService.cpp
        src/sysmlv2/service/implementation/InstanceManager.cpp
        src/sysmlv2/service/StandardLibraryResources.cpp
        src/sysmlv2/service/StandardLibraryTable.h)

if(BUILD_WITH_ONLINE)
    # OpenSSL is only needed here: the fingerprint of a server certificate and the pinned certificate (HttpRequest.cpp,
    # ServerCertificate.cpp). It is the TLS library of libcurl (conanfile.py sets libcurl/*:with_ssl=openssl). Its
    # headers are private, no OpenSSL type appears in the installed headers.
    find_package(CURL REQUIRED)
    find_package(OpenSSL REQUIRED)
    target_sources(sysmlv2service PRIVATE ${ONLINE_HEADER} ${ONLINE_PRIVATE_HEADER} ${ONLINE_SOURCE})
    target_link_libraries(sysmlv2service CURL::libcurl OpenSSL::SSL OpenSSL::Crypto)
endif()

target_link_libraries(sysmlv2service
        Boost::headers
        nlohmann_json::nlohmann_json
        sysmlv2rest
        kerml
        sysmlv2interfaces
        sysmlv2parser
        sysmlv2resources
        sysmlv2xmiresources)


include(GNUInstallDirs)
install(TARGETS sysmlv2service ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(TARGETS sysmlv2service RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${GLOBAL_HEADER} DESTINATION include/sysmlv2/service)
install(FILES ${API_HEADER} DESTINATION include/sysmlv2/service/implementation)
if(BUILD_WITH_ONLINE)
    install(FILES ${ONLINE_HEADER} DESTINATION include/sysmlv2/service/online)
endif()

if(MSVC)
    target_compile_options(sysmlv2service PRIVATE /W4 /WX- /bigobj)
    target_link_directories(sysmlv2service PUBLIC ${CMAKE_BINARY_DIR}/out)
    target_include_directories(sysmlv2service PUBLIC
        ./include
        ../rest-api/include
        ../sysmlinterfaces/include
        ../filehandling/include
        ../kerml/include)
else ()
    target_compile_options(sysmlv2service PRIVATE -Wall -Wextra -Wpedantic $<$<BOOL:${SYSMLV2_WERROR}>:-Werror> $<$<AND:$<BOOL:${SYSMLV2_WERROR}>,$<CXX_COMPILER_ID:GNU>>:-Wno-error=uninitialized -Wno-error=maybe-uninitialized>)
    target_include_directories(sysmlv2service PRIVATE
        ./include
        ../rest-api/include
        ../filehandling/include
        ../sysmlinterfaces/include
        ../kerml/include)
endif()

file(GLOB_RECURSE _source_list *.cpp* *.h* *.hpp*)
foreach(_source IN ITEMS ${_source_list})
    get_filename_component(_source_path "${_source}" PATH)
    string(REPLACE "${CMAKE_SOURCE_DIR}" "" _group_path "${_source_path}")
    string(REPLACE "/" "\\" _group_path "${_group_path}")
    source_group("${_group_path}" FILES "${_source}")
endforeach()

if(RUN_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()