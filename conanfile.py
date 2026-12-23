from conan import ConanFile
from conan.errors import ConanInvalidConfiguration
from conan.tools.cmake import CMakeToolchain, CMake, cmake_layout, CMakeDeps
from conan.tools.env import Environment
from conan.tools.apple import XcodeDeps
import os
from sys import platform


class CPPSysMLRecipe(ConanFile):
    name = "sysmllib"
    package_type = "library"

    # Optional metadata
    license = "GPL v3"
    author = "Moritz Herzog"
    url = "https://github.com/Protestator-Research/CPP-SysMLv2"
    description = "This library defines a SysMLv2 C++ Library allowing the usage of this for other projects."
    topics = ("SysMLv2", "modeling", "library")

    # Binary configuration
    settings = "os", "compiler", "build_type", "arch"
    options = {"shared": [True, False], "fPIC": [True, False], "with_rest": [True, False], "with_services":[True, False], "with_parsing":[True,False], "with_online":[True, False], "with_check":[True, False], "with_evaluation": [True, False]}
    default_options = {"shared": True, "fPIC": True, "with_rest": True, "with_services": True, "with_parsing": True, "with_online": True, "with_check": False, "with_evaluation": True}

    # Sources are located in the same place as this recipe, copy them to the recipe
    exports_sources = "CMakeLists.txt", "interfaces/*", "conformance-test/*", "filehandling/*", "kerml/*", "rest-api/*", "services/*", "sysmlinterfaces/*", "resources/*", "sysml/*", "check/*", "evaluation/*"

    def requirements(self):
        self.requires("boost/[>=1.86.0 <2]")
        self.requires("nlohmann_json/[>=3.11.3 <44]")
        self.requires("pugixml/[>=1.14 <2]")
        self.requires("date/3.0.5")
        if self.options.with_online:
            self.requires("libcurl/[>=8.4.0 <9]")
            # The fingerprint of server certificates and the pinned certificate need OpenSSL (the TLS library of libcurl, see
            # configure). The range is the one of libcurl, so a consumer may pin an exact version such as openssl/3.6.5.
            self.requires("openssl/[>=3 <4]")
        self.requires("antlr4-cppruntime/4.13.2", transitive_headers=True)

    def config_options(self):
        if self.settings.os == "Windows":
            del self.options.fPIC

    def validate(self):
        if self.options.with_services and not self.options.with_rest:
            raise ConanInvalidConfiguration("with_services=True needs with_rest=True (sysmlv2service links sysmlv2rest)")
        if self.options.with_online:
            # libcurl has to use OpenSSL: the certificate functions compare the SSL objects of libcurl with the OpenSSL that is
            # linked here (the recipe sets the option in configure(), a consumer could still override it).
            if str(self.dependencies["libcurl"].options.with_ssl) != "openssl":
                raise ConanInvalidConfiguration("with_online=True needs libcurl/*:with_ssl=openssl (certificates are read and compared with OpenSSL)")
        if self.options.with_check and not self.options.with_parsing:
            raise ConanInvalidConfiguration("with_check=True needs with_parsing=True")

    def configure(self):
        if not self.options.with_online:
            # date is only used through date/date.h (REST entities). Its time zone library, which the default build of the
            # package links, needs libcurl; the header-only variant needs nothing.
            self.options["date/*"].header_only = True
        if self.options.with_online:
            # checkServerCertificate / performHttpRequest read and compare certificates with OpenSSL: libcurl has to use it.
            self.options["libcurl/*"].with_ssl = "openssl"
        if self.options.shared:
            self.options["boost/*"].shared = True
            self.options["nlohmann_json/*"].shared = True
            if self.options.with_online:
                self.options["date/*"].shared = True
            self.options["gtest/*"].shared = True
            if self.options.with_online:
                self.options["libcurl/*"].shared = True
                self.options["openssl/*"].shared = True
            self.options["antlr4-cppruntime/*"].shared = True
        else:
            self.options["boost/*"].shared = False
            self.options["nlohmann_json/*"].shared = False
            if self.options.with_online:
                self.options["date/*"].shared = False
            self.options["gtest/*"].shared = False
            if self.options.with_online:
                self.options["libcurl/*"].shared = False
                self.options["openssl/*"].shared = False
            self.options["antlr4-cppruntime/*"].shared = False

    def layout(self):
        cmake_layout(self)

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)

        if(self.options.with_parsing):
            tc.variables["BUILD_WITH_PARSING"]=True

        tc.variables["BUILD_WITH_ONLINE"] = bool(self.options.with_online)
        tc.variables["BUILD_WITH_REST"] = bool(self.options.with_rest)
        tc.variables["BUILD_WITH_SERVICES"] = bool(self.options.with_services)
        tc.variables["BUILD_WITH_CHECK"] = bool(self.options.with_check)
        tc.variables["BUILD_WITH_EVALUATION"] = bool(self.options.with_evaluation)

        tc.user_presets_path = 'CMakePresets.json'
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def build_requirements(self):
        self.tool_requires("cmake/[>=3.30.0 <5]")
        self.test_requires("gtest/[>=1.14.0 <2]")

    def test(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.test()

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        # dependents first (static link order): check > service > rest > parser > evaluation > sysml > kerml > resources > interfaces
        libs = []
        if self.options.with_check:
            libs.append("sysmlv2check")
        if self.options.with_services:
            libs.append("sysmlv2service")
        if self.options.with_rest:
            libs.append("sysmlv2rest")
        if self.options.with_parsing:
            libs.append("sysmlv2parser")
        if self.options.with_evaluation:
            libs.append("sysmlv2evaluation")
        libs += ["sysml", "kerml"]
        if self.options.with_parsing:
            libs.append("sysmlv2resources")
        libs.append("sysmlv2interfaces")
        self.cpp_info.libs = libs
        if not self.options.shared:
            self.cpp_info.defines.append("SYSMLV2_STATIC")
        self.cpp_info.builddirs.append(os.path.join("lib", "cmake", "sysmlv2"))

    

    
