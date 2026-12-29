cmake_minimum_required(VERSION 3.15)

project(conformance-test CXX C)


find_package(GTest REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(Boost REQUIRED)
find_package(date REQUIRED)
find_package(antlr4-runtime REQUIRED)

add_executable(conformance-test
        src/TestKerMLParser.cpp
        src/TestSysMLParser.cpp
        src/TestProjectController.cpp
        src/TestRestAPI.cpp
        src/TestResourcePackages.cpp
        src/TestElementDeserialization.cpp
        src/TestKerMLJson.cpp
        src/TestSysMLJson.cpp
        src/TestBranchRequest.cpp
        src/TestRestFoundation.cpp
        src/TestRestVersioning.cpp
        src/TestRestData.cpp
        src/TestRestQuery.cpp
        src/TestRestDeserializer.cpp
)

# The pagination tests need the online part of the services (SysMLAPIImplementation). The certificate tests create their
# certificates with OpenSSL (the TLS library of libcurl) and run a TLS server on 127.0.0.1 (POSIX only, see the file).
if(BUILD_WITH_ONLINE)
    find_package(OpenSSL REQUIRED)
    target_sources(conformance-test PRIVATE src/TestOnlinePagination.cpp src/TestServerCertificate.cpp)
    target_link_libraries(conformance-test OpenSSL::SSL OpenSSL::Crypto)
endif()

# TestRestAPI.cpp (unchanged tests) deliberately uses the deprecated ProjectRequest API to prove it keeps working.
if(MSVC)
    set_source_files_properties(src/TestRestAPI.cpp PROPERTIES COMPILE_OPTIONS /wd4996)
else()
    set_source_files_properties(src/TestRestAPI.cpp PROPERTIES COMPILE_OPTIONS -Wno-deprecated-declarations)
endif()

# TestKerMLJson.cpp and TestSysMLJson.cpp instantiate their round trip for every KerML/SysML metaclass and need more sections than an object file allows by default.
if(MSVC)
    set_source_files_properties(src/TestKerMLJson.cpp src/TestSysMLJson.cpp PROPERTIES COMPILE_OPTIONS /bigobj)
endif()

#if((EXISTS antlr4_shared) OR (MSVC))
    target_link_libraries(conformance-test
            Boost::headers
            nlohmann_json::nlohmann_json
            date::date
            gtest::gtest
            antlr4_shared
            sysmlv2interfaces
            sysmlv2parser
            sysmlv2service
            sysmlv2rest
            kerml)
target_link_libraries(conformance-test sysml)
#else ()
#    target_link_libraries(conformance-test
#            Boost::headers
#            nlohmann_json::nlohmann_json
#            date::date
#            gtest::gtest
#            antlr4_static
#            sysmlv2interfaces
#            sysmlv2parser
#            sysmlv2service
#            sysmlv2rest
#            kerml)
#endif ()

target_include_directories(conformance-test PRIVATE
        ../filehandling/include
        ../services/include
        ../kerml/include
        ../rest-api/include)

target_compile_definitions(conformance-test PRIVATE
        CONFORMANCE_SYSML_VALID_DIR="${CMAKE_CURRENT_SOURCE_DIR}/testdata/syntax/sysml/valid")

# The pre-existing test binary above (parser regression tests plus the service/REST tests) keeps its
# single-executable layout; its tests are all labeled "regression" below. AP1's new lexer/syntax/
# library/robustness suites, added underneath, each get their own executable so CTest
# can label them independently and so the (slow) library/robustness suites can be run or skipped on
# their own via `ctest -L <label>`.
add_test(NAME conformance-regression COMMAND conformance-test)
set_tests_properties(conformance-regression PROPERTIES LABELS regression)

file(GLOB_RECURSE _source_list *.cpp* *.h* *.hpp*)
foreach(_source IN ITEMS ${_source_list})
    get_filename_component(_source_path "${_source}" PATH)
    string(REPLACE "${CMAKE_SOURCE_DIR}" "" _group_path "${_source_path}")
    string(REPLACE "/" "\\" _group_path "${_group_path}")
    source_group("${_group_path}" FILES "${_source}")
endforeach()

# ---------------------------------------------------------------------------
# AP1/AP2/AP4(e): lexer, syntax, library and robustness suites.
#
# Each links only what it needs (the parser + model libraries, not the REST/service stack), per its
# own small executable so CTest can attach a distinct label to it. All four
# share conformance-test/src/support/TestHelpers.h (named<T>, parseFile, readFile, listFiles,
# loadExpectedFailures) instead of redefining their own copies.
#
# SYSML_LIBRARY_DIR / CONFORMANCE_TESTDATA_DIR / CONFORMANCE_EXPECTED_FAILURES_FILE are plain string
# compile definitions consumed as e.g. `std::filesystem::path root(SYSML_LIBRARY_DIR);` --
# CMAKE_SOURCE_DIR here is the top-level project source dir (CPP-SysMLv2/), same as any other
# target's, regardless of this subdirectory's own project(conformance-test ...) call above.
# ---------------------------------------------------------------------------
set(CONFORMANCE_LIBRARY_LINK_LIBS
        Boost::headers
        nlohmann_json::nlohmann_json
        date::date
        gtest::gtest
        antlr4_shared
        sysmlv2parser
        kerml
        sysml)
set(CONFORMANCE_LIBRARY_INCLUDE_DIRS
        ../filehandling/include
        ../kerml/include)

add_executable(conformance-lexer
        src/lexer/TestLexer.cpp
        src/support/TestHelpers.h)
target_link_libraries(conformance-lexer ${CONFORMANCE_LIBRARY_LINK_LIBS})
target_include_directories(conformance-lexer PRIVATE ${CONFORMANCE_LIBRARY_INCLUDE_DIRS})
add_test(NAME conformance-lexer COMMAND conformance-lexer)
set_tests_properties(conformance-lexer PROPERTIES LABELS lexer)

# Diagram description format .sysmlg (graphical notation): diagram graph and structural validation.
add_executable(conformance-graphical
        src/graphical/TestDiagramGraph.cpp
        src/graphical/TestGraphicalMapping.cpp
        src/graphical/TestDiagramLowering.cpp
        src/graphical/TestDiagramLoweringMatrix.cpp
        src/graphical/TestGraphicalWorkspace.cpp
        src/graphical/TestGraphicalCoverage.cpp
        src/graphical/TestGraphicalVariants.cpp
        src/graphical/ModelFacts.h)
target_link_libraries(conformance-graphical ${CONFORMANCE_LIBRARY_LINK_LIBS})
target_include_directories(conformance-graphical PRIVATE ${CONFORMANCE_LIBRARY_INCLUDE_DIRS} ../sysml/include)
target_compile_definitions(conformance-graphical PRIVATE
        CONFORMANCE_GRAPHICAL_DIR="${CMAKE_CURRENT_SOURCE_DIR}/testdata/graphical"
        SYSML_LIBRARY_DIR="${CMAKE_SOURCE_DIR}/resources/sysml.library"
        CONFORMANCE_GRAPHICAL_HEADERS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../filehandling/include/sysmlv2/graphical"
        CONFORMANCE_GRAPHICAL_GRAMMAR_DIR="${CMAKE_CURRENT_SOURCE_DIR}/../filehandling/resources/grammars"
        CONFORMANCE_README="${CMAKE_CURRENT_SOURCE_DIR}/../README.md")
add_test(NAME conformance-graphical COMMAND conformance-graphical)
set_tests_properties(conformance-graphical PROPERTIES LABELS graphical)

# The two tools of the graphical grammar as tests. The self-check compares SysMLv2Graphical.g4 with the pinned manifest and deviations file
# (the comparison with the BNF of the standard needs a file that is not part of the repository). The second test fails if the checked-in
# parser is not what ANTLR generates from the grammars, for example after a change of SysMLv2.g4 or KerML.g4 alone; it needs Java 11 or
# later (ANTLR 4.13) and the ANTLR jar. Both tests are always registered; one that cannot run is disabled, so that CTest says so.
find_package(Python3 COMPONENTS Interpreter)
find_package(Java 11 COMPONENTS Runtime)
set(GRAPHICAL_ANTLR_JAR ${CMAKE_CURRENT_SOURCE_DIR}/../tools/antlr-4.13.2-complete.jar)
set(GRAPHICAL_TOOLS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../filehandling/tools)
set(GRAPHICAL_PYTHON python3)
if(Python3_Interpreter_FOUND)
    set(GRAPHICAL_PYTHON ${Python3_EXECUTABLE})
endif()
set(GRAPHICAL_JAVA java)
if(Java_JAVA_EXECUTABLE)
    set(GRAPHICAL_JAVA ${Java_JAVA_EXECUTABLE})
endif()
add_test(NAME graphical-grammar-check
        COMMAND ${GRAPHICAL_PYTHON} ${GRAPHICAL_TOOLS_DIR}/check_graphical_grammar.py --self-check)
add_test(NAME graphical-parser-up-to-date
        COMMAND ${GRAPHICAL_PYTHON} ${GRAPHICAL_TOOLS_DIR}/generate_graphical_parser.py
                --check --java ${GRAPHICAL_JAVA} --jar ${GRAPHICAL_ANTLR_JAR})
set_tests_properties(graphical-grammar-check graphical-parser-up-to-date PROPERTIES LABELS graphical)
if(NOT Python3_Interpreter_FOUND)
    message(STATUS "Tests graphical-grammar-check and graphical-parser-up-to-date are disabled: no Python 3 interpreter found")
    set_tests_properties(graphical-grammar-check graphical-parser-up-to-date PROPERTIES DISABLED TRUE)
endif()
if(NOT Java_FOUND OR NOT Java_Runtime_FOUND)
    message(STATUS "Test graphical-parser-up-to-date is disabled: no Java runtime 11 or later found")
    set_tests_properties(graphical-parser-up-to-date PROPERTIES DISABLED TRUE)
endif()
if(NOT EXISTS ${GRAPHICAL_ANTLR_JAR})
    message(STATUS "Test graphical-parser-up-to-date is disabled: ${GRAPHICAL_ANTLR_JAR} is missing")
    set_tests_properties(graphical-parser-up-to-date PROPERTIES DISABLED TRUE)
endif()

add_executable(conformance-syntax
        src/syntax/TestSyntax.cpp
        src/support/TestHelpers.h)
target_link_libraries(conformance-syntax ${CONFORMANCE_LIBRARY_LINK_LIBS})
target_include_directories(conformance-syntax PRIVATE ${CONFORMANCE_LIBRARY_INCLUDE_DIRS})
target_compile_definitions(conformance-syntax PRIVATE
        CONFORMANCE_TESTDATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/testdata/syntax"
        CONFORMANCE_EXPECTED_FAILURES_FILE="${CMAKE_CURRENT_SOURCE_DIR}/expected_failures.txt")
add_test(NAME conformance-syntax COMMAND conformance-syntax)
set_tests_properties(conformance-syntax PROPERTIES LABELS syntax)

add_executable(conformance-library
        src/library/TestLibrary.cpp
        src/support/TestHelpers.h)
target_link_libraries(conformance-library ${CONFORMANCE_LIBRARY_LINK_LIBS})
target_include_directories(conformance-library PRIVATE ${CONFORMANCE_LIBRARY_INCLUDE_DIRS})
target_compile_definitions(conformance-library PRIVATE
        SYSML_LIBRARY_DIR="${CMAKE_SOURCE_DIR}/resources/sysml.library"
        CONFORMANCE_EXPECTED_FAILURES_FILE="${CMAKE_CURRENT_SOURCE_DIR}/expected_failures.txt")
add_test(NAME conformance-library COMMAND conformance-library)
set_tests_properties(conformance-library PROPERTIES LABELS library)

add_executable(conformance-robustness
        src/robustness/TestRobustness.cpp
        src/support/TestHelpers.h)
target_link_libraries(conformance-robustness ${CONFORMANCE_LIBRARY_LINK_LIBS})
target_include_directories(conformance-robustness PRIVATE ${CONFORMANCE_LIBRARY_INCLUDE_DIRS})
target_compile_definitions(conformance-robustness PRIVATE
        SYSML_LIBRARY_DIR="${CMAKE_SOURCE_DIR}/resources/sysml.library")
add_test(NAME conformance-robustness COMMAND conformance-robustness)
set_tests_properties(conformance-robustness PROPERTIES LABELS robustness)

# AP10: name-resolution suite (unit tests of the scoped resolver plus the whole-library resolution ratchet).
# CONFORMANCE_EXPECTED_UNRESOLVED_FILE lists the library references that are still unresolved.
add_executable(conformance-resolution
        src/resolution/TestResolution.cpp
        src/resolution/TestParallelLoading.cpp
        src/support/TestHelpers.h)
target_link_libraries(conformance-resolution ${CONFORMANCE_LIBRARY_LINK_LIBS})
target_include_directories(conformance-resolution PRIVATE ${CONFORMANCE_LIBRARY_INCLUDE_DIRS})
target_compile_definitions(conformance-resolution PRIVATE
        SYSML_LIBRARY_DIR="${CMAKE_SOURCE_DIR}/resources/sysml.library"
        SYSML_LIBRARY_XMI_DIR="${CMAKE_SOURCE_DIR}/resources/sysml.library.xmi"
        CONFORMANCE_SYSML_VALID_DIR="${CMAKE_CURRENT_SOURCE_DIR}/testdata/syntax/sysml/valid"
        CONFORMANCE_EXPECTED_UNRESOLVED_FILE="${CMAKE_CURRENT_SOURCE_DIR}/expected_unresolved.txt")
add_test(NAME conformance-resolution COMMAND conformance-resolution)
set_tests_properties(conformance-resolution PROPERTIES LABELS resolution)

# AP11: abstract-syntax suites.
#  - conformance-abstract-syntax: the ownership structure of the whole library (memberships, owners, explicit relationships) against the
#    XMI that the pilot implementation exported (resources/sysml.library.xmi, NOT the .implied variant), one test per library file, with the
#    ratchet expected_xmi_diffs.txt. Also holds the unit tests of the XMI reader. (SYSML_LIBRARY_DIR / SYSML_LIBRARY_XMI_DIR: see above.)
#  - the metaclass-name test is generated from the model headers (tools/generate_metaclass_name_test.py): every concrete class of kerml/ and
#    sysml/ is instantiated and must report its exact metaclass name.
add_executable(conformance-abstract-syntax
        src/abstractsyntax/TestAbstractSyntax.cpp
        src/abstractsyntax/TestMetaclassNames.cpp
        src/support/TestHelpers.h
        src/support/XmiReader.h
        src/support/ModelDiff.h)
target_link_libraries(conformance-abstract-syntax ${CONFORMANCE_LIBRARY_LINK_LIBS})
target_include_directories(conformance-abstract-syntax PRIVATE ${CONFORMANCE_LIBRARY_INCLUDE_DIRS} ../sysml/include)
target_compile_definitions(conformance-abstract-syntax PRIVATE
        SYSML_LIBRARY_DIR="${CMAKE_SOURCE_DIR}/resources/sysml.library"
        SYSML_LIBRARY_XMI_DIR="${CMAKE_SOURCE_DIR}/resources/sysml.library.xmi"
        CONFORMANCE_EXPECTED_XMI_DIFFS_FILE="${CMAKE_CURRENT_SOURCE_DIR}/expected_xmi_diffs.txt")
add_test(NAME conformance-abstract-syntax COMMAND conformance-abstract-syntax)
set_tests_properties(conformance-abstract-syntax PROPERTIES LABELS abstract-syntax)

# XMI import: the XMI files of the pilot implementation (resources/sysml.library.xmi) are read by SysMLv2::Files::XmiReader into a Workspace and
# compared with the same files through the oracle of the abstract-syntax suite (src/support/ModelDiff.h); testdata/xmi/negative holds the
# malformed and inconsistent files whose ParserErrors are checked. TestXmiExport.cpp checks the XMI writer by round trips (library files and
# the SysML models of testdata/syntax/sysml/valid).
add_executable(conformance-xmi
        src/xmi/TestXmiImport.cpp
        src/xmi/TestXmiExport.cpp
        src/xmi/TestRealLocale.cpp
        src/support/TestHelpers.h
        src/support/XmiReader.h
        src/support/ModelDiff.h)
target_link_libraries(conformance-xmi ${CONFORMANCE_LIBRARY_LINK_LIBS})
target_include_directories(conformance-xmi PRIVATE ${CONFORMANCE_LIBRARY_INCLUDE_DIRS} ../sysml/include)
target_compile_definitions(conformance-xmi PRIVATE
        SYSML_LIBRARY_XMI_DIR="${CMAKE_SOURCE_DIR}/resources/sysml.library.xmi"
        XMI_NEGATIVE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/testdata/xmi/negative"
        SYSML_VALID_DIR="${CMAKE_CURRENT_SOURCE_DIR}/testdata/syntax/sysml/valid")
add_test(NAME conformance-xmi COMMAND conformance-xmi)
set_tests_properties(conformance-xmi PROPERTIES LABELS xmi)

# The ids of the elements of the model libraries (KerML 1.0, 9.1): escapedName() and path(), the two id functions, the ids that the Workspace assigns to the
# library packages of the text it parses, and the standard library parsed from its text against the ids of the official XMI files.
add_executable(conformance-library-ids
        src/ids/TestLibraryElementIds.cpp)
target_link_libraries(conformance-library-ids ${CONFORMANCE_LIBRARY_LINK_LIBS})
target_include_directories(conformance-library-ids PRIVATE ${CONFORMANCE_LIBRARY_INCLUDE_DIRS} ../sysml/include)
target_compile_definitions(conformance-library-ids PRIVATE
        SYSML_LIBRARY_DIR="${CMAKE_SOURCE_DIR}/resources/sysml.library"
        SYSML_LIBRARY_XMI_DIR="${CMAKE_SOURCE_DIR}/resources/sysml.library.xmi")
add_test(NAME conformance-library-ids COMMAND conformance-library-ids)
set_tests_properties(conformance-library-ids PROPERTIES LABELS library-ids)

# Benchmark of the InstanceManager and of the Workspace on the standard library (text and XMI). It is a tool, not a test: no add_test.
# Usage: conformance-benchmark [--runs=N] [--only=1,2,3,4,5] [--modes=...], see src/benchmark/BenchmarkInstanceManager.cpp.
add_executable(conformance-benchmark
        src/benchmark/BenchmarkInstanceManager.cpp)
target_link_libraries(conformance-benchmark
        ${CONFORMANCE_LIBRARY_LINK_LIBS}
        sysmlv2service
        sysmlv2resources
        sysmlv2xmiresources)
target_include_directories(conformance-benchmark PRIVATE
        ${CONFORMANCE_LIBRARY_INCLUDE_DIRS}
        ../services/include
        ../rest-api/include
        ../sysml/include)
target_compile_definitions(conformance-benchmark PRIVATE
        SYSML_LIBRARY_DIR="${CMAKE_SOURCE_DIR}/resources/sysml.library")

# Evaluation (sysmlv2evaluation): end-to-end tests of the Evaluator on text parsed by the real parsers (KerML and SysML), with and without
# the standard library (text and XMI).
if (BUILD_WITH_EVALUATION)
    add_executable(conformance-evaluation
            src/evaluation/TestEvaluation.cpp
            src/support/TestHelpers.h)
    target_link_libraries(conformance-evaluation ${CONFORMANCE_LIBRARY_LINK_LIBS} sysmlv2evaluation)
    target_include_directories(conformance-evaluation PRIVATE ${CONFORMANCE_LIBRARY_INCLUDE_DIRS} ../evaluation/include)
    target_compile_definitions(conformance-evaluation PRIVATE
            SYSML_LIBRARY_DIR="${CMAKE_SOURCE_DIR}/resources/sysml.library"
            SYSML_LIBRARY_XMI_DIR="${CMAKE_SOURCE_DIR}/resources/sysml.library.xmi")
    add_test(NAME conformance-evaluation COMMAND conformance-evaluation)
    set_tests_properties(conformance-evaluation PROPERTIES LABELS evaluation)
endif ()
