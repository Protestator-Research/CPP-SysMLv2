//
// Variants of the grammar that the coverage of rules does not see: the optional parts of nodes (layout, identifier), empty
// compartments and the words of the format and of KerML as names at the places of the overridden rules.
//
#include <gtest/gtest.h>

#include <algorithm>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include <sysmlv2/Parser.h>
#include <sysmlv2/graphical/DiagramReader.h>

namespace {

    using namespace SysMLv2::Files::Graphical;
    using SysMLv2::Files::ErrorType;
    using SysMLv2::Files::Parser;
    using SysMLv2::Files::ParserError;

    std::string diagram(const std::string& body) { return "diagram general-view {\n" + body + "}\n"; }

    std::string describe(const std::vector<std::shared_ptr<ParserError>>& errors) {
        std::string result;
        for (const auto& error : errors)
            result += std::to_string(error->getLine()) + ":" + std::to_string(error->getColumn()) + " " + error->description() + "\n";
        return result;
    }

    /// The lowered text of a diagram that has no error and whose text is read without a syntax error.
    std::string lowered(const std::string& body) {
        const std::string text = diagram(body);
        const auto result = Parser::lowerSysMLv2Graphical(text);
        EXPECT_TRUE(result.second.empty()) << text << describe(result.second);
        const auto parsed = Parser::parseSysMLv2(result.first, "lowered.sysml");
        EXPECT_TRUE(parsed.second.empty()) << text << result.first << describe(parsed.second);
        return result.first;
    }

    void expectSyntaxError(const std::string& body) {
        const auto result = Parser::lowerSysMLv2Graphical(diagram(body));
        ASSERT_FALSE(result.second.empty()) << body << result.first;
        EXPECT_EQ(result.second.front()->errorType(), ErrorType::SYNTAX_ERROR) << body << describe(result.second);
        EXPECT_TRUE(result.first.empty()) << body;
    }

    void expectUnsupported(const std::string& body, const std::string& row) {
        const auto result = Parser::lowerSysMLv2Graphical(diagram(body));
        ASSERT_FALSE(result.second.empty()) << body << result.first;
        for (const auto& error : result.second)
            EXPECT_NE(error->description().find("(" + row + ")"), std::string::npos) << body << describe(result.second);
        EXPECT_TRUE(result.first.empty()) << body;
    }

    struct NodeCase {
        NodeSymbol symbol;
        /// What follows the keyword, the identifier and the layout.
        std::string body;
        /// Written after the node (the links of the n-ary dot).
        std::string after;
        bool identifierRequired = false;
    };

    const std::vector<NodeCase>& nodeCases() {
        static const std::vector<NodeCase> cases = {
                {NodeSymbol::PackageWithNameInside, "{ P }", ""},
                {NodeSymbol::PackageWithNameInTab, "{ P }", ""},
                {NodeSymbol::ImportedPackageWithNameInside, "{ P }", ""},
                {NodeSymbol::ImportedPackageWithNameInTab, "{ P }", ""},
                {NodeSymbol::ExtendedDef, "{ «#m def» A }", ""},
                {NodeSymbol::AttributeDef, "{ «attribute def» A }", ""},
                {NodeSymbol::EnumerationDef, "{ «enum def» A }", ""},
                {NodeSymbol::ItemDef, "{ «item def» A }", ""},
                {NodeSymbol::PartDef, "{ «part def» A }", ""},
                {NodeSymbol::ExtendedUsage, "{ «#m» a }", ""},
                {NodeSymbol::Attribute, "{ «attribute» a }", ""},
                {NodeSymbol::Enumeration, "{ «enum» a }", ""},
                {NodeSymbol::Item, "{ «item» a }", ""},
                {NodeSymbol::ItemRef, "{ «item» a }", ""},
                {NodeSymbol::Part, "{ «part» a }", ""},
                {NodeSymbol::PartRef, "{ «part» a }", ""},
                {NodeSymbol::CommentWithoutKeyword, "{ /* c */ }", ""},
                {NodeSymbol::CommentWithKeyword, "{ «comment» /* c */ }", ""},
                // (documentation and textual representation need their annotation link, so their node needs an identifier)
                {NodeSymbol::DocumentationNode, "{ «doc» /* d */ }", "part u { «part» u }\nannotation-link (n1 -> u)\n", true},
                {NodeSymbol::TextualRepresentationNode, "{ «rep» language \"x\" /* r */ }",
                 "part u { «part» u }\nannotation-link (n1 -> u)\n", true},
                {NodeSymbol::NAryAssociationDot, "",
                 "part u { «part» u }\npart v { «part» v }\npart w { «part» w }\n"
                 "n-ary-dependency-client-link (u -> n1)\nn-ary-dependency-client-link (v -> n1)\n"
                 "n-ary-dependency-supplier-link (n1 -> w)\n", true},
        };
        return cases;
    }

    TEST(GraphicalVariants, LayoutAndIdentifierOfEveryNodeSymbolDoNotChangeTheText) {
        std::set<NodeSymbol> covered;
        for (const NodeCase& node : nodeCases()) {
            const std::string keyword(toKeyword(node.symbol));
            SCOPED_TRACE(keyword);
            covered.insert(node.symbol);
            const auto source = [&](const std::string& identifier, const std::string& layout) {
                return keyword + identifier + layout + " " + node.body + "\n" + node.after;
            };
            const std::string layout = " layout (1, -2.5, 30, 40)";

            const std::string with = lowered(source(" n1", layout));
            EXPECT_FALSE(with.empty());
            EXPECT_EQ(lowered(source(" n1", "")), with);
            if (!node.identifierRequired) {
                EXPECT_EQ(lowered(source("", "")), with);
                EXPECT_EQ(lowered(source("", layout)), with);
            }

            const auto read = readDiagram(diagram(source(" n1", layout)));
            ASSERT_TRUE(read.diagnostics.empty());
            ASSERT_FALSE(read.graph.nodes.empty());
            const Node& first = read.graph.nodes.front();
            EXPECT_EQ(first.symbol, node.symbol);
            EXPECT_EQ(first.identifier, std::optional<std::string>("n1"));
            ASSERT_TRUE(first.layout.has_value());
            EXPECT_EQ(first.layout->x, 1.0);
            EXPECT_EQ(first.layout->y, -2.5);
            EXPECT_EQ(first.layout->width, 30.0);
            EXPECT_EQ(first.layout->height, 40.0);
        }
        for (const NodeSymbol symbol : allNodeSymbols()) EXPECT_EQ(covered.count(symbol), 1u) << toKeyword(symbol);
    }

    TEST(GraphicalVariants, DocumentationAndTextualRepresentationWithoutIdentifierCannotBeLinked) {
        for (const std::string node : {"documentation-node { «doc» /* d */ }", "documentation-node layout (1, 2, 3, 4) { «doc» /* d */ }",
                                       "textual-representation-node { «rep» language \"x\" /* r */ }"}) {
            const auto result = Parser::lowerSysMLv2Graphical(diagram(node + "\n"));
            ASSERT_EQ(result.second.size(), 1u) << node << describe(result.second);
            EXPECT_EQ(result.second.front()->errorType(), ErrorType::LOGICAL_ERROR) << node;
            EXPECT_NE(result.second.front()->description().find("needs exactly one annotation link"), std::string::npos) << node;
            EXPECT_TRUE(result.first.empty()) << node;
        }
    }

    TEST(GraphicalVariants, ImportedPackagesWithoutANameOrWithSeveralCompartments) {
        expectUnsupported("imported-package-with-name-in-tab { }\n", "construct:imported-package-unnamed");
        expectUnsupported("imported-package-with-name-inside { }\n", "construct:imported-package-unnamed");
        // any compartment counts as contents, also an empty one
        expectUnsupported("imported-package-with-name-in-tab { P members-compartment { } packages-compartment { } }\n",
                          "construct:imported-package-contents");
        expectUnsupported("imported-package-with-name-in-tab { P members-compartment { part a; } packages-compartment { Q; } }\n",
                          "construct:imported-package-contents");
    }

    TEST(GraphicalVariants, EmptyCompartmentsAddNothing) {
        const std::string plain = lowered("part-def n1 { «part def» A }\n");
        for (const std::string compartment : {"members-compartment", "directed-features-compartment", "attributes-compartment",
                                              "features-compartment", "parts-compartment", "relationships-compartment"}) {
            EXPECT_EQ(lowered("part-def n1 { «part def» A " + compartment + " { } }\n"), plain) << compartment;
        }
    }

    const std::vector<std::string> FORMAT_WORDS = {"diagram", "layout", "definition", "subclassification", "subsetting",
                                                   "enumeration", "defines", "specialized", "subsetted", "performs",
                                                   "performed", "allocated", "satisfied"};
    const std::vector<std::string> KERML_WORDS = {"var", "const", "feature", "type", "class", "step", "expr", "member"};

    /// An entry of a members compartment of a package (KerML elements such as `metaclass` are no members of a definition).
    std::string member(const std::string& entry) {
        return "package-with-name-in-tab n1 { D members-compartment { " + entry + " } }\n";
    }

    /// The places of the overridden rules that read a name as NAME or a word of the format; `$` is the name.
    const std::vector<std::string> OVERRIDDEN_PLACES = {
            "connection c : B connect $ ::> x to y;",                       // connector_end
            "connection c : B connect x to $ references y;",
            "connection c : B connect [1] $ ::> x to [0..1] y;",            // ... with a cross multiplicity
            "interface i : B connect $ ::> x to y;",                        // interface_end
            "interface i : B connect [1] $ ::> x to [0..*] y;",
            "part def Q { feature $ : Real; }",                             // feature_identification
            "part def Q { feature <$> other : Real; }",
            "part def Q { feature <other> $ : Real; }",
            "metaclass M $;",                                               // metaclass
            "metaclass M N specializes $;",
    };

    std::string at(std::string place, const std::string& name) { return place.replace(place.find('$'), 1, name); }

    TEST(GraphicalVariants, EveryWordOfTheFormatIsANameAtEveryOverriddenPlace) {
        for (const std::string& word : FORMAT_WORDS) {
            for (const std::string& place : OVERRIDDEN_PLACES) {
                const std::string entry = at(place, word);
                EXPECT_NE(lowered(member(entry)).find(entry), std::string::npos) << entry;
            }
        }
    }

    TEST(GraphicalVariants, WordsOfKerMLAreNoNamesAtTheOverriddenPlaces) {
        // (the textual rules read NAME there; the overrides add the words of the format only)
        for (const std::string& word : KERML_WORDS) {
            for (const std::string& place : OVERRIDDEN_PLACES) expectSyntaxError(member(at(place, word)));
            // (without a second name the specialization is the one of the classifier declaration, which reads any SysML name)
            const std::string entry = at("metaclass M specializes $;", word);
            EXPECT_NE(lowered(member(entry)).find(entry), std::string::npos) << entry;
        }
    }

    TEST(GraphicalVariants, OtherFormsOfMetaclass) {
        for (const std::string entry : {"metaclass M;", "abstract metaclass M definition;", "#m metaclass M layout;",
                                        "metaclass M :> layout;", "metaclass M specializes N, layout;",
                                        "metaclass all M;", "metaclass <layout> definition;"}) {
            EXPECT_NE(lowered(member(entry)).find(entry), std::string::npos) << entry;
        }
    }

    TEST(GraphicalVariants, WordsOfKerMLAndOfTheFormatAreNamesWhereTheTextReadsSysMLNames) {
        std::vector<std::string> words = FORMAT_WORDS;
        words.insert(words.end(), KERML_WORDS.begin(), KERML_WORDS.end());
        for (const std::string& word : words) {
            // as an identifier of a node, a name in a name compartment, of an entry and of a package
            const std::string text = lowered("part-def " + word + " { «part def» " + word + " attributes-compartment { " + word +
                                             " : Real; } }\npackage-with-name-inside p { " + word + "_p }\n");
            EXPECT_NE(text.find("part def " + word + " {"), std::string::npos) << text;
            EXPECT_NE(text.find("attribute " + word + " : Real;"), std::string::npos) << text;
        }
    }
}
