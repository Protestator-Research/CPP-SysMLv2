//
// Private to the library (not installed): how the reader of diagram files gets the guards of the textual parsers.
//
// The guards (deadline and cancellation, nesting and look-ahead limits, the thread with a large stack) live in Workspace.cpp.
// readDiagramWith() does everything that is specific to diagrams and leaves the run of the parser to a GuardedParse.
//
#pragma once

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include <antlr4-runtime/ANTLRErrorListener.h>

#include <sysmlv2/ParserError.h>
#include <sysmlv2/graphical/DiagramReader.h>
#include <sysmlv2/graphical/parser/SysMLv2GraphicalLexer.h>
#include <sysmlv2/graphical/parser/SysMLv2GraphicalParser.h>

namespace SysMLv2::Files::Graphical::Detail {

    /**
     * Parses the tokens of @p lexer and calls @p use with the tree while the parser is alive. @p errors receives the syntax
     * errors of the parser. If the text exceeds a limit of the parser, @p use is not called and the diagnostic of the limit
     * is returned.
     */
    using GuardedParse = std::function<std::optional<Diagnostic>(
            SysMLv2GraphicalLexer& lexer, antlr4::ANTLRErrorListener& errors,
            const std::function<void(SysMLv2GraphicalParser::Diagram_fileContext&)>& use)>;

    /// readDiagram() with the run of the parser given by @p parse; @p done is called after the graph is built ("build") and after it is
    /// validated ("validate"). Exceptions of @p parse, @p done and the graph builder propagate.
    DiagramReadResult readDiagramWith(const std::string& text, const GuardedParse& parse,
                                      const std::function<void(const char* phase)>& done);

    // Defined in Workspace.cpp, where the guards are. Both run on a thread with a large stack.

    /// readDiagram(): guarded reading; an exception of the reader becomes a diagnostic.
    DiagramReadResult readDiagramGuarded(const std::string& text);

    /// Parser::lowerSysMLv2Graphical(): reading and lowering only.
    std::pair<std::string, std::vector<std::shared_ptr<ParserError>>> lowerDiagramTextGuarded(const std::string& text,
                                                                                              const std::string& sourceName);
}
