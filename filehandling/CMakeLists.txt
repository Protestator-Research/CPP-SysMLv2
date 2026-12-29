cmake_minimum_required(VERSION 3.15)

project(sysmlv2parser CXX C)

find_package(nlohmann_json REQUIRED)
find_package(Boost REQUIRED)
find_package(antlr4-runtime REQUIRED)
find_package(pugixml REQUIRED)

# The Conan package of the ANTLR runtime provides antlr4_shared or antlr4_static, depending on its option.
if(TARGET antlr4_shared)
    set(SYSMLV2_ANTLR4_TARGET antlr4_shared)
elseif(TARGET antlr4_static)
    set(SYSMLV2_ANTLR4_TARGET antlr4_static)
else()
    set(SYSMLV2_ANTLR4_TARGET antlr4_shared)
endif()


set(GLOBAL_HEADER
        include/sysmlv2/sysmlv2file_global.h
        include/sysmlv2/ParserError.h
        include/sysmlv2/Parser.h
        include/sysmlv2/Workspace.h)

set(RESOLUTION_HEADER
        include/sysmlv2/resolution/ResolutionData.h
        include/sysmlv2/resolution/Retarget.h)

set(OWNERSHIP_HEADER
        include/sysmlv2/ownership/Ownership.h)

set(XMI_HEADER
        include/sysmlv2/xmi/XmiReader.h
        include/sysmlv2/xmi/XmiWriter.h)

set(KERML_PARSER_HEADER
        include/kerml/ErrorTypes.h
        include/kerml/parser/KerMLBaseListener.h
        include/kerml/parser/KerMLLexer.h
        include/kerml/parser/KerMLListener.h
        include/kerml/parser/KerMLParser.h
        include/kerml/parser/KerMlError.h
        include/kerml/parser/KerMlErrorListener.h
        include/kerml/parser/KerMlListenerImplementation.h)

set(SYSML_PARSER_HEADER
        include/sysmlv2/parser/SysMLv2ListenerImplementation.h
        include/sysmlv2/parser/SysMLv2BaseListener.h
        include/sysmlv2/parser/SysMLv2Lexer.h
        include/sysmlv2/parser/SysMLv2Listener.h
        include/sysmlv2/parser/SysMLv2Parser.h
        include/sysmlv2/parser/SysMLv2Error.h
        include/sysmlv2/parser/SysMLv2ErrorListener.h
        include/sysmlv2/parser/KeywordMisuseDiagnoser.h
        include/sysmlv2/parser/LexerErrorHint.h
        include/sysmlv2/parser/AnnotationText.h
        include/sysmlv2/detail/WorkspaceTesting.h)

set(SYSML_GRAPHICAL_PARSER_HEADER
        include/sysmlv2/graphical/parser/SysMLv2GraphicalBaseListener.h
        include/sysmlv2/graphical/parser/SysMLv2GraphicalBaseVisitor.h
        include/sysmlv2/graphical/parser/SysMLv2GraphicalLexer.h
        include/sysmlv2/graphical/parser/SysMLv2GraphicalListener.h
        include/sysmlv2/graphical/parser/SysMLv2GraphicalParser.h
        include/sysmlv2/graphical/parser/SysMLv2GraphicalVisitor.h)

set(SYSML_GRAPHICAL_HEADER
        include/sysmlv2/graphical/Diagnostic.h
        include/sysmlv2/graphical/DiagramGraph.h
        include/sysmlv2/graphical/DiagramGraphBuilder.h
        include/sysmlv2/graphical/DiagramLowering.h
        include/sysmlv2/graphical/DiagramReader.h
        include/sysmlv2/graphical/DiagramValidation.h
        include/sysmlv2/graphical/GraphicalMapping.h)

add_library(sysmlv2parser
        ${KERML_PARSER_HEADER}
        ${SYSML_PARSER_HEADER}
        ${SYSML_GRAPHICAL_PARSER_HEADER}
        ${SYSML_GRAPHICAL_HEADER}
        ${GLOBAL_HEADER}
        ${RESOLUTION_HEADER}
        ${OWNERSHIP_HEADER}
        ${XMI_HEADER}
        src/kerml/parser/KerMLBaseListener.cpp
        src/kerml/parser/KerMLLexer.cpp
        src/kerml/parser/KerMLListener.cpp
        src/kerml/parser/KerMLParser.cpp
        src/sysmlv2/parser/SysMLv2BaseListener.cpp
        src/sysmlv2/parser/ArgumentStructure.h
        src/sysmlv2/parser/RealLiteral.h
        src/sysmlv2/parser/LiteralText.h
        src/sysmlv2/parser/SysMLv2ListenerImplementation.cpp
        src/sysmlv2/parser/SysMLv2Lexer.cpp
        src/sysmlv2/parser/SysMLv2Listener.cpp
        src/sysmlv2/parser/SysMLv2Parser.cpp
        src/kerml/parser/KerMlErrorListener.cpp
        src/kerml/parser/KerMlError.cpp
        src/sysmlv2/parser/SysMLv2ErrorListener.cpp
        src/sysmlv2/parser/SysMLv2Error.cpp
        src/sysmlv2/parser/KeywordMisuseDiagnoser.cpp
        src/sysmlv2/parser/LexerErrorHint.cpp
        src/sysmlv2/parser/AnnotationText.cpp
        src/sysmlv2/Parser.cpp
        src/sysmlv2/ParserError.cpp
        src/sysmlv2/Workspace.cpp
        src/sysmlv2/resolution/ImplicitGenerals.cpp
        src/sysmlv2/resolution/ImplicitGenerals.h
        src/sysmlv2/resolution/ResolutionData.cpp
        src/sysmlv2/resolution/Resolver.cpp
        src/sysmlv2/resolution/Resolver.h
        src/sysmlv2/ownership/Ownership.cpp
        src/sysmlv2/xmi/XmiBindings.h
        src/sysmlv2/xmi/XmiBindings.generated.cpp
        src/sysmlv2/xmi/XmiReader.cpp
        src/sysmlv2/xmi/XmiWriter.cpp
        src/sysmlv2/xmi/XmiText.h
        src/sysmlv2/graphical/parser/SysMLv2GraphicalBaseListener.cpp
        src/sysmlv2/graphical/parser/SysMLv2GraphicalBaseVisitor.cpp
        src/sysmlv2/graphical/parser/SysMLv2GraphicalLexer.cpp
        src/sysmlv2/graphical/parser/SysMLv2GraphicalListener.cpp
        src/sysmlv2/graphical/parser/SysMLv2GraphicalParser.cpp
        src/sysmlv2/graphical/parser/SysMLv2GraphicalVisitor.cpp
        src/sysmlv2/graphical/DiagramGraph.cpp
        src/sysmlv2/graphical/EdgeRules.h
        src/sysmlv2/graphical/DiagramGraphBuilder.cpp
        src/sysmlv2/graphical/DiagramReader.cpp
        src/sysmlv2/graphical/GraphicalParse.h
        src/sysmlv2/graphical/GraphicalSource.h
        src/sysmlv2/graphical/GraphicalSource.cpp
        src/sysmlv2/graphical/DiagramValidation.cpp
        src/sysmlv2/graphical/DiagramLowering.cpp
        src/sysmlv2/graphical/LoweringChecks.h
        src/sysmlv2/graphical/LoweringChecks.cpp
        src/sysmlv2/graphical/LoweringText.h
        src/sysmlv2/graphical/LoweringText.cpp
        src/sysmlv2/graphical/GraphicalMapping.cpp
        src/kerml/parser/KerMlListenerImplementation.cpp)

#if((EXISTS antlr4_shared) OR (MSVC))
    target_link_libraries(sysmlv2parser
            Boost::headers
            nlohmann_json::nlohmann_json
            ${SYSMLV2_ANTLR4_TARGET}
            pugixml::pugixml
            kerml
            sysml
            sysmlv2resources
            sysmlv2interfaces)
#else ()
#    target_link_libraries(sysmlv2parser
#            Boost::headers
#            nlohmann_json::nlohmann_json
#            date::date
#            antlr4_static
#            kerml)
#endif ()


if(NOT EMSCRIPTEN AND NOT WIN32)
    # texts are parsed on a thread with a large stack
    find_package(Threads REQUIRED)
    target_link_libraries(sysmlv2parser Threads::Threads)
endif()

include(GNUInstallDirs)
install(TARGETS sysmlv2parser ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
install(TARGETS sysmlv2parser RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${KERML_PARSER_HEADER} DESTINATION include/kerml/parser)
install(FILES ${SYSML_PARSER_HEADER} DESTINATION include/sysmlv2/parser)
install(FILES ${SYSML_GRAPHICAL_PARSER_HEADER} DESTINATION include/sysmlv2/graphical/parser)
install(FILES ${SYSML_GRAPHICAL_HEADER} DESTINATION include/sysmlv2/graphical)
install(FILES ${GLOBAL_HEADER} DESTINATION include/sysmlv2)
install(FILES ${RESOLUTION_HEADER} DESTINATION include/sysmlv2/resolution)
install(FILES ${OWNERSHIP_HEADER} DESTINATION include/sysmlv2/ownership)
install(FILES ${XMI_HEADER} DESTINATION include/sysmlv2/xmi)

if(MSVC)
    target_compile_options(sysmlv2parser PRIVATE /W4 /WX- /bigobj)
    target_link_directories(sysmlv2parser PUBLIC ${CMAKE_BINARY_DIR}/out)
    target_include_directories(sysmlv2parser PUBLIC
        ../kerml/include
        include)
else ()
    target_compile_options(sysmlv2parser PRIVATE -Wall -Wextra -Wpedantic $<$<BOOL:${SYSMLV2_WERROR}>:-Werror> $<$<AND:$<BOOL:${SYSMLV2_WERROR}>,$<CXX_COMPILER_ID:GNU>>:-Wno-error=uninitialized -Wno-error=maybe-uninitialized>)
    target_include_directories(sysmlv2parser PRIVATE
        ../kerml/include
        include)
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
