//
// The diagnostics of the lowering and the checks of compartment entries (private header of the sysmlv2parser library).
//
#pragma once

#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>

#include <sysmlv2/graphical/Diagnostic.h>
#include <sysmlv2/graphical/DiagramGraph.h>
#include <sysmlv2/graphical/GraphicalMapping.h>

namespace SysMLv2::Files::Graphical::Detail {

    /// The unsupported constructs found: one per construct, the row with the smallest precedence.
    class Reports {
    public:
        /// @param construct position of the offending construct, which identifies it. @param at position to report.
        void add(const SourcePosition& construct, const MappingRow& row, const SourcePosition& at);
        /// For constructs that are reported at their own position.
        void add(const SourcePosition& construct, Construct row);

        bool empty() const { return Found.empty(); }
        /// Ordered by position.
        std::vector<Diagnostic> diagnostics() const;

    private:
        std::map<std::pair<size_t, size_t>, std::pair<SourcePosition, const MappingRow*>> Found;
    };

    /// The node is a variation: `variation` is written in its prefix.
    bool isVariation(const Node& node);

    /// Any word precedes the element keyword of the usage.
    bool hasPrefix(const UsagePrefix& prefix);

    /// The prefix has a `#` keyword.
    bool hasExtensionKeyword(const UsagePrefix& prefix);

    /// Reports what has no textual form about an entry of a textual compartment of @p node that is lowered (not inherited).
    void checkEntry(Reports& reports, const Node& node, const Compartment& compartment, const CompartmentEntry& entry);
}
