//
// The property of the lowering over generated diagrams: a diagram that reads without diagnostics either lowers to text that
// the textual parser accepts syntactically, or gives unsupported diagnostics. What the entries and nodes of an accepted
// diagram declare has to be in the model, under the namespace the diagram puts it in. The diagrams are combinations of the
// kinds of namespaces, compartments, prefixes and forms of entries, and of node symbols, prefixes, declarations and
// placements; every other one has a line break and a comment inside, and a third of the entries have a second one.
//
#include <gtest/gtest.h>

#include <algorithm>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include <antlr4-runtime/ANTLRInputStream.h>
#include <antlr4-runtime/CommonTokenStream.h>

#include <sysmlv2/Workspace.h>
#include <sysmlv2/ParserError.h>
#include <sysmlv2/graphical/DiagramLowering.h>
#include <sysmlv2/graphical/DiagramReader.h>
#include <sysmlv2/parser/SysMLv2Lexer.h>
#include <sysmlv2/parser/SysMLv2Parser.h>

#include "ModelFacts.h"

using namespace SysMLv2::Files::Graphical;

namespace {

    using Words = std::vector<std::string>;

    bool parses(const std::string& text) {
        antlr4::ANTLRInputStream input(text);
        SysMLv2Lexer lexer(&input);
        lexer.removeErrorListeners();
        antlr4::CommonTokenStream tokens(&lexer);
        SysMLv2Parser parser(&tokens);
        parser.removeErrorListeners();
        parser.start();
        return lexer.getNumberOfSyntaxErrors() == 0 && parser.getNumberOfSyntaxErrors() == 0;
    }

    /// The declared name of a node, `_` if it has none.
    std::string nameOf(const Node& node) {
        const std::optional<Declaration>& declaration =
                node.nameCompartment ? node.nameCompartment->declaration : node.identification;
        if (!declaration || !declaration->declaredName) return "_";
        if (node.nameCompartment && node.nameCompartment->usagePrefix &&
            node.nameCompartment->usagePrefix->unnamedWithCrossFeature)
            return "_";
        return normalizeIdentifier(declaration->declaredName->text);
    }

    /**
     * The paths of what the diagram declares below the node `o` or at the node `n`: entries in their node, nodes in their
     * owner.
     */
    std::vector<std::string> declared(const DiagramGraph& graph) {
        const auto owners = graph.owners();
        const auto pathOf = [&](size_t index) {
            std::string path = nameOf(graph.nodes[index]);
            for (auto owner = owners[index]; owner; owner = owners[*owner]) path = nameOf(graph.nodes[*owner]) + "::" + path;
            return path;
        };
        std::vector<std::string> paths;
        for (size_t i = 0; i < graph.nodes.size(); ++i) {
            const Node& node = graph.nodes[i];
            const bool inherited = node.nameCompartment && node.nameCompartment->inheritedMarker;
            if (node.identifier == "z" || inherited) continue;
            if (node.identifier == "n" && nameOf(node) != "_") paths.push_back(pathOf(i));
            for (const Compartment& compartment : node.compartments)
                for (const CompartmentEntry& entry : compartment.entries) {
                    if (entry.prefix == EntryPrefix::Inherited || !entry.names.declaredName) continue;
                    // a bare variant is a reference, an alias is no element of its own
                    const bool variants = compartment.kind == CompartmentKind::Variants;
                    if (entry.element && ((variants && entry.element->isBareName) || entry.element->kind == ItemKind::Alias))
                        continue;
                    // the textual listener of the project does not record KerML elements (only packages have them here)
                    if (entry.element && entry.element->detail == ElementDetail::KerMLElement) continue;
                    paths.push_back(pathOf(i) + "::" + entry.names.declaredName->normalized);
                }
        }
        return paths;
    }

    /// Collects the diagrams that lower to text with syntax errors or without the declared elements.
    class Property {
    public:
        void check(const std::string& body) {
            const DiagramReadResult read = readDiagram("diagram general-view {\n" + body + "\n}\n");
            if (!read.diagnostics.empty()) return;
            const LoweringResult result = lowerDiagram(read.graph);
            if (!result.diagnostics.empty()) return;
            ++Accepted;
            // many models are parsed at once, each in a package of its own
            const std::string package = "w" + std::to_string(Accepted);
            Batch += "package " + package + " {\n" + result.text + "}\n";
            for (const std::string& path : declared(read.graph)) Expected.emplace_back(package + "::" + path, body);
            Texts.emplace_back(body, result.text);
            if (Texts.size() == 100) checkBatch();
        }

        void expectHolds(size_t atLeast, size_t namesAtLeast) {
            checkBatch();
            EXPECT_GE(Accepted, atLeast) << "the combinations hardly give diagrams that are lowered";
            EXPECT_GE(Names, namesAtLeast) << "the combinations hardly declare names";
            for (const std::string& failure : Failures) ADD_FAILURE() << failure;
        }

    private:
        size_t Accepted = 0;
        size_t Names = 0;
        std::string Batch;
        /// Diagram and lowered text of the batch.
        std::vector<std::pair<std::string, std::string>> Texts;
        /// Path of an element and the diagram that declares it.
        std::vector<std::pair<std::string, std::string>> Expected;
        std::vector<std::string> Failures;

        void fail(const std::string& failure) {
            if (Failures.size() < 20) Failures.push_back(failure);
        }

        /// One parse for the whole batch; only a batch with errors is parsed text by text to find the culprits.
        void checkBatch() {
            if (Texts.empty()) return;
            // without resolve(): the declared names are all that is looked at, and resolving costs most of the time
            SysMLv2::Files::Workspace workspace;
            workspace.addText(Batch, "matrix", SysMLv2::Files::SourceLanguage::SysML);
            const auto& problems = workspace.errors(0);
            const bool errors = std::any_of(problems.begin(), problems.end(), [](const auto& error) {
                return error->errorType() != SysMLv2::Files::WARNING;
            });
            bool located = false;
            if (errors) {
                for (const auto& [body, text] : Texts) {
                    if (parses(text)) continue;
                    located = true;
                    fail(body + "\n--- lowered to\n" + text);
                }
                if (!located) fail("errors in a batch of models: " + problems.front()->description() + "\n" + Batch);
            }
            const std::set<std::string> found = GraphicalTest::ModelFacts::namedElements(workspace.elements(0));
            for (const auto& [path, body] : Expected) {
                ++Names;
                if (!errors && found.count(path) == 0) fail("no element " + path + " in the model of\n" + body);
            }
            Batch.clear();
            Texts.clear();
            Expected.clear();
        }
    };

    /**
     * Every other text gets a line break and a note after its first word. (A comment block is an element of its own
     * and allowed in bodies only.)
     */
    std::string broken(const std::string& text, size_t index) {
        const size_t space = text.find(' ');
        if (index % 2 == 0 || space == std::string::npos) return text;
        return text.substr(0, space) + "\n //* c\n */ " + text.substr(space + 1);
    }

    std::string joined(const std::string& left, const std::string& right) {
        if (left.empty()) return right;
        return right.empty() ? left : left + " " + right;
    }

    const std::string CONTEXT = "package-with-name-in-tab z { Z members-compartment { part def T; part a { part b; } } }\n";

    /// A namespace node O of every kind, with the given contents.
    std::string owner(const std::string& kind, const std::string& contents) {
        if (kind == "definition") return "part-def o { «part def» O " + contents + " }";
        if (kind == "variation") return "part-def o { «variation part def» O " + contents + " }";
        if (kind == "enumeration") return "enumeration-def o { «enum def» O " + contents + " }";
        if (kind == "usage") return "part o { «part» O " + contents + " }";
        if (kind == "variation usage") return "part o { «variation part» O " + contents + " }";
        return "package-with-name-in-tab o { O " + contents + " }";
    }

    /// Entries that are complete textual elements.
    TEST(DiagramLoweringMatrix, TextualElements) {
        const Words keywords = {"",        "part",      "ref",       "ref part", "enum",     "#m",      "feature",
                                "step",    "connection", "end",      "end part", "end ref",  "end #m",  "derived",
                                "abstract", "in",       "end x",     "variant",  "composite", "individual"};
        const Words declarations = {"x",           "x : Z::T",       "<s> x",       ": Z::T",         ":> Z::a",
                                    ":>> Z::a",    "::> Z::a",       "[2]",         "ordered",        "= 3",
                                    "x = 3",       "'q r'",          "x :> Z::a",   "x subsets Z::a [2]",
                                    "x :> Z::a.b ordered",           "x ~Z::T",     "x chains Z::a.b",
                                    "x featured by Z::T",            "all x",       "x :> Z::a { doc /* d */ }",
                                    "x : Z::T { /* c */ }"};
        const std::vector<std::pair<std::string, Words>> places = {
                {"definition", {"members", "variants", "directed-features"}},
                {"variation", {"members", "variants", "variant-elementusages"}},
                {"enumeration", {"members", "directed-features"}},
                {"usage", {"members"}},
                {"variation usage", {"members", "variants"}},
                {"package", {"members"}}};
        Property property;
        size_t index = 0;
        for (const std::string& keyword : keywords)
            for (const std::string& declaration : declarations) {
                const std::string entry = joined(keyword, declaration) + (declaration.back() == '}' ? "" : ";");
                for (const auto& [kind, compartments] : places)
                    for (const std::string& compartment : compartments) {
                        const std::string direction = compartment == "directed-features" ? "in " : "";
                        ++index;
                        const std::string second = index % 3 == 0 ? " " + direction + "part y;" : "";
                        const auto check = [&](const std::string& mark) {
                            property.check(CONTEXT + owner(kind, compartment + "-compartment { " + mark + direction +
                                                                         broken(entry, index) + second + " }"));
                        };
                        check("");
                        if (kind == "definition") check("/ ");
                        else if (kind == "enumeration" && index % 2 == 0) check("/ ");
                    }
            }
        property.expectHolds(1200, 800);
    }

    /// Entries that are usage declarations.
    TEST(DiagramLoweringMatrix, UsageDeclarations) {
        const Words prefixes = {"",        "ref",       "in",        "derived",   "abstract",    "constant",
                                "in derived abstract constant ref",  "end",       "end x",       "end [1]",
                                "end x : Z::T",         "individual", "snapshot", "#m",          "end #m",
                                "ref #m",  "variation"};
        const Words declarations = {"x",        "x : Z::T",  "<s> x",    ": Z::T",  ":> Z::a",   ":>> Z::a",
                                    "::> Z::a", "[2]",       "ordered",  "= 3",     "x = 3",     "x :> Z::a",
                                    "x subsets Z::a [2]"};
        const std::vector<std::pair<std::string, Words>> places = {
                {"definition", {"features", "attributes", "enums", "items", "parts"}},
                {"variation", {"features", "parts"}},
                {"enumeration", {"features", "enums", "attributes"}},
                {"usage", {"features"}},
                {"variation usage", {"features"}}};
        Property property;
        size_t index = 0;
        for (const std::string& prefix : prefixes)
            for (const std::string& declaration : declarations)
                for (const auto& [kind, compartments] : places)
                    for (const std::string& compartment : compartments) {
                        const std::string entry = joined(prefix, declaration) + ";";
                        ++index;
                        const std::string second = index % 3 == 0 ? " y;" : "";
                        const auto check = [&](const std::string& mark) {
                            property.check(CONTEXT + owner(kind, compartment + "-compartment { " + mark +
                                                                         broken(entry, index) + second + " }"));
                        };
                        check("");
                        if (kind == "definition") check("/ ");
                    }
        property.expectHolds(1000, 500);
    }

    /// Usage and definition nodes with every prefix and form of declaration, at every kind of place.
    TEST(DiagramLoweringMatrix, Nodes) {
        const std::vector<std::pair<std::string, std::string>> usages = {
                {"part", "part"},           {"part-ref", "part"},       {"item", "item"}, {"item-ref", "item"},
                {"attribute", "attribute"}, {"enumeration", "enum"},    {"extended-usage", "#m"}};
        const Words prefixes = {"",    "in",       "derived", "abstract", "constant",    "ref", "individual",
                                "end", "end x",    "end [2]", "end #m",   "in derived abstract constant ref",
                                "#m",  "snapshot", "variation"};
        const Words declarations = {"x", "", ": Z::T", ":> Z::a", ":>> Z::a", "[2]", "ordered", "x :> Z::a", "^ x"};
        Property property;
        size_t index = 0;
        for (const auto& [symbol, keyword] : usages)
            for (const std::string& prefix : prefixes)
                for (const std::string& declaration : declarations) {
                    ++index;
                    const std::string node =
                            symbol + " n { «" + broken(joined(prefix, keyword), index) + "» " + declaration + " }";
                    property.check(CONTEXT + node);
                    for (const std::string kind : {"definition", "variation", "enumeration", "package",
                                                   index % 4 == 0 ? "variation usage" : "usage"})
                        property.check(CONTEXT + owner(kind, "general-compartment { " + node + " }"));
                    for (const std::string edge : {"composite-feature-membership", "noncomposite-feature-membership"})
                        property.check(CONTEXT + owner("usage", "") + "\n" + node + "\n" + edge + " (n -> o)");
                }
        const Words definitions = {"part def", "attribute def", "enum def", "item def", "#m def"};
        const Words symbols = {"part-def", "attribute-def", "enumeration-def", "item-def", "extended-def"};
        for (size_t i = 0; i < definitions.size(); ++i)
            for (const std::string prefix : {"", "abstract", "variation", "#m", "abstract #m"})
                for (const std::string declaration : {"x", "", "<s>", ":> Z::T", "x :> Z::T", "x specializes Z::T, Z::a"}) {
                    ++index;
                    const std::string node =
                            symbols[i] + " n { «" + broken(joined(prefix, definitions[i]), index) + "» " + declaration + " }";
                    property.check(CONTEXT + node);
                    for (const std::string kind : {"definition", "variation", "enumeration"})
                        property.check(CONTEXT + owner(kind, "general-compartment { " + node + " }"));
                }
        property.expectHolds(1000, 500);
    }
}
