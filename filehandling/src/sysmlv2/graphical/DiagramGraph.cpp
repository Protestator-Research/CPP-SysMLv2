#include <sysmlv2/graphical/DiagramGraph.h>

#include <array>
#include <tuple>

#include <kerml/root/elements/NameEscaping.h>

#include "EdgeRules.h"

namespace SysMLv2::Files::Graphical {

    namespace {
        // Indexed by the enumerators.
        constexpr std::array<std::string_view, 21> NodeKeywords = {
                "package-with-name-inside", "package-with-name-in-tab", "imported-package-with-name-inside",
                "imported-package-with-name-in-tab", "extended-def", "attribute-def", "enumeration-def", "item-def", "part-def",
                "extended-usage", "attribute", "enumeration", "item", "item-ref", "part", "part-ref", "comment-without-keyword",
                "comment-with-keyword", "documentation-node", "textual-representation-node", "n-ary-association-dot"};

        constexpr std::array<std::string_view, 16> EdgeKeywords = {
                "binary-dependency", "n-ary-dependency-client-link", "n-ary-dependency-supplier-link", "annotation-link", "import",
                "top-level-import", "recursive-import", "owned-membership", "unowned-membership", "subclassification",
                "subsetting", "reference-subsetting", "definition", "redefinition", "composite-feature-membership",
                "noncomposite-feature-membership"};

        constexpr std::array<std::string_view, 13> CompartmentKeywords = {
                "general-compartment", "documentation-compartment", "packages-compartment", "members-compartment",
                "relationships-compartment", "features-compartment", "variants-compartment",
                "variant-elementusages-compartment", "attributes-compartment", "enums-compartment", "items-compartment",
                "parts-compartment", "directed-features-compartment"};

        static_assert(NodeKeywords.size() == static_cast<size_t>(NodeSymbol::NAryAssociationDot) + 1);
        static_assert(EdgeKeywords.size() == static_cast<size_t>(EdgeSymbol::NoncompositeFeatureMembership) + 1);
        static_assert(CompartmentKeywords.size() == static_cast<size_t>(CompartmentKind::DirectedFeatures) + 1);

        template<typename Enum, size_t N>
        std::vector<Enum> allValues(const std::array<std::string_view, N>&) {
            std::vector<Enum> values;
            for (size_t i = 0; i < N; ++i) values.push_back(static_cast<Enum>(i));
            return values;
        }

        template<typename Enum, size_t N>
        std::optional<Enum> fromKeyword(const std::array<std::string_view, N>& keywords, std::string_view keyword) {
            for (size_t i = 0; i < N; ++i)
                if (keywords[i] == keyword) return static_cast<Enum>(i);
            return std::nullopt;
        }

        bool before(const SourcePosition& left, const SourcePosition& right) {
            return std::tie(left.line, left.column) < std::tie(right.line, right.column);
        }
    }

    const std::vector<NodeSymbol>& allNodeSymbols() {
        static const auto values = allValues<NodeSymbol>(NodeKeywords);
        return values;
    }

    const std::vector<EdgeSymbol>& allEdgeSymbols() {
        static const auto values = allValues<EdgeSymbol>(EdgeKeywords);
        return values;
    }

    const std::vector<CompartmentKind>& allCompartmentKinds() {
        static const auto values = allValues<CompartmentKind>(CompartmentKeywords);
        return values;
    }

    std::string_view toKeyword(NodeSymbol symbol) { return NodeKeywords.at(static_cast<size_t>(symbol)); }
    std::string_view toKeyword(EdgeSymbol symbol) { return EdgeKeywords.at(static_cast<size_t>(symbol)); }
    std::string_view toKeyword(CompartmentKind kind) { return CompartmentKeywords.at(static_cast<size_t>(kind)); }

    std::optional<NodeSymbol> nodeSymbolFromKeyword(std::string_view keyword) {
        return fromKeyword<NodeSymbol>(NodeKeywords, keyword);
    }

    std::optional<EdgeSymbol> edgeSymbolFromKeyword(std::string_view keyword) {
        return fromKeyword<EdgeSymbol>(EdgeKeywords, keyword);
    }

    std::optional<CompartmentKind> compartmentKindFromKeyword(std::string_view keyword) {
        return fromKeyword<CompartmentKind>(CompartmentKeywords, keyword);
    }

    bool isDefinitionNode(NodeSymbol symbol) {
        switch (symbol) {
            case NodeSymbol::ExtendedDef:
            case NodeSymbol::AttributeDef:
            case NodeSymbol::EnumerationDef:
            case NodeSymbol::ItemDef:
            case NodeSymbol::PartDef:
                return true;
            default:
                return false;
        }
    }

    bool isUsageNode(NodeSymbol symbol) {
        switch (symbol) {
            case NodeSymbol::ExtendedUsage:
            case NodeSymbol::Attribute:
            case NodeSymbol::Enumeration:
            case NodeSymbol::Item:
            case NodeSymbol::ItemRef:
            case NodeSymbol::Part:
            case NodeSymbol::PartRef:
                return true;
            default:
                return false;
        }
    }

    bool isPackageNode(NodeSymbol symbol) {
        switch (symbol) {
            case NodeSymbol::PackageWithNameInside:
            case NodeSymbol::PackageWithNameInTab:
            case NodeSymbol::ImportedPackageWithNameInside:
            case NodeSymbol::ImportedPackageWithNameInTab:
                return true;
            default:
                return false;
        }
    }

    bool isAnnotationNode(NodeSymbol symbol) {
        switch (symbol) {
            case NodeSymbol::CommentWithoutKeyword:
            case NodeSymbol::CommentWithKeyword:
            case NodeSymbol::DocumentationNode:
            case NodeSymbol::TextualRepresentationNode:
                return true;
            default:
                return false;
        }
    }

    bool isDotNode(NodeSymbol symbol) { return symbol == NodeSymbol::NAryAssociationDot; }

    bool isTypeNode(NodeSymbol symbol) { return isDefinitionNode(symbol) || isUsageNode(symbol); }

    bool isNamespaceNode(NodeSymbol symbol) { return isPackageNode(symbol) || isTypeNode(symbol); }

    bool isElementNode(NodeSymbol symbol) { return isNamespaceNode(symbol) || isAnnotationNode(symbol); }

    bool isOwnershipEdge(EdgeSymbol symbol) {
        return symbol == EdgeSymbol::OwnedMembership || symbol == EdgeSymbol::CompositeFeatureMembership ||
               symbol == EdgeSymbol::NoncompositeFeatureMembership;
    }

    std::string normalizeIdentifier(std::string_view written) {
        return KerML::Names::unescapeName(std::string(written));
    }

    DiagramGraph::IdentifierIndex DiagramGraph::identifierIndex() const {
        IdentifierIndex index;
        for (size_t i = 0; i < nodes.size(); ++i)
            if (nodes[i].identifier) index.emplace(normalizeIdentifier(*nodes[i].identifier), ElementRef{ElementType::Node, i});
        for (size_t i = 0; i < edges.size(); ++i) {
            if (!edges[i].identifier) continue;
            auto [entry, inserted] = index.emplace(normalizeIdentifier(*edges[i].identifier), ElementRef{ElementType::Edge, i});
            if (inserted) continue;
            const ElementRef other = entry->second;
            const SourcePosition& otherPosition =
                    other.type == ElementType::Node ? nodes[other.index].position : edges[other.index].position;
            if (before(edges[i].position, otherPosition)) entry->second = ElementRef{ElementType::Edge, i};
        }
        return index;
    }

    std::optional<ElementRef> DiagramGraph::find(std::string_view identifier) const {
        const auto index = identifierIndex();
        const auto entry = index.find(normalizeIdentifier(identifier));
        if (entry == index.end()) return std::nullopt;
        return entry->second;
    }

    std::vector<std::optional<size_t>> DiagramGraph::owners() const {
        const Detail::Resolution resolution(*this);
        std::vector<std::optional<size_t>> result(nodes.size());
        std::vector<bool> byEdge(nodes.size(), false);
        for (const Edge& edge : edges) {
            if (!isOwnershipEdge(edge.symbol) || !resolution.check(edge).valid()) continue;
            // the ends of a valid ownership edge are nodes
            const size_t member = *resolution.node(edge.tail.identifier);
            if (byEdge[member]) continue;
            result[member] = resolution.node(edge.head.identifier);
            byEdge[member] = true;
        }
        for (size_t i = 0; i < nodes.size(); ++i)
            if (!byEdge[i]) result[i] = nodes[i].parent;
        return result;
    }
}
