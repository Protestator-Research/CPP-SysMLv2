#include <sysmlv2/graphical/DiagramValidation.h>

#include <algorithm>
#include <cmath>
#include <map>
#include <set>
#include <string>
#include <tuple>

#include "EdgeRules.h"

namespace SysMLv2::Files::Graphical {

    namespace {
        using Detail::EdgeCheck;
        using Detail::EndKind;
        using Detail::EndProblem;

        class Validator {
        public:
            explicit Validator(const DiagramGraph& graph) : Graph(graph), Resolution(graph) {}

            std::vector<Diagnostic> run() {
                checkIdentifiers();
                checkEdges();
                checkOwnership();
                checkNodes();
                std::stable_sort(Result.begin(), Result.end(), [](const Diagnostic& left, const Diagnostic& right) {
                    return std::tie(left.line, left.column) < std::tie(right.line, right.column);
                });
                return std::move(Result);
            }

        private:
            const DiagramGraph& Graph;
            const Detail::Resolution Resolution;
            std::vector<Diagnostic> Result;
            /// Nodes that an invalid annotation link or n-ary link touches: their link counts would only repeat the error.
            std::set<size_t> BrokenAnnotationLinks;
            std::set<size_t> BrokenNaryLinks;

            void report(DiagnosticCode code, const SourcePosition& position, std::string message) {
                Result.push_back({code, std::move(message), position.line, position.column});
            }

            void checkIdentifiers() {
                std::vector<std::pair<SourcePosition, const std::string*>> identifiers;
                for (const auto& diagram : Graph.diagrams)
                    if (diagram.identifier) identifiers.emplace_back(diagram.position, &*diagram.identifier);
                for (const auto& element : Graph.nodes)
                    if (element.identifier) identifiers.emplace_back(element.position, &*element.identifier);
                for (const auto& element : Graph.edges)
                    if (element.identifier) identifiers.emplace_back(element.position, &*element.identifier);
                std::stable_sort(identifiers.begin(), identifiers.end(), [](const auto& left, const auto& right) {
                    return std::tie(left.first.line, left.first.column) < std::tie(right.first.line, right.first.column);
                });
                std::set<std::string> seen;
                for (const auto& [position, identifier] : identifiers)
                    if (!seen.insert(normalizeIdentifier(*identifier)).second)
                        report(DiagnosticCode::DuplicateIdentifier, position,
                               "The identifier '" + *identifier + "' is used more than once.");
            }

            void reportEnd(const Edge& edge, const EdgeEnd& end, EndProblem problem, EndKind kind) {
                switch (problem) {
                    case EndProblem::Unknown:
                        report(DiagnosticCode::UnknownEdgeEnd, end.position,
                               "There is no element with the identifier '" + end.identifier + "'.");
                        break;
                    case EndProblem::SelfReferential:
                        report(DiagnosticCode::SelfReferentialEdge, end.position,
                               "The edge '" + end.identifier + "' must not be its own end.");
                        break;
                    case EndProblem::WrongKind:
                        report(DiagnosticCode::InvalidEdgeEnd, end.position,
                               "This end of '" + std::string(toKeyword(edge.symbol)) + "' has to be " +
                               std::string(Detail::describe(kind)) + ", '" + end.identifier + "' is not.");
                        break;
                    case EndProblem::None:
                    case EndProblem::Ambiguous:
                        break;
                }
            }

            void checkEdges() {
                for (const Edge& edge : Graph.edges) {
                    const EdgeCheck check = Resolution.check(edge);
                    if (check.valid()) continue;
                    const Detail::EndKinds kinds = Detail::endKinds(edge.symbol);
                    reportEnd(edge, edge.tail, check.tail, kinds.tail);
                    reportEnd(edge, edge.head, check.head, kinds.head);
                    if (check.sameElement)
                        report(DiagnosticCode::SameElementAtBothEnds, edge.head.position,
                               "Both ends of '" + std::string(toKeyword(edge.symbol)) + "' denote the same element.");

                    std::set<size_t>* broken = nullptr;
                    if (edge.symbol == EdgeSymbol::AnnotationLink) broken = &BrokenAnnotationLinks;
                    else if (edge.symbol == EdgeSymbol::NAryDependencyClientLink ||
                             edge.symbol == EdgeSymbol::NAryDependencySupplierLink) broken = &BrokenNaryLinks;
                    if (broken == nullptr) continue;
                    for (const EdgeEnd* end : {&edge.tail, &edge.head})
                        if (const auto node = Resolution.node(end->identifier)) broken->insert(*node);
                }
            }

            void checkOwnership() {
                // The ownership edge that determines the owner of a node, see DiagramGraph::owners().
                std::vector<const Edge*> ownerEdge(Graph.nodes.size(), nullptr);
                for (const Edge& edge : Graph.edges) {
                    if (!isOwnershipEdge(edge.symbol) || !Resolution.check(edge).valid()) continue;
                    const size_t member = *Resolution.node(edge.tail.identifier);
                    if (ownerEdge[member] != nullptr)
                        report(DiagnosticCode::MultipleOwners, edge.position,
                               "'" + edge.tail.identifier + "' already has an owner.");
                    else
                        ownerEdge[member] = &edge;
                }

                const auto owners = Graph.owners();
                enum class State { Open, Active, Done };
                std::vector<State> states(Graph.nodes.size(), State::Open);
                for (size_t start = 0; start < Graph.nodes.size(); ++start) {
                    std::vector<size_t> path;
                    std::optional<size_t> current = start;
                    while (current && states[*current] == State::Open) {
                        states[*current] = State::Active;
                        path.push_back(*current);
                        current = owners[*current];
                    }
                    if (current && states[*current] == State::Active) reportCycle(path, *current, ownerEdge);
                    for (size_t index : path) states[index] = State::Done;
                }
            }

            /// Reports a cycle once, at its first ownership edge (nesting alone cannot be cyclic).
            void reportCycle(const std::vector<size_t>& path, size_t entry, const std::vector<const Edge*>& ownerEdge) {
                const Edge* first = nullptr;
                for (auto member = std::find(path.begin(), path.end(), entry); member != path.end(); ++member) {
                    const Edge* edge = ownerEdge[*member];
                    if (edge != nullptr && (first == nullptr || edge < first)) first = edge;
                }
                const SourcePosition& position = first != nullptr ? first->position : Graph.nodes[entry].position;
                report(DiagnosticCode::OwnershipCycle, position, "The ownership is cyclic.");
            }

            void checkNodes() {
                std::map<size_t, std::set<std::string>> clients;
                std::map<size_t, std::set<std::string>> suppliers;
                std::map<size_t, size_t> annotationLinks;
                for (const Edge& edge : Graph.edges) {
                    if (!Resolution.check(edge).valid()) continue;
                    if (edge.symbol == EdgeSymbol::NAryDependencyClientLink) {
                        clients[*Resolution.node(edge.head.identifier)].insert(normalizeIdentifier(edge.tail.identifier));
                    } else if (edge.symbol == EdgeSymbol::NAryDependencySupplierLink) {
                        suppliers[*Resolution.node(edge.tail.identifier)].insert(normalizeIdentifier(edge.head.identifier));
                    } else if (edge.symbol == EdgeSymbol::AnnotationLink) {
                        ++annotationLinks[*Resolution.node(edge.tail.identifier)];
                    }
                }

                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    const Node& element = Graph.nodes[i];
                    // Links that name a duplicate identifier are not counted; the duplicate is reported already.
                    const bool ambiguous = element.identifier && Resolution.isDuplicate(*element.identifier);
                    if (isDotNode(element.symbol) && !ambiguous && BrokenNaryLinks.count(i) == 0) {
                        const size_t clientCount = clients[i].size();
                        const size_t supplierCount = suppliers[i].size();
                        if (clientCount == 0)
                            report(DiagnosticCode::MissingNaryClient, element.position, "The n-ary dependency has no client link.");
                        if (supplierCount == 0)
                            report(DiagnosticCode::MissingNarySupplier, element.position, "The n-ary dependency has no supplier link.");
                        if (clientCount == 1 && supplierCount == 1)
                            report(DiagnosticCode::NaryTooFewEnds, element.position,
                                   "An n-ary dependency needs two or more clients or two or more suppliers.");
                    }
                    if ((element.symbol == NodeSymbol::DocumentationNode || element.symbol == NodeSymbol::TextualRepresentationNode) &&
                        !ambiguous && (BrokenAnnotationLinks.count(i) == 0 ? annotationLinks[i] != 1 : annotationLinks[i] > 1))
                        report(DiagnosticCode::AnnotationLinkCount, element.position,
                               "A '" + std::string(toKeyword(element.symbol)) + "' needs exactly one annotation link.");
                    if (element.layout) checkLayout(*element.layout);
                }
            }

            void checkLayout(const Layout& layout) {
                if (!std::isfinite(layout.x) || !std::isfinite(layout.y) || !std::isfinite(layout.width) ||
                    !std::isfinite(layout.height))
                    report(DiagnosticCode::InvalidLayoutValue, layout.position, "A layout value is not a finite number.");
                else if (layout.width < 0 || layout.height < 0)
                    report(DiagnosticCode::NegativeLayoutSize, layout.position, "Width and height must not be negative.");
            }
        };
    }

    std::vector<Diagnostic> validate(const DiagramGraph& graph) {
        return Validator(graph).run();
    }
}
