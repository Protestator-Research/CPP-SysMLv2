//
// Translation of a diagram graph into the textual notation.
//
// The phases, each over the whole graph, none of them recursive:
//  1. structure: owners, variations and the nodes whose contents declare nothing,
//  2. relationships: dependencies and imports, repetitions merged,
//  3. annotations: where each annotation is written,
//  4. constructs that have no textual form for what they are or where they are (nodes, entries, edges),
//  5. declarations: the names of every namespace, duplicates,
//  6. members: every reference is resolved to a qualified name and the text of the members is assembled,
//  7. writing (LoweringText.cpp).
// Every check reports on its own; of several reports for one construct the row with the smallest precedence remains.
//
#include <sysmlv2/graphical/DiagramLowering.h>

#include <algorithm>
#include <map>
#include <set>
#include <string_view>
#include <tuple>

#include <sysmlv2/graphical/DiagramValidation.h>
#include <sysmlv2/graphical/GraphicalMapping.h>

#include "EdgeRules.h"
#include "LoweringChecks.h"
#include "LoweringText.h"

namespace SysMLv2::Files::Graphical {

    namespace {
        using Detail::hasExtensionKeyword;
        using Detail::hasPrefix;
        using Detail::Line;
        using Detail::Member;

        using Key = std::pair<size_t, size_t>;

        Key keyOf(const SourcePosition& position) { return {position.line, position.column}; }

        bool before(const SourcePosition& left, const SourcePosition& right) { return keyOf(left) < keyOf(right); }

        /// The words the textual notation needs that are not the fixed text of a mapping row.
        namespace Words {
            constexpr std::string_view Alias_for = "for";
            constexpr std::string_view Import = "import";
            constexpr std::string_view Locale = "locale";
            constexpr std::string_view Private = "private";
            constexpr std::string_view Public = "public";
            constexpr std::string_view Representation = "rep";
        }

        std::string_view textOf(Construct construct) { return mappingOf(construct).text; }

        /// The node whose own declaration receives a qualified name.
        struct Referrer {
            size_t node = 0;
            bool redefinition = false;
        };

        /// A qualified name of an element of the diagram, or why there is none.
        struct Reference {
            std::optional<Construct> problem;
            /// The name as written in the textual notation.
            std::string text;
            /// The normalized segments.
            std::vector<std::string> key;
        };

        /// A specialization of an element, stated by an edge or a relationships compartment entry.
        struct Clause {
            SourcePosition order;
            EdgeSymbol symbol = EdgeSymbol::Definition;
            /// Normalized segments of the target; empty if the target has no name.
            std::vector<std::string> key;
            /// Entries: the target as written. Edges: the qualified name, at the position of the edge end that names it.
            TextPiece target;
            bool verbatim = false;
        };

        /// A dependency or import: a member with a relationship body.
        struct Relationship {
            SourcePosition order;
            /// The list of the namespace it is written in.
            size_t scope = 0;
            Member member;
            /// List of the relationship body.
            size_t body = 0;
            /// Annotation node and position of its first link.
            std::vector<std::pair<size_t, SourcePosition>> annotations;
        };

        /// A target of `about`.
        struct About {
            size_t node = 0;
            /// The annotation link.
            SourcePosition link;
            /// The end of the link that names the target.
            SourcePosition end;
        };

        /// Where an annotation node is written.
        struct AnnotationPlacement {
            enum class Kind { Owner, Element, Relationship, Nowhere } kind = Kind::Owner;
            /// Element: node index. Relationship: index into Lowering::Relationships.
            size_t index = 0;
            /// Comment nodes: what is written in front of the body.
            CommentText text = CommentText::Keyword;
            std::vector<About> about;
        };

        /// A name that a construct declares in a namespace.
        struct Declared {
            /// Position of the construct.
            SourcePosition construct;
            /// Position a diagnostic reports.
            SourcePosition report;
            size_t scope = 0;
            std::vector<std::string> names;
        };

        struct Alias {
            size_t node = 0;
            const QualifiedName* name = nullptr;
            size_t scope = 0;
        };

        class Lowering {
        public:
            Lowering(const DiagramGraph& graph, size_t maximumTextSize)
                    : Graph(graph), Resolution(graph), MaximumTextSize(maximumTextSize) {}

            LoweringResult run() {
                prepare();
                collectRelationships();
                placeAnnotations();
                checkNodes();
                checkEdges();
                declare();
                collectSpecializations();
                buildNodes();
                buildEntries();
                buildAliases();
                buildRelationships();
                buildAnnotations();
                return finish();
            }

        private:
            const DiagramGraph& Graph;
            const Detail::Resolution Resolution;

            /// Effective owner by nesting and ownership edges (not yet the placement of annotations).
            std::vector<std::optional<size_t>> Owners;
            /// The edge that gives the owner, if one does.
            std::vector<const Edge*> OwnerEdge;
            /// The node is inside an inherited node or an imported package node: it is reported there.
            std::vector<bool> Dead;
            std::vector<AnnotationPlacement> Placements;
            std::vector<Relationship> Relationships;
            /// Relationship of a binary dependency or import edge, and of a dot.
            std::map<size_t, size_t> EdgeRelationship;
            std::map<size_t, size_t> DotRelationship;
            std::vector<std::vector<Clause>> Clauses;
            /// The node has a specialization edge or entry, with or without a textual form.
            std::vector<bool> Specialized;
            /// Declared names of the members of each list, and names shadowing members that the diagram only repeats.
            std::vector<std::set<std::string>> Members;
            /// Names that unnamed usage nodes get from a redefinition, by list and name.
            std::map<std::pair<size_t, std::string>, std::set<size_t>> EffectiveNames;
            std::vector<Declared> Declarations;
            /// Tail to head of the first redefinition edge of a node, and of its first reference subsetting edge.
            std::map<size_t, size_t> NamingEdges;
            std::map<size_t, size_t> ReferenceEdges;
            /// The nodes that specialize a node, by an edge or a relationships compartment entry.
            std::vector<std::vector<size_t>> Specializers;
            /// The nodes that have a member of a name, their own or effective one, by name.
            std::map<std::string, std::vector<size_t>> Declaring;
            /// Cache of inheritorsOf().
            std::map<std::string, std::set<size_t>> Inheritors;
            std::vector<Alias> Aliases;
            /// The limit of the text, how long the generated qualified names are so far, and where they exceeded it.
            const size_t MaximumTextSize;
            size_t GeneratedSize = 0;
            std::optional<SourcePosition> TooLarge;
            /// The other name (of name and short name) of the elements of the diagram that have both, by each of the two.
            std::map<std::string, std::set<std::string>> Synonyms;
            std::map<std::pair<size_t, std::string>, size_t> Namespaces;
            Detail::Outline Outline;

            Detail::Reports Reports;

            // ---------------------------------------------------------------------------------------------------- helpers

            void report(const SourcePosition& construct, const MappingRow& row, const SourcePosition& at) {
                Reports.add(construct, row, at);
            }

            void report(const SourcePosition& construct, Construct row) { Reports.add(construct, row); }

            const Node& node(size_t index) const { return Graph.nodes[index]; }

            /// Index of the list of the body of a node; 0 is the root namespace.
            static size_t listOf(std::optional<size_t> index) { return index ? *index + 1 : 0; }

            std::optional<size_t> nodeAt(const EdgeEnd& end) const { return Resolution.node(end.identifier); }

            bool isImported(size_t index) const {
                return mappingOf(node(index).symbol).form == LoweringForm::NamespaceImportOfNode;
            }

            bool isInherited(size_t index) const {
                const auto& name = node(index).nameCompartment;
                return name && name->inheritedMarker;
            }

            /// The node declares no element: it is inherited, imported or inside such a node.
            bool declaresNothing(size_t index) const { return Dead[index] || isImported(index) || isInherited(index); }

            bool isVariation(size_t index) const { return Detail::isVariation(node(index)); }

            bool isEnumerationDefinition(size_t index) const { return node(index).symbol == NodeSymbol::EnumerationDef; }

            /// Effective owner: the placement of an annotation, else the owner.
            std::optional<size_t> ownerOf(size_t index) const {
                if (Placements[index].kind == AnnotationPlacement::Kind::Element) return Placements[index].index;
                return Owners[index];
            }

            size_t scopeOf(size_t index) const { return listOf(ownerOf(index)); }

            const Declaration* declarationOf(size_t index) const {
                const Node& element = node(index);
                if (element.nameCompartment) {
                    const auto& prefix = element.nameCompartment->usagePrefix;
                    // the names of such a declaration belong to the cross feature
                    if (prefix && prefix->unnamedWithCrossFeature) return nullptr;
                    return element.nameCompartment->declaration ? &*element.nameCompartment->declaration : nullptr;
                }
                if (element.identification) return &*element.identification;
                if (element.annotation && element.annotation->identification) return &*element.annotation->identification;
                return nullptr;
            }

            /// The name a reference uses, as written.
            const std::string* nameOf(size_t index) const {
                const Declaration* declaration = declarationOf(index);
                if (declaration == nullptr) return nullptr;
                if (declaration->declaredName) return &declaration->declaredName->text;
                if (declaration->shortName) return &declaration->shortName->text;
                return nullptr;
            }

            static std::vector<std::string> namesOf(const Declaration* declaration) {
                std::vector<std::string> names;
                if (declaration != nullptr) {
                    if (declaration->declaredName) names.push_back(normalizeIdentifier(declaration->declaredName->text));
                    if (declaration->shortName) names.push_back(normalizeIdentifier(declaration->shortName->text));
                }
                return names;
            }

            static std::vector<std::string> namesOf(const DeclaredNames& declared) {
                std::vector<std::string> names;
                if (declared.declaredName) names.push_back(declared.declaredName->normalized);
                if (declared.shortName) names.push_back(declared.shortName->normalized);
                return names;
            }

            static std::vector<std::string> namesOf(const std::optional<RelName>& label) {
                std::vector<std::string> names;
                if (label && label->kind == RelNameKind::Identification) {
                    if (label->name) names.push_back(normalizeIdentifier(label->name->text));
                    if (label->shortName) names.push_back(normalizeIdentifier(label->shortName->text));
                }
                return names;
            }

            /// The qualified name of a node, used in the namespace with the list @p from.
            Reference referenceTo(size_t target, size_t from, std::optional<Referrer> referrer = std::nullopt) {
                Reference reference;
                if (TooLarge) return reference;
                std::vector<const std::string*> segments;
                std::optional<size_t> current = target;
                // ends: ownership is acyclic, and an annotation is never written in the body of another annotation
                while (current) {
                    const std::string* name = nameOf(*current);
                    if (name == nullptr) {
                        reference.problem = *current == target ? Construct::UnnamedEdgeEnd : Construct::UnnamedNamespaceReference;
                        return reference;
                    }
                    segments.push_back(name);
                    if (Placements[*current].kind == AnnotationPlacement::Kind::Relationship) {
                        reference.problem = Construct::ReferenceToRelationshipAnnotation;
                        return reference;
                    }
                    current = ownerOf(*current);
                }
                for (auto segment = segments.rbegin(); segment != segments.rend(); ++segment) {
                    if (!reference.text.empty()) reference.text += textOf(Construct::QualifiedEndName);
                    reference.text += **segment;
                    reference.key.push_back(normalizeIdentifier(**segment));
                }
                // only the root namespace may hold the element the first segment names
                for (size_t scope = from; scope != 0; scope = scopeOf(scope - 1)) {
                    if (isShadowing(scope, reference.key.front(), referrer)) {
                        reference.problem = Construct::ShadowedQualifiedName;
                        break;
                    }
                }
                return reference;
            }

            /**
             * A member of the namespace with the list @p list has the name, declared there or inherited. The name that the
             * referrer gets from its own redefinition does not shadow what it redefines; for its other specializations the
             * same name of a sibling does.
             */
            bool isShadowing(size_t list, const std::string& name, const std::optional<Referrer>& referrer) {
                if (Members[list].count(name) > 0) return true;
                const auto found = EffectiveNames.find({list, name});
                if (found != EffectiveNames.end()) {
                    const bool own = referrer && found->second.count(referrer->node) > 0 &&
                                     (referrer->redefinition || found->second.size() == 1);
                    if (!own) return true;
                }
                return list != 0 && inheritorsOf(name).count(list - 1) > 0;
            }

            /// The nodes that inherit a member of the name from a node drawn in the diagram.
            const std::set<size_t>& inheritorsOf(const std::string& name) {
                const auto [entry, inserted] = Inheritors.try_emplace(name);
                std::set<size_t>& inheritors = entry->second;
                const auto declaring = Declaring.find(name);
                if (!inserted || declaring == Declaring.end()) return inheritors;
                // each node is visited once, so that cycles of specializations end
                std::vector<size_t> open = declaring->second;
                while (!open.empty()) {
                    const size_t general = open.back();
                    open.pop_back();
                    for (const size_t specializer : Specializers[general])
                        if (inheritors.insert(specializer).second) open.push_back(specializer);
                }
                return inheritors;
            }

            /// Counts a generated name that becomes part of the text, so that the lowering stops before it holds names of more than the
            /// limit. A repeated relationship is not counted: its name is dropped.
            void keep(const std::string& name, const SourcePosition& construct) {
                GeneratedSize += name.size();
                if (GeneratedSize > MaximumTextSize && !TooLarge) TooLarge = construct;
            }

            /// referenceTo(), reporting a problem at the construct that refers.
            Reference refer(size_t target, size_t from, const SourcePosition& construct,
                            std::optional<Referrer> referrer = std::nullopt) {
                Reference reference = referenceTo(target, from, referrer);
                if (reference.problem) report(construct, *reference.problem);
                return reference;
            }

            // ---------------------------------------------------------------------------------------------- 1 structure

            void prepare() {
                const size_t count = Graph.nodes.size();
                Owners = Graph.owners();
                OwnerEdge.assign(count, nullptr);
                for (const Edge& edge : Graph.edges) {
                    if (!isOwnershipEdge(edge.symbol)) continue;
                    const size_t member = *nodeAt(edge.tail);
                    if (OwnerEdge[member] == nullptr) OwnerEdge[member] = &edge;
                }

                Dead.assign(count, false);
                std::vector<bool> known(count, false);
                std::vector<size_t> path;
                for (size_t start = 0; start < count; ++start) {
                    path.clear();
                    std::optional<size_t> current = start;
                    for (; current && !known[*current]; current = Owners[*current]) path.push_back(*current);
                    bool dead = current && (Dead[*current] || isImported(*current) || isInherited(*current));
                    for (auto member = path.rbegin(); member != path.rend(); ++member) {
                        Dead[*member] = dead;
                        known[*member] = true;
                        dead = dead || isImported(*member) || isInherited(*member);
                    }
                }

                Placements.resize(count);
                Clauses.resize(count);
                Specialized.assign(count, false);
                Members.resize(count + 1);
                Outline.lists.resize(count + 1);
            }

            // ------------------------------------------------------------------------------------------ 2 relationships

            struct ImportStatement {
                SourcePosition order;
                size_t scope;
                std::string visibility;
                /// The written visibility, if there is one.
                const TextPiece* writtenVisibility;
                std::string_view suffix;
                /// Edges: the imported node. Imported package nodes: the node itself.
                size_t node;
                std::optional<size_t> edge;
            };

            size_t addRelationship(const SourcePosition& order, size_t scope) {
                Relationship relationship;
                relationship.order = order;
                relationship.scope = scope;
                relationship.member.order = order;
                relationship.member.terminated = true;
                Relationships.push_back(std::move(relationship));
                return Relationships.size() - 1;
            }

            /// Creates the dependencies and imports in the graph's order; repetitions are mapped to the first occurrence.
            void collectRelationships() {
                std::map<std::tuple<size_t, size_t, std::vector<std::string>, size_t>, size_t> dependencies;
                for (size_t i = 0; i < Graph.edges.size(); ++i) {
                    const Edge& edge = Graph.edges[i];
                    if (mappingOf(edge.symbol).form != LoweringForm::Dependency) continue;
                    const size_t tail = *nodeAt(edge.tail);
                    const size_t head = *nodeAt(edge.head);
                    if (declaresNothing(tail) || declaresNothing(head)) continue;
                    if (edge.parent && declaresNothing(*edge.parent)) continue;
                    const size_t scope = listOf(edge.parent);
                    std::vector<std::string> label = namesOf(edge.label);
                    if (edge.label)
                        for (const Name& segment : edge.label->segments) label.push_back(segment.normalized);
                    const auto [entry, inserted] = dependencies.emplace(std::make_tuple(tail, head, label, scope), 0);
                    if (inserted) entry->second = addRelationship(edge.position, scope);
                    EdgeRelationship[i] = entry->second;
                }

                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    if (!isDotNode(node(i).symbol)) continue;
                    if (node(i).parent && declaresNothing(*node(i).parent)) continue;
                    DotRelationship[i] = addRelationship(node(i).position, listOf(node(i).parent));
                }

                collectImports();
            }

            void collectImports() {
                std::vector<ImportStatement> statements;
                for (size_t i = 0; i < Graph.edges.size(); ++i) {
                    const Edge& edge = Graph.edges[i];
                    const MappingRow& row = mappingOf(edge.symbol);
                    if (row.form != LoweringForm::Import) continue;
                    const size_t tail = *nodeAt(edge.tail);
                    const size_t head = *nodeAt(edge.head);
                    if (declaresNothing(tail) || declaresNothing(head)) continue;
                    ImportStatement statement{edge.position, listOf(tail), std::string(Words::Private), nullptr, row.text,
                                              head, i};
                    if (edge.visibility) {
                        statement.visibility = edge.visibility->text;
                        statement.writtenVisibility = &*edge.visibility;
                    }
                    statements.push_back(statement);
                }
                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    if (!isImported(i) || Dead[i] || nameOfImport(i) == nullptr) continue;
                    const size_t scope = scopeOfImport(i);
                    statements.push_back({node(i).position, scope,
                                          std::string(scope == 0 ? Words::Private : Words::Public), nullptr,
                                          mappingOf(node(i).symbol).text, i, std::nullopt});
                }
                std::sort(statements.begin(), statements.end(),
                          [](const ImportStatement& left, const ImportStatement& right) {
                              return before(left.order, right.order);
                          });

                using ImportKey = std::tuple<size_t, std::string_view, std::string, std::vector<std::string>>;
                std::map<ImportKey, size_t> imports;
                for (const ImportStatement& statement : statements) {
                    // Namespace nodes have their names and owners already.
                    std::optional<Reference> target;
                    std::vector<std::string> key;
                    if (statement.edge) {
                        target = referenceTo(statement.node, 0);
                        if (!target->problem) key = target->key;
                        // without a name the import cannot repeat another one
                        else key = {std::string(), std::to_string(statement.node)};
                    } else {
                        key = {normalizeIdentifier(nameOfImport(statement.node)->text)};
                    }
                    const auto [entry, inserted] = imports.emplace(
                            ImportKey{statement.scope, statement.suffix, statement.visibility, key}, 0);
                    if (inserted) {
                        entry->second = addRelationship(statement.order, statement.scope);
                        buildImport(Relationships[entry->second], statement);
                    }
                    if (statement.edge) EdgeRelationship[*statement.edge] = entry->second;
                }
            }

            const TextPiece* nameOfImport(size_t index) const {
                const auto& identification = node(index).identification;
                if (!identification || !identification->declaredName) return nullptr;
                return &*identification->declaredName;
            }

            /// The list an imported package node is written in (it never is an annotation).
            size_t scopeOfImport(size_t index) const { return listOf(Owners[index]); }

            void buildImport(Relationship& relationship, const ImportStatement& statement) {
                Line& line = relationship.member.head;
                if (statement.writtenVisibility != nullptr) line.copy(*statement.writtenVisibility);
                else line.word(statement.visibility, statement.order);
                line.word(Words::Import, statement.order);
                // For edges buildImportTargets() adds the name: the shadowing check needs the members of all namespaces.
                if (!statement.edge) line.copy(*nameOfImport(statement.node)).glue(statement.suffix, statement.order);
            }

            // -------------------------------------------------------------------------------------------- 3 annotations

            void placeAnnotations() {
                const auto identifiers = Graph.identifierIndex();
                struct Target {
                    bool relationship;
                    size_t index;
                    SourcePosition link;
                    SourcePosition end;
                };
                std::vector<std::vector<Target>> targets(Graph.nodes.size());
                for (size_t i = 0; i < Graph.edges.size(); ++i) {
                    const Edge& edge = Graph.edges[i];
                    if (mappingOf(edge.symbol).form != LoweringForm::AnnotationLink) continue;
                    if (edge.label) report(edge.position, Construct::AnnotationLinkLabel);
                    const size_t annotation = *nodeAt(edge.tail);
                    const ElementRef head = identifiers.find(normalizeIdentifier(edge.head.identifier))->second;
                    if (head.type == ElementType::Edge) {
                        const auto relationship = EdgeRelationship.find(head.index);
                        if (relationship != EdgeRelationship.end())
                            targets[annotation].push_back({true, relationship->second, edge.position, edge.head.position});
                        else if (!isWrittenAsRelationship(Graph.edges[head.index].symbol))
                            report(edge.position, Construct::AnnotationOnOtherEdge);
                    } else if (isDotNode(node(head.index).symbol)) {
                        const auto relationship = DotRelationship.find(head.index);
                        if (relationship != DotRelationship.end())
                            targets[annotation].push_back({true, relationship->second, edge.position, edge.head.position});
                    } else if (!declaresNothing(head.index)) {
                        targets[annotation].push_back({false, head.index, edge.position, edge.head.position});
                    }
                }

                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    if (!node(i).annotation || Dead[i]) continue;
                    placeAnnotation(i, targets[i]);
                }

                for (size_t r = 0; r < Relationships.size(); ++r) {
                    auto& annotations = Relationships[r].annotations;
                    std::sort(annotations.begin(), annotations.end(), [](const auto& left, const auto& right) {
                        return before(left.second, right.second);
                    });
                    for (size_t i = 1; i < annotations.size(); ++i)
                        report(annotations[i].second, Construct::SeveralAnnotationsOnRelationship);
                }
            }

            static bool isWrittenAsRelationship(EdgeSymbol symbol) {
                const LoweringForm form = mappingOf(symbol).form;
                return form == LoweringForm::Dependency || form == LoweringForm::Import;
            }

            static bool isIdentified(const Annotation& annotation) {
                const auto& identification = annotation.identification;
                return identification && (identification->declaredName || identification->shortName);
            }

            template<typename Target>
            void placeAnnotation(size_t index, const std::vector<Target>& links) {
                const Annotation& annotation = *node(index).annotation;
                // two links to one element count once; the first link stands for the element
                std::vector<Target> distinct;
                std::set<std::pair<bool, size_t>> seen;
                for (const Target& target : links)
                    if (seen.emplace(target.relationship, target.index).second) distinct.push_back(target);
                const bool onRelationship = std::any_of(distinct.begin(), distinct.end(),
                                                        [](const Target& target) { return target.relationship; });

                AnnotationPlacement& placement = Placements[index];
                const MappingRow& row = mappingOf(annotation.kind);
                if (row.form != LoweringForm::Comment) {
                    // documentation and textual representation are written where the annotated element is
                    if (distinct.empty()) {
                        placement.kind = AnnotationPlacement::Kind::Nowhere;
                        return;
                    }
                    placeAt(index, distinct.front());
                    return;
                }

                const LinkCount count = distinct.empty() ? LinkCount::None
                                                         : distinct.size() == 1 ? LinkCount::One : LinkCount::Several;
                const CommentRule& rule = commentRule(isIdentified(annotation), count, onRelationship);
                placement.text = rule.text;
                if (rule.unsupported) {
                    report(node(index).position, *rule.unsupported);
                    placement.kind = AnnotationPlacement::Kind::Nowhere;
                } else if (rule.placement == Graphical::Placement::OwnerBody) {
                    if (rule.text == CommentText::KeywordAbout)
                        for (const Target& target : distinct) placement.about.push_back({target.index, target.link, target.end});
                } else {
                    placeAt(index, distinct.front());
                }
            }

            template<typename Target>
            void placeAt(size_t index, const Target& target) {
                AnnotationPlacement& placement = Placements[index];
                if (target.relationship) {
                    placement.kind = AnnotationPlacement::Kind::Relationship;
                    Relationships[target.index].annotations.emplace_back(index, target.link);
                } else if (node(target.index).annotation) {
                    report(target.link, Construct::AnnotationOnAnnotation);
                    placement.kind = AnnotationPlacement::Kind::Nowhere;
                } else {
                    placement.kind = AnnotationPlacement::Kind::Element;
                }
                placement.index = target.index;
            }

            // ------------------------------------------------------------------------- 4 constructs without textual form

            void checkNodes() {
                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    if (Dead[i]) continue;
                    const Node& element = node(i);
                    if (isImported(i)) {
                        checkImportedPackage(i);
                        continue;
                    }
                    if (isInherited(i)) {
                        if (!element.compartments.empty() || !element.children.empty() ||
                            !element.nameCompartment->aliases.empty())
                            report(element.position, Construct::InheritedNodeContents);
                        continue;
                    }
                    checkTypeNode(i);
                    checkOwnership(i);
                }
            }

            void checkImportedPackage(size_t index) {
                const Node& element = node(index);
                if (element.parent && isEnumerationDefinition(*element.parent))
                    report(element.position, Construct::EnumDefOtherMember);
                if (nameOfImport(index) == nullptr) report(element.position, Construct::ImportedPackageUnnamed);
                if (!element.compartments.empty() || !element.children.empty())
                    report(element.position, Construct::ImportedPackageContents);
            }

            void checkTypeNode(size_t index) {
                const Node& element = node(index);
                if (!element.nameCompartment) return;
                const NameCompartment& name = *element.nameCompartment;
                if (isEnumerationDefinition(index) && name.definitionPrefix && name.definitionPrefix->abstractOrVariation)
                    report(element.position, Construct::EnumDefAbstractOrVariation);
                if (name.usagePrefix) {
                    if (name.usagePrefix->unnamedWithCrossFeature) report(element.position, Construct::EndCrossFeatureUnnamed);
                    if (mappingOf(element.symbol).form == LoweringForm::ReferenceUsage && name.usagePrefix->end &&
                        !name.usagePrefix->ref)
                        report(element.position, Construct::RefOrDerivedOnEnd);
                }
            }

            /// What the owner of a node does not allow.
            void checkOwnership(size_t index) {
                const Node& element = node(index);
                if (isDotNode(element.symbol)) {
                    if (element.parent && !declaresNothing(*element.parent) && isEnumerationDefinition(*element.parent))
                        report(element.position, Construct::EnumDefOtherMember);
                    return;
                }
                if (Placements[index].kind != AnnotationPlacement::Kind::Owner) {
                    checkAnnotationOwner(index);
                    return;
                }
                const Edge* edge = OwnerEdge[index];
                const std::optional<size_t> owner = Owners[index];
                if (!owner) return;
                const bool featureMembership = edge != nullptr && edge->symbol != EdgeSymbol::OwnedMembership;
                const SourcePosition& at = edge != nullptr ? edge->position : element.position;
                if (isEnumerationDefinition(*owner)) {
                    const bool value = element.symbol == NodeSymbol::Enumeration;
                    if (featureMembership || (!value && !element.annotation)) report(at, Construct::EnumDefOtherMember);
                    if (value) checkEnumerationValue(index);
                }
                // A usage node in a variation is a variant, except through a feature membership, which is reported.
                if (isVariation(*owner) && !featureMembership && isUsageNode(element.symbol)) {
                    if (element.symbol == NodeSymbol::Enumeration) report(element.position, Construct::VariantEnum);
                    if (element.symbol == NodeSymbol::ExtendedUsage)
                        report(element.position, Construct::VariantExtensionKeyword);
                }
            }

            void checkEnumerationValue(size_t index) {
                const Node& element = node(index);
                if (!element.nameCompartment || !element.nameCompartment->usagePrefix) return;
                if (hasPrefix(*element.nameCompartment->usagePrefix))
                    report(element.position, Construct::EnumValuePrefix);
            }

            /// An ownership edge of an annotation must agree with where the annotation is written.
            void checkAnnotationOwner(size_t index) {
                const Edge* edge = OwnerEdge[index];
                if (edge == nullptr) return;
                const AnnotationPlacement& placement = Placements[index];
                const bool elsewhere = placement.kind == AnnotationPlacement::Kind::Relationship ||
                                       (placement.kind == AnnotationPlacement::Kind::Element && Owners[index] != placement.index);
                if (elsewhere) report(edge->position, Construct::AnnotationOwnedElsewhere);
            }

            void checkEdges() {
                for (const Edge& edge : Graph.edges) {
                    bool usable = true;
                    for (const EdgeEnd* end : {&edge.tail, &edge.head}) {
                        const auto index = nodeAt(*end);
                        if (!index) continue;
                        if (isImported(*index) && !Dead[*index]) report(edge.position, Construct::EdgeAtImportedPackage);
                        if (isInherited(*index) && !Dead[*index]) report(edge.position, Construct::EdgeAtInheritedNode);
                        if (declaresNothing(*index)) usable = false;
                    }
                    const MappingRow& row = mappingOf(edge.symbol);
                    if (row.status == SupportStatus::UnsupportedInStage1) report(edge.position, row, edge.position);
                    if (!usable) continue;
                    switch (row.form) {
                        case LoweringForm::Nesting:
                        case LoweringForm::ReferenceNesting:
                            checkMembership(edge);
                            break;
                        case LoweringForm::Dependency:
                            checkDependency(edge);
                            break;
                        case LoweringForm::Import:
                            if (isEnumerationDefinition(*nodeAt(edge.tail)))
                                report(edge.position, Construct::EnumDefOtherMember);
                            break;
                        default:
                            break;
                    }
                }
                for (const auto& [dot, relationship] : DotRelationship) {
                    const auto& label = node(dot).label;
                    if (label && label->kind == RelNameKind::QualifiedName)
                        report(node(dot).position, Construct::DependencyQualifiedName);
                }
            }

            void checkDependency(const Edge& edge) {
                if (edge.label && edge.label->kind == RelNameKind::QualifiedName)
                    report(edge.position, Construct::DependencyQualifiedName);
                if (edge.parent && !declaresNothing(*edge.parent) && isEnumerationDefinition(*edge.parent))
                    report(edge.position, Construct::EnumDefOtherMember);
            }

            void checkMembership(const Edge& edge) {
                if (edge.symbol == EdgeSymbol::OwnedMembership) return;
                const size_t member = *nodeAt(edge.tail);
                const size_t owner = *nodeAt(edge.head);
                if (isVariation(owner)) report(edge.position, Construct::FeatureMembershipIntoVariation);
                const Node& element = node(member);
                if (!element.nameCompartment || !element.nameCompartment->usagePrefix) return;
                const UsagePrefix& prefix = *element.nameCompartment->usagePrefix;
                const bool referenceNode = mappingOf(element.symbol).form == LoweringForm::ReferenceUsage;
                if (mappingOf(edge.symbol).form == LoweringForm::ReferenceNesting) {
                    if (prefix.end && !prefix.ref && !referenceNode) report(edge.position, Construct::RefOrDerivedOnEnd);
                } else if (referenceNode || element.symbol == NodeSymbol::Attribute ||
                           element.symbol == NodeSymbol::Enumeration || prefix.ref || prefix.direction || prefix.end) {
                    report(edge.position, Construct::CompositeMembershipOnReferentialUsage);
                }
            }

            // ------------------------------------------------------------------------------------------- 5 declarations

            void addDeclaration(const SourcePosition& construct, const SourcePosition& at, size_t scope,
                                std::vector<std::string> names) {
                if (names.empty()) return;
                Members[scope].insert(names.begin(), names.end());
                Declarations.push_back({construct, at, scope, std::move(names)});
            }

            /// Entries that are lowered: not inherited, in a node that declares something.
            template<typename Function>
            void forEachEntry(Function&& function) {
                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    if (declaresNothing(i)) continue;
                    for (const Compartment& compartment : node(i).compartments)
                        for (const CompartmentEntry& entry : compartment.entries)
                            if (entry.prefix != EntryPrefix::Inherited) function(i, compartment, entry);
                }
            }

            static bool isVariantCompartment(const Compartment& compartment) {
                return mappingOf(compartment.kind).form == LoweringForm::VariantElement;
            }

            void declare() {
                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    if (declaresNothing(i) || Placements[i].kind == AnnotationPlacement::Kind::Relationship ||
                        Placements[i].kind == AnnotationPlacement::Kind::Nowhere) continue;
                    const Node& element = node(i);
                    if (isDotNode(element.symbol)) continue;
                    addDeclaration(element.position, element.position, scopeOf(i), namesOf(declarationOf(i)));
                    if (!element.annotation) {
                        for (const std::string& name : namesOf(declarationOf(i))) {
                            Namespaces.emplace(std::make_pair(scopeOf(i), name), i);
                        }
                    }
                }
                for (const auto& [edge, relationship] : firstDependencyEdges()) {
                    const Edge& dependency = Graph.edges[edge];
                    addDeclaration(dependency.position, dependency.position, Relationships[relationship].scope,
                                   namesOf(dependency.label));
                }
                for (const auto& [dot, relationship] : DotRelationship)
                    addDeclaration(node(dot).position, node(dot).position, Relationships[relationship].scope,
                                   namesOf(node(dot).label));
                forEachEntry([this](size_t i, const Compartment& compartment, const CompartmentEntry& entry) {
                    // a bare variant is a reference to an existing element
                    if (isVariantCompartment(compartment) && entry.element && entry.element->isBareName) return;
                    addDeclaration(entry.position, entry.position, listOf(i), namesOf(entry.names));
                });
                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    if (declaresNothing(i)) continue;
                    for (const Compartment& compartment : node(i).compartments) {
                        if (compartment.documentation && compartment.documentation->identification)
                            addDeclaration(compartment.position, compartment.position, listOf(i),
                                           namesOf(&*compartment.documentation->identification));
                    }
                }
                declareAliases();
                reportDuplicates();
                declareShadowingNames();
            }

            /**
             * The names an unnamed usage node gets from its first redefinition: the one written in its declaration, else the
             * one of an edge. A reference subsetting gives none.
             */
            std::vector<std::string> impliedNames(size_t index) const {
                const Declaration* declaration = declarationOf(index);
                if (declaration != nullptr && declaration->effectiveName)
                    return withSynonyms({declaration->effectiveName->normalized});
                const auto edge = NamingEdges.find(index);
                // an unnamed head is reported at the edge, so there is no chain to follow
                return edge == NamingEdges.end() ? std::vector<std::string>() : withSynonyms(namesOf(declarationOf(edge->second)));
            }

            /**
             * The names and, for each, the other name of an element of the diagram that is known by it: the textual resolver knows a
             * usage that is named by what it redefines or references under the name and under the short name of that element.
             */
            std::vector<std::string> withSynonyms(std::vector<std::string> names) const {
                const size_t given = names.size();
                for (size_t i = 0; i < given; ++i) {
                    const auto found = Synonyms.find(names[i]);
                    if (found == Synonyms.end()) continue;
                    for (const std::string& other : found->second)
                        if (std::find(names.begin(), names.end(), other) == names.end()) names.push_back(other);
                }
                return names;
            }

            void addSynonyms(const std::vector<std::string>& names) {
                if (names.size() != 2 || names[0] == names[1]) return;
                Synonyms[names[0]].insert(names[1]);
                Synonyms[names[1]].insert(names[0]);
            }

            void collectSynonyms() {
                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    addSynonyms(namesOf(declarationOf(i)));
                    for (const Compartment& compartment : node(i).compartments)
                        for (const CompartmentEntry& entry : compartment.entries) addSynonyms(namesOf(entry.names));
                }
            }

            /**
             * The names of an unnamed usage node of a variation that references a feature, in its declaration or else by a reference
             * subsetting edge: it is named by what it references, not by what it redefines. Empty otherwise.
             */
            std::vector<std::string> variantReferenceNames(size_t index) const {
                if (!Owners[index] || !isVariation(*Owners[index])) return {};
                const Declaration* declaration = declarationOf(index);
                if (declaration != nullptr && declaration->referencedName)
                    return withSynonyms({declaration->referencedName->normalized});
                const auto edge = ReferenceEdges.find(index);
                if (edge == ReferenceEdges.end()) return {};
                std::vector<std::string> names = namesOf(declarationOf(edge->second));
                if (names.empty()) return impliedNames(edge->second);
                return withSynonyms(std::move(names));
            }

            /**
             * Members that shadow a name without declaring it: what the diagram marks as inherited, names that follow from a
             * redefinition, and what a namespace inherits from a node of the diagram. They are no duplicates of anything.
             */
            void declareShadowingNames() {
                for (const Edge& edge : Graph.edges) {
                    if (edge.symbol == EdgeSymbol::Redefinition) NamingEdges.emplace(*nodeAt(edge.tail), *nodeAt(edge.head));
                    if (edge.symbol == EdgeSymbol::ReferenceSubsetting) ReferenceEdges.emplace(*nodeAt(edge.tail), *nodeAt(edge.head));
                }
                collectSynonyms();
                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    if (Dead[i] || isImported(i)) continue;
                    if (isInherited(i)) {
                        declareInherited(i);
                        continue;
                    }
                    if (isUsageNode(node(i).symbol) && nameOf(i) == nullptr) {
                        std::vector<std::string> names = variantReferenceNames(i);
                        if (names.empty()) names = impliedNames(i);
                        for (const std::string& name : names) EffectiveNames[{scopeOf(i), name}].insert(i);
                    }
                    declareEntryNames(i);
                }
                collectInheritance();
            }

            void declareInherited(size_t index) {
                std::vector<std::string> names = namesOf(declarationOf(index));
                if (names.empty()) names = impliedNames(index);
                Members[scopeOf(index)].insert(names.begin(), names.end());
            }

            void collectInheritance() {
                Specializers.resize(Graph.nodes.size());
                for (const Edge& edge : Graph.edges) {
                    if (mappingOf(edge.symbol).form != LoweringForm::SpecializationClause) continue;
                    const size_t tail = *nodeAt(edge.tail);
                    const size_t head = *nodeAt(edge.head);
                    if (!declaresNothing(tail) && !declaresNothing(head)) Specializers[head].push_back(tail);
                }
                forEachEntry([this](size_t i, const Compartment&, const CompartmentEntry& entry) {
                    if (!entry.relationshipTarget || !entry.relationship) return;
                    if (mappingOf(*entry.relationship).status != SupportStatus::Supported) return;
                    if (const auto general = declaredNode(*entry.relationshipTarget, scopeOf(i)))
                        Specializers[*general].push_back(i);
                });

                for (size_t list = 1; list < Members.size(); ++list)
                    for (const std::string& name : Members[list]) Declaring[name].push_back(list - 1);
                for (const auto& [key, nodes] : EffectiveNames)
                    if (key.first != 0) Declaring[key.second].push_back(key.first - 1);
            }

            /// The node a written qualified name denotes, looked up from the namespace with the list @p from outwards.
            std::optional<size_t> declaredNode(const QualifiedName& name, size_t from) const {
                for (size_t scope = from;; scope = scopeOf(scope - 1)) {
                    auto found = Namespaces.find({scope, name.segments.front().normalized});
                    for (size_t s = 1; found != Namespaces.end() && s < name.segments.size(); ++s)
                        found = Namespaces.find({found->second + 1, name.segments[s].normalized});
                    if (found != Namespaces.end()) return found->second;
                    if (scope == 0) return std::nullopt;
                }
            }

            void declareEntryNames(size_t index) {
                for (const Compartment& compartment : node(index).compartments)
                    for (const CompartmentEntry& entry : compartment.entries) {
                        std::set<std::string>& members = Members[listOf(index)];
                        if (entry.effectiveName) {
                            const std::vector<std::string> names = withSynonyms({entry.effectiveName->normalized});
                            members.insert(names.begin(), names.end());
                        }
                        // `variant x;` is a usage that is named x by its reference
                        if (compartment.kind == CompartmentKind::Variants && entry.element && entry.element->isBareName) {
                            const std::vector<std::string> names = withSynonyms(namesOf(entry.names));
                            members.insert(names.begin(), names.end());
                        }
                        // so are a `perform`, `exhibit` or `include` usage and a variant without a name of its own
                        if (entry.referencedName && entry.element &&
                            (entry.element->isPerformed || isVariantCompartment(compartment))) {
                            const std::vector<std::string> names = withSynonyms({entry.referencedName->normalized});
                            members.insert(names.begin(), names.end());
                        }
                        if (entry.prefix != EntryPrefix::Inherited) continue;
                        const std::vector<std::string> names = namesOf(entry.names);
                        members.insert(names.begin(), names.end());
                    }
            }

            /// The first edge of every binary dependency.
            std::vector<std::pair<size_t, size_t>> firstDependencyEdges() const {
                std::vector<std::pair<size_t, size_t>> result;
                std::set<size_t> seen;
                for (const auto& [edge, relationship] : EdgeRelationship)
                    if (mappingOf(Graph.edges[edge].symbol).form == LoweringForm::Dependency &&
                        seen.insert(relationship).second)
                        result.emplace_back(edge, relationship);
                return result;
            }

            void declareAliases() {
                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    if (declaresNothing(i) || !node(i).nameCompartment) continue;
                    for (const QualifiedName& name : node(i).nameCompartment->aliases) declareAlias(i, name);
                }
            }

            void declareAlias(size_t index, const QualifiedName& name) {
                const SourcePosition& at = node(index).position;
                if (nameOf(index) == nullptr) report(name.position, mappingOf(Construct::AliasOfUnnamed), at);
                std::optional<size_t> scope;
                if (name.segments.size() == 1) {
                    scope = scopeOf(index);
                    if (*scope == 0) {
                        report(name.position, mappingOf(Construct::RootAlias), at);
                        return;
                    }
                } else {
                    size_t current = 0;
                    for (size_t s = 0; s + 1 < name.segments.size(); ++s) {
                        const auto found = Namespaces.find({current, name.segments[s].normalized});
                        if (found == Namespaces.end()) {
                            report(name.position, mappingOf(Construct::AliasUnknownNamespace), at);
                            return;
                        }
                        current = found->second + 1;
                    }
                    scope = current;
                }
                if (isEnumerationDefinition(*scope - 1))
                    report(name.position, mappingOf(Construct::EnumDefOtherMember), at);
                Aliases.push_back({index, &name, *scope});
                addDeclaration(name.position, at, *scope, {name.segments.back().normalized});
            }

            void reportDuplicates() {
                std::stable_sort(Declarations.begin(), Declarations.end(), [](const Declared& left, const Declared& right) {
                    return before(left.construct, right.construct);
                });
                std::set<std::pair<size_t, std::string>> seen;
                for (const Declared& declared : Declarations) {
                    bool duplicate = false;
                    for (const std::string& name : declared.names)
                        duplicate = duplicate || seen.count({declared.scope, name}) > 0;
                    if (duplicate)
                        report(declared.construct, mappingOf(Construct::DuplicateDeclaration), declared.report);
                    for (const std::string& name : declared.names) seen.emplace(declared.scope, name);
                }
            }

            // ------------------------------------------------------------------------------------------------ 6 members

            /// Packages, definitions and usages; dots and annotations are built with their relationships and links.
            void buildNodes() {
                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    if (declaresNothing(i)) continue;
                    const Node& element = node(i);
                    const MappingRow& row = mappingOf(element.symbol);
                    Member member;
                    member.order = element.position;
                    member.terminated = true;
                    member.body = i + 1;
                    switch (row.form) {
                        case LoweringForm::PackageDeclaration:
                            member.head.word(row.text, element.position);
                            if (element.identification) member.head.copy(element.identification->text);
                            break;
                        case LoweringForm::Definition:
                        case LoweringForm::Usage:
                        case LoweringForm::ReferenceUsage:
                            buildTypeHead(member.head, i);
                            break;
                        default:
                            continue;
                    }
                    Outline.add(scopeOf(i), std::move(member));
                }
            }

            void collectSpecializations() {
                collectEntrySpecializations();
                // the first statement of every specialization, by element, kind and target
                std::map<std::tuple<size_t, EdgeSymbol, std::vector<std::string>>, SourcePosition> stated;
                for (size_t i = 0; i < Clauses.size(); ++i)
                    for (const Clause& clause : Clauses[i]) {
                        const auto [entry, inserted] = stated.try_emplace({i, clause.symbol, clause.key}, clause.order);
                        if (!inserted && before(clause.order, entry->second)) entry->second = clause.order;
                    }
                for (const Edge& edge : Graph.edges) {
                    if (mappingOf(edge.symbol).form != LoweringForm::SpecializationClause) continue;
                    const size_t tail = *nodeAt(edge.tail);
                    const size_t head = *nodeAt(edge.head);
                    if (declaresNothing(tail) || declaresNothing(head)) continue;
                    Specialized[tail] = true;
                    // the body of the element itself is not around the point of use
                    const Reference reference = refer(head, scopeOf(tail), edge.position,
                                                      Referrer{tail, edge.symbol == EdgeSymbol::Redefinition});
                    // a repetition is not written (appendClauses()), so its name is not kept
                    if (!reference.key.empty()) {
                        const auto [entry, inserted] = stated.try_emplace({tail, edge.symbol, reference.key}, edge.position);
                        if (!inserted && before(entry->second, edge.position)) continue;
                    }
                    keep(reference.text, edge.position);
                    Clauses[tail].push_back({edge.position, edge.symbol, reference.key,
                                             TextPiece{reference.text, edge.head.position}, false});
                }
            }

            void collectEntrySpecializations() {
                forEachEntry([this](size_t i, const Compartment& compartment, const CompartmentEntry& entry) {
                    if (mappingOf(compartment.kind).form != LoweringForm::SpecializationClause || !entry.relationship) return;
                    Specialized[i] = true;
                    if (entry.prefix == EntryPrefix::Derived) report(entry.position, Construct::DerivedNotPossible);
                    const MappingRow& row = mappingOf(*entry.relationship);
                    if (row.status == SupportStatus::UnsupportedInStage1) {
                        report(entry.position, row, entry.position);
                        return;
                    }
                    const bool fits = (row.appliesTo == DeclarationKinds::Definitions && isDefinitionNode(node(i).symbol)) ||
                                      (row.appliesTo == DeclarationKinds::Usages && isUsageNode(node(i).symbol));
                    if (!fits) {
                        report(entry.position, Construct::RelationshipWrongOwner);
                        return;
                    }
                    Clause clause{entry.position, *row.equivalentEdge, {}, *entry.relationshipTarget, true};
                    for (const Name& segment : entry.relationshipTarget->segments)
                        clause.key.push_back(segment.normalized);
                    Clauses[i].push_back(std::move(clause));
                });
            }

            /// Appends the specializations to the declaration, repetitions once.
            void appendClauses(Line& line, size_t index, bool hasSpecializationPart) {
                std::vector<Clause>& clauses = Clauses[index];
                std::stable_sort(clauses.begin(), clauses.end(), [](const Clause& left, const Clause& right) {
                    return before(left.order, right.order);
                });
                std::set<std::pair<EdgeSymbol, std::vector<std::string>>> written;
                for (const Clause& clause : clauses) {
                    if (!clause.key.empty() && !written.emplace(clause.symbol, clause.key).second) continue;
                    const MappingRow& row = mappingOf(clause.symbol);
                    // definitions have one subclassification list
                    if (row.appliesTo == DeclarationKinds::Definitions && hasSpecializationPart)
                        line.glue(textOf(Construct::DefinitionSpecializationAppend), clause.order);
                    else
                        line.word(row.text, clause.order);
                    hasSpecializationPart = true;
                    if (clause.verbatim) line.copy(clause.target);
                    else line.word(clause.target.text, clause.target.position);
                }
            }

            void buildTypeHead(Line& line, size_t index) {
                const Node& element = node(index);
                if (!element.nameCompartment) return;
                const NameCompartment& name = *element.nameCompartment;
                const std::optional<size_t> owner = Owners[index];
                if (owner && isVariation(*owner) && isUsageNode(element.symbol))
                    line.word(textOf(Construct::VariantByOwnership), element.position);

                std::vector<std::pair<size_t, std::string_view>> insertions;
                if (needsReference(index)) {
                    const MappingRow& symbol = mappingOf(element.symbol);
                    std::string_view word = symbol.form == LoweringForm::ReferenceUsage
                                                    ? symbol.text
                                                    : mappingOf(EdgeSymbol::NoncompositeFeatureMembership).text;
                    if (symbol.form != LoweringForm::ReferenceUsage && isOwnedFeature(index))
                        word = textOf(Construct::OwnedUsageBecomesFeature);
                    insertions.emplace_back(referenceOffset(name), word);
                }
                line.copy(name.keyword, insertions, element.position);

                const auto& declaration = name.declaration;
                if (declaration) line.copy(declaration->text);
                appendClauses(line, index, declaration && declaration->hasSpecializationPart);

                const bool named = declaration && (declaration->declaredName || declaration->shortName);
                const bool specialized = isUsageNode(element.symbol) &&
                                         (Specialized[index] || (declaration && declaration->hasSpecializationPart));
                if (!named && !specialized) report(element.position, Construct::UnnamedWithoutTextualForm);
            }

            /// A `*-ref` node or the tail of a noncomposite membership that does not say `ref` yet.
            bool needsReference(size_t index) const {
                const Node& element = node(index);
                const auto& prefix = element.nameCompartment->usagePrefix;
                if (!prefix || prefix->ref || prefix->end) return false;
                if (mappingOf(element.symbol).form == LoweringForm::ReferenceUsage) return true;
                const Edge* edge = OwnerEdge[index];
                if (edge == nullptr) return false;
                return mappingOf(edge->symbol).form == LoweringForm::ReferenceNesting || isOwnedFeature(index);
            }

            /**
             * A usage that a type owns through `owned-membership` is a referential feature (the edge shows no composition), unless it
             * is referential already: attributes, enumerations and directed usages are, and `ref` and `end` usages are excluded by
             * needsReference(). A variant is no feature of its variation.
             */
            bool isOwnedFeature(size_t index) const {
                const Node& element = node(index);
                const std::optional<size_t> owner = Owners[index];
                return OwnerEdge[index]->symbol == EdgeSymbol::OwnedMembership && owner && isUsageNode(element.symbol) &&
                       (isDefinitionNode(node(*owner).symbol) || isUsageNode(node(*owner).symbol)) && !isVariation(*owner) &&
                       element.symbol != NodeSymbol::Attribute && element.symbol != NodeSymbol::Enumeration &&
                       !element.nameCompartment->usagePrefix->direction;
            }

            /// Where `ref` goes into the text between the guillemets: after the words of the ref prefix.
            static size_t referenceOffset(const NameCompartment& name) {
                const UsagePrefix& prefix = *name.usagePrefix;
                size_t offset = 0;
                for (const auto* word : {&prefix.direction, &prefix.derived, &prefix.abstractOrVariation, &prefix.constant})
                    if (*word) offset = Detail::offsetOf(name.keyword, (*word)->position) + (*word)->text.size();
                return offset;
            }

            // ---------------------------------------------------------------------------------------- compartment entries

            void buildEntries() {
                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    if (declaresNothing(i)) continue;
                    for (const Compartment& compartment : node(i).compartments) {
                        if (compartment.documentation) buildDocumentationCompartment(i, compartment);
                        for (const CompartmentEntry& entry : compartment.entries)
                            if (entry.prefix != EntryPrefix::Inherited) buildEntry(i, compartment, entry);
                    }
                }
            }

            void buildDocumentationCompartment(size_t index, const Compartment& compartment) {
                Member member;
                member.order = compartment.position;
                buildAnnotationHead(member.head, *compartment.documentation, compartment.position, CommentText::Keyword, {});
                Outline.add(index + 1, std::move(member));
            }

            void buildEntry(size_t index, const Compartment& compartment, const CompartmentEntry& entry) {
                const MappingRow& row = mappingOf(compartment.kind);
                if (row.form == LoweringForm::SpecializationClause) return;
                Detail::checkEntry(Reports, node(index), compartment, entry);

                Member member;
                member.order = entry.position;
                Line& line = member.head;
                switch (row.form) {
                    case LoweringForm::PackageEntry:
                        line.word(row.text, entry.position).copy(entry.text);
                        member.terminated = true;
                        break;
                    case LoweringForm::KeywordedEntry:
                        buildUsageEntry(line, row.text, entry, std::nullopt);
                        member.terminated = true;
                        break;
                    case LoweringForm::PlainEntry:
                        buildUsageEntry(line, {}, entry, referenceInsertion(index, entry));
                        member.terminated = true;
                        break;
                    case LoweringForm::CopiedElement:
                        copyElement(line, entry, entry.text, 0, referenceInsertion(index, entry));
                        break;
                    case LoweringForm::VariantElement:
                        line.word(row.text, entry.position);
                        copyElement(line, entry, entry.text, 0, std::nullopt);
                        break;
                    case LoweringForm::DirectedElement: {
                        const TextualElement& element = *entry.element;
                        if (element.visibility) line.copy(*element.visibility);
                        if (element.direction) line.copy(*element.direction);
                        if (element.body)
                            copyElement(line, entry, *element.body, entry.text.text.size() - element.body->text.size(),
                                        std::nullopt);
                        break;
                    }
                    default:
                        return;
                }
                Outline.add(index + 1, std::move(member));
            }

            using Insertion = std::pair<size_t, std::string_view>;

            /**
             * The `ref` of a members or features entry that the textual notation reads differently without it, see
             * CompartmentEntry::referenceOffset.
             */
            std::optional<Insertion> referenceInsertion(size_t index, const CompartmentEntry& entry) const {
                if (!entry.referenceOffset) return std::nullopt;
                if (entry.element && entry.element->isEnd)
                    return Insertion{*entry.referenceOffset, textOf(Construct::MembersEndReference)};
                // `x :> a` is a relationship only in the body of a type, and `derived` in front of it prevents that already
                if (!isTypeNode(node(index).symbol) || entry.prefix == EntryPrefix::Derived) return std::nullopt;
                return Insertion{*entry.referenceOffset, textOf(Construct::SubsettingShorthandReference)};
            }

            /// Copies a textual element, with `derived` for an entry marked `/` or with `ref`.
            void copyElement(Line& line, const CompartmentEntry& entry, const TextPiece& piece, size_t skipped,
                             const std::optional<Insertion>& reference) {
                std::vector<Insertion> insertions;
                const TextualElement& element = *entry.element;
                if (entry.prefix == EntryPrefix::Derived && element.derivedOffset)
                    insertions.emplace_back(*element.derivedOffset > skipped ? *element.derivedOffset - skipped : 0,
                                            textOf(Construct::DerivedEntry));
                if (reference) insertions.push_back(*reference);
                line.copy(piece, insertions, entry.position);
            }

            /// `<prefix> <keyword> <rest>` of the compartments whose entries are usage declarations.
            void buildUsageEntry(Line& line, std::string_view keyword, const CompartmentEntry& entry,
                                 const std::optional<Insertion>& reference) {
                if (!entry.usagePrefix || !entry.rest) {
                    line.copy(entry.text);
                    return;
                }
                const UsagePrefix& prefix = *entry.usagePrefix;
                const size_t rest = Detail::offsetOf(entry.text, entry.rest->position);
                std::vector<Insertion> insertions;
                if (entry.prefix == EntryPrefix::Derived && !prefix.derived && !prefix.end) {
                    const size_t offset = prefix.direction
                                                  ? Detail::offsetOf(entry.text, prefix.direction->position) +
                                                            prefix.direction->text.size()
                                                  : 0;
                    insertions.emplace_back(offset, textOf(Construct::DerivedEntry));
                }
                if (!keyword.empty())
                    insertions.emplace_back(rest, keyword);
                else if (prefix.end && !prefix.unnamedWithCrossFeature && !hasExtensionKeyword(prefix))
                    insertions.emplace_back(rest, textOf(Construct::FeaturesEndReference));
                else if (reference)
                    insertions.push_back(*reference);
                line.copy(entry.text, insertions, entry.position);
            }

            // ------------------------------------------------------------------------------------------------ aliases

            void buildAliases() {
                const MappingRow& row = mappingOf(Construct::QualifiedAlias);
                for (const Alias& alias : Aliases) {
                    const SourcePosition& at = alias.name->position;
                    if (nameOf(alias.node) == nullptr) continue;
                    const Reference reference = refer(alias.node, alias.scope, at);
                    Member member;
                    member.order = at;
                    member.terminated = true;
                    const Name& name = alias.name->segments.back();
                    keep(reference.text, at);
                    member.head.word(row.text, at).copy(name.written).word(Words::Alias_for, at).word(reference.text, at);
                    Outline.add(alias.scope, std::move(member));
                }
            }

            // ------------------------------------------------------------------------------------------ relationships

            void buildRelationships() {
                buildBinaryDependencies();
                buildNaryDependencies();
                buildImportTargets();
                for (Relationship& relationship : Relationships) {
                    relationship.body = Outline.lists.size();
                    Outline.lists.emplace_back();
                    relationship.member.body = relationship.body;
                    Outline.add(relationship.scope, std::move(relationship.member));
                }
            }

            void buildBinaryDependencies() {
                for (size_t i = 0; i < Graph.edges.size(); ++i) {
                    const auto found = EdgeRelationship.find(i);
                    if (found == EdgeRelationship.end()) continue;
                    const Edge& edge = Graph.edges[i];
                    if (mappingOf(edge.symbol).form != LoweringForm::Dependency) continue;
                    Relationship& relationship = Relationships[found->second];
                    // every repetition is checked, the first one is written
                    const Reference client = refer(*nodeAt(edge.tail), relationship.scope, edge.position);
                    const Reference supplier = refer(*nodeAt(edge.head), relationship.scope, edge.position);
                    if (before(relationship.order, edge.position)) continue;
                    keep(client.text, edge.position);
                    keep(supplier.text, edge.position);
                    buildDependency(relationship, edge.label, edge.position, {{client.text, edge.tail.position}},
                                    {{supplier.text, edge.head.position}});
                }
            }

            using Names = std::vector<std::pair<std::string, SourcePosition>>;

            void buildDependency(Relationship& relationship, const std::optional<RelName>& label,
                                 const SourcePosition& element, const Names& clients, const Names& suppliers) {
                Line& line = relationship.member.head;
                line.word(mappingOf(EdgeSymbol::BinaryDependency).text, element);
                if (label) {
                    line.copy(label->text);
                    line.word(mappingOf(EdgeSymbol::NAryDependencyClientLink).text, element);
                }
                const auto list = [&line, &element](const Names& names) {
                    for (size_t i = 0; i < names.size(); ++i) {
                        if (i > 0) line.glue(",", element);
                        line.word(names[i].first, names[i].second);
                    }
                };
                list(clients);
                line.word(mappingOf(EdgeSymbol::NAryDependencySupplierLink).text, element);
                list(suppliers);
            }

            void buildNaryDependencies() {
                std::map<size_t, std::pair<Names, Names>> ends;
                std::set<std::tuple<size_t, bool, size_t>> linked;
                for (const Edge& edge : Graph.edges) {
                    const LoweringForm form = mappingOf(edge.symbol).form;
                    const bool client = form == LoweringForm::DependencyClient;
                    if (!client && form != LoweringForm::DependencySupplier) continue;
                    const size_t dot = *nodeAt(client ? edge.head : edge.tail);
                    const size_t other = *nodeAt(client ? edge.tail : edge.head);
                    const auto relationship = DotRelationship.find(dot);
                    if (relationship == DotRelationship.end() || declaresNothing(other)) continue;
                    const Reference reference = refer(other, Relationships[relationship->second].scope, edge.position);
                    if (!linked.emplace(dot, client, other).second) continue;
                    keep(reference.text, edge.position);
                    auto& [clients, suppliers] = ends[dot];
                    (client ? clients : suppliers).emplace_back(reference.text, (client ? edge.tail : edge.head).position);
                }
                for (const auto& [dot, relationship] : DotRelationship) {
                    const auto& [clients, suppliers] = ends[dot];
                    buildDependency(Relationships[relationship], node(dot).label, node(dot).position, clients, suppliers);
                }
            }

            void buildImportTargets() {
                std::set<size_t> built;
                // In source order, so that the first edge of an import is the one that is written.
                for (size_t i = 0; i < Graph.edges.size(); ++i) {
                    const Edge& edge = Graph.edges[i];
                    const MappingRow& row = mappingOf(edge.symbol);
                    const auto found = EdgeRelationship.find(i);
                    if (row.form != LoweringForm::Import || found == EdgeRelationship.end()) continue;
                    Relationship& relationship = Relationships[found->second];
                    const Reference target = refer(*nodeAt(edge.head), relationship.scope, edge.position);
                    // an imported package node that comes first has written the name already
                    if (before(relationship.order, edge.position) || !built.insert(found->second).second) continue;
                    keep(target.text, edge.position);
                    relationship.member.head.word(target.text, edge.head.position).glue(row.text, edge.position);
                }
            }

            // -------------------------------------------------------------------------------------------- annotations

            void buildAnnotationHead(Line& line, const Annotation& annotation, const SourcePosition& element,
                                     CommentText text, const Names& about) {
                const MappingRow& row = mappingOf(annotation.kind);
                const bool identified = isIdentified(annotation);
                switch (row.form) {
                    case LoweringForm::Comment:
                        if (text != CommentText::Bare) {
                            line.word(row.text, element);
                            if (annotation.identification) line.copy(annotation.identification->text);
                        }
                        if (text == CommentText::KeywordAbout) {
                            line.word(mappingOf(EdgeSymbol::AnnotationLink).text, element);
                            for (size_t i = 0; i < about.size(); ++i) {
                                if (i > 0) line.glue(",", element);
                                line.word(about[i].first, about[i].second);
                            }
                        }
                        break;
                    case LoweringForm::Documentation:
                        line.word(row.text, element);
                        if (annotation.identification) line.copy(annotation.identification->text);
                        break;
                    case LoweringForm::TextualRepresentation:
                        if (identified) {
                            line.word(Words::Representation, element);
                            line.copy(annotation.identification->text);
                        }
                        line.word(row.text, element);
                        if (annotation.language) line.copy(*annotation.language);
                        break;
                    default:
                        break;
                }
                if (annotation.locale) {
                    line.word(Words::Locale, element);
                    line.copy(*annotation.locale);
                }
                line.copy(annotation.body);
            }

            void buildAnnotations() {
                for (size_t i = 0; i < Graph.nodes.size(); ++i) {
                    const Node& element = node(i);
                    if (!element.annotation || Dead[i] || Placements[i].kind == AnnotationPlacement::Kind::Nowhere) continue;
                    const AnnotationPlacement& placement = Placements[i];
                    const bool onRelationship = placement.kind == AnnotationPlacement::Kind::Relationship;
                    Names about;
                    for (const About& target : placement.about) {
                        const Reference reference = refer(target.node, scopeOf(i), target.link);
                        keep(reference.text, target.link);
                        about.emplace_back(reference.text, target.end);
                    }
                    Member member;
                    member.order = element.position;
                    buildAnnotationHead(member.head, *element.annotation, element.position, placement.text, about);
                    const size_t list = onRelationship ? Relationships[placement.index].body : scopeOf(i);
                    Outline.add(list, std::move(member));
                }
            }

            // ------------------------------------------------------------------------------------------------ 7 result

            LoweringResult finish() {
                LoweringResult result;
                if (!TooLarge && !Reports.empty()) {
                    result.diagnostics = Reports.diagnostics();
                    return result;
                }
                if (!TooLarge) TooLarge = Detail::write(Outline, result.text, result.positions, MaximumTextSize);
                if (TooLarge) {
                    result = LoweringResult();
                    result.diagnostics.push_back({DiagnosticCode::LimitExceeded,
                                                  "lowered text too large: the SysML text of this diagram would be larger than " +
                                                  std::to_string(MaximumTextSize) + " bytes (names that edges refer to are written fully "
                                                  "qualified); the diagram is not translated",
                                                  TooLarge->line, TooLarge->column});
                }
                return result;
            }
        };
    }

    LoweringResult lowerDiagram(const DiagramGraph& graph, size_t maximumTextSize) {
        std::vector<Diagnostic> problems = validate(graph);
        if (!problems.empty()) {
            LoweringResult result;
            result.diagnostics = std::move(problems);
            return result;
        }
        return Lowering(graph, maximumTextSize).run();
    }
}
