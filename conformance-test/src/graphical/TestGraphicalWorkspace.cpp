//
// Tests of diagram sources (.sysmlg) in Workspace and Parser: selection of the language, the model, resolution across sources,
// positions of errors in the diagram, limits and XMI.
//
#include <gtest/gtest.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <regex>
#include <sstream>
#include <string>
#include <thread>
#include <tuple>
#include <vector>

#include <sysmlv2/Parser.h>
#include <sysmlv2/Workspace.h>
#include <sysmlv2/detail/WorkspaceTesting.h>
#include <sysmlv2/graphical/DiagramLowering.h>
#include <sysmlv2/graphical/DiagramReader.h>

#include "ModelFacts.h"

using SysMLv2::Files::ErrorType;
using SysMLv2::Files::ParseCancelled;
using SysMLv2::Files::Parser;
using SysMLv2::Files::ParserError;
using SysMLv2::Files::ParseTimeout;
using SysMLv2::Files::SourceLanguage;
using SysMLv2::Files::Workspace;
namespace Graphical = SysMLv2::Files::Graphical;

namespace {

    namespace fs = std::filesystem;
    using Errors = std::vector<std::shared_ptr<ParserError>>;

    const fs::path LOWERED_EXAMPLES = fs::path(CONFORMANCE_GRAPHICAL_DIR) / "lowering";

    std::string diagram(const std::string& body) { return "diagram general-view {\n" + body + "}\n"; }

    const std::string SIMPLE_DIAGRAM = diagram("part-def n1 { «part def» Engine }\n");
    const std::string SIMPLE_TEXT = "part def Engine;\n";

    std::string readFile(const fs::path& path) {
        std::ifstream in(path, std::ios::binary);
        std::stringstream buffer;
        buffer << in.rdbuf();
        return buffer.str();
    }

    void writeFile(const fs::path& path, const std::string& text) {
        std::ofstream out(path, std::ios::binary);
        out << text;
    }

    /// A directory of its own for one test, removed afterwards.
    struct TemporaryDirectory {
        fs::path path;
        TemporaryDirectory() {
            static std::atomic<unsigned> next{0};
            path = fs::temp_directory_path() / ("sysmlg-test-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) +
                                                "-" + std::to_string(next++));
            fs::create_directories(path);
        }
        ~TemporaryDirectory() {
            std::error_code ignored;
            fs::remove_all(path, ignored);
        }
    };

    std::string describe(const Errors& errors) {
        std::string result;
        for (const auto& error : errors) {
            result += error->getSource() + ":" + std::to_string(error->getLine()) + ":" + std::to_string(error->getColumn()) + " " +
                      error->description() + "\n";
        }
        return result;
    }

    struct Position {
        int line = 0;
        int column = 0;
    };

    /// Where the @p occurrence-th @p needle starts: 1-based line, 0-based column in code points; a byte order mark does not count.
    Position positionOf(const std::string& text, const std::string& needle, size_t occurrence = 1) {
        size_t offset = std::string::npos;
        for (size_t i = 0; i < occurrence; ++i) offset = text.find(needle, offset == std::string::npos ? 0 : offset + 1);
        EXPECT_NE(offset, std::string::npos) << needle;
        Position position{1, 0};
        for (size_t i = text.rfind("\xEF\xBB\xBF", 0) == 0 ? 3 : 0; i < offset && i < text.size(); ++i) {
            if (text[i] == '\n') {
                ++position.line;
                position.column = 0;
            } else if ((static_cast<unsigned char>(text[i]) & 0xC0) != 0x80) {
                ++position.column;
            }
        }
        return position;
    }

    void expectAt(const ParserError& error, const std::string& text, const std::string& needle, size_t occurrence = 1) {
        const Position expected = positionOf(text, needle, occurrence);
        EXPECT_EQ(error.getLine(), expected.line) << error.getColumn() << " " << needle << "\n" << text;
        EXPECT_EQ(error.getColumn(), expected.column) << needle << "\n" << text;
    }

    bool isSyntaxError(const std::shared_ptr<ParserError>& error) { return error->errorType() == ErrorType::SYNTAX_ERROR; }

    std::vector<std::string> facts(const Workspace& workspace) { return GraphicalTest::ModelFacts::of(workspace.elements()); }

    std::vector<std::string> unresolvedNames(const Workspace& workspace) {
        std::vector<std::string> names;
        for (const auto& reference : workspace.unresolvedReferences()) names.push_back(reference.name);
        std::sort(names.begin(), names.end());
        return names;
    }

    bool declares(const std::vector<std::shared_ptr<KerML::Entities::Element>>& elements, const std::string& path) {
        return GraphicalTest::ModelFacts::namedElements(elements).count(path) != 0;
    }

    // ---- selection ------------------------------------------------------------------------------------------------------------

    TEST(GraphicalWorkspace, TheExtensionSelectsTheDiagramReader) {
        Workspace workspace;
        workspace.addText(SIMPLE_DIAGRAM, "x.sysmlg");
        EXPECT_TRUE(workspace.errors().empty()) << describe(workspace.errors());
        EXPECT_EQ(workspace.loweredText(0).find("part def Engine"), 0u) << workspace.loweredText(0);
        EXPECT_TRUE(declares(workspace.elements(), "Engine"));
    }

    TEST(GraphicalWorkspace, AnExplicitLanguageBeatsTheExtensionInBothDirections) {
        Workspace workspace;
        workspace.addText(SIMPLE_DIAGRAM, "x.sysml", SourceLanguage::SysMLGraphical);
        workspace.addText("part def Wheel;", "y.sysmlg", SourceLanguage::SysML);
        workspace.addText("package P;", "z.sysmlg", SourceLanguage::KerML);
        EXPECT_TRUE(workspace.errors().empty()) << describe(workspace.errors());
        EXPECT_FALSE(workspace.loweredText(0).empty());
        EXPECT_TRUE(workspace.loweredText(1).empty());
        EXPECT_TRUE(declares(workspace.elements(), "Engine"));
        EXPECT_TRUE(declares(workspace.elements(), "Wheel"));
    }

    TEST(GraphicalWorkspace, TheWrongLanguageGivesSyntaxErrorsOfTheSelectedParser) {
        Workspace workspace;
        workspace.addText(SIMPLE_DIAGRAM, "x.sysml");
        workspace.addText(SIMPLE_TEXT, "y.sysmlg");
        ASSERT_FALSE(workspace.errors(0).empty());
        EXPECT_TRUE(isSyntaxError(workspace.errors(0).front()));
        ASSERT_FALSE(workspace.errors(1).empty());
        EXPECT_TRUE(isSyntaxError(workspace.errors(1).front()));
        // the diagram reader expects `diagram`, the textual parser does not know it
        EXPECT_NE(workspace.errors(1).front()->description().find("diagram"), std::string::npos) << describe(workspace.errors(1));
        EXPECT_TRUE(workspace.elements(1).empty());
        EXPECT_EQ(workspace.errors(1).front()->getSource(), "y.sysmlg");
    }

    TEST(GraphicalWorkspace, TheOtherExtensionsBehaveAsBefore) {
        Workspace workspace;
        workspace.addText("part def A;", "a.sysml");
        workspace.addText("package B { class C; }", "b.kerml");
        workspace.addText(SIMPLE_TEXT, "c.txt");
        EXPECT_TRUE(workspace.errors().empty()) << describe(workspace.errors());
        for (const std::string name : {"d.sysmlx", "e.kermlx", "f.xmi"}) {
            const size_t index = workspace.addText("part def A;", name);
            ASSERT_FALSE(workspace.errors(index).empty()) << name;   // (read as XML)
            EXPECT_TRUE(workspace.elements(index).empty()) << name;
        }
        for (size_t i = 0; i < workspace.sourceCount(); ++i) EXPECT_TRUE(workspace.loweredText(i).empty()) << i;
    }

    TEST(GraphicalWorkspace, FilesDirectoriesAndReplaceSelectByLanguage) {
        const TemporaryDirectory directory;
        const fs::path diagramFile = directory.path / "d.sysmlg";
        writeFile(diagramFile, SIMPLE_DIAGRAM);
        writeFile(directory.path / "t.sysml", "part def Wheel;\n");

        const auto parsed = Parser::parseFile(diagramFile.string());
        EXPECT_TRUE(parsed.second.empty()) << describe(parsed.second);
        EXPECT_TRUE(declares(parsed.first, "Engine"));

        Workspace loaded;
        EXPECT_EQ(loaded.loadLibrary(directory.path.string()), 2u);
        EXPECT_TRUE(loaded.errors().empty()) << describe(loaded.errors());
        EXPECT_TRUE(declares(loaded.elements(), "Engine"));
        EXPECT_TRUE(declares(loaded.elements(), "Wheel"));
        EXPECT_EQ(loaded.addTexts({{SIMPLE_DIAGRAM, "other.sysmlg"}}).size(), 1u);
        EXPECT_FALSE(loaded.loweredText(2).empty());

        Workspace workspace;
        workspace.addText(SIMPLE_DIAGRAM, "x.sysmlg");
        workspace.addText(SIMPLE_DIAGRAM, "y.sysml", SourceLanguage::SysMLGraphical);
        for (size_t source = 0; source < 2; ++source) {
            workspace.replaceSource(source, diagram("part-def n1 { «part def» Gear }\n"));
            EXPECT_TRUE(workspace.errors(source).empty()) << describe(workspace.errors(source));
            EXPECT_TRUE(declares(workspace.elements(source), "Gear"));
        }
        workspace.replaceSource(0, "part def Text;", SourceLanguage::SysML);
        EXPECT_TRUE(workspace.errors(0).empty()) << describe(workspace.errors(0));
        EXPECT_TRUE(workspace.loweredText(0).empty());
        workspace.replaceSource(0, "part def Text2;");   // Auto keeps SysML, although the name ends in .sysmlg
        EXPECT_TRUE(workspace.errors(0).empty()) << describe(workspace.errors(0));
    }

    TEST(GraphicalWorkspace, DiagramsAreAddedInParallel) {
        Workspace workspace;
        std::vector<SysMLv2::Files::TextInput> inputs;
        for (int i = 0; i < 16; ++i) {
            inputs.push_back({diagram("part n1 { «part» p" + std::to_string(i) + " : Missing }\n"), std::to_string(i) + ".sysmlg"});
        }
        const auto indices = workspace.addTexts(std::move(inputs), 4);
        workspace.resolve();
        ASSERT_EQ(indices.size(), 16u);
        for (const size_t source : indices) {
            EXPECT_TRUE(workspace.errors(source).empty()) << describe(workspace.errors(source));
            ASSERT_EQ(workspace.unresolvedAsWarnings(source).size(), 1u);
            EXPECT_EQ(workspace.unresolvedAsWarnings(source)[0]->getLine(), 2);
        }
    }

    TEST(GraphicalWorkspace, AMissingDiagramFileIsOneError) {
        Workspace workspace;
        workspace.addFile("/nonexistent/x.sysmlg");
        ASSERT_EQ(workspace.errors(0).size(), 1u);
        EXPECT_TRUE(workspace.loweredText(0).empty());
        EXPECT_THROW(static_cast<void>(workspace.loweredText(1)), std::out_of_range);
    }

    // ---- the model ------------------------------------------------------------------------------------------------------------

    TEST(GraphicalWorkspace, EveryLoweringExampleGivesTheModelOfItsExpectedText) {
        std::vector<fs::path> files;
        for (const auto& entry : fs::directory_iterator(LOWERED_EXAMPLES)) {
            if (entry.path().extension() == ".sysmlg") files.push_back(entry.path());
        }
        ASSERT_GE(files.size(), 40u);
        for (const auto& file : files) {
            SCOPED_TRACE(file.filename().string());
            fs::path text = file;
            text.replace_extension(".sysml");
            Workspace fromDiagram;
            fromDiagram.addFile(file.string());
            fromDiagram.resolve();
            Workspace fromText;
            fromText.addFile(text.string());
            fromText.resolve();
            EXPECT_TRUE(fromDiagram.errors().empty()) << describe(fromDiagram.errors());
            EXPECT_EQ(facts(fromDiagram), facts(fromText));
            EXPECT_EQ(GraphicalTest::ModelFacts::namedElements(fromDiagram.elements()),
                      GraphicalTest::ModelFacts::namedElements(fromText.elements()));
            EXPECT_EQ(fromDiagram.elements().size(), fromText.elements().size());
            EXPECT_EQ(unresolvedNames(fromDiagram), unresolvedNames(fromText));
            EXPECT_EQ(fromDiagram.referenceCount(), fromText.referenceCount());
        }
    }

    // ---- resolution across sources --------------------------------------------------------------------------------------------

    TEST(GraphicalWorkspace, DiagramsAndTextsResolveEachOther) {
        Workspace workspace;
        workspace.addText("package T { part def Engine; }\npackage U { private import D::*; part spare : Drawn; }\n", "t.sysml");
        workspace.addText(diagram("package-with-name-in-tab p { D general-view {\n"
                                  "  part-def n1 { «part def» Drawn }\n"
                                  "  part n2 { «part» engine : T::Engine }\n"
                                  "} }\n"),
                          "d.sysmlg");
        workspace.resolve();
        EXPECT_TRUE(workspace.errors().empty()) << describe(workspace.errors());
        EXPECT_TRUE(workspace.unresolvedReferences().empty()) << describe(workspace.unresolvedAsWarnings(0))
                                                              << describe(workspace.unresolvedAsWarnings(1));
        const auto lines = facts(workspace);
        const auto has = [&](const std::string& fact) { return std::find(lines.begin(), lines.end(), fact) != lines.end(); };
        std::string all;
        for (const auto& line : lines) all += line + "\n";
        EXPECT_TRUE(has("typing U::spare -> D::Drawn")) << all;
        EXPECT_TRUE(has("typing D::engine -> T::Engine")) << all;
    }

    TEST(GraphicalWorkspace, ADiagramResolvesTypesOfTheStandardLibrary) {
        const std::string text = diagram("part-def n1 { «part def» A attributes-compartment { x : ScalarValues::Real; } }\n");
        Workspace without;
        without.addText(text, "d.sysmlg");
        without.resolve();
        EXPECT_EQ(unresolvedNames(without), std::vector<std::string>{"ScalarValues::Real"});

        // (the data types of the kernel library are enough here; the whole standard library only makes the test slow)
        Workspace workspace;
        ASSERT_EQ(workspace.loadLibrary(std::string(SYSML_LIBRARY_DIR) + "/KerML/DataTypes"), 3u);
        const size_t source = workspace.addText(text, "d.sysmlg", SourceLanguage::Auto, 1);
        workspace.resolve();
        EXPECT_TRUE(workspace.errors(source).empty()) << describe(workspace.errors(source));
        EXPECT_TRUE(workspace.unresolvedAsWarnings(source).empty()) << describe(workspace.unresolvedAsWarnings(source));
        const auto lines = GraphicalTest::ModelFacts::of(workspace.elements(source));
        EXPECT_EQ(std::count(lines.begin(), lines.end(), "typing A::x -> ScalarValues::Real"), 1);
    }

    // ---- the example of README.md ---------------------------------------------------------------------------------------------

    const fs::path README_EXAMPLE = fs::path(CONFORMANCE_GRAPHICAL_DIR) / "readme";

    std::string withoutCarriageReturns(std::string text) {
        text.erase(std::remove(text.begin(), text.end(), '\r'), text.end());
        return text;
    }

    TEST(GraphicalReadme, TheExampleIsTranslatedAndResolvesAsShown) {
        const std::string source = withoutCarriageReturns(readFile(README_EXAMPLE / "vehicle.sysmlg"));
        Workspace workspace;
        ASSERT_EQ(workspace.loadLibrary(std::string(SYSML_LIBRARY_DIR) + "/KerML/DataTypes"), 3u);
        const size_t index = workspace.addText(source, "vehicle.sysmlg", SourceLanguage::Auto, 1);
        workspace.resolve();
        EXPECT_TRUE(workspace.errors(index).empty()) << describe(workspace.errors(index));
        EXPECT_TRUE(workspace.unresolvedAsWarnings(index).empty()) << describe(workspace.unresolvedAsWarnings(index));
        EXPECT_EQ(workspace.loweredText(index), withoutCarriageReturns(readFile(README_EXAMPLE / "vehicle.sysml")));
    }

    TEST(GraphicalReadme, TheReadmeShowsTheTestedExample) {
        const std::string readme = withoutCarriageReturns(readFile(CONFORMANCE_README));
        for (const char* name : {"vehicle.sysmlg", "vehicle.sysml"}) {
            const std::string block = "```\n" + withoutCarriageReturns(readFile(README_EXAMPLE / name)) + "```\n";
            EXPECT_NE(readme.find(block), std::string::npos) << "README.md does not show " << name << " verbatim";
        }
    }

    // THE SLOW TEST of this suite: it parses the whole standard library (seconds in a release build, far longer in debug).
    TEST(GraphicalWorkspaceSlow, ADiagramPackageNamedLikeALibraryPackageKeepsItsElements) {
        Workspace workspace;
        ASSERT_GT(workspace.loadLibrary(SYSML_LIBRARY_DIR), 80u);
        const size_t source = workspace.addText(
                diagram("package-with-name-in-tab p { Parts general-view {\n"
                        "  part-def d { «part def» Engine attributes-compartment { mass : ScalarValues::Real; } }\n"
                        "  part n { «part» e : Parts::Engine }\n"
                        "} }\n"),
                "d.sysmlg", SourceLanguage::Auto, 1);
        const size_t example = workspace.addText(readFile(README_EXAMPLE / "vehicle.sysmlg"), "vehicle.sysmlg",
                                                 SourceLanguage::Auto, 1);
        workspace.resolve();
        for (const size_t index : {source, example}) {
            EXPECT_TRUE(workspace.errors(index).empty()) << describe(workspace.errors(index));
            EXPECT_TRUE(workspace.unresolvedAsWarnings(index).empty()) << describe(workspace.unresolvedAsWarnings(index));
        }
        const auto lines = GraphicalTest::ModelFacts::of(workspace.elements(source));
        std::string all;
        for (const auto& line : lines) all += line + "\n";
        // `Engine` exists in the diagram's package only: it is declared by the diagram's source and types `e`
        EXPECT_EQ(std::count(lines.begin(), lines.end(), "typing Parts::e -> Parts::Engine"), 1) << all;
        EXPECT_EQ(std::count(lines.begin(), lines.end(), "typing Parts::Engine::mass -> ScalarValues::Real"), 1) << all;
        EXPECT_TRUE(declares(workspace.elements(source), "Parts::Engine"));
    }

    // ---- positions ------------------------------------------------------------------------------------------------------------

    /// Parses @p text as a diagram and expects exactly one warning, for @p needle.
    void expectUnresolved(const std::string& text, const std::string& needle, size_t occurrence = 1) {
        SCOPED_TRACE(text);
        const auto parsed = Parser::parseSysMLv2Graphical(text, "d.sysmlg", true);
        ASSERT_EQ(parsed.second.size(), 1u) << describe(parsed.second);
        EXPECT_EQ(parsed.second[0]->errorType(), ErrorType::WARNING);
        EXPECT_EQ(parsed.second[0]->getSource(), "d.sysmlg");
        expectAt(*parsed.second[0], text, needle, occurrence);

        Workspace workspace;
        workspace.addText(text, "d.sysmlg");
        workspace.resolve();
        ASSERT_EQ(workspace.unresolvedReferences().size(), 1u);
        const Position expected = positionOf(text, needle, occurrence);
        EXPECT_EQ(workspace.unresolvedReferences()[0].line, expected.line);
        EXPECT_EQ(workspace.unresolvedReferences()[0].column, expected.column);
        EXPECT_TRUE(Parser::parseSysMLv2Graphical(text, "d.sysmlg").second.empty());
    }

    TEST(GraphicalWorkspace, UnresolvedNamesAreReportedWhereTheyAreWritten) {
        expectUnresolved(diagram("part n1 { «part» p : Missing }\n"), "Missing");
        expectUnresolved(diagram("part-def n1 { «part def» A\n  attributes-compartment { x; y : Missing; } }\n"), "Missing");
        // (a diagram has no alias entry of its own; aliases and imports are written in the body of an entry)
        expectUnresolved(diagram("part-def n1 { «part def» A\n  members-compartment { part p { alias B for Missing; } } }\n"), "Missing");
        // (the position of an import is that of the whole declaration)
        expectUnresolved(diagram("part-def n1 { «part def» A\n  members-compartment { part p { import Missing::*; } } }\n"), "import");
        expectUnresolved(diagram("part-def n1 { «part def» A\n  relationships-compartment { specializes Missing; } }\n"), "Missing");
    }

    TEST(GraphicalWorkspace, PositionsCountCodePointsAndIgnoreTheByteOrderMark) {
        const std::string oneLine = "diagram general-view { part n1 { «part» 'Ümläut €😀' : Missing } }";
        expectUnresolved("\xEF\xBB\xBF" + oneLine, "Missing");
        expectUnresolved(oneLine, "Missing");
        const std::string crlf = diagram("// ö €\r\n part n1 {\r\n «part»\r\n 'Ümläut €😀' : Missing }\r\n");
        expectUnresolved("\xEF\xBB\xBF" + crlf, "Missing");
    }

    TEST(GraphicalWorkspace, ASyntaxErrorInTheTextOfANode) {
        const std::string text = diagram("part n1 { «part» 'ä' : : B }\n");
        const auto parsed = Parser::parseSysMLv2Graphical(text, "d.sysmlg");
        ASSERT_FALSE(parsed.second.empty());
        EXPECT_TRUE(isSyntaxError(parsed.second[0]));
        EXPECT_EQ(parsed.second[0]->getSource(), "d.sysmlg");
        expectAt(*parsed.second[0], text, ": : B");
        EXPECT_TRUE(parsed.first.empty());
    }

    TEST(GraphicalWorkspace, AStructuralError) {
        const std::string text = diagram("part n1 { «part» a }\nsubsetting (n1 -> nothing)\n");
        const auto parsed = Parser::parseSysMLv2Graphical(text, "d.sysmlg");
        ASSERT_EQ(parsed.second.size(), 1u) << describe(parsed.second);
        EXPECT_EQ(parsed.second[0]->errorType(), ErrorType::LOGICAL_ERROR);
        EXPECT_EQ(parsed.second[0]->getSource(), "d.sysmlg");
        expectAt(*parsed.second[0], text, "nothing");
    }

    TEST(GraphicalWorkspace, UnsupportedConstructsKeepTheirRowAndLine) {
        const std::regex expect("// expect: (\\d+) (.+)");
        size_t checked = 0;
        for (const auto& entry : fs::directory_iterator(LOWERED_EXAMPLES / "unsupported")) {
            if (entry.path().extension() != ".sysmlg") continue;
            SCOPED_TRACE(entry.path().filename().string());
            const std::string text = readFile(entry.path());
            const auto parsed = Parser::parseSysMLv2Graphical(text, "u.sysmlg");
            EXPECT_TRUE(parsed.first.empty());
            for (std::sregex_iterator it(text.begin(), text.end(), expect), end; it != end; ++it) {
                std::string row = (*it)[2].str();
                while (!row.empty() && (row.back() == '\r' || row.back() == ' ')) row.pop_back();
                const int line = std::stoi((*it)[1].str());
                EXPECT_TRUE(std::any_of(parsed.second.begin(), parsed.second.end(), [&](const auto& error) {
                    return error->getLine() == line && error->errorType() == ErrorType::LOGICAL_ERROR && error->getSource() == "u.sysmlg" &&
                           error->description().find("(" + row + ")") != std::string::npos;
                })) << line << " " << row << "\n" << describe(parsed.second);
                ++checked;
            }
        }
        EXPECT_GE(checked, 100u);
    }

    TEST(GraphicalWorkspace, TheDiagnosticsOfTheListenerAreInTheDiagram) {
        const std::string text = diagram("part-def n1 { «part def» A\n  attributes-compartment { x = 1e999; } }\n");
        const auto parsed = Parser::parseSysMLv2Graphical(text, "d.sysmlg");
        ASSERT_EQ(parsed.second.size(), 1u) << describe(parsed.second);
        EXPECT_EQ(parsed.second[0]->getSource(), "d.sysmlg");
        expectAt(*parsed.second[0], text, "1e999");
    }

    // ---- robustness -----------------------------------------------------------------------------------------------------------

    TEST(GraphicalWorkspace, InvalidUtf8AndEmptyText) {
        const auto invalid = Parser::parseSysMLv2Graphical("diagram \xff\xfe", "d.sysmlg");
        ASSERT_EQ(invalid.second.size(), 1u) << describe(invalid.second);
        EXPECT_TRUE(isSyntaxError(invalid.second[0]));
        EXPECT_EQ(invalid.second[0]->getLine(), 1);
        const auto empty = Parser::parseSysMLv2Graphical("", "d.sysmlg");
        ASSERT_FALSE(empty.second.empty());
        EXPECT_TRUE(isSyntaxError(empty.second[0]));
        EXPECT_TRUE(empty.first.empty());
        EXPECT_TRUE(Parser::lowerSysMLv2Graphical("").first.empty());
    }

    std::string nestedPackages(size_t depth) {
        std::string text = "diagram general-view {\n";
        for (size_t i = 0; i < depth; ++i) text += "package-with-name-in-tab { P general-view {\n";
        for (size_t i = 0; i < depth; ++i) text += "} }\n";
        return text + "}\n";
    }

    TEST(GraphicalWorkspace, TooDeepNestingIsOneErrorAndNoCrash) {
        const std::string text = nestedPackages(20000);
        const auto read = Graphical::readDiagram(text);
        ASSERT_EQ(read.diagnostics.size(), 1u);
        EXPECT_EQ(read.diagnostics[0].code, Graphical::DiagnosticCode::LimitExceeded);
        EXPECT_NE(read.diagnostics[0].message.find("nesting too deep"), std::string::npos);
        EXPECT_GT(read.diagnostics[0].line, 100u);
        EXPECT_TRUE(read.graph.nodes.empty());

        const auto parsed = Parser::parseSysMLv2Graphical(text, "d.sysmlg");
        ASSERT_EQ(parsed.second.size(), 1u) << describe(parsed.second);
        EXPECT_TRUE(isSyntaxError(parsed.second[0]));
        EXPECT_EQ(parsed.second[0]->getLine(), static_cast<int>(read.diagnostics[0].line));
        EXPECT_TRUE(Graphical::readDiagram(nestedPackages(1000)).diagnostics.empty());
    }

    struct ParseStackGuard {
        ParseStackGuard(bool inlineParsing, size_t stackBytes) { SysMLv2::Files::detail::setParseStackForTesting(inlineParsing, stackBytes); }
        ~ParseStackGuard() { SysMLv2::Files::detail::setParseStackForTesting(false, 0); }
    };

    TEST(GraphicalWorkspace, TheNestingLimitFollowsTheStack) {
        for (const auto& [inlineParsing, bytes] : {std::pair<bool, size_t>{true, 0}, {false, size_t(1) << 20}, {false, size_t(256) << 10}}) {
            const ParseStackGuard guard(inlineParsing, bytes);
            SCOPED_TRACE(bytes);
            const auto read = Graphical::readDiagram(nestedPackages(2000));
            ASSERT_EQ(read.diagnostics.size(), 1u);
            EXPECT_EQ(read.diagnostics[0].code, Graphical::DiagnosticCode::LimitExceeded);
            EXPECT_TRUE(Graphical::readDiagram(nestedPackages(3)).diagnostics.empty());
        }
    }

    std::string longCompartment(size_t entries) {
        std::string text = "diagram general-view {\npart-def n1 { «part def» A attributes-compartment {\n";
        for (size_t i = 0; i < entries; ++i) text += "a" + std::to_string(i) + " : A [1] = 3;\n";
        return text + "} } }\n";
    }

    TEST(GraphicalWorkspace, ALongCompartmentIsNotRejectedByTheLookaheadBudget) {
        const auto parsed = Parser::parseSysMLv2Graphical(longCompartment(2000), "d.sysmlg");
        EXPECT_TRUE(parsed.second.empty()) << describe(parsed.second);
        EXPECT_FALSE(parsed.first.empty());
    }

    TEST(GraphicalWorkspace, DeadlineAndCancellationStopALongCompartment) {
        const std::string text = longCompartment(20000);
        const auto since = [](std::chrono::steady_clock::time_point start) {
            return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        };
        {
            Workspace workspace;
            const auto start = std::chrono::steady_clock::now();
            workspace.setParseDeadline(start + std::chrono::milliseconds(500));
            EXPECT_THROW(workspace.addText(text, "d.sysmlg"), ParseTimeout);
            EXPECT_LT(since(start), 5.0);
            EXPECT_EQ(workspace.sourceCount(), 0u);
            RecordProperty("secondsToDeadlineStop", std::to_string(since(start)));
        }
        {
            Workspace workspace;
            auto cancel = std::make_shared<std::atomic<bool>>(false);
            workspace.setCancellation(cancel);
            std::thread canceller([cancel] {
                std::this_thread::sleep_for(std::chrono::milliseconds(500));
                cancel->store(true);
            });
            const auto start = std::chrono::steady_clock::now();
            EXPECT_THROW(workspace.addText(text, "d.sysmlg"), ParseCancelled);
            EXPECT_LT(since(start), 5.0);
            canceller.join();
            workspace.setCancellation(nullptr);
            workspace.addText(SIMPLE_DIAGRAM, "s.sysmlg");
            EXPECT_TRUE(workspace.errors().empty()) << describe(workspace.errors());
        }
    }

    // ---- the lowered text -----------------------------------------------------------------------------------------------------

    TEST(GraphicalWorkspace, TheLoweredTextIsAccessible) {
        const auto lowered = Parser::lowerSysMLv2Graphical(SIMPLE_DIAGRAM, "d.sysmlg");
        EXPECT_TRUE(lowered.second.empty()) << describe(lowered.second);
        Workspace workspace;
        workspace.addText(SIMPLE_DIAGRAM, "d.sysmlg");
        EXPECT_EQ(lowered.first, workspace.loweredText(0));
        EXPECT_EQ(lowered.first.find("part def Engine"), 0u) << lowered.first;
        const auto broken = Parser::lowerSysMLv2Graphical("diagram", "d.sysmlg");
        EXPECT_TRUE(broken.first.empty());
        ASSERT_FALSE(broken.second.empty());
        EXPECT_EQ(broken.second[0]->getSource(), "d.sysmlg");
    }

    // ---- XMI ------------------------------------------------------------------------------------------------------------------

    TEST(GraphicalWorkspace, XmiExportDoesNotCollideWithTheTextOfTheSameNameAndRoundTrips) {
        const TemporaryDirectory directory;
        Workspace workspace;
        workspace.addText("part def Wheel;", "x.sysml");
        workspace.addText(diagram("part-def n1 { «part def» Engine }\npart n2 { «part» e : Engine }\n"), "x.sysmlg");
        workspace.resolve();
        const auto errors = workspace.exportXmi(directory.path.string());
        EXPECT_TRUE(errors.empty()) << describe(errors);
        EXPECT_TRUE(fs::exists(directory.path / "x.sysmlx"));
        ASSERT_TRUE(fs::exists(directory.path / "x.sysmlg.sysmlx"));

        Workspace again;
        again.addFile((directory.path / "x.sysmlg.sysmlx").string());
        again.resolve();
        EXPECT_TRUE(again.errors().empty()) << describe(again.errors());
        EXPECT_TRUE(again.unresolvedReferences().empty());
        EXPECT_TRUE(declares(again.elements(), "Engine"));
        EXPECT_TRUE(declares(again.elements(), "e"));

        const fs::path single = directory.path / "single.sysmlx";
        const auto written = workspace.writeXmi(1, single.string());
        EXPECT_TRUE(written.empty()) << describe(written);
        EXPECT_TRUE(fs::exists(single));
    }

    // ---- hooks ----------------------------------------------------------------------------------------------------------------

    /// Installs a hook that is called after every phase of reading a diagram, and removes it again.
    struct PhaseHook {
        explicit PhaseHook(std::function<void(const std::string&)> hook) {
            SysMLv2::Files::detail::setGraphicalPhaseHookForTesting([hook = std::move(hook)](const char* phase) { hook(phase); });
        }
        ~PhaseHook() { SysMLv2::Files::detail::setGraphicalPhaseHookForTesting({}); }
    };

    struct AllowanceGuard {
        explicit AllowanceGuard(std::uint64_t units) { SysMLv2::Files::detail::setDiagramLookaheadAllowanceForTesting(units); }
        ~AllowanceGuard() { SysMLv2::Files::detail::setDiagramLookaheadAllowanceForTesting(std::nullopt); }
    };

    double secondsSince(std::chrono::steady_clock::time_point start) {
        return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    }

    // ---- mapping of positions and stops ---------------------------------------------------------------------------------------

    /// One textual element with a long body of unresolved references: one verbatim run of the lowered text.
    std::string longBody(size_t lines) {
        std::string text = "diagram general-view {\npart-def n1 { «part def» A members-compartment { part def B {\n";
        for (size_t i = 0; i < lines; ++i) text += "part q" + std::to_string(i) + " : Miss" + std::to_string(i) + ";\n";
        return text + "} } }\n}\n";
    }

    TEST(GraphicalWorkspace, MappingThePositionsOfALongBodyIsNotQuadratic) {
        const std::string text = longBody(20000);
        const std::string lowered = Parser::lowerSysMLv2Graphical(text).first;
        ASSERT_FALSE(lowered.empty());
        Workspace asText;
        const auto textStart = std::chrono::steady_clock::now();
        asText.addText(lowered, "t.sysml");
        const double textSeconds = secondsSince(textStart);

        Workspace asDiagram;
        const auto diagramStart = std::chrono::steady_clock::now();
        asDiagram.addText(text, "d.sysmlg");
        const double diagramSeconds = secondsSince(diagramStart);
        // (a quadratic mapping took ten seconds on top)
        EXPECT_LT(diagramSeconds, 2 * textSeconds + 3.0) << textSeconds;

        asDiagram.resolve();
        ASSERT_EQ(asDiagram.unresolvedReferences().size(), 20000u);
        const auto& last = asDiagram.unresolvedReferences().back();
        const Position expected = positionOf(text, "Miss19999");
        EXPECT_EQ(last.line, expected.line);
        EXPECT_EQ(last.column, expected.column);
    }

    TEST(GraphicalWorkspace, AStopRequestedDuringAPhaseIsHonouredBeforeTheNextOne) {
        const std::string text = longBody(1000);
        for (const std::string stopAt : {"parse", "build", "validate", "lower", "mapping", "map"}) {
            SCOPED_TRACE(stopAt);
            auto cancel = std::make_shared<std::atomic<bool>>(false);
            std::vector<std::string> phases;
            const PhaseHook hook([&](const std::string& phase) {
                phases.push_back(phase);
                if (phase == stopAt) cancel->store(true);
            });
            Workspace workspace;
            workspace.setCancellation(cancel);
            EXPECT_THROW(workspace.addText(text, "d.sysmlg"), ParseCancelled);
            ASSERT_FALSE(phases.empty());
            EXPECT_EQ(phases.back(), stopAt);
            EXPECT_EQ(std::count(phases.begin(), phases.end(), stopAt), 1);
            EXPECT_EQ(workspace.sourceCount(), 0u);
        }
        size_t mappingChecks = 0;
        const PhaseHook hook([&](const std::string& phase) { mappingChecks += phase == "mapping"; });
        Workspace workspace;
        workspace.addText(text, "d.sysmlg");
        EXPECT_GE(mappingChecks, 3u);   // (the check is made while the positions are mapped, not only before)
    }

    // ---- errors of the translated text ----------------------------------------------------------------------------------------

    TEST(GraphicalWorkspace, AValueThatDoesNotFitKeepsTheModelAndTheText) {
        Workspace workspace;
        workspace.addText(diagram("part-def n1 { «part def» A attributes-compartment { x = 1e999; } }\n"), "d.sysmlg");
        ASSERT_EQ(workspace.errors(0).size(), 1u) << describe(workspace.errors(0));
        EXPECT_EQ(workspace.errors(0)[0]->errorType(), ErrorType::LOGICAL_ERROR);
        EXPECT_FALSE(workspace.elements(0).empty());
        EXPECT_FALSE(workspace.loweredText(0).empty());
    }

    TEST(GraphicalWorkspace, ATranslatedTextThatIsNestedTooDeeplyKeepsTheTextAndSaysWhereItComesFrom) {
        std::string body;
        for (int i = 0; i < 3000; ++i) body += "package-with-name-inside p" + std::to_string(i) + " { P" + std::to_string(i) + " }\n";
        for (int i = 0; i + 1 < 3000; ++i) {
            body += "owned-membership (p" + std::to_string(i + 1) + " -> p" + std::to_string(i) + ")\n";
        }
        Workspace workspace;
        workspace.addText(diagram(body), "d.sysmlg");
        ASSERT_EQ(workspace.errors(0).size(), 1u) << describe(workspace.errors(0));
        const auto& error = workspace.errors(0)[0];
        EXPECT_TRUE(isSyntaxError(error));
        EXPECT_EQ(error->description().find("in the SysML text generated from this diagram: nesting too deep"), 0u)
                << error->description();
        EXPECT_GT(error->getLine(), 1);
        EXPECT_TRUE(workspace.elements(0).empty());
        EXPECT_FALSE(workspace.loweredText(0).empty());
    }

    TEST(GraphicalWorkspace, LoweringAloneReportsOnlyTheDiagram) {
        std::vector<std::string> phases;
        const PhaseHook hook([&](const std::string& phase) { phases.push_back(phase); });
        const auto lowered = Parser::lowerSysMLv2Graphical(diagram("part-def n1 { «part def» A attributes-compartment { x = 1e999; } }\n"));
        EXPECT_TRUE(lowered.second.empty()) << describe(lowered.second);
        EXPECT_FALSE(lowered.first.empty());
        EXPECT_EQ(phases, (std::vector<std::string>{"parse", "build", "validate"}));
    }

    // ---- small things ---------------------------------------------------------------------------------------------------------

    TEST(GraphicalWorkspace, TheGraphicalParserIsChosenWithoutASourceName) {
        const auto parsed = Parser::parseSysMLv2Graphical(SIMPLE_DIAGRAM);
        EXPECT_TRUE(parsed.second.empty()) << describe(parsed.second);
        EXPECT_TRUE(declares(parsed.first, "Engine"));
    }

    TEST(GraphicalWorkspace, InvalidUtf8IsReportedAtTheFirstInvalidByte) {
        const std::string head = "diagram general-view {\n part n1 { «part» 'ä€' ";
        const Position expected = positionOf(head + "x", "x");
        for (const std::string bad : {"\xff", "\x80", "\xC0\xAF", "\xE0\x80\x80", "\xED\xA0\x80", "\xF4\x90\x80\x80", "\xE2\x82"}) {
            const auto parsed = Parser::parseSysMLv2Graphical(head + bad);
            ASSERT_EQ(parsed.second.size(), 1u) << describe(parsed.second);
            EXPECT_EQ(parsed.second[0]->getLine(), expected.line);
            EXPECT_EQ(parsed.second[0]->getColumn(), expected.column);
        }
        EXPECT_EQ(Graphical::readDiagram("\xEF\xBB\xBF" "ab\xff").diagnostics.at(0).column, 2u);
    }

    TEST(GraphicalWorkspace, LongSyntaxMessagesAreCut) {
        const std::string text = diagram("part-def n1 { «part def» A attributes-compartment { x = ; } }\n");
        const auto read = Graphical::readDiagram(text);
        ASSERT_FALSE(read.diagnostics.empty());
        ASSERT_GT(read.diagnostics[0].message.size(), 203u);
        const auto parsed = Parser::parseSysMLv2Graphical(text);
        ASSERT_FALSE(parsed.second.empty());
        EXPECT_EQ(parsed.second[0]->description().size(), 203u);
    }

    TEST(GraphicalWorkspace, ASequenceCountsForTheDepthOfTheTree) {
        std::string elements = "1";
        for (int i = 0; i < 1000; ++i) elements += ", 1";
        const std::string text = diagram("part-def n1 { «part def» A attributes-compartment { x = (" + elements + "); } }\n");
        EXPECT_TRUE(Graphical::readDiagram(text).diagnostics.empty());
        const ParseStackGuard guard(false, size_t(1) << 20);
        const auto read = Graphical::readDiagram(text);
        ASSERT_EQ(read.diagnostics.size(), 1u);
        EXPECT_EQ(read.diagnostics[0].code, Graphical::DiagnosticCode::LimitExceeded);
        EXPECT_NE(read.diagnostics[0].message.find("too large for the stack"), std::string::npos) << read.diagnostics[0].message;
    }

    TEST(GraphicalWorkspace, AnExceptionOfTheReaderIsAnInternalError) {
        const PhaseHook hook([](const std::string& phase) {
            if (phase == "build") throw std::logic_error("broken");
        });
        const auto read = Graphical::readDiagram(SIMPLE_DIAGRAM);
        ASSERT_EQ(read.diagnostics.size(), 1u);
        EXPECT_EQ(read.diagnostics[0].code, Graphical::DiagnosticCode::InternalError);
        for (const auto& errors : {Parser::parseSysMLv2Graphical(SIMPLE_DIAGRAM).second, Parser::lowerSysMLv2Graphical(SIMPLE_DIAGRAM).second}) {
            ASSERT_EQ(errors.size(), 1u) << describe(errors);
            EXPECT_EQ(errors[0]->errorType(), ErrorType::INTERNAL_ERROR);
        }
    }

    // ---- limits ---------------------------------------------------------------------------------------------------------------

    TEST(GraphicalWorkspace, TheLookaheadOfADiagramHasItsOwnLimit) {
        const AllowanceGuard guard(0);   // (the budget of a text only: about 1000 entries)
        EXPECT_TRUE(Parser::parseSysMLv2Graphical(longCompartment(500)).second.empty());
        const auto rejected = Parser::parseSysMLv2Graphical(longCompartment(2000));
        ASSERT_EQ(rejected.second.size(), 1u) << describe(rejected.second);
        EXPECT_TRUE(isSyntaxError(rejected.second[0]));
        EXPECT_NE(rejected.second[0]->description().find("plus 0 for a diagram"), std::string::npos) << rejected.second[0]->description();
        EXPECT_TRUE(rejected.first.empty());
    }

    /// @p depth nested packages with @p definitions part definitions in the innermost, each specializing the one before.
    std::string deepNames(int depth, int definitions, int repetitions = 1) {
        std::string body;
        for (int i = 0; i < depth; ++i) body += "package-with-name-in-tab { p" + std::to_string(i) + " general-view {\n";
        for (int i = 0; i < definitions; ++i) body += "part-def d" + std::to_string(i) + " { «part def» D" + std::to_string(i) + " }\n";
        for (int i = 0; i + 1 < definitions; ++i) {
            for (int r = 0; r < repetitions; ++r) {
                body += "subclassification (d" + std::to_string(i + 1) + " -> d" + std::to_string(i) + ")\n";
            }
        }
        for (int i = 0; i < depth; ++i) body += "} }\n";
        return diagram(body);
    }

    TEST(GraphicalWorkspace, TheSizeOfTheTranslatedTextIsLimited) {
        const std::string small = deepNames(800, 200);
        const std::string large = deepNames(1500, 500);
        const auto graph = Graphical::readDiagram(large).graph;
        const size_t size = Graphical::lowerDiagram(graph).text.size();
        // exactly at the limit and one byte below it
        EXPECT_EQ(Graphical::lowerDiagram(graph, size).text.size(), size);
        const auto below = Graphical::lowerDiagram(graph, size - 1);
        EXPECT_TRUE(below.text.empty());
        ASSERT_EQ(below.diagnostics.size(), 1u);
        EXPECT_EQ(below.diagnostics[0].code, Graphical::DiagnosticCode::LimitExceeded);

        ASSERT_GT(size, SysMLv2::Files::GraphicalTextMinimum);
        ASSERT_GT(size, SysMLv2::Files::GraphicalTextExpansion * large.size());
        Workspace workspace;
        workspace.addText(large, "large.sysmlg");
        ASSERT_EQ(workspace.errors(0).size(), 1u) << describe(workspace.errors(0));
        EXPECT_TRUE(isSyntaxError(workspace.errors(0)[0]));
        EXPECT_NE(workspace.errors(0)[0]->description().find("lowered text too large"), std::string::npos);
        EXPECT_TRUE(workspace.elements(0).empty());
        EXPECT_TRUE(workspace.loweredText(0).empty());
        EXPECT_TRUE(Parser::lowerSysMLv2Graphical(large).first.empty());

        // below the minimum, although more than 8 times the diagram
        const auto lowered = Parser::lowerSysMLv2Graphical(small);
        EXPECT_TRUE(lowered.second.empty()) << describe(lowered.second);
        EXPECT_LE(lowered.first.size(), SysMLv2::Files::GraphicalTextMinimum);
        EXPECT_GT(lowered.first.size(), SysMLv2::Files::GraphicalTextExpansion * small.size());
        // above the minimum, but not more than 8 times the diagram (which a note makes larger)
        const std::string padded = large + "//" + std::string(size / SysMLv2::Files::GraphicalTextExpansion, 'x') + "\n";
        const auto allowed = Parser::lowerSysMLv2Graphical(padded);
        EXPECT_TRUE(allowed.second.empty()) << describe(allowed.second);
        EXPECT_EQ(allowed.first.size(), size);
    }

    /// A flat model: @p definitions part definitions in @p levels packages with names of @p nameLength characters, related by
    /// @p edges dependencies.
    std::string flatModel(int levels, size_t nameLength, int definitions, int edges) {
        std::string body;
        for (int i = 0; i < levels; ++i) {
            const std::string name = "Package" + std::to_string(i);
            body += "package-with-name-in-tab { " + name + std::string(nameLength - name.size(), 'p') + " general-view {\n";
        }
        for (int i = 0; i < definitions; ++i) {
            const std::string name = "Definition" + std::to_string(i);
            body += "part-def d" + std::to_string(i) + " { «part def» " + name + std::string(nameLength - name.size(), 'd') + " }\n";
        }
        for (int i = 0; i < edges; ++i) {
            // (no two edges relate the same ends)
            body += "binary-dependency (d" + std::to_string(i % definitions) + " -> d" + std::to_string((i / definitions + i + 1) % definitions) + ")\n";
        }
        for (int i = 0; i < levels; ++i) body += "} }\n";
        return diagram(body);
    }

    TEST(GraphicalWorkspace, AFlatModelWithManyEdgesIsTranslated) {
        for (const auto& [levels, length, edges] : {std::tuple<int, size_t, int>{5, 25, 3000}, {6, 30, 5000}}) {
            const std::string text = flatModel(levels, length, 100, edges);
            const auto lowered = Parser::lowerSysMLv2Graphical(text);
            EXPECT_TRUE(lowered.second.empty()) << describe(lowered.second);
            EXPECT_GT(lowered.first.size(), SysMLv2::Files::GraphicalTextExpansion * text.size());
        }
    }

    TEST(GraphicalWorkspace, NamesOfRepeatedRelationshipsDoNotCountForTheLimit) {
        // 20000 times the same dependency, 20 packages deep: the names generated for them add up to megabytes, the text is small
        std::string body = deepNames(20, 2, 0);
        const std::string repeated = [] {
            std::string edges;
            for (int i = 0; i < 20000; ++i) edges += "binary-dependency (d0 -> d1)\n";
            return edges;
        }();
        const size_t end = body.find("} }\n");
        body.insert(end, repeated);
        const auto lowered = Parser::lowerSysMLv2Graphical(body);
        EXPECT_TRUE(lowered.second.empty()) << describe(lowered.second);
        EXPECT_LT(lowered.first.size(), 100000u);

        // a limit of exactly the size of the text, with every kind of repetition: edges, and an entry next to an edge
        for (const std::string& text : std::vector<std::string>{
                     body, deepNames(100, 2, 1000),
                     diagram("package-with-name-in-tab { LongPackageName general-view {\n"
                             "part-def a { «part def» A }\n"
                             "part-def b { «part def» B relationships-compartment { specializes LongPackageName::A; } }\n"
                             "subclassification (b -> a)\n} }\n")}) {
            const auto graph = Graphical::readDiagram(text).graph;
            const auto whole = Graphical::lowerDiagram(graph);
            ASSERT_TRUE(whole.diagnostics.empty());
            const auto exact = Graphical::lowerDiagram(graph, whole.text.size());
            EXPECT_TRUE(exact.diagnostics.empty()) << exact.diagnostics.front().message;
            EXPECT_EQ(exact.text, whole.text);
        }
    }

    // ---- shadowing by names that the textual resolver derives -----------------------------------------------------------------

    bool isShadowed(const std::string& body) {
        const auto lowered = Parser::lowerSysMLv2Graphical(diagram(body));
        if (lowered.second.empty()) return false;
        EXPECT_NE(lowered.second[0]->description().find("shadowed-qualified-name"), std::string::npos) << describe(lowered.second);
        return true;
    }

    TEST(GraphicalWorkspace, AShortNameOfARedefinedFeatureShadows) {
        const std::string base = "part-def b { «part def» Base members-compartment { part <s> a; } }\n"
                                 "part n { «part» p }\nsubsetting (n -> x0)\n";
        const std::string entry = "part-def d { «part def» D :> Base parts-compartment { :>> a; } }\nowned-membership (n -> d)\n";
        // the short name, and the name when the short name is written
        EXPECT_TRUE(isShadowed("part x0 { «part» s }\n" + base + entry));
        EXPECT_TRUE(isShadowed("part x0 { «part» a }\n" + base +
                               "part-def d { «part def» D :> Base parts-compartment { :>> s; } }\nowned-membership (n -> d)\n"));
        // a node instead of an entry
        EXPECT_TRUE(isShadowed("part x0 { «part» s }\n" + base +
                               "part-def d { «part def» D :> Base }\npart u { «part» :>> a }\nowned-membership (u -> d)\n"
                               "owned-membership (n -> d)\n"));
        EXPECT_FALSE(isShadowed("part x0 { «part» other }\n" + base + entry));
    }

    TEST(GraphicalWorkspace, ABareVariantReferenceShadows) {
        const std::string head = "part x0 { «part» x }\npart n { «part» p }\nowned-membership (n -> v)\nsubsetting (n -> x0)\n";
        EXPECT_TRUE(isShadowed(head + "part-def v { «variation part def» V variants-compartment { x; } }\n"));
        EXPECT_FALSE(isShadowed(head + "part-def v { «variation part def» V variants-compartment { y; } }\npart y0 { «part» y }\n"));
        // an unnamed variant that references x by an edge is named x
        EXPECT_TRUE(isShadowed(head + "part-def v { «variation part def» V }\npart r { «part» }\nowned-membership (r -> v)\n"
                                      "reference-subsetting (r -> x0)\n"));
        // outside a variation a reference gives no name
        EXPECT_FALSE(isShadowed(head + "part-def v { «part def» V }\npart r { «part» }\nowned-membership (r -> v)\n"
                                       "reference-subsetting (r -> x0)\n"));
    }

    // ---- the forward pass over the positions ----------------------------------------------------------------------------------

    TEST(GraphicalWorkspace, PositionsAreMappedInTheOrderOfTheTextAndStartAnewInEveryRun) {
        // the reference of the multiplicity is recorded before that of the type, and the second entry is a verbatim run of its own
        const std::string text = diagram("part-def n1 { «part def» A\n  attributes-compartment { attribute_x : M1 [M2]; } }\n"
                                         "part n2 { «part» p : M3 }\n");
        Workspace workspace;
        workspace.addText(text, "d.sysmlg");
        workspace.resolve();
        std::map<std::string, std::pair<int, int>> found;
        for (const auto& reference : workspace.unresolvedReferences()) found[reference.name] = {reference.line, reference.column};
        ASSERT_EQ(found.size(), 3u);
        for (const std::string name : {"M1", "M2", "M3"}) {
            const Position expected = positionOf(text, name);
            EXPECT_EQ(found[name], std::make_pair(expected.line, expected.column)) << name;
        }
    }

    // ---- usages that are named by what they reference -------------------------------------------------------------------------

    /// A part `x` or `other` at the root, a definition `H` that holds @p entry in a compartment, and a part in `H` that subsets the
    /// root part: its qualified name starts in `H` if the entry is known as `x`.
    std::string referencing(const std::string& compartment, const std::string& entry, const std::string& root) {
        const bool variation = compartment.rfind("variant", 0) == 0;
        return "part r { «part» " + root + " }\npart-def h { «" + (variation ? "variation " : "") + "part def» H " + compartment +
               "-compartment { " + entry + " } general-compartment { part t { «part» t } } }\nsubsetting (t -> r)\n";
    }

    TEST(GraphicalWorkspace, EveryUsageThatIsNamedByItsReferenceShadows) {
        const std::vector<std::pair<std::string, std::string>> entries = {
                {"members", "perform x;"},
                {"members", "perform q.x;"},
                {"members", "perform x { }"},
                {"members", "perform action ::> x;"},
                {"members", "perform action references x;"},
                {"members", "exhibit x;"},
                {"members", "exhibit state ::> x;"},
                {"members", "include x;"},
                {"members", "include use case ::> x;"},
                {"directed-features", "in perform x;"},
                {"variants", "part ::> x;"},
                {"variants", "ref ::> x;"},
                {"variant-elementusages", "part ::> x;"}};
        for (const auto& [compartment, entry] : entries) {
            SCOPED_TRACE(compartment + " " + entry);
            EXPECT_TRUE(isShadowed(referencing(compartment, entry, "x")));
            EXPECT_FALSE(isShadowed(referencing(compartment, entry, "other")));
        }
        // an unnamed variant node that references `x` in its declaration
        const std::string node = "part-def v { «variation part def» V }\npart m { «part» ::> x }\nowned-membership (m -> v)\n"
                                 "part n { «part» p }\nowned-membership (n -> v)\nsubsetting (n -> x0)\n";
        EXPECT_TRUE(isShadowed("part x0 { «part» x }\n" + node));
    }

    TEST(GraphicalWorkspace, OtherUsagesThatReferenceAreNotNamedByIt) {
        for (const std::string entry : {"satisfy x;", "event x;", "assert x;", "ref ::> x;", "part ::> x;", "action ::> x;",
                                        "view def V { render x; }", "action def D { perform x; }", "perform action a ::> x;"}) {
            SCOPED_TRACE(entry);
            const std::string text = diagram(referencing("members", entry, "x"));
            const auto lowered = Parser::lowerSysMLv2Graphical(text);
            ASSERT_TRUE(lowered.second.empty()) << describe(lowered.second);
            const auto parsed = Parser::parseSysMLv2Graphical(text);
            const auto lines = GraphicalTest::ModelFacts::of(parsed.first);
            EXPECT_EQ(std::count(lines.begin(), lines.end(), "subsetting H::t -> x"), 1) << lowered.first;
        }
        // these can only be written in the body of a textual element, not as an entry of their own
        for (const std::string entry : {"require x;", "assume x;", "frame x;", "verify x;", "render x;"}) {
            const auto parsed = Parser::parseSysMLv2Graphical(diagram(referencing("members", entry, "x")));
            ASSERT_FALSE(parsed.second.empty()) << entry;
            EXPECT_TRUE(isSyntaxError(parsed.second[0])) << entry;
        }
    }

    // ---- owned membership ----------------------------------------------------------------------------------------------------

    TEST(GraphicalWorkspace, AUsageOwnedThroughOwnedMembershipIsReferential) {
        const std::string head = "part-def h { «part def» H }\npart-def t { «part def» T }\n";
        const auto lowered = [&head](const std::string& nodes) {
            const auto result = Parser::lowerSysMLv2Graphical(diagram(head + nodes));
            EXPECT_TRUE(result.second.empty()) << nodes << describe(result.second);
            return result.first;
        };
        const auto owned = [&lowered](const std::string& node) { return lowered(node + "\nowned-membership (u -> h)\n"); };
        const auto has = [](const std::string& text, const std::string& member) { return text.find("    " + member) != std::string::npos; };
        std::string text = owned("part u { «part» a : T }");
        EXPECT_TRUE(has(text, "ref part a : T;")) << text;
        text = owned("part u { «derived abstract part» a : T }");
        EXPECT_TRUE(has(text, "derived abstract ref part a : T;")) << text;
        text = owned("item u { «item» a }");
        EXPECT_TRUE(has(text, "ref item a;")) << text;
        for (const auto& [node, member] : std::vector<std::pair<std::string, std::string>>{
                     {"part u { «ref part» a }", "ref part a;"},
                     {"part-ref u { «part» a }", "ref part a;"},
                     {"part u { «in part» a }", "in part a;"},
                     {"part u { «end part» a }", "end part a;"},
                     {"attribute u { «attribute» a }", "attribute a;"}}) {
            text = owned(node);
            EXPECT_TRUE(has(text, member)) << node << text;
        }
        // nesting without an edge is composite; a package and a definition are unchanged; so is a variant
        text = lowered("part-def o { «part def» O general-compartment { part u { «part» a } } }");
        EXPECT_TRUE(has(text, "part a;")) << text;
        text = lowered("package-with-name-inside q { Q }\npart u { «part» a }\nowned-membership (u -> q)\n");
        EXPECT_TRUE(has(text, "part a;")) << text;
        text = lowered("part-def d { «part def» D }\nowned-membership (d -> h)\n");
        EXPECT_TRUE(has(text, "part def D;")) << text;
        text = lowered("part-def v { «variation part def» V }\npart u { «part» a }\nowned-membership (u -> v)\n");
        EXPECT_TRUE(has(text, "variant part a;")) << text;
        // the owner is a usage
        text = lowered("part o { «part» o }\npart u { «part» a }\nowned-membership (u -> o)\n");
        EXPECT_TRUE(has(text, "ref part a;")) << text;
    }

    // ---- words of the format as names ----------------------------------------------------------------------------------------

    TEST(GraphicalWorkspace, WordsOfTheFormatStayAttributeNamesThroughToTheModel) {
        const std::vector<std::string> names = {"definition", "subsetting", "layout", "element", "diagram", "subclassification",
                                                "enumeration", "defines", "specialized", "subsetted", "performs", "performed",
                                                "allocated", "satisfied"};
        std::string entries;
        std::string sum;
        for (const std::string& name : names) {
            entries += name + " = 1; ";
            sum += (sum.empty() ? "" : " + ") + name;
        }
        Workspace workspace;
        workspace.addText(diagram("part-def n1 { «part def» A attributes-compartment { " + entries + "total = " + sum + "; } }\n"),
                          "d.sysmlg");
        workspace.resolve();
        ASSERT_TRUE(workspace.errors().empty()) << describe(workspace.errors()) << workspace.loweredText(0);
        EXPECT_TRUE(workspace.unresolvedReferences().empty()) << workspace.loweredText(0);
        for (const std::string& name : names) EXPECT_TRUE(declares(workspace.elements(), "A::" + name)) << name;
        EXPECT_TRUE(declares(workspace.elements(), "A::total"));
    }

    TEST(GraphicalWorkspace, ASpacedSubtractionIsAnExpressionAndTheKeywordIsNot) {
        const auto source = [](const std::string& value) {
            return diagram("part-def n1 { «part def» A\n  attributes-compartment { annotation = 1; link = 2; "
                           "difference = " + value + "; } }\n");
        };
        Workspace workspace;
        workspace.addText(source("annotation - link"), "d.sysmlg");
        workspace.resolve();
        ASSERT_TRUE(workspace.errors().empty()) << describe(workspace.errors()) << workspace.loweredText(0);
        EXPECT_TRUE(workspace.unresolvedReferences().empty()) << workspace.loweredText(0);
        EXPECT_NE(workspace.loweredText(0).find("difference = annotation - link;"), std::string::npos) << workspace.loweredText(0);
        EXPECT_TRUE(declares(workspace.elements(), "A::difference"));

        const std::string keyword = source("annotation-link");
        const auto parsed = Parser::parseSysMLv2Graphical(keyword, "d.sysmlg");
        ASSERT_FALSE(parsed.second.empty());
        EXPECT_TRUE(isSyntaxError(parsed.second.front()));
        expectAt(*parsed.second.front(), keyword, "annotation-link");
        EXPECT_TRUE(parsed.first.empty());
    }

    TEST(GraphicalWorkspace, AKeywordInGuillemetsThatDoesNotFitTheSymbolIsASyntaxError) {
        for (const auto& [node, wrong] : std::vector<std::pair<std::string, std::string>>{
                     {"part-def n1 { «item def» A }", "item"},
                     {"attribute-def n1 { «part def» A }", "part def"},
                     {"item n1 { «part» a }", "part»"}}) {
            const std::string text = diagram(node + "\n");
            const auto parsed = Parser::parseSysMLv2Graphical(text, "d.sysmlg");
            ASSERT_FALSE(parsed.second.empty()) << node;
            EXPECT_TRUE(isSyntaxError(parsed.second.front())) << node;
            expectAt(*parsed.second.front(), text, wrong);
            EXPECT_TRUE(parsed.first.empty()) << node;
        }
    }
}
