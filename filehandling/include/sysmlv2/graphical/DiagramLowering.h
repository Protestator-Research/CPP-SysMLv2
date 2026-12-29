//
// Lowering of a diagram graph into the textual notation of SysML v2.
//
// The rules are the mapping table (GraphicalMapping.h) and conformance-test/testdata/graphical/lowering/README.md.
//
#pragma once

#include <cstddef>
#include <limits>
#include <optional>
#include <string>
#include <vector>

#include <sysmlv2/graphical/Diagnostic.h>
#include <sysmlv2/graphical/DiagramGraph.h>
#include <sysmlv2/sysmlv2file_global.h>

namespace SysMLv2::Files::Graphical {

    /// A run of the lowered text and where it comes from.
    struct PositionSegment {
        /// Position of the first character of the run in the lowered text.
        SourcePosition start;
        /**
         * Position in the diagram source. For a verbatim run it is that of the first character of the run, the further
         * characters follow as they do in `text`; for inserted text it is that of the element the text was generated for,
         * and for the qualified name an edge refers to it is that of the edge end (in `(a -> b)`) that names the element.
         */
        SourcePosition source;
        /// Verbatim runs only: the text copied from the diagram.
        std::string text;
        bool verbatim = false;
    };

    /// Maps positions of the lowered text back to the diagram source.
    struct SYSMLV2FILE_EXPORT PositionMap {
        /// In the order of the text, without gaps.
        std::vector<PositionSegment> segments;

        /**
         * @param line 1-based line of the lowered text.
         * @param column 0-based column, counted in code points.
         * @return the position in the diagram source. Positions after the end of a line or of the text stand for the last
         *         character of the line or text, positions before the text for its first one. Empty for an empty text.
         */
        std::optional<SourcePosition> toSource(size_t line, size_t column) const;
    };

    struct LoweringResult {
        /// The textual notation (UTF-8). Empty if there are diagnostics.
        std::string text;
        /**
         * Ordered by position. Constructs that have no textual form in stage 1 are reported with the code
         * DiagnosticCode::UnsupportedInStage1, the key of the mapping row and the position of the offending construct, one
         * per construct.
         */
        std::vector<Diagnostic> diagnostics;
        /// Empty if there are diagnostics.
        PositionMap positions;
    };

    /**
     * Translates the diagrams of a file into one text with one root namespace. The result is deterministic. The function
     * does not recurse: the stack it needs does not grow with the nesting depth of the diagrams.
     *
     * The graph has to be one that buildDiagramGraph() or readDiagram() produced and that passed validate(). The function
     * calls validate() itself: for a graph with structural problems it returns those diagnostics and no text. A file that
     * could not be parsed has an empty graph, which is lowered to an empty text without diagnostics; check the diagnostics
     * of readDiagram() first. Graphs filled by hand whose indices (parents, elements) are out of range are not supported.
     *
     * @param maximumTextSize the largest text in bytes; unlimited by default (a Workspace limits it, see GraphicalTextExpansion in
     *        Workspace.h). Names that edges refer to are written fully qualified, so that the text can be far larger than the diagram:
     *        a text that would be larger gives one diagnostic (DiagnosticCode::LimitExceeded) and no text. Names of repeated relationships,
     *        which are written once, do not count.
     */
    SYSMLV2FILE_EXPORT LoweringResult lowerDiagram(const DiagramGraph& graph,
                                                   std::size_t maximumTextSize = std::numeric_limits<std::size_t>::max());
}
