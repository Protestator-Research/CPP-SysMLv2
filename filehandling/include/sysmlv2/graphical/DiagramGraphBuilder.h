//
// Builds a DiagramGraph from the parse tree of SysMLv2Graphical.g4.
//
#pragma once

#include <sysmlv2/graphical/DiagramGraph.h>
#include <sysmlv2/graphical/parser/SysMLv2GraphicalParser.h>
#include <sysmlv2/sysmlv2file_global.h>

namespace SysMLv2::Files::Graphical {

    /**
     * Builds the graph of a parsed file. The tree has to be free of syntax errors and its parser, token stream and character
     * stream have to be alive. The builder is recursive and does not limit the nesting: the guard is in the reader (readDiagram()), so a
     * tree that the caller parsed gets none.
     * @throws std::logic_error if the tree contains a graphical rule the builder does not handle (a programming error).
     */
    SYSMLV2FILE_EXPORT DiagramGraph buildDiagramGraph(SysMLv2GraphicalParser::Diagram_fileContext& file);
}
