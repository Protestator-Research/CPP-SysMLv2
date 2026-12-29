// Tests of the mapping of the graphical notation to the textual notation and of the example files that specify the lowering
// (testdata/graphical/lowering, see the README.md there).

#include <gtest/gtest.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include <sysmlv2/Parser.h>
#include <sysmlv2/graphical/DiagramReader.h>
#include <sysmlv2/graphical/GraphicalMapping.h>

#include "ModelFacts.h"

namespace {
    using namespace SysMLv2::Files::Graphical;
    namespace fs = std::filesystem;

    const fs::path LOWERING = fs::path(CONFORMANCE_GRAPHICAL_DIR) / "lowering";

    // The example files are pinned: removing or adding one, or changing what it expects, is a deliberate change here.
    const std::set<std::string> PAIRS = {
            "aliases",
            "annotation_effective_owner",
            "annotation_on_relationship",
            "attributes_compartment",
            "comments_with_links",
            "comments_without_link",
            "declared_and_drawn",
            "definitions",
            "dependencies",
            "directed_features_compartment",
            "documentation_compartment",
            "documentation_nodes",
            "edges_in_nested_views",
            "end_references",
            "enums_compartment",
            "extended",
            "feature_memberships",
            "features_compartment",
            "imported_packages",
            "imports",
            "inherited_ellipsis_layout",
            "items_compartment",
            "member_order",
            "members_compartment",
            "names",
            "nary_dependency",
            "nested_references",
            "owned_membership",
            "packages",
            "packages_compartment",
            "parts_compartment",
            "qualified_names",
            "relationships_compartment",
            "repeated_relationships",
            "several_diagrams",
            "subclassification",
            "subsetting_shorthand",
            "textual_representation",
            "usage_specializations",
            "usages",
            "variant_membership",
            "variants_compartment"};

    /// File in unsupported/ and the rows of its `// expect:` lines, sorted.
    const std::map<std::string, std::vector<std::string>> UNSUPPORTED = {
            {"alias_of_unnamed", {"construct:alias-of-unnamed"}},
            {"alias_root", {"construct:alias-root"}},
            {"alias_unknown_namespace", {"construct:alias-unknown-namespace"}},
            {"annotation_link_label", {"construct:annotation-link-label"}},
            {"annotation_on_annotation", {"construct:annotation-on-annotation"}},
            {"annotation_on_other_edge", {"construct:annotation-on-other-edge"}},
            {"annotation_owned_elsewhere", {"construct:annotation-owned-elsewhere", "construct:annotation-owned-elsewhere", "construct:annotation-owned-elsewhere"}},
            {"comment_on_relationship_among_several", {"construct:comment-on-relationship-among-several"}},
            {"composite_membership_on_referential_usage", {"construct:composite-membership-on-referential-usage", "construct:composite-membership-on-referential-usage", "construct:composite-membership-on-referential-usage", "construct:composite-membership-on-referential-usage", "construct:composite-membership-on-referential-usage"}},
            {"dependency_qualified_name", {"construct:dependency-qualified-name"}},
            {"derived_not_possible", {"construct:derived-not-possible", "construct:derived-not-possible", "construct:derived-not-possible"}},
            {"directed_end_or_then", {"construct:directed-end-or-then", "construct:directed-end-or-then"}},
            {"directed_non_usage", {"construct:directed-non-usage", "construct:directed-non-usage", "construct:directed-non-usage", "construct:directed-non-usage"}},
            {"directed_two_directions", {"construct:directed-two-directions"}},
            {"directed_variant", {"construct:directed-variant"}},
            {"duplicate_declaration", {"construct:duplicate-declaration", "construct:duplicate-declaration", "construct:duplicate-declaration", "construct:duplicate-declaration", "construct:duplicate-declaration", "construct:duplicate-declaration", "construct:duplicate-declaration"}},
            {"edge_at_imported_package", {"construct:edge-at-imported-package"}},
            {"edge_at_inherited_node", {"construct:edge-at-inherited-node"}},
            {"end_cross_feature_unnamed", {"construct:end-cross-feature-unnamed"}},
            {"enum_def_abstract_variation", {"construct:enum-def-abstract-variation", "construct:enum-def-abstract-variation"}},
            {"enum_def_other_member", {"construct:enum-def-other-member", "construct:enum-def-other-member", "construct:enum-def-other-member", "construct:enum-def-other-member", "construct:enum-def-other-member", "construct:enum-def-other-member", "construct:enum-def-other-member"}},
            {"enum_value_prefix", {"construct:enum-value-prefix"}},
            {"enum_value_without_name", {"construct:enum-value-without-name", "construct:enum-value-without-name"}},
            {"feature_membership_into_variation", {"construct:feature-membership-into-variation", "construct:feature-membership-into-variation"}},
            {"imported_package_contents", {"construct:imported-package-contents"}},
            {"imported_package_unnamed", {"construct:imported-package-unnamed"}},
            {"inherited_node_contents", {"construct:inherited-node-contents", "construct:inherited-node-contents", "construct:inherited-node-contents"}},
            {"kerml_member_in_type_node", {"construct:kerml-member-in-type-node"}},
            {"ref_or_derived_on_end", {"construct:ref-or-derived-on-end", "construct:ref-or-derived-on-end"}},
            {"reference_to_relationship_annotation", {"construct:reference-to-relationship-annotation"}},
            {"relationship_allocated", {"relationship:allocated"}},
            {"relationship_allocated_to", {"relationship:allocated to"}},
            {"relationship_connect_to", {"relationship:connect to"}},
            {"relationship_defines", {"relationship:defines"}},
            {"relationship_performed_by", {"relationship:performed by"}},
            {"relationship_performs", {"relationship:performs"}},
            {"relationship_satisfied_by", {"relationship:satisfied by"}},
            {"relationship_satisfy", {"relationship:satisfy"}},
            {"relationship_specialized_by", {"relationship:specialized by"}},
            {"relationship_subsetted_by", {"relationship:subsetted by"}},
            {"relationship_wrong_owner", {"construct:relationship-wrong-owner", "construct:relationship-wrong-owner", "construct:relationship-wrong-owner", "construct:relationship-wrong-owner"}},
            {"several_annotations_on_relationship", {"construct:several-annotations-on-relationship", "construct:several-annotations-on-relationship"}},
            {"shadowed_qualified_name", {"construct:shadowed-qualified-name"}},
            {"unnamed_comment_several_links", {"construct:unnamed-comment-several-links"}},
            {"unnamed_edge_end", {"construct:unnamed-edge-end"}},
            {"unnamed_namespace_reference", {"construct:unnamed-namespace-reference"}},
            {"unnamed_without_textual_form", {"construct:unnamed-without-textual-form", "construct:unnamed-without-textual-form", "construct:unnamed-without-textual-form", "construct:unnamed-without-textual-form", "construct:unnamed-without-textual-form"}},
            {"unowned_membership", {"edge:unowned-membership"}},
            {"variant_definition", {"construct:variant-definition"}},
            {"variant_enum", {"construct:variant-enum", "construct:variant-enum", "construct:variant-enum"}},
            {"variant_extension_keyword", {"construct:variant-extension-keyword", "construct:variant-extension-keyword", "construct:variant-extension-keyword"}},
            {"variant_non_usage", {"construct:variant-non-usage", "construct:variant-non-usage"}},
            {"variant_outside_variation", {"construct:variant-outside-variation"}},
            {"variant_redefinition_shorthand", {"construct:variant-redefinition-shorthand"}},
            {"variant_without_element_keyword", {"construct:variant-without-element-keyword", "construct:variant-without-element-keyword", "construct:variant-without-element-keyword", "construct:variant-without-element-keyword", "construct:variant-without-element-keyword", "construct:variant-without-element-keyword", "construct:variant-without-element-keyword"}},
            {"variation_compartment_usage", {"construct:variation-compartment-usage"}}
    };

    const std::vector<std::pair<Construct, std::string>> CONSTRUCT_KEYS = {
            {Construct::DefinitionSpecializationAppend, "construct:specialization-append-definition"},
            {Construct::UsageSpecializationAppend, "construct:specialization-append-usage"},
            {Construct::RepeatedRelationship, "construct:repeated-relationship"},
            {Construct::OwnershipEdgeOverridesNesting, "construct:ownership-overrides-nesting"},
            {Construct::QualifiedEndName, "construct:qualified-end-name"},
            {Construct::QualifiedAlias, "construct:alias-qualified"},
            {Construct::UnqualifiedAlias, "construct:alias-unqualified"},
            {Construct::InheritedEntry, "construct:inherited-entry"},
            {Construct::DerivedEntry, "construct:derived-entry"},
            {Construct::Ellipsis, "construct:ellipsis"},
            {Construct::Layout, "construct:layout"},
            {Construct::InheritedNode, "construct:inherited-node"},
            {Construct::VariantByOwnership, "construct:variant-by-ownership"},
            {Construct::RefAlreadyWritten, "construct:ref-already-written"},
            {Construct::UnnamedWithTextualForm, "construct:unnamed-with-textual-form"},
            {Construct::AnnotationOnRelationship, "construct:annotation-on-relationship"},
            {Construct::DirectedVisibility, "construct:directed-visibility"},
            {Construct::FeaturesEndReference, "construct:features-end-reference"},
            {Construct::AnnotationEffectiveOwner, "construct:annotation-effective-owner"},
            {Construct::SeveralDiagrams, "construct:several-diagrams"},
            {Construct::OwnedUsageBecomesFeature, "construct:owned-usage-becomes-feature"},
            {Construct::SpecializationDeclaredAndDrawn, "construct:specialization-declared-and-drawn"},
            {Construct::SubsettingShorthandReference, "construct:subsetting-shorthand-reference"},
            {Construct::MembersEndReference, "construct:members-end-reference"},
            {Construct::UnnamedWithoutTextualForm, "construct:unnamed-without-textual-form"},
            {Construct::UnnamedEdgeEnd, "construct:unnamed-edge-end"},
            {Construct::UnnamedNamespaceReference, "construct:unnamed-namespace-reference"},
            {Construct::ShadowedQualifiedName, "construct:shadowed-qualified-name"},
            {Construct::EnumDefAbstractOrVariation, "construct:enum-def-abstract-variation"},
            {Construct::EnumDefOtherMember, "construct:enum-def-other-member"},
            {Construct::EnumValuePrefix, "construct:enum-value-prefix"},
            {Construct::EnumValueWithoutName, "construct:enum-value-without-name"},
            {Construct::VariantRedefinitionShorthand, "construct:variant-redefinition-shorthand"},
            {Construct::VariantEnum, "construct:variant-enum"},
            {Construct::VariantExtensionKeyword, "construct:variant-extension-keyword"},
            {Construct::VariantDefinition, "construct:variant-definition"},
            {Construct::VariantNonUsage, "construct:variant-non-usage"},
            {Construct::VariantOutsideVariation, "construct:variant-outside-variation"},
            {Construct::VariationCompartmentUsage, "construct:variation-compartment-usage"},
            {Construct::FeatureMembershipIntoVariation, "construct:feature-membership-into-variation"},
            {Construct::KermlMemberInTypeNode, "construct:kerml-member-in-type-node"},
            {Construct::DirectedTwoDirections, "construct:directed-two-directions"},
            {Construct::DirectedVariant, "construct:directed-variant"},
            {Construct::DirectedNonUsage, "construct:directed-non-usage"},
            {Construct::EndCrossFeatureUnnamed, "construct:end-cross-feature-unnamed"},
            {Construct::RefOrDerivedOnEnd, "construct:ref-or-derived-on-end"},
            {Construct::DerivedNotPossible, "construct:derived-not-possible"},
            {Construct::RelationshipWrongOwner, "construct:relationship-wrong-owner"},
            {Construct::RootAlias, "construct:alias-root"},
            {Construct::AliasUnknownNamespace, "construct:alias-unknown-namespace"},
            {Construct::EdgeAtInheritedNode, "construct:edge-at-inherited-node"},
            {Construct::EdgeAtImportedPackage, "construct:edge-at-imported-package"},
            {Construct::ImportedPackageContents, "construct:imported-package-contents"},
            {Construct::ImportedPackageUnnamed, "construct:imported-package-unnamed"},
            {Construct::CompositeMembershipOnReferentialUsage, "construct:composite-membership-on-referential-usage"},
            {Construct::AnnotationOnOtherEdge, "construct:annotation-on-other-edge"},
            {Construct::SeveralAnnotationsOnRelationship, "construct:several-annotations-on-relationship"},
            {Construct::AnnotationOnAnnotation, "construct:annotation-on-annotation"},
            {Construct::UnnamedCommentSeveralLinks, "construct:unnamed-comment-several-links"},
            {Construct::AnnotationOwnedElsewhere, "construct:annotation-owned-elsewhere"},
            {Construct::DependencyQualifiedName, "construct:dependency-qualified-name"},
            {Construct::AnnotationLinkLabel, "construct:annotation-link-label"},
            {Construct::DirectedEndOrSuccession, "construct:directed-end-or-then"},
            {Construct::CommentOnRelationshipAmongSeveral, "construct:comment-on-relationship-among-several"},
            {Construct::InheritedNodeContents, "construct:inherited-node-contents"},
            {Construct::AliasOfUnnamed, "construct:alias-of-unnamed"},
            {Construct::DuplicateDeclaration, "construct:duplicate-declaration"},
            {Construct::ReferenceToRelationshipAnnotation, "construct:reference-to-relationship-annotation"},
            {Construct::VariantWithoutElementKeyword, "construct:variant-without-element-keyword"}
    };

    std::string readFile(const fs::path& path) {
        std::ifstream stream(path, std::ios::binary);
        std::ostringstream content;
        content << stream.rdbuf();
        return content.str();
    }

    std::vector<std::string> linesOf(const std::string& text) {
        std::istringstream stream(text);
        std::vector<std::string> lines;
        std::string line;
        while (std::getline(stream, line)) lines.push_back(line);
        return lines;
    }

    std::vector<fs::path> filesWithExtension(const fs::path& directory, const std::string& extension) {
        std::vector<fs::path> files;
        for (const auto& entry : fs::directory_iterator(directory))
            if (entry.path().extension() == extension) files.push_back(entry.path());
        std::sort(files.begin(), files.end());
        return files;
    }

    std::set<std::string> stems(const std::vector<fs::path>& files) {
        std::set<std::string> result;
        for (const fs::path& file : files) result.insert(file.stem().string());
        return result;
    }

    std::string trim(const std::string& text) {
        const auto first = text.find_first_not_of(" \t\r");
        if (first == std::string::npos) return "";
        return text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
    }

    /// The keys of the `// rows:` lines among the leading `//` lines.
    std::vector<std::string> namedRows(const fs::path& path) {
        std::vector<std::string> keys;
        const std::string marker = "// rows:";
        for (const std::string& line : linesOf(readFile(path))) {
            if (line.rfind("//", 0) != 0) break;
            if (line.rfind(marker, 0) != 0) continue;
            std::istringstream list(line.substr(marker.size()));
            std::string key;
            while (std::getline(list, key, ','))
                if (!trim(key).empty()) keys.push_back(trim(key));
        }
        return keys;
    }

    struct Expectation {
        size_t line;
        std::string row;
    };

    /// The `// expect: <line> <row>` lines among the leading `//` lines.
    std::vector<Expectation> expectations(const fs::path& path) {
        std::vector<Expectation> result;
        const std::regex form(R"(// expect: ([0-9]+) (\S.*\S))");
        for (const std::string& line : linesOf(readFile(path))) {
            if (line.rfind("//", 0) != 0) break;
            if (line.rfind("// expect:", 0) != 0) continue;
            std::smatch match;
            const std::string trimmed = trim(line);
            if (!std::regex_match(trimmed, match, form)) {
                ADD_FAILURE() << path << ": malformed line '" << line << "'";
                continue;
            }
            result.push_back({std::stoul(match[1]), match[2]});
        }
        return result;
    }

    std::map<std::string, const MappingRow*> rowsByKey() {
        std::map<std::string, const MappingRow*> rows;
        for (const MappingRow& row : allMappingRows()) rows.emplace(row.key, &row);
        return rows;
    }

    void expectRowsCovered(const std::set<std::string>& covered, SupportStatus status) {
        for (const MappingRow& row : allMappingRows()) {
            if (row.status == status) {
                EXPECT_EQ(covered.count(std::string(row.key)), 1u) << "no example names the row '" << row.key << "'";
            }
        }
    }

    /**
     * The rows of nodes, edges, compartments, annotations and relationship names that occur in the diagrams of a file, with the
     * lines they occur at.
     */
    std::multimap<std::string, size_t> occurrences(const fs::path& file) {
        const DiagramGraph graph = readDiagram(readFile(file)).graph;
        std::multimap<std::string, size_t> result;
        const auto add = [&result](const MappingRow& row, const SourcePosition& position) {
            result.emplace(std::string(row.key), position.line);
        };
        for (const Node& node : graph.nodes) {
            add(mappingOf(node.symbol), node.position);
            if (node.annotation) add(mappingOf(node.annotation->kind), node.position);
            for (const Compartment& compartment : node.compartments) {
                add(mappingOf(compartment.kind), compartment.position);
                if (compartment.documentation) add(mappingOf(compartment.documentation->kind), compartment.position);
                for (const CompartmentEntry& entry : compartment.entries) {
                    if (!entry.relationshipName) continue;
                    const auto name = relationshipNameFromText(entry.relationshipName->text);
                    if (name) add(mappingOf(*name), entry.position);
                    else ADD_FAILURE() << file << ": unknown relationship name " << entry.relationshipName->text;
                }
            }
        }
        for (const Edge& edge : graph.edges) add(mappingOf(edge.symbol), edge.position);
        return result;
    }

    std::vector<std::string> enumeratorsOf(const std::string& header, const std::string& name) {
        const std::string text = std::regex_replace(readFile(fs::path(CONFORMANCE_GRAPHICAL_HEADERS_DIR) / header),
                                                    std::regex("//[^\n]*|/\\*[\\s\\S]*?\\*/"), "");
        std::vector<std::string> names;
        const auto start = text.find("enum class " + name + " {");
        if (start == std::string::npos) return names;
        const auto open = text.find('{', start);
        std::istringstream list(text.substr(open + 1, text.find('}', open) - open - 1));
        std::string value;
        while (std::getline(list, value, ',')) {
            value.erase(std::remove_if(value.begin(), value.end(), [](unsigned char c) { return std::isspace(c); }),
                        value.end());
            if (!value.empty()) names.push_back(value);
        }
        return names;
    }

    template<typename Enum>
    std::string nameOf(const std::string& enumeration, Enum value, const std::string& header = "GraphicalMapping.h") {
        const auto names = enumeratorsOf(header, enumeration);
        const auto index = static_cast<size_t>(value);
        return index < names.size() ? names[index] : "?";
    }

    /// Every row and comment rule as one line each, without the prose (reason and reference).
    std::string tableDump() {
        std::ostringstream out;
        for (const MappingRow& row : allMappingRows()) {
            out << row.key << '|' << nameOf("LoweringForm", row.form) << '|' << row.text << '|'
                << nameOf("TextRole", row.textRole) << '|' << nameOf("Placement", row.placement) << '|'
                << nameOf("SupportStatus", row.status) << '|' << nameOf("Limit", row.limit) << '|'
                << nameOf("Confirmation", row.confirmation) << '|'
                << (row.equivalentEdge ? nameOf("EdgeSymbol", *row.equivalentEdge, "DiagramGraph.h") : "-") << '|'
                << nameOf("DeclarationKinds", row.appliesTo) << '|' << row.precedence << '\n';
        }
        for (const CommentRule& rule : allCommentRules()) {
            out << "comment|" << (rule.identified ? "true" : "false") << '|' << nameOf("LinkCount", rule.links) << '|'
                << (rule.onRelationship ? "true" : "false") << '|' << nameOf("CommentText", rule.text) << '|'
                << nameOf("Placement", rule.placement) << '|'
                << (rule.unsupported ? std::string(mappingOf(*rule.unsupported).key) : "-") << '\n';
        }
        return out.str();
    }

    template<typename Enum>
    void expectOneRowEach(const std::vector<Enum>& values, MappingCategory category, const std::string& prefix,
                          const std::string& header, const std::string& enumeration) {
        EXPECT_EQ(values.size(), enumeratorsOf(header, enumeration).size()) << "an enumerator of " << enumeration << " has no row";
        std::set<std::string> keys;
        for (const Enum value : values) {
            const MappingRow& row = mappingOf(value);
            EXPECT_EQ(row.category, category) << row.key;
            EXPECT_EQ(std::string(row.key).rfind(prefix, 0), 0u) << row.key;
            EXPECT_TRUE(keys.insert(std::string(row.key)).second) << "two values share the row " << row.key;
        }
        const auto count = std::count_if(allMappingRows().begin(), allMappingRows().end(),
                                         [category](const MappingRow& row) { return row.category == category; });
        EXPECT_EQ(static_cast<size_t>(count), values.size()) << prefix;
    }

    /// The row of a value of a symbol enumeration is the row of its keyword (the tables are in the order of the enumeration).
    template<typename Enum>
    void expectKeysMatchKeywords(const std::vector<Enum>& values, const std::string& prefix) {
        for (const Enum value : values)
            EXPECT_EQ(std::string(mappingOf(value).key), prefix + std::string(toKeyword(value)));
    }

    TEST(GraphicalMapping, EveryValueHasExactlyOneRow) {
        const std::string graph = "DiagramGraph.h";
        const std::string mapping = "GraphicalMapping.h";
        expectOneRowEach(allNodeSymbols(), MappingCategory::Node, "node:", graph, "NodeSymbol");
        expectOneRowEach(allCompartmentKinds(), MappingCategory::Compartment, "compartment:", graph, "CompartmentKind");
        expectOneRowEach(allRelationshipNames(), MappingCategory::Relationship, "relationship:", graph, "RelationshipName");
        expectOneRowEach(allAnnotationKinds(), MappingCategory::Annotation, "annotation:", graph, "AnnotationKind");
        expectOneRowEach(allEdgeSymbols(), MappingCategory::Edge, "edge:", graph, "EdgeSymbol");
        expectOneRowEach(allConstructs(), MappingCategory::Construct, "construct:", mapping, "Construct");
        EXPECT_EQ(rowsByKey().size(), allMappingRows().size()) << "row keys are not unique";
    }

    TEST(GraphicalMapping, RowsBelongToTheirValues) {
        expectKeysMatchKeywords(allNodeSymbols(), "node:");
        expectKeysMatchKeywords(allCompartmentKinds(), "compartment:");
        expectKeysMatchKeywords(allRelationshipNames(), "relationship:");
        expectKeysMatchKeywords(allEdgeSymbols(), "edge:");
        EXPECT_EQ(mappingOf(AnnotationKind::Comment).key, "annotation:comment");
        EXPECT_EQ(mappingOf(AnnotationKind::Documentation).key, "annotation:documentation");
        EXPECT_EQ(mappingOf(AnnotationKind::TextualRepresentation).key, "annotation:textual-representation");
        EXPECT_EQ(CONSTRUCT_KEYS.size(), allConstructs().size());
        for (const auto& [construct, key] : CONSTRUCT_KEYS) EXPECT_EQ(mappingOf(construct).key, key);
        EXPECT_THROW(mappingOf(static_cast<Construct>(1000)), std::out_of_range);
    }

    TEST(GraphicalMapping, RowsAreComplete) {
        for (const MappingRow& row : allMappingRows()) {
            EXPECT_NE(row.reference.find("8.2.3."), std::string_view::npos) << row.key;
            const bool supported = row.status == SupportStatus::Supported;
            EXPECT_EQ(supported, row.reason.empty()) << row.key;
            EXPECT_EQ(supported, row.limit == Limit::None) << row.key;
            EXPECT_EQ(supported, row.form != LoweringForm::None) << row.key;
            EXPECT_EQ(row.text.empty(), row.textRole == TextRole::None) << row.key;
            if (row.confirmation != Confirmation::Proposal) {
                EXPECT_NE(row.reference.find("Table "), std::string_view::npos) << row.key;
            }
            if (row.equivalentEdge) {
                EXPECT_EQ(row.category, MappingCategory::Relationship) << row.key;
                EXPECT_EQ(row.text, mappingOf(*row.equivalentEdge).text) << row.key;
                EXPECT_EQ(row.appliesTo, mappingOf(*row.equivalentEdge).appliesTo) << row.key;
            }
            if (row.form == LoweringForm::SpecializationClause && row.category != MappingCategory::Compartment) {
                EXPECT_NE(row.appliesTo, DeclarationKinds::NotApplicable) << row.key;
            }
        }
    }

    TEST(GraphicalMapping, RelationshipNamesAndSpecializations) {
        EXPECT_EQ(mappingOf(RelationshipName::DefinedBy).equivalentEdge, EdgeSymbol::Definition);
        EXPECT_EQ(mappingOf(RelationshipName::Specializes).equivalentEdge, EdgeSymbol::Subclassification);
        EXPECT_EQ(mappingOf(RelationshipName::Subsets).equivalentEdge, EdgeSymbol::Subsetting);
        EXPECT_EQ(mappingOf(EdgeSymbol::Subclassification).appliesTo, DeclarationKinds::Definitions);
        for (const EdgeSymbol edge : {EdgeSymbol::Definition, EdgeSymbol::Subsetting, EdgeSymbol::Redefinition,
                                      EdgeSymbol::ReferenceSubsetting}) {
            EXPECT_EQ(mappingOf(edge).appliesTo, DeclarationKinds::Usages) << toKeyword(edge);
        }
        EXPECT_EQ(mappingOf(EdgeSymbol::Import).confirmation, Confirmation::TableNote);
        EXPECT_EQ(mappingOf(EdgeSymbol::TopLevelImport).confirmation, Confirmation::TableNote);
        EXPECT_EQ(mappingOf(EdgeSymbol::RecursiveImport).confirmation, Confirmation::TablePair);
    }

    TEST(GraphicalMapping, RelationshipNamesAreReadFromText) {
        for (const RelationshipName name : allRelationshipNames())
            EXPECT_EQ(relationshipNameFromText(toKeyword(name)), name);
        EXPECT_EQ(relationshipNameFromText("defined \n\t by"), RelationshipName::DefinedBy);
        EXPECT_EQ(relationshipNameFromText("allocated"), RelationshipName::Allocated);
        EXPECT_EQ(relationshipNameFromText("allocated to"), RelationshipName::AllocatedTo);
        EXPECT_FALSE(relationshipNameFromText("redefines").has_value());
        EXPECT_FALSE(relationshipNameFromText("").has_value());
    }

    TEST(GraphicalMapping, EveryCaseOfACommentHasOneRule) {
        EXPECT_EQ(allCommentRules().size(), 10u);
        for (const bool identified : {false, true}) {
            for (const LinkCount links : {LinkCount::None, LinkCount::One, LinkCount::Several}) {
                for (const bool relationship : {false, true}) {
                    const CommentRule& rule = commentRule(identified, links, relationship);
                    EXPECT_EQ(rule.identified, identified);
                    EXPECT_EQ(rule.links, links);
                    EXPECT_EQ(rule.onRelationship, links != LinkCount::None && relationship);
                    EXPECT_EQ(rule.unsupported.has_value(), rule.placement == Placement::Nowhere);
                    if (rule.unsupported) {
                        EXPECT_EQ(mappingOf(*rule.unsupported).status, SupportStatus::UnsupportedInStage1);
                    }
                    EXPECT_EQ(rule.text == CommentText::Bare, !identified);
                }
            }
        }
        EXPECT_EQ(commentRule(false, LinkCount::One, false).placement, Placement::AnnotatedElementBody);
        EXPECT_EQ(commentRule(false, LinkCount::One, true).placement, Placement::RelationshipBody);
        EXPECT_EQ(commentRule(true, LinkCount::One, false).text, CommentText::KeywordAbout);
        EXPECT_EQ(commentRule(true, LinkCount::One, true).text, CommentText::Keyword);
        EXPECT_EQ(commentRule(true, LinkCount::Several, true).unsupported, Construct::CommentOnRelationshipAmongSeveral);
        EXPECT_EQ(commentRule(false, LinkCount::Several, false).unsupported, Construct::UnnamedCommentSeveralLinks);
    }

    TEST(GraphicalMapping, TheWholeTableIsPinned) {
        // A change of the data of the mapping is a deliberate change of this file too.
        const auto golden = linesOf(readFile(fs::path(CONFORMANCE_GRAPHICAL_DIR) / "mapping-table.golden"));
        const auto actual = linesOf(tableDump());
        ASSERT_EQ(actual.size(), golden.size());
        for (size_t i = 0; i < actual.size(); ++i) EXPECT_EQ(actual[i], golden[i]);
    }

    TEST(GraphicalMapping, UnsupportedRowsHaveADistinctPrecedence) {
        std::set<int> numbers;
        int unsupported = 0;
        for (const MappingRow& row : allMappingRows()) {
            if (row.status == SupportStatus::Supported) {
                EXPECT_EQ(row.precedence, 0) << row.key;
                continue;
            }
            ++unsupported;
            EXPECT_TRUE(numbers.insert(row.precedence).second) << row.key;
        }
        ASSERT_FALSE(numbers.empty());
        EXPECT_EQ(*numbers.begin(), 1);
        EXPECT_EQ(*numbers.rbegin(), unsupported);
    }

    TEST(GraphicalLoweringExamples, ExampleFilesArePinned) {
        EXPECT_EQ(stems(filesWithExtension(LOWERING, ".sysmlg")), PAIRS);
        EXPECT_EQ(stems(filesWithExtension(LOWERING, ".sysml")), PAIRS);
        EXPECT_EQ(stems(filesWithExtension(LOWERING, ".facts")), PAIRS);
        std::map<std::string, std::vector<std::string>> found;
        for (const fs::path& file : filesWithExtension(LOWERING / "unsupported", ".sysmlg")) {
            auto& rows = found[file.stem().string()];
            for (const Expectation& expectation : expectations(file)) rows.push_back(expectation.row);
            std::sort(rows.begin(), rows.end());
        }
        EXPECT_EQ(found, UNSUPPORTED);
    }

    TEST(GraphicalLoweringExamples, EverySupportedRowHasAPair) {
        const auto rows = rowsByKey();
        std::set<std::string> covered;
        for (const fs::path& file : filesWithExtension(LOWERING, ".sysmlg")) {
            fs::path text = file;
            text.replace_extension(".sysml");
            EXPECT_EQ(namedRows(file), namedRows(text)) << text;
            EXPECT_FALSE(namedRows(file).empty()) << file << " names no row";
            const auto present = occurrences(file);
            for (const std::string& key : namedRows(file)) {
                const auto row = rows.find(key);
                if (row == rows.end()) {
                    ADD_FAILURE() << file << " names the unknown row '" << key << "'";
                    continue;
                }
                EXPECT_EQ(row->second->status, SupportStatus::Supported) << file << ": " << key;
                if (row->second->category != MappingCategory::Construct) {
                    EXPECT_GT(present.count(key), 0u) << file << " names '" << key << "' but does not contain it";
                }
                covered.insert(key);
            }
        }
        expectRowsCovered(covered, SupportStatus::Supported);
    }

    TEST(GraphicalLoweringExamples, EveryUnsupportedRowIsExpectedAtALine) {
        const auto rows = rowsByKey();
        std::set<std::string> covered;
        for (const fs::path& file : filesWithExtension(LOWERING / "unsupported", ".sysmlg")) {
            const auto lines = linesOf(readFile(file));
            const auto present = occurrences(file);
            EXPECT_TRUE(namedRows(file).empty()) << file << " has to use '// expect:' lines";
            EXPECT_FALSE(expectations(file).empty()) << file << " expects nothing";
            for (const Expectation& expectation : expectations(file)) {
                const auto row = rows.find(expectation.row);
                if (row == rows.end()) {
                    ADD_FAILURE() << file << " expects the unknown row '" << expectation.row << "'";
                    continue;
                }
                EXPECT_EQ(row->second->status, SupportStatus::UnsupportedInStage1) << file << ": " << expectation.row;
                covered.insert(expectation.row);
                if (expectation.line < 1 || expectation.line > lines.size()) {
                    ADD_FAILURE() << file << " has no line " << expectation.line;
                    continue;
                }
                const std::string content = trim(lines[expectation.line - 1]);
                EXPECT_TRUE(content.rfind("//", 0) != 0 && content.find_first_not_of("{}") != std::string::npos &&
                            content.rfind("diagram ", 0) != 0)
                        << file << ":" << expectation.line << " holds no element";
                if (row->second->category != MappingCategory::Construct) {
                    const auto range = present.equal_range(expectation.row);
                    EXPECT_TRUE(std::any_of(range.first, range.second,
                                            [&](const auto& found) { return found.second == expectation.line; }))
                            << file << ":" << expectation.line << " does not hold '" << expectation.row << "'";
                }
            }
        }
        expectRowsCovered(covered, SupportStatus::UnsupportedInStage1);
    }

    TEST(GraphicalLoweringExamples, DiagramsReadWithoutDiagnostics) {
        auto files = filesWithExtension(LOWERING, ".sysmlg");
        const auto unsupported = filesWithExtension(LOWERING / "unsupported", ".sysmlg");
        files.insert(files.end(), unsupported.begin(), unsupported.end());
        for (const fs::path& file : files) {
            const auto result = readDiagram(readFile(file));
            EXPECT_FALSE(result.graph.diagrams.empty()) << file;
            for (const auto& diagnostic : result.diagnostics)
                ADD_FAILURE() << file << ":" << diagnostic.line << ":" << diagnostic.column << " " << diagnostic.message;
        }
    }

    /// The lowering adds keywords only: every other word of an expected text is taken from the diagram.
    TEST(GraphicalLoweringExamples, ExpectedTextsUseTheWordsOfTheDiagram) {
        const std::set<std::string> added = {"about", "alias", "attribute", "comment", "def", "dependency", "derived", "doc",
                                             "enum", "for", "from", "import", "item", "language", "package", "part",
                                             "private", "protected", "public", "ref", "rep", "to", "variant"};
        const std::regex comments(R"(/\*[\s\S]*?\*/|//[^\n]*)");
        const std::regex word("[A-Za-z_][A-Za-z0-9_]*");
        const auto wordsOf = [&](const fs::path& file) {
            const std::string text = std::regex_replace(readFile(file), comments, " ");
            std::set<std::string> words;
            for (std::sregex_iterator it(text.begin(), text.end(), word), end; it != end; ++it) words.insert(it->str());
            return words;
        };
        for (const fs::path& file : filesWithExtension(LOWERING, ".sysmlg")) {
            const auto diagram = wordsOf(file);
            fs::path text = file;
            text.replace_extension(".sysml");
            for (const std::string& used : wordsOf(text)) {
                EXPECT_TRUE(diagram.count(used) > 0 || added.count(used) > 0) << text << ": " << used;
            }
        }
    }

    TEST(GraphicalLoweringExamples, ExpectedTextsParseResolveAndMeanTheFacts) {
        for (const fs::path& file : filesWithExtension(LOWERING, ".sysml")) {
            const auto result = SysMLv2::Files::Parser::parseSysMLv2(readFile(file), file.filename().string(), true);
            EXPECT_FALSE(result.first.empty()) << file;
            for (const auto& error : result.second)
                ADD_FAILURE() << file << ":" << error->getLine() << ":" << error->getColumn() << " " << error->description();

            fs::path factsFile = file;
            factsFile.replace_extension(".facts");
            std::vector<std::string> expected;
            for (const std::string& line : linesOf(readFile(factsFile)))
                if (line.rfind("//", 0) != 0 && !trim(line).empty()) expected.push_back(line);
            std::sort(expected.begin(), expected.end());
            EXPECT_EQ(GraphicalTest::ModelFacts::of(result.first), expected) << file;
        }
    }
}
