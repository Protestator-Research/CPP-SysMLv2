//
// Structural validation of a DiagramGraph.
//
#pragma once

#include <vector>

#include <sysmlv2/graphical/Diagnostic.h>
#include <sysmlv2/graphical/DiagramGraph.h>
#include <sysmlv2/sysmlv2file_global.h>

namespace SysMLv2::Files::Graphical {

    /**
     * Checks the rules that need no name resolution: unique identifiers, existing edge ends of the permitted kind, a single
     * and acyclic ownership, the notes on n-ary dependencies (8.2.3.3) and annotations (8.2.3.4) and valid layout sizes.
     * @return the problems, ordered by position; empty if the graph is valid.
     */
    SYSMLV2FILE_EXPORT std::vector<Diagnostic> validate(const DiagramGraph& graph);
}
