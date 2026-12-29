//
// Tests of the lowering of diagrams into the textual notation. The specification is testdata/graphical/lowering/README.md
// with the example files next to it.
//
#include <gtest/gtest.h>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include <antlr4-runtime/ANTLRInputStream.h>
#include <antlr4-runtime/CommonTokenStream.h>

#include <sysmlv2/Parser.h>
#include <sysmlv2/graphical/DiagramLowering.h>
#include <sysmlv2/graphical/DiagramReader.h>
#include <sysmlv2/graphical/DiagramValidation.h>
#include <sysmlv2/graphical/GraphicalMapping.h>
#include <sysmlv2/parser/SysMLv2Lexer.h>
#include <sysmlv2/parser/SysMLv2Parser.h>

#include "ModelFacts.h"

using namespace SysMLv2::Files::Graphical;
using SysMLv2::Files::Parser;

namespace {

    namespace fs = std::filesystem;

    const fs::path EXAMPLES(CONFORMANCE_GRAPHICAL_DIR);
    const fs::path LOWERING = EXAMPLES / "lowering";

    std::string content(const fs::path& path) {
        std::ifstream stream(path, std::ios::binary);
        EXPECT_TRUE(stream) << path;
        std::ostringstream text;
        text << stream.rdbuf();
        return text.str();
    }

    std::vector<fs::path> diagramFiles(const fs::path& directory) {
        std::vector<fs::path> files;
        for (const auto& entry : fs::directory_iterator(directory))
            if (entry.path().extension() == ".sysmlg") files.push_back(entry.path());
        std::sort(files.begin(), files.end());
        return files;
    }

    std::string describe(const std::vector<Diagnostic>& diagnostics) {
        std::ostringstream text;
        for (const auto& d : diagnostics) text << d.line << ":" << d.column << " " << d.row << " " << d.message << "\n";
        return text.str();
    }

    DiagramGraph read(const std::string& text) {
        auto result = readDiagram(text);
        EXPECT_TRUE(result.diagnostics.empty()) << text << describe(result.diagnostics);
        return std::move(result.graph);
    }

    std::string diagram(const std::string& body) { return "diagram general-view {\n" + body + "}\n"; }

    LoweringResult lower(const std::string& text) { return lowerDiagram(read(text)); }

    std::string lowered(const std::string& text) {
        const LoweringResult result = lower(text);
        EXPECT_TRUE(result.diagnostics.empty()) << text << describe(result.diagnostics);
        return result.text;
    }

    /**
     * The comparison of the README: token by token; white space and `//` notes are ignored (the textual lexer does not put
     * them on the default channel), comment blocks are tokens and have to be equal.
     */
    std::vector<std::string> tokensOf(const std::string& text) {
        antlr4::ANTLRInputStream input(text);
        SysMLv2Lexer lexer(&input);
        antlr4::CommonTokenStream stream(&lexer);
        stream.fill();
        std::vector<std::string> tokens;
        for (const antlr4::Token* token : stream.getTokens())
            if (token->getType() != antlr4::Token::EOF && token->getChannel() == antlr4::Token::DEFAULT_CHANNEL)
                tokens.push_back(token->getText());
        return tokens;
    }

    std::vector<std::string> factLines(const fs::path& file) {
        std::istringstream text(content(file));
        std::vector<std::string> lines;
        for (std::string line; std::getline(text, line);)
            if (line.rfind("//", 0) != 0 && line.find_first_not_of(" \t\r") != std::string::npos) lines.push_back(line);
        std::sort(lines.begin(), lines.end());
        return lines;
    }

    std::vector<std::string> errorsOf(const std::vector<std::shared_ptr<SysMLv2::Files::ParserError>>& errors) {
        std::vector<std::string> result;
        for (const auto& error : errors)
            result.push_back(std::to_string(error->getLine()) + ":" + std::to_string(error->getColumn()) + " " +
                             error->description());
        return result;
    }

    bool parsesAsSysML(const std::string& text) {
        antlr4::ANTLRInputStream input(text);
        SysMLv2Lexer lexer(&input);
        lexer.removeErrorListeners();
        antlr4::CommonTokenStream tokens(&lexer);
        SysMLv2Parser parser(&tokens);
        parser.removeErrorListeners();
        parser.start();
        return lexer.getNumberOfSyntaxErrors() == 0 && parser.getNumberOfSyntaxErrors() == 0;
    }

    /// Position (line from 1, column in code points from 0) of the n-th occurrence (from 0) of @p marker.
    SourcePosition at(const std::string& text, const std::string& marker, size_t occurrence = 0) {
        size_t offset = text.find(marker);
        for (size_t i = 0; i < occurrence && offset != std::string::npos; ++i) offset = text.find(marker, offset + 1);
        EXPECT_NE(offset, std::string::npos) << marker << " in\n" << text;
        SourcePosition position{1, 0};
        for (size_t i = 0; i < offset && i < text.size(); ++i) {
            if (text[i] == '\n') {
                ++position.line;
                position.column = 0;
            } else if ((static_cast<unsigned char>(text[i]) & 0xC0) != 0x80) {
                ++position.column;
            }
        }
        return position;
    }

    void expectSource(const PositionMap& map, const SourcePosition& output, const SourcePosition& source) {
        const auto found = map.toSource(output.line, output.column);
        ASSERT_TRUE(found.has_value());
        EXPECT_EQ(std::make_pair(found->line, found->column), std::make_pair(source.line, source.column))
                << "at output " << output.line << ":" << output.column;
    }

    // ------------------------------------------------------------------------------------------------- the examples

    TEST(DiagramLowering, PairsGiveTheExpectedText) {
        for (const fs::path& file : diagramFiles(LOWERING)) {
            SCOPED_TRACE(file.filename().string());
            const LoweringResult result = lower(content(file));
            EXPECT_TRUE(result.diagnostics.empty()) << describe(result.diagnostics);
            fs::path expected = file;
            expected.replace_extension(".sysml");
            EXPECT_EQ(tokensOf(result.text), tokensOf(content(expected)))
                    << "--- produced\n" << result.text << "--- expected\n" << content(expected);
        }
    }

    TEST(DiagramLowering, ProducedTextsParseResolveAndMeanTheFacts) {
        for (const fs::path& file : diagramFiles(LOWERING)) {
            SCOPED_TRACE(file.filename().string());
            const std::string text = lowered(content(file));
            const auto parsed = Parser::parseSysMLv2(text, file.filename().string(), true);
            EXPECT_FALSE(parsed.first.empty()) << text;
            EXPECT_EQ(errorsOf(parsed.second), std::vector<std::string>()) << text;
            fs::path facts = file;
            facts.replace_extension(".facts");
            EXPECT_EQ(GraphicalTest::ModelFacts::of(parsed.first), factLines(facts)) << text;
        }
    }

    TEST(DiagramLowering, UnsupportedConstructsAreReportedOnce) {
        const std::regex expectation(R"(^// expect: (\d+) (.*?)\s*$)");
        for (const fs::path& file : diagramFiles(LOWERING / "unsupported")) {
            SCOPED_TRACE(file.filename().string());
            const std::string text = content(file);
            std::vector<std::pair<size_t, std::string>> expected;
            std::istringstream lines(text);
            for (std::string line; std::getline(lines, line);) {
                std::smatch match;
                if (std::regex_match(line, match, expectation))
                    expected.emplace_back(std::stoul(match[1].str()), match[2].str());
            }
            const LoweringResult result = lower(text);
            std::vector<std::pair<size_t, std::string>> found;
            for (const Diagnostic& diagnostic : result.diagnostics) {
                EXPECT_EQ(diagnostic.code, DiagnosticCode::UnsupportedInStage1);
                EXPECT_NE(diagnostic.message.find(diagnostic.row), std::string::npos);
                found.emplace_back(diagnostic.line, diagnostic.row);
            }
            std::sort(expected.begin(), expected.end());
            std::sort(found.begin(), found.end());
            EXPECT_EQ(found, expected) << describe(result.diagnostics);
            EXPECT_TRUE(result.text.empty());
            EXPECT_TRUE(result.positions.segments.empty());
        }
    }

    /// The examples of the syntax of the format were not written to resolve.
    TEST(DiagramLowering, SyntaxExamplesLowerOrAreUnsupported) {
        // "<line> <row>" per diagnostic; files that are not listed lower without any
        const std::map<std::string, std::vector<std::string>> unsupported = {
                {"definition_usage",
                 {"3 construct:alias-root", "3 construct:alias-root", "12 construct:inherited-node-contents",
                  "23 construct:alias-root"}},
                {"dependencies_annotations",
                 {"10 construct:dependency-qualified-name", "37 construct:annotation-link-label"}},
                {"inherited_rules", {"32 construct:unnamed-without-textual-form"}},
                {"keywords_as_names", {"12 relationship:defines", "13 relationship:specialized by"}},
                {"packages",
                 {"20 construct:derived-not-possible", "33 relationship:defines", "34 construct:relationship-wrong-owner",
                  "35 construct:relationship-wrong-owner", "36 relationship:specialized by", "37 relationship:connect to",
                  "38 construct:relationship-wrong-owner", "39 relationship:subsetted by", "40 relationship:performs",
                  "41 relationship:performed by", "42 relationship:allocated", "43 relationship:allocated to",
                  "44 relationship:satisfy", "50 construct:imported-package-contents",
                  "60 construct:edge-at-imported-package", "61 construct:edge-at-imported-package",
                  "65 edge:unowned-membership"}},
                {"unnamed",
                 {"4 construct:unnamed-without-textual-form", "5 construct:unnamed-without-textual-form",
                  "7 construct:unnamed-without-textual-form", "8 construct:unnamed-without-textual-form",
                  "12 construct:unnamed-without-textual-form", "12 construct:alias-of-unnamed",
                  "13 construct:unnamed-without-textual-form", "13 construct:alias-of-unnamed",
                  "13 construct:alias-of-unnamed", "15 construct:unnamed-without-textual-form",
                  "19 construct:unnamed-edge-end", "20 construct:unnamed-edge-end", "21 construct:unnamed-edge-end",
                  "22 construct:unnamed-edge-end", "23 construct:unnamed-edge-end", "24 construct:unnamed-edge-end",
                  "25 construct:unnamed-without-textual-form"}}};
        const std::set<std::string> supported = {"attributes_enumerations_items", "parts", "vehicle"};

        std::set<std::string> seen;
        for (const fs::path& file : diagramFiles(EXAMPLES / "valid")) {
            SCOPED_TRACE(file.filename().string());
            const std::string name = file.stem().string();
            seen.insert(name);
            const LoweringResult result = lower(content(file));
            std::vector<std::string> found;
            for (const Diagnostic& diagnostic : result.diagnostics) {
                EXPECT_EQ(diagnostic.code, DiagnosticCode::UnsupportedInStage1) << describe(result.diagnostics);
                found.push_back(std::to_string(diagnostic.line) + " " + diagnostic.row);
            }
            std::vector<std::string> expected;
            if (const auto entry = unsupported.find(name); entry != unsupported.end()) expected = entry->second;
            else EXPECT_EQ(supported.count(name), 1u) << "the file is not pinned";
            std::sort(found.begin(), found.end());
            std::sort(expected.begin(), expected.end());
            EXPECT_EQ(found, expected);
            if (result.diagnostics.empty()) {
                EXPECT_TRUE(parsesAsSysML(result.text)) << result.text;
            }
        }
        EXPECT_EQ(seen.size(), supported.size() + unsupported.size());
    }

    // ------------------------------------------------------------------------------------------------ general behaviour

    TEST(DiagramLowering, IsDeterministic) {
        for (const fs::path& file : diagramFiles(LOWERING)) {
            const DiagramGraph graph = read(content(file));
            EXPECT_EQ(lowerDiagram(graph).text, lowerDiagram(graph).text) << file;
            EXPECT_EQ(lowerDiagram(graph).text, lowered(content(file))) << file;
        }
    }

    TEST(DiagramLowering, EmptyInput) {
        const LoweringResult empty = lower("diagram general-view { }\n");
        EXPECT_TRUE(empty.diagnostics.empty());
        EXPECT_EQ(empty.text, "");
        EXPECT_FALSE(empty.positions.toSource(1, 0).has_value());
        EXPECT_EQ(lowerDiagram(DiagramGraph()).text, "");
    }

    TEST(DiagramLowering, SeveralDiagramsAreOneText) {
        EXPECT_EQ(lowered("diagram general-view { part-def a { «part def» A } }\n"
                          "diagram general-view { }\n"
                          "diagram general-view { part-def b { «part def» B } subclassification (b -> a) }\n"),
                  "part def A;\npart def B :> A;\n");
    }

    TEST(DiagramLowering, TextIsIndented) {
        EXPECT_EQ(lowered(diagram("package-with-name-in-tab p { P general-view { package-with-name-in-tab q { Q\n"
                                  "general-view { package-with-name-in-tab r { R general-view {\n"
                                  "part-def n { «part def» A } } } } } } }\n")),
                  "package P {\n    package Q {\n        package R {\n            part def A;\n        }\n    }\n}\n");
        EXPECT_EQ(lowered(diagram("package-with-name-in-tab p { P general-view { part-def n { «part def» A } } }\n")),
                  "package P {\n    part def A;\n}\n");
    }

    /// The lowering does not recurse: a graph nested far deeper than the reader can produce is translated.
    TEST(DiagramLowering, DeeplyNestedGraph) {
        constexpr size_t Depth = 20000;
        DiagramGraph graph = read(diagram("package-with-name-inside p { P }\n"));
        const Node prototype = graph.nodes.front();
        graph.nodes.assign(Depth, prototype);
        for (size_t i = 0; i < Depth; ++i) {
            graph.nodes[i].identifier.reset();
            graph.nodes[i].position = {i + 2, 0};
            if (i > 0) {
                graph.nodes[i].parent = i - 1;
                graph.nodes[i - 1].children = {{ElementType::Node, i}};
            }
        }
        graph.diagrams.front().elements = {{ElementType::Node, 0}};
        const LoweringResult result = lowerDiagram(graph);
        EXPECT_TRUE(result.diagnostics.empty()) << describe(result.diagnostics);
        EXPECT_EQ(static_cast<size_t>(std::count(result.text.begin(), result.text.end(), '}')), Depth - 1);
    }

    TEST(DiagramLowering, GraphsWithStructuralProblemsGiveTheirDiagnostics) {
        const std::string part = "«part» ";
        const std::map<DiagnosticCode, std::string> cases = {
                {DiagnosticCode::DuplicateIdentifier, "part a { «part» x }\npart a { «part» y }\n"},
                {DiagnosticCode::UnknownEdgeEnd, "part a { «part» x }\nsubsetting (a -> nothing)\n"},
                {DiagnosticCode::SelfReferentialEdge, "part a { «part» x }\nannotation-link e (e -> a)\n"},
                {DiagnosticCode::SameElementAtBothEnds, "part a { «part» x }\nsubsetting (a -> a)\n"},
                {DiagnosticCode::InvalidEdgeEnd, "part a { «part» x }\nsubclassification (a -> a)\n"},
                {DiagnosticCode::MultipleOwners,
                 "package-with-name-inside p { P }\npackage-with-name-inside q { Q }\nowned-membership (q -> p)\n"
                 "owned-membership (q -> p)\n"},
                {DiagnosticCode::OwnershipCycle,
                 "package-with-name-inside p { P }\npackage-with-name-inside q { Q }\nowned-membership (q -> p)\n"
                 "owned-membership (p -> q)\n"},
                {DiagnosticCode::MissingNaryClient, "n-ary-association-dot d\npart a { «part» x }\n"
                                                    "n-ary-dependency-supplier-link (d -> a)\n"},
                {DiagnosticCode::MissingNarySupplier, "n-ary-association-dot d\npart a { «part» x }\n"
                                                      "n-ary-dependency-client-link (a -> d)\n"},
                {DiagnosticCode::NaryTooFewEnds, "n-ary-association-dot d\npart a { «part» x }\npart b { «part» y }\n"
                                                 "n-ary-dependency-client-link (a -> d)\n"
                                                 "n-ary-dependency-supplier-link (d -> b)\n"},
                {DiagnosticCode::AnnotationLinkCount, "documentation-node d { «doc» /* d */ }\n"},
                {DiagnosticCode::NegativeLayoutSize, "part a layout (0, 0, -1, 1) { «part» x }\n"},
                {DiagnosticCode::InvalidLayoutValue, "part a layout (1e999, 0, 1, 1) { «part» x }\n"}};
        for (const auto& [code, body] : cases) {
            const std::string text = diagram(body);
            SCOPED_TRACE(text);
            const auto readResult = readDiagram(text);
            ASSERT_TRUE(std::any_of(readResult.diagnostics.begin(), readResult.diagnostics.end(),
                                    [code = code](const Diagnostic& d) { return d.code == code; }))
                    << describe(readResult.diagnostics);
            const LoweringResult result = lowerDiagram(readResult.graph);
            EXPECT_EQ(describe(result.diagnostics), describe(readResult.diagnostics));
            EXPECT_TRUE(result.text.empty());
        }
        for (const std::string& unreadable : {std::string("diagram nonsense"), std::string("\xff")}) {
            const LoweringResult result = lowerDiagram(readDiagram(unreadable).graph);
            EXPECT_EQ(result.text, "");
        }
    }

    /// Annotations that annotate each other: neither may become the owner of the other.
    TEST(DiagramLowering, AnnotationsOfEachOther) {
        const LoweringResult result = lower(diagram("comment-without-keyword a { /* a */ }\n"
                                                    "comment-without-keyword b { /* b */ }\n"
                                                    "annotation-link (a -> b)\n"
                                                    "annotation-link (b -> a)\n"
                                                    "binary-dependency (a -> b)\n"));
        ASSERT_FALSE(result.diagnostics.empty());
        EXPECT_EQ(result.diagnostics.front().row, mappingOf(Construct::AnnotationOnAnnotation).key);
    }

    // ------------------------------------------------------------------------------- rules without an example of their own

    std::vector<std::string> unsupportedRows(const std::string& body) {
        std::vector<std::string> rows;
        for (const Diagnostic& diagnostic : lower(diagram(body)).diagnostics)
            rows.push_back(std::to_string(diagnostic.line) + " " + diagnostic.row);
        return rows;
    }

    TEST(DiagramLoweringRules, AnImportedPackageNodeIsNoEnumeratedValue) {
        EXPECT_EQ(unsupportedRows("enumeration-def e { «enum def» E general-compartment {\n"
                                  "imported-package-with-name-inside i { P } } }\n"),
                  std::vector<std::string>{"3 construct:enum-def-other-member"});
    }

    TEST(DiagramLoweringRules, AnEnumerationNodeIsAnEnumeratedValue) {
        EXPECT_EQ(lowered(diagram("enumeration-def e { «enum def» E general-compartment { enumeration v { «enum» red } } }\n")),
                  "enum def E {\n    enum red;\n}\n");
    }

    TEST(DiagramLoweringRules, ARepetitionOfAnImportKeepsTheAnnotationOfTheEdge) {
        EXPECT_EQ(lowered(diagram("package-with-name-inside p { P }\n"
                                  "package-with-name-in-tab q { Q general-view { imported-package-with-name-inside i { P } } }\n"
                                  "top-level-import e (q -> p) { «public import»* }\n"
                                  "comment-without-keyword c { /* c */ }\n"
                                  "annotation-link (c -> e)\n")),
                  "package P;\npackage Q {\n    public import P::* {\n        /* c */\n    }\n}\n");
    }

    TEST(DiagramLoweringRules, NamesOfAliasesShadow) {
        EXPECT_EQ(unsupportedRows("part-def a { «part def» A }\n"
                                  "package-with-name-in-tab p { P general-view {\n"
                                  "part-def b { «part def» B «alias» A }\n"
                                  "part x { «part» x }\n"
                                  "definition (x -> a) } }\n"),
                  std::vector<std::string>{"6 construct:shadowed-qualified-name"});
    }

    TEST(DiagramLoweringRules, NoncompositeMembershipOfAnEndFeature) {
        EXPECT_EQ(unsupportedRows("part-def a { «part def» A }\n"
                                  "part x { «end part» x }\n"
                                  "noncomposite-feature-membership (x -> a)\n"),
                  std::vector<std::string>{"4 construct:ref-or-derived-on-end"});
    }

    using Rows = std::vector<std::string>;

    std::string partDef(const std::string& id, const std::string& name, const std::string& contents = "") {
        return "part-def " + id + " { «part def» " + name + " " + contents + " }\n";
    }

    std::string package(const std::string& id, const std::string& name, const std::string& view) {
        return "package-with-name-in-tab " + id + " { " + name + " general-view {\n" + view + "} }\n";
    }

    std::string compartment(const std::string& kind, const std::string& entries) {
        return kind + "-compartment { " + entries + " }";
    }

    /// Diagnostics of a diagram whose only offending construct is on the line with `!`.
    void expectRow(const std::string& body, Construct row) {
        SCOPED_TRACE(body);
        const auto rows = unsupportedRows(body);
        ASSERT_EQ(rows.size(), 1u);
        EXPECT_EQ(rows.front().substr(rows.front().find(' ') + 1), mappingOf(row).key);
    }

    TEST(DiagramLoweringRules, InTheBodyOfATypeASingleSubsettingGetsRef) {
        const auto inPart = [](const std::string& entries) {
            return lowered(diagram(partDef("d", "D", compartment("members", "part a; " + entries))));
        };
        EXPECT_EQ(inPart("x subsets a;"), "part def D {\n    part a;\n    ref x subsets a;\n}\n");
        // `derived` in front of it keeps it a usage already
        EXPECT_EQ(inPart("/ x :> a;"), "part def D {\n    part a;\n    derived x :> a;\n}\n");
        for (const std::string entry : {"x : D :> a;", "x[2] :> a;", "x :> a = 3;", "x :> a, a;", "<s> x :> a;", "ref x :> a;",
                                        "x :>> a;", "x ::> a;"})
            EXPECT_EQ(inPart(entry), "part def D {\n    part a;\n    " + entry + "\n}\n");
    }

    TEST(DiagramLoweringRules, ASubsettingAmongTheDirectedFeaturesIsAUsage) {
        const std::string text = lowered(diagram(
                partDef("d", "D", compartment("members", "part a;") + " " +
                                          compartment("directed-features", "in x :> a; / out y subsets a [2];"))));
        EXPECT_EQ(text, "part def D {\n    part a;\n    in x :> a;\n    out derived y subsets a [2];\n}\n");
        const auto parsed = Parser::parseSysMLv2(text, "d", true);
        EXPECT_EQ(errorsOf(parsed.second), std::vector<std::string>()) << text;
        const auto facts = GraphicalTest::ModelFacts::of(parsed.first);
        for (const char* fact : {"subsetting D::x -> D::a", "subsetting D::y -> D::a"})
            EXPECT_NE(std::find(facts.begin(), facts.end(), fact), facts.end()) << fact;
        // two directions, or a qualified name in front of the subsetting, make it no usage
        expectRow(partDef("d", "D", compartment("directed-features", "in a::b :> c;")), Construct::KermlMemberInTypeNode);
    }

    TEST(DiagramLoweringRules, EnumeratedValuesHaveNoPrefix) {
        const auto in = [](const std::string& contents) {
            return "enumeration-def e { «enum def» E " + contents + " }\n";
        };
        for (const std::string entry : {"/ enum v;", "in enum v;", "derived enum v;", "ref enum v;", "end enum v;", "#m enum v;"})
            expectRow(in(compartment("members", entry)), Construct::EnumValuePrefix);
        expectRow(in(compartment("directed-features", "in enum v;")), Construct::EnumValuePrefix);
        expectRow(in("general-compartment { enumeration v { «ref enum» x } }"), Construct::EnumValuePrefix);
        EXPECT_EQ(lowered(diagram(in(compartment("members", "enum v; enum w;")))),
                  "enum def E {\n    enum v;\n    enum w;\n}\n");
        // the variation is what is wrong, not the values
        expectRow("enumeration-def e { «variation enum def» E " + compartment("enums", "a;") + " }\n",
                  Construct::EnumDefAbstractOrVariation);
    }

    TEST(DiagramLoweringRules, KerMLFeaturesAreNoMembersOfATypeBody) {
        for (const std::string entry : {"x ~D;", "x chains a.b;", "x featured by D;", "x inverse of a;", "x disjoint from a;",
                                        "x unions a;", "x conjugates a;", "in x ~D;", "derived x chains a.b;",
                                        "abstract x unions a;", "all x;", "end x chains a.b;"})
            expectRow(partDef("d", "D", compartment("members", entry)), Construct::KermlMemberInTypeNode);
        // a package has them
        EXPECT_EQ(lowered(diagram(package("p", "P", "") + "package-with-name-in-tab q { Q " +
                                  compartment("members", "step x; y chains a.b;") + " }\n")),
                  "package P;\npackage Q {\n    step x;\n    y chains a.b;\n}\n");
    }

    TEST(DiagramLoweringRules, AWordOfTheMultiplicityIsNoBareName) {
        expectRow("part-def v { «variation part def» V " + compartment("variants", "ordered;") + " }\n",
                  Construct::VariantWithoutElementKeyword);
    }

    /// A member that the diagram only repeats, or whose name follows from a redefinition, shadows all the same.
    TEST(DiagramLoweringRules, ImpliedNamesShadow) {
        const std::string base = package("p", "P", partDef("x", "X")) + partDef("bb", "BB") + partDef("b", "B") +
                                 "part y { «part» y }\n";
        const auto inC = [&base](const std::string& contents) {
            return base + partDef("c", "C", contents) +
                   "owned-membership (y -> c)\ndefinition (y -> x)\n";
        };
        for (const std::string& contents :
             std::vector<std::string>{compartment("parts", "^ P : BB;"), compartment("parts", ":>> B::P;"), compartment("members", "part :>> B::P;"),
              compartment("members", "^ part P : BB;"), "general-compartment { part i { «part» ^P : BB } }",
              "general-compartment { part i { «part» :>> B::P } }",               compartment("members", "part redefines B::'P' [2];")})
            expectRow(inC(contents), Construct::ShadowedQualifiedName);
        // named by a redefinition edge
        expectRow(base + partDef("c", "C", "general-compartment { part i { «part» } }") +
                          "part o { «part» P }\nowned-membership (o -> b)\nredefinition (i -> o)\n"
                          "owned-membership (y -> c)\ndefinition (y -> x)\n",
                  Construct::ShadowedQualifiedName);
        // neither a duplicate of a declaration, nor a shadow of the element's own reference
        EXPECT_TRUE(unsupportedRows(partDef("d", "D", compartment("parts", "P : D; :>> P;"))).empty());
        EXPECT_EQ(lowered(diagram("part a { «part» a }\n" + partDef("d", "D", "general-compartment { part i { «part» } }") +
                                  "reference-subsetting (i -> a)\n")),
                  "part a;\npart def D {\n    part ::> a;\n}\n");
    }

    /// `P::X` must not be taken for `BB::X`, where `BB` types a member `P`.
    std::string shadowBase() {
        return package("p", "P", partDef("x", "X")) + partDef("bb", "BB") +
               partDef("b", "B", compartment("parts", "P : BB; q;"));
    }

    std::vector<std::string> modelFacts(const std::string& text) {
        const auto parsed = Parser::parseSysMLv2(text, "diagram", true);
        EXPECT_EQ(errorsOf(parsed.second), std::vector<std::string>()) << text;
        return GraphicalTest::ModelFacts::of(parsed.first);
    }

    bool holds(const std::vector<std::string>& facts, const std::string& fact) {
        return std::find(facts.begin(), facts.end(), fact) != facts.end();
    }

    TEST(DiagramLoweringRules, OnlyARedefinitionNamesAUsage) {
        const std::string use = "part k { «part» k }\nowned-membership (k -> o)\ndefinition (k -> x)\n";
        for (const std::string& entry : std::vector<std::string>{"part ::> B::q :>> B::P;", "part :>> B::P ::> B::q;",
                                                                "part references B::q redefines B::P;"})
            expectRow(shadowBase() + partDef("o", "O", compartment("members", entry)) + use,
                      Construct::ShadowedQualifiedName);
        // the same with edges, the reference subsetting written first
        expectRow(shadowBase() +
                          partDef("o", "O", "general-compartment { part i { «part» } }") +
                          partDef("h", "H") + "part q { «part» Q }\npart m { «part» P }\nowned-membership (q -> b)\n"
                          "owned-membership (m -> h)\n"
                          "reference-subsetting (i -> q)\nredefinition (i -> m)\n" +
                          use,
                  Construct::ShadowedQualifiedName);

        // a reference subsetting names nothing: neither a sibling nor the other unnamed usage is shadowed
        const std::string base = "part a { «part» a }\n" +
                                 partDef("d", "D", "general-compartment { part n { «part» } part m { «part» } }");
        EXPECT_EQ(lowered(diagram(base + "reference-subsetting (n -> a)\nsubsetting (m -> a)\n")),
                  "part a;\npart def D {\n    part ::> a;\n    part :> a;\n}\n");
        const std::string text = lowered(diagram(base + "reference-subsetting (n -> a)\nreference-subsetting (m -> a)\n"));
        EXPECT_EQ(text, "part a;\npart def D {\n    part ::> a;\n    part ::> a;\n}\n");
        EXPECT_TRUE(holds(modelFacts(text), "reference-subsetting D::_ -> a"));
    }

    TEST(DiagramLoweringRules, SiblingsMayRedefineTheSameElement) {
        const std::string base = "part a { «part» a }\n" +
                                 partDef("d", "D", "general-compartment { part n { «part» } part m { «part» } }");
        const std::string text = lowered(diagram(base + "redefinition (n -> a)\nredefinition (m -> a)\n"));
        EXPECT_EQ(text, "part a;\npart def D {\n    part :>> a;\n    part :>> a;\n}\n");
        const auto facts = modelFacts(text);
        EXPECT_EQ(std::count(facts.begin(), facts.end(), "redefinition D::_ -> a"), 2);
        // any other specialization of one of them would find the sibling
        expectRow(base + "redefinition (n -> a)\nredefinition (m -> a)\nsubsetting (n -> a)\n",
                  Construct::ShadowedQualifiedName);
    }

    /// `C` specializes `B`, which has a member `P`: seen from `C`, `P::X` starts there.
    TEST(DiagramLoweringRules, InheritedMembersOfTheDiagramShadow) {
        const std::string use = "part k { «part» k }\nowned-membership (k -> c)\ndefinition (k -> x)\n";
        const std::string base = shadowBase() + partDef("c", "C");
        for (const std::string& relation : std::vector<std::string>{"subclassification (c -> b)\n"})
            expectRow(base + relation + use, Construct::ShadowedQualifiedName);
        expectRow(shadowBase() + partDef("c", "C", compartment("relationships", "specializes B;")) + use,
                  Construct::ShadowedQualifiedName);
        // transitively, and through usages: typed, subsetting, redefining, reference subsetting
        expectRow(shadowBase() + partDef("e", "E") + partDef("c", "C") + "subclassification (e -> b)\n" +
                          "subclassification (c -> e)\n" + use,
                  Construct::ShadowedQualifiedName);
        for (const std::string edge : {"subsetting", "redefinition", "reference-subsetting"})
            expectRow(shadowBase() + "part u { «part» u }\npart c { «part» c }\ndefinition (u -> b)\n" + edge +
                              " (c -> u)\n" + use,
                      Construct::ShadowedQualifiedName);
        for (const std::string entry : {"defined by B;", "subsets u;"})
            expectRow(shadowBase() + "part u { «part» u }\ndefinition (u -> b)\npart c { «part» c " +
                              compartment("relationships", entry) + " }\n" + use,
                      Construct::ShadowedQualifiedName);

        // what is inherited from BB is not `P`, and without the specialization nothing is inherited
        EXPECT_TRUE(unsupportedRows(base + "subclassification (c -> bb)\n" + use).empty());
        EXPECT_TRUE(unsupportedRows(base + use).empty());
        // the specialization itself is named outside of the body
        EXPECT_TRUE(unsupportedRows(base + "subclassification (c -> b)\n").empty());
    }

    TEST(DiagramLoweringRules, CyclicSpecializationsEnd) {
        const std::string base = shadowBase() + partDef("c", "C") + partDef("e", "E") +
                                 "subclassification (c -> e)\nsubclassification (e -> c)\n"
                                 "part k { «part» k }\nowned-membership (k -> c)\ndefinition (k -> x)\n";
        EXPECT_TRUE(unsupportedRows(base).empty());
        expectRow(base + "subclassification (e -> b)\n", Construct::ShadowedQualifiedName);
    }

    TEST(DiagramLoweringRules, NamesOfUnnamedInheritedNodesAndDirectedEntriesShadow) {
        const std::string use = "part k { «part» k }\nowned-membership (k -> o)\ndefinition (k -> x)\n";
        // an unnamed `^` node: by its text and by an edge
        expectRow(shadowBase() + partDef("o", "O", "general-compartment { part i { «part» ^ :>> B::P } }") + use,
                  Construct::ShadowedQualifiedName);
        const auto rows = unsupportedRows(shadowBase() + partDef("o", "O", "general-compartment { part i { «part» ^ } }") +
                                          partDef("h", "H") + "part m { «part» P }\nowned-membership (m -> h)\n"
                                                             "redefinition (i -> m)\n" + use);
        ASSERT_EQ(rows.size(), 2u);
        EXPECT_NE(rows[0].find(mappingOf(Construct::EdgeAtInheritedNode).key), std::string::npos) << rows[0];
        EXPECT_NE(rows[1].find(mappingOf(Construct::ShadowedQualifiedName).key), std::string::npos) << rows[1];
        expectRow(shadowBase() + partDef("o", "O", compartment("directed-features", "in :>> B::P;")) + use,
                  Construct::ShadowedQualifiedName);
        expectRow(shadowBase() + partDef("o", "O", compartment("directed-features", "out part redefines B::P;")) + use,
                  Construct::ShadowedQualifiedName);
    }

    /// A generous bound: the run time must not grow quadratically with a chain of redefinitions.
    TEST(DiagramLowering, ManyUnnamedUsagesInAChain) {
        constexpr size_t Count = 20000;
        std::string body;
        for (size_t i = 0; i < Count; ++i) body += "part n" + std::to_string(i) + " { «part» }\n";
        for (size_t i = 1; i < Count; ++i)
            body += "redefinition (n" + std::to_string(i) + " -> n" + std::to_string(i - 1) + ")\n";
        const DiagramGraph graph = read(diagram(body));
        const auto start = std::chrono::steady_clock::now();
        const LoweringResult result = lowerDiagram(graph);
        const auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - start);
        EXPECT_FALSE(result.diagnostics.empty());
        EXPECT_LT(elapsed.count(), 8);
    }

    TEST(DiagramLoweringRules, EveryNamespaceAroundAReferenceShadows) {
        const std::string target = partDef("a", "A");
        // two levels out
        expectRow(target + package("p", "P", partDef("s", "A") +
                                                    package("q", "Q", "part x { «part» x }\n")) +
                          "definition (x -> a)\n",
                  Construct::ShadowedQualifiedName);
        const std::string inner = package("p", "P", partDef("s", "A") + "comment-with-keyword n { «comment» N /* n */ }\n");
        expectRow(target + inner + "annotation-link (n -> a)\n", Construct::ShadowedQualifiedName);
    }

    TEST(DiagramLoweringRules, AliasTargetsAndImportedNamesAreShadowed) {
        const std::string outer = "package-with-name-inside o { O }\n";
        // the supplier of a dependency, seen from the namespace it is written in
        expectRow(outer + "package-with-name-inside z { Z }\n" +
                          package("p", "P", "package-with-name-inside s { O }\nbinary-dependency (z -> o)\n"),
                  Construct::ShadowedQualifiedName);
        expectRow(outer + package("p", "P", "package-with-name-inside s { O }\n") + "import (p -> o) { «import» }\n",
                  Construct::ShadowedQualifiedName);
        expectRow(partDef("t", "T", "«alias» P::U") + package("p", "P", partDef("s", "T")),
                  Construct::ShadowedQualifiedName);
    }

    TEST(DiagramLoweringRules, WhatMakesTwoRepetitions) {
        const std::string two = "package-with-name-inside a { A }\npackage-with-name-inside b { B }\n";
        EXPECT_EQ(lowered(diagram(two + "binary-dependency (a -> b) { x }\nbinary-dependency (a -> b) { y }\n")),
                  "package A;\npackage B;\ndependency x from A to B;\ndependency y from A to B;\n");
        EXPECT_EQ(lowered(diagram(two + "binary-dependency (a -> b)\n" + package("p", "P", "binary-dependency (a -> b)\n"))),
                  "package A;\npackage B;\ndependency A to B;\npackage P {\n    dependency A to B;\n}\n");
        EXPECT_EQ(lowered(diagram(two + "import (a -> b) { «public import» }\nimport (a -> b) { «import» }\n"
                                  "top-level-import (a -> b) { «import»* }\n")),
                  "package A {\n    public import B;\n    private import B;\n    private import B::*;\n}\npackage B;\n");
    }

    TEST(DiagramLoweringRules, AnnotationsAndNames) {
        // an ownership edge that agrees with the placement is fine
        EXPECT_EQ(lowered(diagram(partDef("a", "A") + "documentation-node d { «doc» /* d */ }\nannotation-link (d -> a)\n"
                                  "package-with-name-inside p { P }\n")),
                  "part def A {\n    doc /* d */\n}\npackage P;\n");
        EXPECT_EQ(lowered(diagram("package-with-name-inside p { P }\ndocumentation-node d { «doc» /* d */ }\n"
                                  "annotation-link (d -> p)\nowned-membership (d -> p)\n")),
                  "package P {\n    doc /* d */\n}\n");
        // names of dots and of documentation compartments are declarations
        expectRow("package-with-name-inside a { A }\npackage-with-name-inside b { B }\nn-ary-association-dot d { A }\n"
                  "n-ary-dependency-client-link (a -> d)\nn-ary-dependency-client-link (b -> d)\n"
                  "n-ary-dependency-supplier-link (d -> b)\n",
                  Construct::DuplicateDeclaration);
        expectRow(partDef("a", "A", compartment("documentation", "x /* d */") + " " + compartment("parts", "x;")),
                  Construct::DuplicateDeclaration);
        // an annotation is no namespace for an alias
        expectRow(partDef("a", "A", "«alias» A::D::y") + "documentation-node d { «doc» D /* d */ }\nannotation-link (d -> a)\n",
                  Construct::AliasUnknownNamespace);
        // a bare variant declares nothing
        EXPECT_TRUE(unsupportedRows("part-def v { «variation part def» V " + compartment("variants", "x; part x;") + " }\n")
                            .empty());
        expectRow("package-with-name-inside a { A }\npackage-with-name-inside b { B }\n"
                  "n-ary-association-dot d { A::x }\nn-ary-dependency-client-link (a -> d)\n"
                  "n-ary-dependency-client-link (b -> d)\nn-ary-dependency-supplier-link (d -> b)\n",
                  Construct::DependencyQualifiedName);
        // unsupported edges at unusable ends are reported for what they are
        EXPECT_EQ(unsupportedRows("package-with-name-inside a { A }\nimported-package-with-name-inside i { A }\n"
                                  "unowned-membership (i -> a)\n"),
                  Rows{"4 edge:unowned-membership"});
    }

    TEST(DiagramLoweringRules, InsertedWords) {
        EXPECT_EQ(lowered(diagram("part-ref r { «constant part» r }\n")), "constant ref part r;\n");
        EXPECT_EQ(lowered(diagram(partDef("d", "D", compartment("parts", "/ derived x : D;") + " " +
                                                            compartment("members", "/ derived part y;") + " " +
                                                            compartment("features", "end #m z : D;")))),
                  "part def D {\n    derived part x : D;\n    derived part y;\n    end #m z : D;\n}\n");
    }

    TEST(DiagramLoweringRules, EntriesOfSpecialNodes) {
        expectRow("part-def v { «variation part def» V " + compartment("directed-features", "in variant x;") + " }\n",
                  Construct::DirectedVariant);
        // only the edge is wrong: the member of a feature membership is no variant
        expectRow("part-def v { «variation part def» V }\nenumeration e { «enum» x }\n"
                  "composite-feature-membership (e -> v)\n",
                  Construct::FeatureMembershipIntoVariation);
        // what is inside an inherited node is reported with that node only
        expectRow("part i { «part» ^p general-compartment { part j { «part» ^q } } }\npart k { «part» k }\n"
                  "subsetting (k -> j)\n",
                  Construct::InheritedNodeContents);
        expectRow("part-def v { «variation part def» V " + compartment("members", "part x;") + " }\n",
                  Construct::VariationCompartmentUsage);
        expectRow(partDef("d", "D", compartment("members", "/ end part x;")), Construct::RefOrDerivedOnEnd);
        expectRow("package-with-name-in-tab p { P " + compartment("members", "/ step x;") + " }\n",
                  Construct::DerivedNotPossible);
        expectRow(partDef("d", "D", compartment("directed-features", "in variant part x;")),
                  Construct::VariantOutsideVariation);
        // a definition in a variation is no variant
        EXPECT_EQ(lowered(diagram("part-def v { «variation part def» V general-compartment { part-def d { «part def» D } } }\n")),
                  "variation part def V {\n    part def D;\n}\n");
    }

    /// Edges and entries are appended in the order in which they are written.
    TEST(DiagramLoweringRules, ClausesKeepTheSourceOrder) {
        EXPECT_EQ(lowered(diagram(partDef("a", "A") + "part x { «part» x }\npart y { «part» y }\n" +
                                  "part u { «part» u }\nsubsetting (u -> x)\n" +
                                  "part w { «part» w " + compartment("relationships", "defined by A; subsets x;") + " }\n" +
                                  "subsetting (w -> y)\ndefinition (u -> a)\n")),
                  "part def A;\npart x;\npart y;\npart u :> x : A;\npart w : A :> x :> y;\n");
        EXPECT_EQ(lowered(diagram("part x { «part» x }\npart y { «part» y }\npart u { «part» u }\nsubsetting (u -> y)\n"
                                  "part-def d { «part def» D general-compartment { part i { «part» i } } }\n"
                                  "part w { «part» w general-compartment { part j { «part» j } } }\n")),
                  "part x;\npart y;\npart u :> y;\npart def D {\n    part i;\n}\npart w {\n    part j;\n}\n");
    }

    /// Equivalent names that are written differently are not recognized as one (README, section 4).
    TEST(DiagramLoweringRules, DifferentlyWrittenNamesAreWrittenTwice) {
        EXPECT_EQ(lowered(diagram(package("p", "P", partDef("x", "X") + "part a { «part» a " +
                                                            compartment("relationships", "defined by X;") + " }\n") +
                                  "definition (a -> x)\n")),
                  "package P {\n    part def X;\n    part a : X : P::X;\n}\n");
    }

    // ----------------------------------------------------------------------------------------------------- position map

    TEST(DiagramLoweringPositions, VerbatimPiecesMapCharacterByCharacter) {
        const std::string source = diagram(
                "    part-def 'ä€𝄞' { «part def» 'Ünit' members-compartment { attribute 'näme' :\n"
                "        String = \"ü\"; } }\n");
        const LoweringResult result = lower(source);
        ASSERT_TRUE(result.diagnostics.empty()) << describe(result.diagnostics);
        for (const std::string marker : {"'Ünit'", "nit", "attribute 'näme'", "me' :", "String", "\"ü\""})
            expectSource(result.positions, at(result.text, marker), at(source, marker));
        expectSource(result.positions, at(result.text, "part def"), at(source, "part def"));
    }

    TEST(DiagramLoweringPositions, InsertedWordsSplitAVerbatimPiece) {
        const std::string source = diagram("part-def d { «part def» T parts-compartment { / in abstract part4 : T; } }\n"
                                           "part-ref r { «abstract individual part» p : T }\n");
        const LoweringResult result = lower(source);
        ASSERT_TRUE(result.diagnostics.empty()) << describe(result.diagnostics);
        expectSource(result.positions, at(result.text, "in derived"), at(source, "in abstract"));
        expectSource(result.positions, at(result.text, "derived"), at(source, "/ in"));
        expectSource(result.positions, at(result.text, "abstract part part4"), at(source, "abstract part4"));
        expectSource(result.positions, at(result.text, "part4"), at(source, "part4"));
        expectSource(result.positions, at(result.text, "individual"), at(source, "individual"));
        expectSource(result.positions, at(result.text, "ref"), at(source, "part-ref r"));
    }

    TEST(DiagramLoweringPositions, InsertedTextMapsToItsElement) {
        const std::string source = diagram("    part-def a { «part def» A }\n"
                                           "    part-def b { «part def» B }\n"
                                           "    subclassification e (b -> a)\n"
                                           "    package-with-name-inside p { P }\n");
        const LoweringResult result = lower(source);
        ASSERT_EQ(result.text, "part def A;\npart def B :> A;\npackage P;\n");
        expectSource(result.positions, at(result.text, ";"), at(source, "part-def a"));
        expectSource(result.positions, at(result.text, ":>"), at(source, "subclassification"));
        expectSource(result.positions, at(result.text, "A", 1), at(source, "a)"));
        expectSource(result.positions, at(result.text, "package"), at(source, "package-with-name-inside"));
        expectSource(result.positions, at(result.text, "P;"), at(source, "P }"));
        // first and last character, and positions outside the text
        expectSource(result.positions, {1, 0}, at(source, "part def"));
        expectSource(result.positions, {3, 9}, at(source, "package-with-name-inside"));
        expectSource(result.positions, {3, 100}, at(source, "package-with-name-inside"));
        expectSource(result.positions, {100, 0}, at(source, "package-with-name-inside"));
        expectSource(result.positions, {0, 0}, at(source, "part def"));
    }

    TEST(DiagramLoweringPositions, VerbatimTextAtTheEnd) {
        const std::string source = diagram("comment-without-keyword c { /* first\nsecönd */ }\n");
        const LoweringResult result = lower(source);
        ASSERT_EQ(result.text, "/* first\nsecönd */\n");
        expectSource(result.positions, at(result.text, "/*"), at(source, "/*"));
        expectSource(result.positions, at(result.text, "cönd"), at(source, "cönd"));
        expectSource(result.positions, at(result.text, "*/"), at(source, "*/"));
    }

    TEST(DiagramLoweringPositions, GeneratedNamesMapToTheEdgeEndThatNamesTheElement) {
        const std::string source = diagram("part-def alpha { «part def» A }\n"
                                           "part-def beta { «part def» B }\n"
                                           "subclassification (beta -> alpha)\n"
                                           "binary-dependency (beta -> alpha)\n"
                                           "package-with-name-inside pack { P }\n"
                                           "package-with-name-inside other { Q }\n"
                                           "import (pack -> other) { «import» }\n"
                                           "comment-with-keyword note { «comment» N /* n */ }\n"
                                           "annotation-link (note -> alpha)\n"
                                           "n-ary-association-dot dot\n"
                                           "n-ary-dependency-client-link (alpha -> dot)\n"
                                           "n-ary-dependency-client-link (beta -> dot)\n"
                                           "n-ary-dependency-supplier-link (dot -> other)\n");
        const LoweringResult result = lower(source);
        ASSERT_TRUE(result.diagnostics.empty()) << describe(result.diagnostics);
        const std::string& text = result.text;
        // the clause, both ends of the dependency, the import, `about` and the n-ary ends
        expectSource(result.positions, at(text, ":> A"), at(source, "subclassification"));
        expectSource(result.positions, {at(text, ":> A").line, at(text, ":> A").column + 3}, at(source, "alpha)"));
        const SourcePosition dependency = at(text, "dependency B to A");
        expectSource(result.positions, {dependency.line, dependency.column + 11}, at(source, "beta -> alpha", 1));
        expectSource(result.positions, {dependency.line, dependency.column + 16}, at(source, "alpha)", 1));
        expectSource(result.positions, at(text, "Q;"), at(source, "other)"));
        expectSource(result.positions, at(text, "A /* n */"), at(source, "alpha)", 2));
        const SourcePosition nary = at(text, "dependency A, B to Q");
        expectSource(result.positions, {nary.line, nary.column + 11}, at(source, "alpha -> dot"));
        expectSource(result.positions, {nary.line, nary.column + 14}, at(source, "beta -> dot"));
        expectSource(result.positions, {nary.line, nary.column + 19}, at(source, "other)", 1));
    }

    /**
     * An edge can only name elements of the diagram, so the text is damaged here: the declaration of the target is renamed
     * (keeping all positions), and the parser reports the generated reference.
     */
    TEST(DiagramLoweringPositions, AnUnresolvedNameOfAnEdgeIsReportedAtItsIdentifier) {
        const std::string source = diagram("part-def target { «part def» X }\n"
                                           "part n { «part» a }\n"
                                           "package-with-name-inside p { P }\n"
                                           "definition (n -> target)\n"
                                           "binary-dependency (p -> target)\n");
        const LoweringResult result = lower(source);
        ASSERT_TRUE(result.diagnostics.empty()) << describe(result.diagnostics);
        std::string text = result.text;
        text.replace(text.find("part def X;"), 11, "part def Y;");
        const auto parsed = Parser::parseSysMLv2(text, "diagram", true);
        ASSERT_EQ(parsed.second.size(), 2u) << text;
        std::vector<std::pair<size_t, size_t>> found;
        for (const auto& error : parsed.second) {
            const auto position = result.positions.toSource(static_cast<size_t>(error->getLine()),
                                                            static_cast<size_t>(error->getColumn()));
            ASSERT_TRUE(position.has_value());
            found.emplace_back(position->line, position->column);
        }
        std::sort(found.begin(), found.end());
        const SourcePosition clause = at(source, "target)");
        const SourcePosition dependency = at(source, "target)", 1);
        EXPECT_EQ(found, (std::vector<std::pair<size_t, size_t>>{{clause.line, clause.column},
                                                                 {dependency.line, dependency.column}}));
    }

    TEST(DiagramLoweringPositions, ClosingBracesAndLaterLinesBelongToTheirElement) {
        const std::string source = diagram("    package-with-name-in-tab p { P general-view {\n"
                                           "        part-def a { «part def» A } } }\n");
        const LoweringResult result = lower(source);
        ASSERT_EQ(result.text, "package P {\n    part def A;\n}\n");
        expectSource(result.positions, {3, 0}, at(source, "package-with"));
        expectSource(result.positions, {2, 4}, at(source, "part def"));
    }

    TEST(DiagramLoweringPositions, ErrorsOfTheTextualParserPointIntoTheDiagram) {
        const std::vector<std::string> sources = {
                diagram("    part a {\n        «part» x : Missing\n    }\n"),
                diagram("    part a {\n        «part» x\n        relationships-compartment { defined by Missing; }\n    }\n"),
                diagram("    part-def a { «part def» A\n        attributes-compartment { y : Missing; } }\n")};
        for (const std::string& source : sources) {
            SCOPED_TRACE(source);
            const LoweringResult result = lower(source);
            ASSERT_TRUE(result.diagnostics.empty()) << describe(result.diagnostics);
            const auto parsed = Parser::parseSysMLv2(result.text, "diagram", true);
            ASSERT_FALSE(parsed.second.empty()) << result.text;
            const auto& error = parsed.second.front();
            ASSERT_GE(error->getLine(), 1) << error->description();
            expectSource(result.positions, {static_cast<size_t>(error->getLine()), static_cast<size_t>(error->getColumn())},
                         at(source, "Missing"));
        }
    }
}
