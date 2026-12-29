//
// Rules for the ends of edges, shared by DiagramGraph::owners() and validate() (private header of the sysmlv2parser library).
//
#pragma once

#include <set>
#include <string>
#include <string_view>

#include <sysmlv2/graphical/DiagramGraph.h>

namespace SysMLv2::Files::Graphical::Detail {

    /// Kind of element an edge end has to denote.
    enum class EndKind { Definition, Usage, Type, Element, Namespace, Annotation, Dot, Any };

    struct EndKinds {
        EndKind tail;
        EndKind head;
    };

    inline EndKinds endKinds(EdgeSymbol symbol) {
        switch (symbol) {
            case EdgeSymbol::Subclassification: return {EndKind::Definition, EndKind::Definition};
            case EdgeSymbol::Definition: return {EndKind::Usage, EndKind::Definition};
            case EdgeSymbol::Subsetting:
            case EdgeSymbol::ReferenceSubsetting:
            case EdgeSymbol::Redefinition: return {EndKind::Usage, EndKind::Usage};
            case EdgeSymbol::CompositeFeatureMembership:
            case EdgeSymbol::NoncompositeFeatureMembership: return {EndKind::Usage, EndKind::Type};
            case EdgeSymbol::OwnedMembership:
            case EdgeSymbol::UnownedMembership: return {EndKind::Element, EndKind::Namespace};
            case EdgeSymbol::Import:
            case EdgeSymbol::TopLevelImport:
            case EdgeSymbol::RecursiveImport: return {EndKind::Namespace, EndKind::Namespace};
            case EdgeSymbol::BinaryDependency: return {EndKind::Element, EndKind::Element};
            case EdgeSymbol::NAryDependencyClientLink: return {EndKind::Element, EndKind::Dot};
            case EdgeSymbol::NAryDependencySupplierLink: return {EndKind::Dot, EndKind::Element};
            case EdgeSymbol::AnnotationLink: return {EndKind::Annotation, EndKind::Any};
        }
        return {EndKind::Any, EndKind::Any};
    }

    inline bool matches(NodeSymbol symbol, EndKind kind) {
        switch (kind) {
            case EndKind::Definition: return isDefinitionNode(symbol);
            case EndKind::Usage: return isUsageNode(symbol);
            case EndKind::Type: return isTypeNode(symbol);
            case EndKind::Element: return isElementNode(symbol);
            case EndKind::Namespace: return isNamespaceNode(symbol);
            case EndKind::Annotation: return isAnnotationNode(symbol);
            case EndKind::Dot: return isDotNode(symbol);
            case EndKind::Any: return true;
        }
        return false;
    }

    inline std::string_view describe(EndKind kind) {
        switch (kind) {
            case EndKind::Definition: return "a definition node";
            case EndKind::Usage: return "a usage node";
            case EndKind::Type: return "a definition or usage node";
            case EndKind::Element: return "an element node";
            case EndKind::Namespace: return "a namespace node";
            case EndKind::Annotation: return "an annotation node";
            case EndKind::Dot: return "an n-ary association dot";
            case EndKind::Any: return "a node or an edge";
        }
        return "";
    }

    enum class EndProblem {
        None,
        /// No diagram, node or edge has the identifier.
        Unknown,
        /// The end names its own edge.
        SelfReferential,
        WrongKind,
        /// The identifier is used more than once (reported as such); the end is not checked.
        Ambiguous
    };

    struct EdgeCheck {
        EndProblem tail = EndProblem::None;
        EndProblem head = EndProblem::None;
        /// Both ends are fine on their own but denote the same element, which the symbol does not allow.
        bool sameElement = false;

        bool valid() const { return tail == EndProblem::None && head == EndProblem::None && !sameElement; }
    };

    /// True for the symbols whose two ends must be different elements.
    inline bool needsDifferentEnds(EdgeSymbol symbol) {
        switch (symbol) {
            case EdgeSymbol::AnnotationLink:
            case EdgeSymbol::Subclassification:
            case EdgeSymbol::Subsetting:
            case EdgeSymbol::ReferenceSubsetting:
            case EdgeSymbol::Redefinition:
                return true;
            default:
                return false;
        }
    }

    /// The identifiers of a graph, prepared for checking its edges.
    class Resolution {
    public:
        explicit Resolution(const DiagramGraph& graph) : Graph(graph), Index(graph.identifierIndex()) {
            std::set<std::string> seen;
            const auto add = [this, &seen](const std::optional<std::string>& identifier) {
                if (!identifier) return;
                const std::string name = normalizeIdentifier(*identifier);
                if (!seen.insert(name).second) Duplicates.insert(name);
            };
            for (const auto& diagram : graph.diagrams) {
                add(diagram.identifier);
                if (diagram.identifier) Diagrams.insert(normalizeIdentifier(*diagram.identifier));
            }
            for (const auto& element : graph.nodes) add(element.identifier);
            for (const auto& element : graph.edges) add(element.identifier);
        }

        /// The identifier (as written) is used more than once.
        bool isDuplicate(const std::string& identifier) const {
            return Duplicates.count(normalizeIdentifier(identifier)) > 0;
        }

        /// Node with the identifier, if the identifier denotes a node.
        std::optional<size_t> node(const std::string& identifier) const {
            const auto entry = Index.find(normalizeIdentifier(identifier));
            if (entry == Index.end() || entry->second.type != ElementType::Node) return std::nullopt;
            return entry->second.index;
        }

        EdgeCheck check(const Edge& edge) const {
            const EndKinds kinds = endKinds(edge.symbol);
            EdgeCheck result;
            result.tail = checkEnd(edge, edge.tail, kinds.tail);
            result.head = checkEnd(edge, edge.head, kinds.head);
            result.sameElement = result.tail == EndProblem::None && result.head == EndProblem::None &&
                                 needsDifferentEnds(edge.symbol) &&
                                 normalizeIdentifier(edge.tail.identifier) == normalizeIdentifier(edge.head.identifier);
            return result;
        }

    private:
        const DiagramGraph& Graph;
        const DiagramGraph::IdentifierIndex Index;
        std::set<std::string> Diagrams;
        std::set<std::string> Duplicates;

        EndProblem checkEnd(const Edge& edge, const EdgeEnd& end, EndKind kind) const {
            const std::string name = normalizeIdentifier(end.identifier);
            if (Duplicates.count(name) > 0) return EndProblem::Ambiguous;
            if (edge.identifier && normalizeIdentifier(*edge.identifier) == name) return EndProblem::SelfReferential;
            const auto entry = Index.find(name);
            if (entry == Index.end()) return Diagrams.count(name) > 0 ? EndProblem::WrongKind : EndProblem::Unknown;
            const bool fits = entry->second.type == ElementType::Edge ? kind == EndKind::Any
                                                                      : matches(Graph.nodes[entry->second.index].symbol, kind);
            return fits ? EndProblem::None : EndProblem::WrongKind;
        }
    };
}
