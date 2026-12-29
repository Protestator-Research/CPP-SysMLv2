//
// Private to the library (not installed): the parts of a diagram source of a Workspace that do not need its internals.
//
#pragma once

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <sysmlv2/ParserError.h>
#include <sysmlv2/graphical/DiagramLowering.h>
#include <sysmlv2/graphical/DiagramReader.h>
#include <sysmlv2/resolution/ResolutionData.h>

namespace SysMLv2::Files::Graphical::Detail {

    /**
     * Lowers what was read. Problems of reading, validation and lowering are appended to @p errors (syntax errors, invalid
     * encoding and exceeded limits as SYNTAX_ERROR, internal errors as INTERNAL_ERROR, everything else as LOGICAL_ERROR), with
     * @p sourceName as their source. The lowered text is at most @p maximumTextSize bytes; @p shorten cuts long syntax messages.
     * @return the lowering, or nothing if there was a problem.
     */
    std::optional<LoweringResult> lowerSource(const DiagramReadResult& read, const std::string& sourceName,
                                              std::vector<std::shared_ptr<ParserError>>& errors, size_t maximumTextSize,
                                              std::string (*shorten)(const std::string&));

    /**
     * Turns the positions that the parse of the lowered text recorded into positions of the diagram: those of @p errors
     * (which are replaced by new objects) and of the references, imports and aliases of @p data, from which the workspace
     * takes the positions of everything that resolve() reports. A position that cannot be mapped becomes unknown (-1, -1):
     * a position of the lowered text is never kept. The positions are mapped in one pass in their order; @p check is called every
     * few hundred of them and may throw (the data is then partly mapped and must be discarded).
     */
    void mapToDiagram(const PositionMap& positions, std::vector<std::shared_ptr<ParserError>>& errors, ResolutionData& data,
                      const std::function<void()>& check);
}
