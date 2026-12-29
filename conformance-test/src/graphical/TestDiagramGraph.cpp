//
// Tests of the diagram graph of the description format `.sysmlg` and of its structural validation.
//
#include <gtest/gtest.h>

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

#include <antlr4-runtime/ANTLRInputStream.h>
#include <antlr4-runtime/CommonTokenStream.h>

#include <sysmlv2/graphical/DiagramGraph.h>
#include <sysmlv2/graphical/DiagramReader.h>
#include <sysmlv2/graphical/DiagramValidation.h>
#include <sysmlv2/graphical/parser/SysMLv2GraphicalLexer.h>
#include <sysmlv2/parser/SysMLv2Lexer.h>
#include <sysmlv2/parser/SysMLv2Parser.h>

using namespace SysMLv2::Files::Graphical;

namespace {

    using Found = std::tuple<DiagnosticCode, size_t, size_t>;

    std::string readFile(const std::filesystem::path& path) {
        std::ifstream stream(path, std::ios::binary);
        EXPECT_TRUE(stream) << path;
        std::ostringstream content;
        content << stream.rdbuf();
        return content.str();
    }

    std::vector<std::filesystem::path> examples(const std::string& directory) {
        std::vector<std::filesystem::path> files;
        for (const auto& entry : std::filesystem::directory_iterator(std::filesystem::path(CONFORMANCE_GRAPHICAL_DIR) / directory))
            if (entry.path().extension() == ".sysmlg") files.push_back(entry.path());
        std::sort(files.begin(), files.end());
        return files;
    }

    /// Position (line from 1, column in code points from 0) of the n-th occurrence (from 0) of @p marker.
    SourcePosition at(const std::string& text, const std::string& marker, size_t occurrence = 0) {
        size_t offset = text.find(marker);
        for (size_t i = 0; i < occurrence && offset != std::string::npos; ++i) offset = text.find(marker, offset + 1);
        EXPECT_NE(offset, std::string::npos) << marker;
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

    Found expected(DiagnosticCode code, const SourcePosition& position) { return {code, position.line, position.column}; }

    std::vector<Found> found(const std::vector<Diagnostic>& diagnostics) {
        std::vector<Found> result;
        for (const auto& diagnostic : diagnostics) result.emplace_back(diagnostic.code, diagnostic.line, diagnostic.column);
        return result;
    }

    std::string describe(const std::vector<Diagnostic>& diagnostics) {
        std::ostringstream text;
        for (const auto& d : diagnostics) text << d.line << ":" << d.column << " " << d.message << "\n";
        return text.str();
    }

    DiagramGraph read(const std::string& text) {
        auto result = readDiagram(text);
        EXPECT_TRUE(result.diagnostics.empty()) << describe(result.diagnostics);
        return std::move(result.graph);
    }

    std::string diagram(const std::string& body) { return "diagram general-view {\n" + body + "}\n"; }

    void expectDiagnostics(const std::string& text, const std::vector<Found>& diagnostics) {
        const auto result = readDiagram(text);
        EXPECT_EQ(found(result.diagnostics), diagnostics) << text << describe(result.diagnostics);
    }

    void expectValid(const std::string& text) { expectDiagnostics(text, {}); }

#define EXPECT_POSITION(actual, expectedLine, expectedColumn) \
    do {                                                      \
        EXPECT_EQ((actual).line, size_t(expectedLine));       \
        EXPECT_EQ((actual).column, size_t(expectedColumn));   \
    } while (false)

    /// The textual parser of the project accepts the text.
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

    std::string withoutSpace(std::string text) {
        text.erase(std::remove_if(text.begin(), text.end(), [](unsigned char c) { return std::isspace(c) != 0; }), text.end());
        return text;
    }

    std::string textOf(const std::optional<TextPiece>& piece) { return piece ? piece.value().text : std::string(); }

    /// The parts of a usage prefix in their order, separated by `|`.
    std::string parts(const UsagePrefix& p) {
        return textOf(p.direction) + "|" + textOf(p.derived) + "|" + textOf(p.abstractOrVariation) + "|" + textOf(p.constant) +
               "|" + textOf(p.ref) + "|" + textOf(p.end) + "|" + textOf(p.remainder);
    }

    /// The prefix written out, with `derived` or `ref` inserted at their places on request.
    std::string join(const UsagePrefix& p, bool addDerived = false, bool addRef = false) {
        std::string text;
        const auto add = [&text](const std::string& part) {
            if (!part.empty()) text += part + " ";
        };
        add(textOf(p.direction));
        add(addDerived && !p.derived ? "derived" : textOf(p.derived));
        add(textOf(p.abstractOrVariation));
        add(textOf(p.constant));
        add(addRef && !p.ref ? "ref" : textOf(p.ref));
        add(textOf(p.end));
        if (p.crossFeature) {
            const CrossFeature& cross = p.crossFeature.value();
            for (const auto* part : {&cross.direction, &cross.derived, &cross.abstractOrVariation, &cross.constant, &cross.ref})
                add(textOf(*part));
            add(cross.declaration.text);
        }
        add(textOf(p.remainder));
        return text;
    }

    const std::string Nodes =
            "    part-def d { «part def» D }\n"
            "    part-def e { «part def» E }\n"
            "    part u { «part» u }\n"
            "    part v { «part» v }\n"
            "    package-with-name-inside p { P }\n"
            "    comment-without-keyword c { /* c */ }\n"
            "    n-ary-association-dot o\n"
            "    n-ary-dependency-client-link (d -> o)\n"
            "    n-ary-dependency-client-link (e -> o)\n"
            "    n-ary-dependency-supplier-link (o -> u)\n";
}

TEST(DiagramExamples, ValidFilesReadWithoutDiagnostics) {
    const auto files = examples("valid");
    ASSERT_FALSE(files.empty());
    for (const auto& file : files) {
        const auto result = readDiagram(readFile(file));
        EXPECT_TRUE(result.diagnostics.empty()) << file << "\n" << describe(result.diagnostics);
        EXPECT_FALSE(result.graph.diagrams.empty()) << file;
    }
}

TEST(DiagramExamples, InvalidFilesHaveSyntaxDiagnostics) {
    const auto files = examples("invalid");
    ASSERT_FALSE(files.empty());
    for (const auto& file : files) {
        const auto result = readDiagram(readFile(file));
        EXPECT_TRUE(std::any_of(result.diagnostics.begin(), result.diagnostics.end(), [](const Diagnostic& d) {
            return d.code == DiagnosticCode::SyntaxError;
        })) << file;
        EXPECT_TRUE(result.graph.nodes.empty()) << file;
    }
}

TEST(DiagramGraphContent, Vehicle) {
    const auto graph = read(readFile(std::filesystem::path(CONFORMANCE_GRAPHICAL_DIR) / "valid" / "vehicle.sysmlg"));
    ASSERT_EQ(graph.diagrams.size(), 1u);
    ASSERT_EQ(graph.nodes.size(), 5u);
    ASSERT_EQ(graph.edges.size(), 2u);

    const Diagram& d = graph.diagrams.at(0);
    EXPECT_FALSE(d.identifier);
    EXPECT_POSITION(d.position, 2, 0);
    ASSERT_EQ(d.elements.size(), 1u);
    EXPECT_EQ(d.elements.at(0).type, ElementType::Node);

    const Node& package = graph.nodes.at(0);
    EXPECT_EQ(package.symbol, NodeSymbol::PackageWithNameInTab);
    EXPECT_EQ(package.identifier, "p1");
    EXPECT_POSITION(package.position, 3, 4);
    ASSERT_TRUE(package.identification);
    EXPECT_EQ(package.identification.value().declaredName.value().text, "VehicleModel");
    EXPECT_POSITION(package.identification.value().text.position, 4, 8);
    EXPECT_FALSE(package.parent);
    EXPECT_TRUE(package.compartments.empty());
    ASSERT_EQ(package.children.size(), 6u);
    for (size_t i = 0; i < 4; ++i) {
        EXPECT_EQ(package.children.at(i).type, ElementType::Node);
        EXPECT_EQ(package.children.at(i).index, i + 1);
        EXPECT_EQ(graph.nodes.at(i + 1).parent, 0u);
    }
    for (size_t i = 4; i < 6; ++i) {
        EXPECT_EQ(package.children.at(i).type, ElementType::Edge);
        EXPECT_EQ(package.children.at(i).index, i - 4);
    }

    const Node& vehicle = graph.nodes.at(1);
    EXPECT_EQ(vehicle.symbol, NodeSymbol::PartDef);
    EXPECT_EQ(vehicle.identifier, "n1");
    EXPECT_POSITION(vehicle.position, 6, 12);
    ASSERT_TRUE(vehicle.layout);
    EXPECT_EQ(vehicle.layout.value().x, 40);
    EXPECT_EQ(vehicle.layout.value().y, 30);
    EXPECT_EQ(vehicle.layout.value().width, 200);
    EXPECT_EQ(vehicle.layout.value().height, 120);
    ASSERT_TRUE(vehicle.nameCompartment);
    EXPECT_EQ(vehicle.nameCompartment.value().keyword.text, "abstract part def");
    EXPECT_POSITION(vehicle.nameCompartment.value().keyword.position, 7, 17);
    ASSERT_TRUE(vehicle.nameCompartment.value().declaration);
    EXPECT_EQ(vehicle.nameCompartment.value().declaration.value().text.text, "Vehicle");
    EXPECT_EQ(vehicle.nameCompartment.value().declaration.value().declaredName.value().text, "Vehicle");
    EXPECT_FALSE(vehicle.nameCompartment.value().declaration.value().shortName);
    EXPECT_FALSE(vehicle.nameCompartment.value().declaration.value().hasSpecializationPart);
    EXPECT_POSITION(vehicle.nameCompartment.value().declaration.value().text.position, 7, 36);
    EXPECT_FALSE(vehicle.nameCompartment.value().inheritedMarker);
    EXPECT_TRUE(vehicle.nameCompartment.value().aliases.empty());

    ASSERT_EQ(vehicle.compartments.size(), 1u);
    const Compartment& attributes = vehicle.compartments.at(0);
    EXPECT_EQ(attributes.kind, CompartmentKind::Attributes);
    EXPECT_POSITION(attributes.position, 8, 16);
    EXPECT_TRUE(attributes.ellipsis);
    ASSERT_EQ(attributes.entries.size(), 2u);
    EXPECT_EQ(attributes.entries.at(0).prefix, EntryPrefix::None);
    EXPECT_EQ(attributes.entries.at(0).text.text, "mass : Real");
    EXPECT_POSITION(attributes.entries.at(0).position, 9, 20);
    EXPECT_EQ(attributes.entries.at(1).prefix, EntryPrefix::Inherited);
    EXPECT_EQ(attributes.entries.at(1).text.text, "name : String");
    EXPECT_POSITION(attributes.entries.at(1).position, 10, 20);
    EXPECT_POSITION(attributes.entries.at(1).text.position, 10, 22);

    EXPECT_EQ(graph.nodes.at(2).identifier, "n2");
    EXPECT_EQ(graph.nodes.at(2).nameCompartment.value().declaration.value().text.text, "Car");
    EXPECT_EQ(graph.nodes.at(3).nameCompartment.value().declaration.value().text.text, "Engine");
    const Node& engine = graph.nodes.at(4);
    EXPECT_EQ(engine.symbol, NodeSymbol::Part);
    EXPECT_EQ(engine.nameCompartment.value().keyword.text, "part");
    EXPECT_EQ(engine.nameCompartment.value().declaration.value().text.text, "engine : Engine [1]");
    EXPECT_EQ(engine.nameCompartment.value().declaration.value().declaredName.value().text, "engine");
    EXPECT_TRUE(engine.nameCompartment.value().declaration.value().hasSpecializationPart);

    const Edge& specialization = graph.edges.at(0);
    EXPECT_EQ(specialization.symbol, EdgeSymbol::Subclassification);
    EXPECT_EQ(specialization.identifier, "e1");
    EXPECT_POSITION(specialization.position, 18, 12);
    EXPECT_EQ(specialization.tail.identifier, "n2");
    EXPECT_EQ(specialization.head.identifier, "n1");
    EXPECT_POSITION(specialization.tail.position, 18, 34);
    EXPECT_POSITION(specialization.head.position, 18, 40);
    EXPECT_EQ(specialization.parent, 0u);
    const Edge& membership = graph.edges.at(1);
    EXPECT_EQ(membership.symbol, EdgeSymbol::CompositeFeatureMembership);
    EXPECT_EQ(membership.tail.identifier, "n4");
    EXPECT_EQ(membership.head.identifier, "n2");

    const auto reference = graph.find("e2");
    ASSERT_TRUE(reference);
    EXPECT_EQ(reference.value().type, ElementType::Edge);
    EXPECT_EQ(reference.value().index, 1u);
    EXPECT_FALSE(graph.find("unknown"));
    EXPECT_EQ(graph.owners().at(4), 2u);
}

TEST(DiagramGraphContent, TextPiecesAreVerbatim) {
    const std::string text =
            "diagram general-view {\n"
            "    part-def a { «part def» <'G'> 'Gerät' // Prüfung …\n"
            "          :>   'Bäse' }\n"
            "    part b { «part» ^ b : A [2] «alias» 'ö', Q::r }\n"
            "    attribute-def c {\n"
            "        «attribute def» :> Real\n"
            "        attributes-compartment {\n"
            "            mass : Real   //* ü */\n"
            "                = 1 +\n"
            "                  2;\n"
            "            / <m> other;\n"
            "        }\n"
            "    }\n"
            "}\n";
    const auto graph = read(text);
    ASSERT_EQ(graph.nodes.size(), 3u);

    const auto& first = graph.nodes.at(0).nameCompartment.value();
    EXPECT_EQ(first.declaration.value().text.text, "<'G'> 'Gerät' // Prüfung …\n          :>   'Bäse'");
    EXPECT_POSITION(first.declaration.value().text.position, 2, 28);
    EXPECT_EQ(first.declaration.value().shortName.value().text, "'G'");
    EXPECT_EQ(first.declaration.value().declaredName.value().text, "'Gerät'");
    EXPECT_POSITION(first.declaration.value().declaredName.value().position, 2, 34);
    EXPECT_TRUE(first.declaration.value().hasSpecializationPart);

    const auto& second = graph.nodes.at(1).nameCompartment.value();
    ASSERT_TRUE(second.inheritedMarker);
    EXPECT_POSITION(second.inheritedMarker.value(), at(text, "^").line, at(text, "^").column);
    EXPECT_EQ(second.declaration.value().text.text, "b : A [2]");
    ASSERT_EQ(second.aliases.size(), 2u);
    EXPECT_EQ(second.aliases.at(0).text, "'ö'");
    EXPECT_EQ(second.aliases.at(1).text, "Q::r");
    EXPECT_POSITION(second.aliases.at(1).position, at(text, "Q::r").line, at(text, "Q::r").column);

    const auto& third = graph.nodes.at(2);
    EXPECT_EQ(third.nameCompartment.value().declaration.value().text.text, ":> Real");
    EXPECT_FALSE(third.nameCompartment.value().declaration.value().declaredName);
    EXPECT_TRUE(third.nameCompartment.value().declaration.value().hasSpecializationPart);
    const auto& entries = third.compartments.at(0).entries;
    ASSERT_EQ(entries.size(), 2u);
    EXPECT_EQ(entries.at(0).text.text, "mass : Real   //* ü */\n                = 1 +\n                  2");
    EXPECT_POSITION(entries.at(0).text.position, 8, 12);
    EXPECT_EQ(entries.at(1).prefix, EntryPrefix::Derived);
    EXPECT_EQ(entries.at(1).text.text, "<m> other");
}

TEST(DiagramGraphContent, CompartmentsAnnotationsAndLabels) {
    const auto graph = read(readFile(std::filesystem::path(CONFORMANCE_GRAPHICAL_DIR) / "valid" / "packages.sysmlg"));
    const auto p3 = graph.find("p3");
    ASSERT_TRUE(p3);
    const Node& catalogue = graph.nodes.at(p3.value().index);
    ASSERT_EQ(catalogue.compartments.size(), 4u);
    const auto& documentation = catalogue.compartments.at(0).documentation.value();
    EXPECT_EQ(documentation.kind, AnnotationKind::Documentation);
    EXPECT_EQ(documentation.identification.value().declaredName.value().text, "catalogueDoc");
    EXPECT_EQ(documentation.body.text, "/* The catalogue of parts. */");
    const auto& members = catalogue.compartments.at(2);
    ASSERT_EQ(members.entries.size(), 6u);
    EXPECT_EQ(members.entries.at(0).text.text, "part def Frame;");
    EXPECT_EQ(members.entries.at(2).text.text, "part chassis : Frame { attribute weight : Mass; }");
    EXPECT_EQ(members.entries.at(3).prefix, EntryPrefix::Inherited);
    EXPECT_EQ(members.entries.at(3).text.text, "part spare : Frame;");
    EXPECT_TRUE(members.ellipsis);
    const auto& relationships = catalogue.compartments.at(3);
    ASSERT_GE(relationships.entries.size(), 2u);
    EXPECT_EQ(relationships.entries.at(1).text.text, "defined by Library::Frame");
    EXPECT_EQ(relationships.entries.at(1).relationshipName.value().text, "defined by");
    EXPECT_EQ(relationships.entries.at(1).relationshipTarget.value().text, "Library::Frame");

    const auto i2 = graph.find("i2");
    ASSERT_TRUE(i2);
    EXPECT_EQ(graph.edges.at(i2.value().index).visibility.value().text, "private");

    const auto annotated = read(readFile(std::filesystem::path(CONFORMANCE_GRAPHICAL_DIR) / "valid" / "dependencies_annotations.sysmlg"));
    const auto node = [&annotated](const char* identifier) -> const Node& {
        return annotated.nodes.at(annotated.find(identifier).value().index);
    };
    const auto& comment = node("c2").annotation.value();
    EXPECT_EQ(comment.identification.value().declaredName.value().text, "remark");
    EXPECT_EQ(comment.locale.value().text, "\"en_US\"");
    EXPECT_EQ(comment.body.text, "/* A comment with keyword, name and locale. */");
    EXPECT_EQ(node("c5").annotation.value().language.value().text, "\"ocl\"");
    EXPECT_EQ(node("dot1").label.value().text.text, "sharedUse");
    EXPECT_EQ(node("dot1").layout.value().y, -20);
    EXPECT_EQ(annotated.edges.at(annotated.find("d4").value().index).label.value().text.text, "Dependencies::uses");
}

TEST(DiagramGraphContent, NestingInGeneralViewsAndCompartments) {
    const auto graph = read(diagram(
            "    package-with-name-in-tab p {\n"
            "        P\n"
            "        general-view { part a { «part» a } … }\n"
            "        general-compartment { part b { «part» b } … }\n"
            "    }\n"));
    const Node& package = graph.nodes.at(0);
    ASSERT_EQ(package.children.size(), 2u);
    EXPECT_EQ(package.children.at(0).index, 1u);
    EXPECT_EQ(package.children.at(1).index, 2u);
    EXPECT_TRUE(package.viewEllipsis);
    ASSERT_EQ(package.compartments.size(), 1u);
    ASSERT_EQ(package.compartments.at(0).elements.size(), 1u);
    EXPECT_EQ(package.compartments.at(0).elements.at(0).index, 2u);
    EXPECT_TRUE(package.compartments.at(0).ellipsis);
    EXPECT_EQ(graph.nodes.at(2).parent, 0u);
}

TEST(DiagramGraphContent, Owners) {
    const auto graph = read(diagram(
            "    package-with-name-in-tab p {\n"
            "        P\n"
            "        general-view {\n"
            "            part-def d { «part def» D }\n"
            "            part u { «part» u }\n"
            "        }\n"
            "    }\n"
            "    part-def t { «part def» T }\n"
            "    composite-feature-membership (u -> t)\n"
            "    unowned-membership (d -> t)\n"));
    const auto index = [&graph](const char* identifier) { return graph.find(identifier).value().index; };
    const auto owners = graph.owners();
    EXPECT_EQ(owners.at(index("u")), index("t"));
    EXPECT_EQ(owners.at(index("d")), index("p"));
    EXPECT_FALSE(owners.at(index("p")));
    EXPECT_FALSE(owners.at(index("t")));
}

TEST(DiagramInput, ByteOrderMarkAndCrLf) {
    const std::string text = "\xEF\xBB\xBF" "diagram general-view {\r\n    part-def a { «part def» A\r\n :> B }\r\n}\r\n";
    const auto graph = read(text);
    ASSERT_EQ(graph.nodes.size(), 1u);
    EXPECT_POSITION(graph.diagrams.at(0).position, 1, 0);
    EXPECT_POSITION(graph.nodes.at(0).position, 2, 4);
    EXPECT_EQ(graph.nodes.at(0).nameCompartment.value().declaration.value().text.text, "A\r\n :> B");
}

TEST(DiagramInput, InvalidUtf8IsADiagnostic) {
    DiagramReadResult result;
    ASSERT_NO_THROW(result = readDiagram("diagram general-view { \xC3\x28 }"));
    EXPECT_EQ(found(result.diagnostics), std::vector<Found>{expected(DiagnosticCode::InvalidEncoding, {1, 23})});
    EXPECT_TRUE(result.graph.diagrams.empty());
}

TEST(DiagramInput, SyntaxErrorPosition) {
    const std::string text = diagram("    part-def a { «part def» A } }\n}\n");
    const auto result = readDiagram(text);
    ASSERT_FALSE(result.diagnostics.empty());
    EXPECT_EQ(result.diagnostics.at(0).code, DiagnosticCode::SyntaxError);
    EXPECT_EQ(result.diagnostics.at(0).line, 3u);
    EXPECT_TRUE(result.graph.diagrams.empty());
}

TEST(DiagramValidationRules, UniqueIdentifiers) {
    const std::string twoNodes = diagram("    part-def a { «part def» A }\n    part a { «part» a }\n");
    expectDiagnostics(twoNodes, {expected(DiagnosticCode::DuplicateIdentifier, at(twoNodes, "part a"))});

    const std::string edge = diagram("    part u { «part» u }\n    part v { «part» v }\n    part w { «part» w }\n    subsetting u (v -> w)\n");
    expectDiagnostics(edge, {expected(DiagnosticCode::DuplicateIdentifier, at(edge, "subsetting"))});

    const std::string withDiagram = "diagram a general-view {\n    part-def a { «part def» A }\n}\n";
    expectDiagnostics(withDiagram, {expected(DiagnosticCode::DuplicateIdentifier, at(withDiagram, "part-def"))});

    expectValid("diagram x general-view {\n}\ndiagram y general-view {\n    part-def a { «part def» A }\n}\n");
}

TEST(DiagramValidationRules, EdgeEndsExistAndAreNotTheEdge) {
    const std::string unknown = diagram(Nodes + "    subsetting (u -> missing)\n");
    expectDiagnostics(unknown, {expected(DiagnosticCode::UnknownEdgeEnd, at(unknown, "missing"))});
    const std::string self = diagram(Nodes + "    annotation-link k (c -> k)\n");
    expectDiagnostics(self, {expected(DiagnosticCode::SelfReferentialEdge, at(self, "k)"))});
    expectValid(diagram(Nodes + "    annotation-link k (c -> u)\n"));
}

TEST(DiagramValidationRules, EdgeEndKinds) {
    struct Case {
        const char* symbol;
        const char* validTail;
        const char* validHead;
        /// Identifiers that are not allowed at the respective end.
        std::vector<const char*> invalidTails;
        std::vector<const char*> invalidHeads;
        const char* suffix = "";
    };
    const std::vector<Case> cases = {
            {"subclassification", "d", "e", {"u", "p"}, {"u", "c"}},
            {"definition", "u", "d", {"d"}, {"v", "p"}},
            {"subsetting", "u", "v", {"d"}, {"d"}},
            {"reference-subsetting", "u", "v", {"d"}, {"d"}},
            {"redefinition", "u", "v", {"d"}, {"d"}},
            {"composite-feature-membership", "u", "d", {"d"}, {"p", "c"}},
            {"composite-feature-membership", "u", "v", {"p"}, {"o"}},
            {"noncomposite-feature-membership", "u", "v", {"d"}, {"p"}},
            {"owned-membership", "c", "p", {"o"}, {"c", "o"}},
            {"unowned-membership", "p", "d", {"o"}, {"c"}},
            {"import", "p", "d", {"c"}, {"o"}, " { «import» }"},
            {"top-level-import", "d", "p", {"c"}, {"c"}, " { «import»* }"},
            {"recursive-import", "u", "p", {"c"}, {"c"}, " { «import»** }"},
            {"binary-dependency", "c", "p", {"o"}, {"o"}},
            {"n-ary-dependency-client-link", "u", "o", {"o"}, {"u"}},
            {"n-ary-dependency-supplier-link", "o", "d", {"u"}, {"o"}},
            {"annotation-link", "c", "o", {"d", "p"}, {}},
    };
    // An edge usable as end: only annotation links may end at it.
    const std::string base = Nodes + "    subsetting r (u -> v)\n";
    for (const Case& c : cases) {
        const auto line = [&c](const std::string& tail, const std::string& head) {
            return std::string("    ") + c.symbol + " (" + tail + " -> " + head + ")" + c.suffix + "\n";
        };
        const std::string valid = diagram(base + line(c.validTail, c.validHead));
        expectValid(valid);
        const auto check = [&](const std::string& tail, const std::string& head, bool atTail) {
            const std::string text = diagram(base + line(tail, head));
            SourcePosition position = at(text, std::string("    ") + c.symbol + " (" + tail + " -> " + head);
            position.column = 4 + std::string(c.symbol).size() + 2 + (atTail ? 0 : tail.size() + 4);
            expectDiagnostics(text, {expected(DiagnosticCode::InvalidEdgeEnd, position)});
        };
        for (const char* tail : c.invalidTails) check(tail, c.validHead, true);
        for (const char* head : c.invalidHeads) check(c.validTail, head, false);
        if (std::string(c.symbol) != "annotation-link") {
            check("r", c.validHead, true);
            check(c.validTail, "r", false);
        }
    }
    expectValid(diagram(base + "    annotation-link (c -> r)\n"));
    const std::string toDiagram = "diagram g general-view {\n    comment-without-keyword c { /* c */ }\n    annotation-link (c -> g)\n}\n";
    expectDiagnostics(toDiagram, {expected(DiagnosticCode::InvalidEdgeEnd, at(toDiagram, "g)"))});
}

TEST(DiagramValidationRules, SingleOwner) {
    const std::string two = diagram(Nodes +
            "    composite-feature-membership (u -> d)\n"
            "    noncomposite-feature-membership (u -> e)\n");
    expectDiagnostics(two, {expected(DiagnosticCode::MultipleOwners, at(two, "noncomposite"))});
    expectValid(diagram(Nodes +
            "    composite-feature-membership (u -> d)\n"
            "    noncomposite-feature-membership (v -> d)\n"
            "    unowned-membership (u -> e)\n"));
}

TEST(DiagramValidationRules, AcyclicOwnership) {
    const std::string edges = diagram(Nodes +
            "    composite-feature-membership (u -> v)\n"
            "    composite-feature-membership (v -> u)\n");
    expectDiagnostics(edges, {expected(DiagnosticCode::OwnershipCycle, at(edges, "composite-feature-membership"))});

    const std::string self = diagram(Nodes + "    composite-feature-membership (u -> u)\n");
    expectDiagnostics(self, {expected(DiagnosticCode::OwnershipCycle, at(self, "composite-feature-membership"))});

    const std::string nesting = diagram(
            "    package-with-name-in-tab p {\n"
            "        P\n"
            "        general-view { package-with-name-inside q { Q } }\n"
            "    }\n"
            "    owned-membership (p -> q)\n");
    expectDiagnostics(nesting, {expected(DiagnosticCode::OwnershipCycle, at(nesting, "owned-membership"))});
    expectValid(diagram(Nodes + "    composite-feature-membership (u -> v)\n    composite-feature-membership (v -> d)\n"));
}

TEST(DiagramValidationRules, NaryDependency) {
    const std::string head = "    part-def a { «part def» A }\n    part-def b { «part def» B }\n"
                             "    part-def c { «part def» C }\n    n-ary-association-dot o\n";
    const auto client = [](const char* end) { return std::string("    n-ary-dependency-client-link (") + end + " -> o)\n"; };
    const auto supplier = [](const char* end) { return std::string("    n-ary-dependency-supplier-link (o -> ") + end + ")\n"; };
    const auto check = [&head](const std::string& links, const std::vector<DiagnosticCode>& codes) {
        const std::string text = diagram(head + links);
        std::vector<Found> diagnostics;
        for (auto code : codes) diagnostics.push_back(expected(code, at(text, "n-ary-association-dot")));
        expectDiagnostics(text, diagnostics);
    };
    check("", {DiagnosticCode::MissingNaryClient, DiagnosticCode::MissingNarySupplier});
    check(client("a") + client("b"), {DiagnosticCode::MissingNarySupplier});
    check(supplier("a") + supplier("b"), {DiagnosticCode::MissingNaryClient});
    check(supplier("a"), {DiagnosticCode::MissingNaryClient});
    check(client("a"), {DiagnosticCode::MissingNarySupplier});
    check(client("a") + supplier("b"), {DiagnosticCode::NaryTooFewEnds});
    check(client("a") + client("a") + supplier("b"), {DiagnosticCode::NaryTooFewEnds});
    check(client("a") + client("b") + supplier("c"), {});
    check(client("a") + supplier("b") + supplier("c"), {});
}

TEST(DiagramValidationRules, AnnotationLinkCount) {
    const std::string target = "    part-def a { «part def» A }\n";
    for (const std::string& node : {std::string("    documentation-node n { «doc» /* d */ }\n"),
                                   std::string("    textual-representation-node n { «rep» language \"ocl\" /* r */ }\n")}) {
        const std::string none = diagram(target + node);
        expectDiagnostics(none, {expected(DiagnosticCode::AnnotationLinkCount, {3, 4})});
        expectValid(diagram(target + node + "    annotation-link (n -> a)\n"));
        const std::string two = diagram(target + node + "    annotation-link (n -> a)\n    annotation-link (n -> a)\n");
        expectDiagnostics(two, {expected(DiagnosticCode::AnnotationLinkCount, {3, 4})});
    }
    const std::string comment = "    comment-with-keyword n { «comment» /* c */ }\n";
    expectValid(diagram(target + comment));
    expectValid(diagram(target + comment + "    annotation-link (n -> a)\n    annotation-link (n -> a)\n"));
}

TEST(DiagramValidationRules, LayoutSize) {
    const std::string width = diagram("    part u layout (-1, -2, -3, 4) { «part» u }\n");
    expectDiagnostics(width, {expected(DiagnosticCode::NegativeLayoutSize, at(width, "layout"))});
    const std::string height = diagram("    n-ary-association-dot o layout (0, 0, 1, -0.5)\n"
                                       "    part u { «part» u }\n    part v { «part» v }\n"
                                       "    n-ary-dependency-client-link (u -> o)\n    n-ary-dependency-client-link (v -> o)\n"
                                       "    n-ary-dependency-supplier-link (o -> u)\n");
    expectDiagnostics(height, {expected(DiagnosticCode::NegativeLayoutSize, at(height, "layout"))});
    const std::string huge = diagram("    part u layout (1e999, 0, 1, 1) { «part» u }\n");
    expectDiagnostics(huge, {expected(DiagnosticCode::InvalidLayoutValue, at(huge, "layout"))});
    expectValid(diagram("    part u layout (-1, -2, 0, 0) { «part» u }\n"));
}

TEST(DiagramValidationRules, IsCallableOnAHandMadeGraph) {
    DiagramGraph graph;
    graph.diagrams.push_back({});
    Edge edge;
    edge.tail = {"a", {4, 2}};
    edge.head = {"b", {4, 7}};
    graph.edges.push_back(edge);
    EXPECT_EQ(found(validate(graph)), (std::vector<Found>{expected(DiagnosticCode::UnknownEdgeEnd, {4, 2}),
                                                          expected(DiagnosticCode::UnknownEdgeEnd, {4, 7})}));
}

TEST(DiagramSymbols, EverySymbolAndCompartmentIsProduced) {
    const std::string text = diagram(
            "    package-with-name-inside p1 { A }\n"
            "    package-with-name-in-tab p2 {\n"
            "        B\n"
            "        general-compartment { }\n"
            "        documentation-compartment { /* d */ }\n"
            "        packages-compartment { C; }\n"
            "        members-compartment { part def M; }\n"
            "        relationships-compartment { defines M; }\n"
            "    }\n"
            "    imported-package-with-name-inside p3 { C }\n"
            "    imported-package-with-name-in-tab p4 { D }\n"
            "    extended-def d1 {\n"
            "        «#safety def» E\n"
            "        features-compartment { f; }\n"
            "        variants-compartment { part g; }\n"
            "        variant-elementusages-compartment { part h; }\n"
            "    }\n"
            "    attribute-def d2 { «attribute def» F attributes-compartment { a; } }\n"
            "    enumeration-def d3 { «enum def» G enums-compartment { e; } }\n"
            "    item-def d4 { «item def» H items-compartment { i; } }\n"
            "    part-def d5 { «part def» I parts-compartment { p; } directed-features-compartment { in x : I; } }\n"
            "    extended-usage u1 { «#safety» j }\n"
            "    attribute u2 { «attribute» k }\n"
            "    enumeration u3 { «enum» l }\n"
            "    item u4 { «item» m }\n"
            "    item-ref u5 { «ref item» n }\n"
            "    part u6 { «part» o }\n"
            "    part-ref u7 { «ref part» q }\n"
            "    comment-without-keyword c1 { /* c */ }\n"
            "    comment-with-keyword c2 { «comment» /* c */ }\n"
            "    documentation-node c3 { «doc» /* c */ }\n"
            "    textual-representation-node c4 { «rep» language \"ocl\" /* c */ }\n"
            "    n-ary-association-dot o\n"
            "    binary-dependency (u1 -> u2)\n"
            "    n-ary-dependency-client-link (u1 -> o)\n"
            "    n-ary-dependency-client-link (u2 -> o)\n"
            "    n-ary-dependency-supplier-link (o -> u3)\n"
            "    annotation-link (c3 -> d1)\n"
            "    annotation-link (c4 -> d1)\n"
            "    import (p1 -> p2) { «import» }\n"
            "    top-level-import (p1 -> p3) { «import»* }\n"
            "    recursive-import (p1 -> p4) { «import»** }\n"
            "    owned-membership (p3 -> p1)\n"
            "    unowned-membership (p4 -> p1)\n"
            "    subclassification (d1 -> d2)\n"
            "    subsetting (u1 -> u2)\n"
            "    reference-subsetting (u1 -> u3)\n"
            "    definition (u1 -> d1)\n"
            "    redefinition (u2 -> u3)\n"
            "    composite-feature-membership (u6 -> d5)\n"
            "    noncomposite-feature-membership (u7 -> d5)\n");
    const auto graph = read(text);

    std::set<NodeSymbol> nodes;
    std::set<CompartmentKind> compartments;
    for (const auto& node : graph.nodes) {
        nodes.insert(node.symbol);
        // the symbol matches the keyword at the node's position
        const std::string keyword = std::string(toKeyword(node.symbol)) + " " + node.identifier.value_or("");
        EXPECT_EQ(at(text, "    " + keyword).line, node.position.line) << keyword;
        for (const auto& compartment : node.compartments) compartments.insert(compartment.kind);
    }
    std::set<EdgeSymbol> edges;
    for (const auto& edge : graph.edges) edges.insert(edge.symbol);
    EXPECT_EQ(nodes.size(), allNodeSymbols().size());
    EXPECT_EQ(edges.size(), allEdgeSymbols().size());
    EXPECT_EQ(compartments.size(), allCompartmentKinds().size());
}

// A keyword added to the grammar has to be a symbol, a compartment kind or listed here.
TEST(DiagramSymbols, EveryGrammarKeywordIsKnown) {
    for (auto symbol : allNodeSymbols()) EXPECT_EQ(nodeSymbolFromKeyword(toKeyword(symbol)), symbol);
    for (auto symbol : allEdgeSymbols()) EXPECT_EQ(edgeSymbolFromKeyword(toKeyword(symbol)), symbol);
    for (auto kind : allCompartmentKinds()) EXPECT_EQ(compartmentKindFromKeyword(toKeyword(kind)), kind);

    const std::set<std::string> others = {"diagram", "layout", "general-view", "defines", "specialized", "subsetted",
                                          "performs", "performed", "allocated", "satisfied"};
    antlr4::ANTLRInputStream input("");
    SysMLv2GraphicalLexer lexer(&input);
    const auto& vocabulary = lexer.getVocabulary();
    size_t keywords = 0;
    for (size_t type = 1; type <= vocabulary.getMaxTokenType(); ++type) {
        if (vocabulary.getSymbolicName(type).rfind("GKEYWORD_", 0) != 0) continue;
        ++keywords;
        std::string keyword(vocabulary.getLiteralName(type));
        ASSERT_GT(keyword.size(), 2u);
        keyword = keyword.substr(1, keyword.size() - 2);
        EXPECT_TRUE(nodeSymbolFromKeyword(keyword) || edgeSymbolFromKeyword(keyword) ||
                    compartmentKindFromKeyword(keyword) || others.count(keyword) > 0) << keyword;
    }
    EXPECT_GT(keywords, 40u);
}

TEST(DiagramGraphContent, TwoDiagrams) {
    const auto graph = read(
            "diagram one general-view {\n"
            "    part-def a { «part def» A }\n"
            "    part u { «part» u }\n"
            "    …\n"
            "}\n"
            "diagram two general-view {\n"
            "    part-def b { «part def» B }\n"
            "    subclassification (b -> a)\n"
            "}\n");
    ASSERT_EQ(graph.diagrams.size(), 2u);
    EXPECT_TRUE(graph.diagrams.at(0).ellipsis);
    EXPECT_FALSE(graph.diagrams.at(1).ellipsis);
    EXPECT_EQ(graph.diagrams.at(1).identifier, "two");
    ASSERT_EQ(graph.nodes.size(), 3u);
    ASSERT_EQ(graph.edges.size(), 1u);
    EXPECT_EQ(graph.nodes.at(0).diagram, 0u);
    EXPECT_EQ(graph.nodes.at(2).diagram, 1u);
    EXPECT_EQ(graph.edges.at(0).diagram, 1u);
    EXPECT_EQ(graph.diagrams.at(1).elements.size(), 2u);
}

TEST(DiagramGraphContent, EllipsisLocaleLabelAndVisibility) {
    const auto graph = read(diagram(
            "    package-with-name-in-tab p { P relationships-compartment { defines X; … } }\n"
            "    package-with-name-inside q { Q }\n"
            "    documentation-node n { «doc» locale \"de_DE\" /* d */ }\n"
            "    annotation-link k (n -> p) { note }\n"
            "    import i (p -> q) { «protected import» }\n"));
    EXPECT_TRUE(graph.nodes.at(0).compartments.at(0).ellipsis);
    EXPECT_EQ(graph.nodes.at(2).annotation.value().locale.value().text, "\"de_DE\"");
    EXPECT_EQ(graph.edges.at(0).label.value().text.text, "note");
    EXPECT_EQ(graph.edges.at(1).visibility.value().text, "protected");
}

TEST(DiagramGraphContent, RelNames) {
    const auto graph = read(diagram(
            "    part-def a { «part def» A }\n"
            "    binary-dependency (a -> a) { A::'b::c'::d }\n"
            "    binary-dependency (a -> a) { 'b::c' }\n"
            "    binary-dependency (a -> a) { <s> n }\n"
            "    binary-dependency (a -> a)\n"));
    ASSERT_EQ(graph.edges.size(), 4u);
    const RelName& qualified = graph.edges.at(0).label.value();
    EXPECT_EQ(qualified.kind, RelNameKind::QualifiedName);
    EXPECT_EQ(qualified.text.text, "A::'b::c'::d");
    EXPECT_FALSE(qualified.name);
    const RelName& quoted = graph.edges.at(1).label.value();
    EXPECT_EQ(quoted.kind, RelNameKind::Identification);
    EXPECT_EQ(quoted.name.value().text, "'b::c'");
    EXPECT_FALSE(quoted.shortName);
    const RelName& both = graph.edges.at(2).label.value();
    EXPECT_EQ(both.kind, RelNameKind::Identification);
    EXPECT_EQ(both.shortName.value().text, "s");
    EXPECT_EQ(both.name.value().text, "n");
    EXPECT_FALSE(graph.edges.at(3).label);
}

TEST(DiagramGraphContent, UsagePrefixesOfEntries) {
    const auto graph = read(diagram(
            "    part-def d {\n"
            "        «part def» D\n"
            "        attributes-compartment {\n"
            "            inout derived abstract constant ref #m a : Real;\n"
            "            in   abstract ref mass : Real = 2;\n"
            "            ref #m b;\n"
            "            c;\n"
            "            end : X;\n"
            "        }\n"
            "        items-compartment { out variation ref individual snapshot #m i : Cargo; timeslice j; }\n"
            "        parts-compartment { individual k; }\n"
            "        features-compartment { derived f; }\n"
            "        enums-compartment { g; }\n"
            "    }\n"));
    const auto& compartments = graph.nodes.at(0).compartments;
    const auto& attributes = compartments.at(0).entries;
    ASSERT_EQ(attributes.size(), 5u);
    EXPECT_EQ(parts(attributes.at(0).usagePrefix.value()), "inout|derived|abstract|constant|ref||#m");
    EXPECT_EQ(attributes.at(0).rest.value().text, "a : Real");
    EXPECT_EQ(parts(attributes.at(1).usagePrefix.value()), "in||abstract||ref||");
    EXPECT_EQ(attributes.at(1).rest.value().text, "mass : Real = 2");
    EXPECT_EQ(parts(attributes.at(2).usagePrefix.value()), "||||ref||#m");
    EXPECT_EQ(parts(attributes.at(3).usagePrefix.value()), "||||||");
    EXPECT_EQ(parts(attributes.at(4).usagePrefix.value()), "|||||end|");
    const auto& items = compartments.at(1).entries;
    EXPECT_EQ(parts(items.at(0).usagePrefix.value()), "out||variation||ref||individual snapshot #m");
    EXPECT_EQ(parts(items.at(1).usagePrefix.value()), "||||||timeslice");
    EXPECT_EQ(parts(compartments.at(2).entries.at(0).usagePrefix.value()), "||||||individual");
    EXPECT_EQ(parts(compartments.at(3).entries.at(0).usagePrefix.value()), "|derived|||||");
    EXPECT_EQ(parts(compartments.at(4).entries.at(0).usagePrefix.value()), "||||||");

    const std::vector<std::string> keywords = {"attribute", "item", "part", "attribute", "enum"};
    for (size_t c = 0; c < compartments.size(); ++c) {
        for (const auto& entry : compartments.at(c).entries) {
            ASSERT_TRUE(entry.usagePrefix && entry.rest) << entry.text.text;
            EXPECT_EQ(withoutSpace(join(entry.usagePrefix.value()) + entry.rest.value().text), withoutSpace(entry.text.text));
        }
    }
    // the insertions are accepted by the textual parser
    const auto lowered = [](const CompartmentEntry& entry, const std::string& keyword, bool derived, bool ref) {
        return join(entry.usagePrefix.value(), derived, ref) + keyword + " " + entry.rest.value().text + ";";
    };
    EXPECT_TRUE(parsesAsSysML(lowered(attributes.at(1), "attribute", true, false)));
    EXPECT_EQ(lowered(attributes.at(1), "attribute", true, false), "in derived abstract ref attribute mass : Real = 2;");
    EXPECT_TRUE(parsesAsSysML(lowered(attributes.at(2), "attribute", true, false)));
    EXPECT_TRUE(parsesAsSysML(lowered(attributes.at(3), "attribute", true, true)));
    EXPECT_TRUE(parsesAsSysML(lowered(items.at(0), "item", true, false)));
    EXPECT_TRUE(parsesAsSysML(lowered(items.at(1), "item", true, true)));
    EXPECT_TRUE(parsesAsSysML(lowered(compartments.at(2).entries.at(0), "part", false, true)));
}

TEST(DiagramGraphContent, PrefixesAndKeywordsOfNameCompartments) {
    const auto graph = read(diagram(
            "    part a { «in derived variation constant ref individual timeslice #m part» a }\n"
            "    part-ref b { «ref part» b }\n"
            "    attribute c { «attribute» c }\n"
            "    enumeration d { «end enum» d }\n"
            "    item e { «abstract item» e }\n"
            "    extended-usage f { «out ref #m #n» f }\n"
            "    part-def g { «abstract #m part def» G }\n"
            "    extended-def h { «variation #m #n def» H }\n"
            "    attribute-def i { «attribute def» I }\n"
            "    enumeration-def j { «enum   def» J }\n"
            "    item-def k { «#m item def» K }\n"));
    const auto name = [&graph](const char* identifier) -> const NameCompartment& {
        return *graph.nodes.at(graph.find(identifier).value().index).nameCompartment;
    };
    EXPECT_EQ(parts(name("a").usagePrefix.value()), "in|derived|variation|constant|ref||individual timeslice #m");
    EXPECT_EQ(parts(name("b").usagePrefix.value()), "||||ref||");
    EXPECT_EQ(parts(name("c").usagePrefix.value()), "||||||");
    EXPECT_EQ(parts(name("d").usagePrefix.value()), "|||||end|");
    EXPECT_EQ(parts(name("e").usagePrefix.value()), "||abstract||||");
    EXPECT_EQ(parts(name("f").usagePrefix.value()), "out||||ref||#m #n");
    EXPECT_FALSE(name("f").elementKeyword);
    EXPECT_EQ(name("g").definitionPrefix.value().abstractOrVariation.value().text, "abstract");
    EXPECT_EQ(name("g").definitionPrefix.value().extensionKeywords.value().text, "#m");
    EXPECT_EQ(name("h").definitionPrefix.value().abstractOrVariation.value().text, "variation");
    EXPECT_EQ(name("h").definitionPrefix.value().extensionKeywords.value().text, "#m #n");
    EXPECT_FALSE(name("i").definitionPrefix.value().abstractOrVariation);
    EXPECT_FALSE(name("i").definitionPrefix.value().extensionKeywords);
    const std::vector<std::pair<const char*, const char*>> keywords = {
            {"a", "part"}, {"b", "part"}, {"c", "attribute"}, {"d", "enum"}, {"e", "item"}, {"g", "part def"},
            {"h", "def"}, {"i", "attribute def"}, {"j", "enum   def"}, {"k", "item def"}};
    for (const auto& [identifier, keyword] : keywords) EXPECT_EQ(name(identifier).elementKeyword.value().text, keyword);
    for (const auto& node : graph.nodes) {
        const NameCompartment& compartment = node.nameCompartment.value();
        std::string joined;
        if (compartment.usagePrefix) joined = join(compartment.usagePrefix.value());
        if (compartment.definitionPrefix)
            joined = textOf(compartment.definitionPrefix.value().abstractOrVariation) +
                     textOf(compartment.definitionPrefix.value().extensionKeywords);
        joined += textOf(compartment.elementKeyword);
        EXPECT_EQ(withoutSpace(joined), withoutSpace(compartment.keyword.text));
    }
}

TEST(DiagramGraphContent, CompleteTextualEntries) {
    const auto graph = read(diagram(
            "    package-with-name-in-tab p {\n"
            "        P\n"
            "        members-compartment {\n"
            "            in ref x : A;\n"
            "            part y;\n"
            "            derived part z;\n"
            "            abstract part q;\n"
            "            :>> h = 4;\n"
            "            part def D;\n"
            "            doc /* k */\n"
            "            attribute 'ü' : Real;\n"
            "        }\n"
            "    }\n"
            "    part-def d {\n"
            "        «part def» D\n"
            "        directed-features-compartment {\n"
            "            in private part w;\n"
            "            in alias x for y;\n"
            "            in doc /* k */\n"
            "            in private import A::*;\n"
            "            out part def E;\n"
            "            out ref exhaust : Gas;\n"
            "            ^ inout   attribute torque : Real;\n"
            "            in derived attribute u;\n"
            "        }\n"
            "    }\n"));
    const auto lowered = [](const CompartmentEntry& entry) {
        std::string text = entry.text.text;
        text.insert(entry.element.value().derivedOffset.value(), "derived ");
        return text;
    };
    const auto& members = graph.nodes.at(0).compartments.at(0).entries;
    ASSERT_EQ(members.size(), 8u);
    EXPECT_EQ(members.at(0).element.value().kind, ItemKind::Usage);
    EXPECT_EQ(members.at(0).element.value().direction.value().text, "in");
    EXPECT_EQ(lowered(members.at(0)), "in derived ref x : A;");
    EXPECT_FALSE(members.at(1).element.value().direction);
    EXPECT_EQ(lowered(members.at(1)), "derived part y;");
    EXPECT_TRUE(members.at(2).element.value().derived);
    EXPECT_FALSE(members.at(2).element.value().derivedOffset);
    EXPECT_EQ(lowered(members.at(3)), "derived abstract part q;");
    EXPECT_EQ(lowered(members.at(4)), "derived :>> h = 4;");
    EXPECT_EQ(members.at(5).element.value().kind, ItemKind::Definition);
    EXPECT_FALSE(members.at(5).element.value().derivedOffset);
    EXPECT_EQ(members.at(6).element.value().kind, ItemKind::Annotation);
    EXPECT_EQ(lowered(members.at(7)), "derived attribute 'ü' : Real;");
    for (size_t i : {0u, 1u, 3u, 4u, 7u}) EXPECT_TRUE(parsesAsSysML(lowered(members.at(i)))) << lowered(members.at(i));

    const auto& directed = graph.nodes.at(1).compartments.at(0).entries;
    ASSERT_EQ(directed.size(), 8u);
    const std::vector<ItemKind> kinds = {ItemKind::Usage, ItemKind::Alias, ItemKind::Annotation, ItemKind::Import,
                                         ItemKind::Definition, ItemKind::Usage, ItemKind::Usage, ItemKind::Usage};
    for (size_t i = 0; i < kinds.size(); ++i) EXPECT_EQ(directed.at(i).element.value().kind, kinds[i]) << directed.at(i).text.text;
    EXPECT_EQ(directed.at(0).element.value().visibility.value().text, "private");
    EXPECT_EQ(directed.at(3).element.value().visibility.value().text, "private");
    EXPECT_FALSE(directed.at(5).element.value().visibility);
    EXPECT_EQ(directed.at(5).element.value().direction.value().text, "out");
    EXPECT_EQ(lowered(directed.at(5)), "out derived ref exhaust : Gas;");
    EXPECT_EQ(lowered(directed.at(6)), "inout   derived attribute torque : Real;");
    EXPECT_TRUE(directed.at(7).element.value().derived);
    EXPECT_FALSE(directed.at(7).element.value().derivedOffset);
    for (size_t i : {5u, 6u}) EXPECT_TRUE(parsesAsSysML(lowered(directed.at(i)))) << lowered(directed.at(i));
}

TEST(DiagramGraphContent, QuotedIdentifiers) {
    EXPECT_EQ(normalizeIdentifier("u"), "u");
    EXPECT_EQ(normalizeIdentifier("'u'"), "u");
    EXPECT_EQ(normalizeIdentifier("'a\\'b\\\\c'"), "a'b\\c");

    const auto graph = read(diagram(
            "    part u { «part» u }\n"
            "    part 'a\\'b' { «part» v }\n"
            "    subsetting ('u' -> 'a\\'b')\n"
            "    composite-feature-membership ('a\\'b' -> u)\n"));
    EXPECT_EQ(graph.nodes.at(1).identifier, "'a\\'b'");
    EXPECT_EQ(graph.edges.at(0).tail.identifier, "'u'");
    EXPECT_EQ(graph.find("'u'").value().index, 0u);
    EXPECT_EQ(graph.find("u").value().index, 0u);
    EXPECT_EQ(graph.owners().at(1), 0u);

    const std::string duplicate = diagram("    part u { «part» u }\n    part 'u' { «part» v }\n");
    expectDiagnostics(duplicate, {expected(DiagnosticCode::DuplicateIdentifier, at(duplicate, "part 'u'"))});
}

TEST(DiagramGraphContent, IndexKeepsTheFirstElementInTheSource) {
    const std::string text = diagram(
            "    part u { «part» u }\n"
            "    subsetting x (u -> u)\n"
            "    part x { «part» x }\n");
    const auto result = readDiagram(text);
    const auto entry = result.graph.find("x");
    ASSERT_TRUE(entry);
    EXPECT_EQ(entry.value().type, ElementType::Edge);
}

TEST(DiagramValidationRules, SameElementAtBothEnds) {
    for (const char* symbol : {"subsetting", "reference-subsetting", "redefinition"}) {
        const std::string text = diagram(Nodes + std::string("    ") + symbol + " (u -> 'u')\n");
        expectDiagnostics(text, {expected(DiagnosticCode::SameElementAtBothEnds, at(text, "'u'"))});
    }
    const std::string classes = diagram(Nodes + "    subclassification (d -> d)\n");
    expectDiagnostics(classes, {expected(DiagnosticCode::SameElementAtBothEnds, at(classes, "d)"))});
    for (const char* node : {"documentation-node n { «doc» /* x */ }", "comment-without-keyword n { /* x */ }"}) {
        const std::string text = diagram(std::string("    ") + node + "\n    annotation-link (n -> n)\n");
        expectDiagnostics(text, {expected(DiagnosticCode::SameElementAtBothEnds, at(text, "n)"))});
    }
    expectValid(diagram(Nodes + "    binary-dependency (u -> u)\n    import (p -> p) { «import» }\n"));
}

TEST(DiagramValidationRules, OneMistakeOneDiagnostic) {
    const std::string defs = "    part-def a { «part def» A }\n    part-def b { «part def» B }\n";
    // reversed client link: the dot is not reported as incomplete
    const std::string client = diagram(defs + "    n-ary-association-dot o\n    n-ary-dependency-client-link (o -> a)\n"
                                              "    n-ary-dependency-supplier-link (o -> b)\n");
    expectDiagnostics(client, {expected(DiagnosticCode::InvalidEdgeEnd, at(client, "o -> a")),
                               expected(DiagnosticCode::InvalidEdgeEnd, at(client, "a)"))});
    const std::string annotation = diagram(defs + "    documentation-node n { «doc» /* d */ }\n    annotation-link (a -> n)\n");
    expectDiagnostics(annotation, {expected(DiagnosticCode::InvalidEdgeEnd, at(annotation, "a -> n"))});
    const std::string missing = diagram("    documentation-node n { «doc» /* d */ }\n    annotation-link (n -> gone)\n");
    expectDiagnostics(missing, {expected(DiagnosticCode::UnknownEdgeEnd, at(missing, "gone"))});

    // an ownership edge with a wrong end kind owns nothing
    const std::string wrongOwner = diagram(Nodes + "    composite-feature-membership (u -> p)\n"
                                                   "    composite-feature-membership (u -> d)\n");
    expectDiagnostics(wrongOwner, {expected(DiagnosticCode::InvalidEdgeEnd, at(wrongOwner, "p)", 0))});
    const auto result = readDiagram(wrongOwner);
    EXPECT_EQ(result.graph.owners().at(result.graph.find("u").value().index), result.graph.find("d").value().index);
    const std::string wrongCycle = diagram(Nodes + "    composite-feature-membership (d -> e)\n"
                                                   "    composite-feature-membership (e -> d)\n");
    expectDiagnostics(wrongCycle, {expected(DiagnosticCode::InvalidEdgeEnd, at(wrongCycle, "d -> e")),
                                   expected(DiagnosticCode::InvalidEdgeEnd, at(wrongCycle, "e -> d"))});

    // duplicates cause no follow-up diagnostics
    const std::string duplicate = diagram("    part-def a { «part def» A }\n    part a { «part» a }\n"
                                          "    part-def b { «part def» B }\n    definition (a -> b)\n"
                                          "    subclassification (a -> b)\n");
    expectDiagnostics(duplicate, {expected(DiagnosticCode::DuplicateIdentifier, at(duplicate, "part a"))});
    const std::string edgeId = diagram("    part u { «part» u }\n    part v { «part» v }\n    subsetting u (u -> v)\n");
    expectDiagnostics(edgeId, {expected(DiagnosticCode::DuplicateIdentifier, at(edgeId, "subsetting"))});
    const std::string twice = diagram("    documentation-node n { «doc» /* d */ }\n"
                                      "    documentation-node n { «doc» /* e */ }\n"
                                      "    part u { «part» u }\n    annotation-link (n -> u)\n");
    expectDiagnostics(twice, {expected(DiagnosticCode::DuplicateIdentifier, at(twice, "documentation-node", 1))});
}

TEST(DiagramValidationRules, DiagnosticsAreOrderedByPosition) {
    // the layout is checked last but written first
    const std::string text = diagram("    part u layout (0, 0, -1, 1) { «part» u }\n    subsetting (u -> gone)\n");
    expectDiagnostics(text, {expected(DiagnosticCode::NegativeLayoutSize, at(text, "layout")),
                             expected(DiagnosticCode::UnknownEdgeEnd, at(text, "gone"))});
}

TEST(DiagramValidationRules, OwnersWithSeveralOwnershipEdges) {
    const auto result = readDiagram(diagram(Nodes +
            "    composite-feature-membership (u -> d)\n"
            "    composite-feature-membership (u -> e)\n"));
    EXPECT_EQ(result.graph.owners().at(result.graph.find("u").value().index), result.graph.find("d").value().index);
}

TEST(DiagramGraphContent, EndPrefixWithCrossFeature) {
    const auto graph = read(diagram(
            "    part-def d {\n"
            "        «part def» D\n"
            "        attributes-compartment {\n"
            "            end n : X;\n"
            "            end e : X [2];\n"
            "            end ref n : T;\n"
            "            end a b : X;\n"
            "            end : X;\n"
            "            end [2] : X;\n"
            "            end in derived abstract constant ref n b;\n"
            "            end n #m : X;\n"
            "        }\n"
            "        items-compartment { end i : Cargo; }\n"
            "        parts-compartment { end p q : X; end p : X; }\n"
            "    }\n"
            "    attribute a { «end x attribute» y }\n"
            "    part b { «end x part» : T }\n"
            "    part c { «end part» y }\n"));
    const auto& compartments = graph.nodes.at(0).compartments;
    const auto& entries = compartments.at(0).entries;
    ASSERT_EQ(entries.size(), 8u);
    const auto prefix = [](const CompartmentEntry& entry) -> const UsagePrefix& { return entry.usagePrefix.value(); };
    const auto cross = [&prefix](const CompartmentEntry& entry) -> const CrossFeature& {
        return prefix(entry).crossFeature.value();
    };
    for (const auto& compartment : compartments) {
        for (const auto& entry : compartment.entries) {
            EXPECT_EQ(prefix(entry).end.value().text, "end");
            EXPECT_EQ(withoutSpace(join(prefix(entry)) + entry.rest.value().text), withoutSpace(entry.text.text));
        }
    }
    EXPECT_EQ(cross(entries.at(0)).declaration.text, "n");
    EXPECT_TRUE(cross(entries.at(0)).hasIdentification);
    EXPECT_EQ(entries.at(0).rest.value().text, ": X");
    EXPECT_TRUE(prefix(entries.at(0)).unnamedWithCrossFeature);
    EXPECT_EQ(cross(entries.at(1)).declaration.text, "e : X");
    EXPECT_EQ(entries.at(1).rest.value().text, "[2]");
    EXPECT_TRUE(prefix(entries.at(1)).unnamedWithCrossFeature);
    EXPECT_EQ(cross(entries.at(2)).ref.value().text, "ref");
    EXPECT_EQ(cross(entries.at(2)).declaration.text, "n");
    EXPECT_FALSE(prefix(entries.at(2)).ref);
    EXPECT_EQ(cross(entries.at(3)).declaration.text, "a");
    EXPECT_EQ(entries.at(3).rest.value().text, "b : X");
    EXPECT_FALSE(prefix(entries.at(3)).unnamedWithCrossFeature);
    EXPECT_FALSE(prefix(entries.at(4)).crossFeature);
    EXPECT_FALSE(prefix(entries.at(4)).unnamedWithCrossFeature);
    EXPECT_EQ(cross(entries.at(5)).declaration.text, "[2]");
    EXPECT_FALSE(cross(entries.at(5)).hasIdentification);
    EXPECT_TRUE(prefix(entries.at(5)).unnamedWithCrossFeature);
    const CrossFeature& full = cross(entries.at(6));
    EXPECT_EQ(full.direction.value().text, "in");
    EXPECT_EQ(full.derived.value().text, "derived");
    EXPECT_EQ(full.abstractOrVariation.value().text, "abstract");
    EXPECT_EQ(full.constant.value().text, "constant");
    EXPECT_EQ(prefix(entries.at(7)).remainder.value().text, "#m");
    EXPECT_TRUE(prefix(compartments.at(1).entries.at(0)).unnamedWithCrossFeature);
    EXPECT_FALSE(prefix(compartments.at(2).entries.at(0)).unnamedWithCrossFeature);
    EXPECT_TRUE(prefix(compartments.at(2).entries.at(1)).unnamedWithCrossFeature);

    const auto name = [&graph](const char* identifier) -> const UsagePrefix& {
        return graph.nodes.at(graph.find(identifier).value().index).nameCompartment.value().usagePrefix.value();
    };
    EXPECT_EQ(name("a").crossFeature.value().declaration.text, "x");
    EXPECT_FALSE(name("a").unnamedWithCrossFeature);
    EXPECT_TRUE(name("b").unnamedWithCrossFeature);
    EXPECT_FALSE(name("c").crossFeature);
    EXPECT_FALSE(name("c").unnamedWithCrossFeature);
}

TEST(DiagramGraphContent, RedefinitionShorthandInDirectedFeatures) {
    const std::vector<std::string> inputs = {"in :>> h;", "in :>> h = 4;", "in :>> h : T;", "in redefines h : T [2];",
                                             "in :>> h { attribute i; }", "in :>> h, k;", "in abstract :>> h;"};
    std::string body = "    part-def d {\n        «part def» D\n        directed-features-compartment {\n";
    for (const auto& input : inputs) body += "            " + input + "\n";
    const auto graph = read(diagram(body + "        }\n    }\n"));
    const auto& entries = graph.nodes.at(0).compartments.at(0).entries;
    ASSERT_EQ(entries.size(), inputs.size());
    for (size_t i = 0; i < inputs.size(); ++i) {
        const TextualElement& element = entries.at(i).element.value();
        EXPECT_EQ(element.kind, ItemKind::Usage) << inputs.at(i);
        EXPECT_EQ(element.derivedOffset.value(), 3u) << inputs.at(i);
        std::string text = entries.at(i).text.text;
        text.insert(element.derivedOffset.value(), "derived ");
        EXPECT_TRUE(parsesAsSysML(text)) << text;
    }
}

TEST(DiagramGraphContent, DirectedFeaturesElements) {
    const std::vector<std::string> inputs = {
            "in out x;",                       // 0
            "in variant part x;",              // 1
            "in then part x;",                 // 2
            "in end part x;",                  // 3
            "in private part w;",              // 4
            "in derived feature x;",           // 5
            "in feature x;",                   // 6
            "in private variant part y;",      // 7
            "in public attribute a;",          // 8
            "in protected feature f;",         // 9
            "in package P;",                   // 10
            "in import A::*;",                 // 11
            "out part def E;",                 // 12
            "in alias x for y;",               // 13
            "in doc /* k */",                  // 14
            "in // ü\n ref x : A;",           // 15
            "in private out part v;"           // 16
    };
    std::string body = "    part-def d {\n        «part def» D\n        directed-features-compartment {\n";
    for (const auto& input : inputs) body += "            " + input + "\n";
    const auto graph = read(diagram(body + "        }\n    }\n"));
    const auto& entries = graph.nodes.at(0).compartments.at(0).entries;
    ASSERT_EQ(entries.size(), inputs.size());
    const auto element = [&entries](size_t i) -> const TextualElement& { return entries.at(i).element.value(); };
    const auto second = [&element](size_t i) { return textOf(element(i).secondDirection); };

    EXPECT_EQ(element(0).direction.value().text, "in");
    EXPECT_EQ(second(0), "out");
    EXPECT_EQ(element(0).body.value().text, "out x;");
    EXPECT_EQ(element(1).body.value().text, "variant part x;");
    EXPECT_EQ(element(1).derivedOffset.value(), std::string("in variant ").size());
    EXPECT_EQ(element(2).body.value().text, "then part x;");
    EXPECT_FALSE(element(2).derivedOffset);
    EXPECT_EQ(element(3).body.value().text, "end part x;");
    EXPECT_FALSE(element(3).derivedOffset);
    EXPECT_EQ(element(4).body.value().text, "part w;");
    EXPECT_EQ(element(4).visibility.value().text, "private");
    EXPECT_POSITION(element(4).visibility.value().position, 9, 15);
    EXPECT_POSITION(element(4).body.value().position, 9, 23);
    EXPECT_TRUE(element(5).derived);
    EXPECT_FALSE(element(5).derivedOffset);
    EXPECT_FALSE(element(6).derived);
    EXPECT_FALSE(element(6).derivedOffset);
    EXPECT_EQ(element(7).visibility.value().text, "private");
    EXPECT_EQ(element(8).visibility.value().text, "public");
    EXPECT_EQ(element(8).kind, ItemKind::Usage);
    EXPECT_EQ(element(9).visibility.value().text, "protected");
    EXPECT_EQ(element(10).kind, ItemKind::Other);
    EXPECT_EQ(element(11).kind, ItemKind::Import);
    for (size_t i : {10u, 11u, 12u, 13u, 14u}) EXPECT_FALSE(element(i).derivedOffset) << inputs.at(i);
    // byte offset behind a two byte character
    EXPECT_EQ(element(15).derivedOffset.value(), std::string("in // ü\n ").size());
    EXPECT_EQ(second(16), "out");
    EXPECT_EQ(element(16).direction.value().text, "in");
    EXPECT_EQ(element(16).visibility.value().text, "private");
    EXPECT_EQ(element(16).body.value().text, "out part v;");
    for (size_t i : {1u, 4u, 8u, 12u}) EXPECT_FALSE(element(i).secondDirection) << inputs.at(i);
    for (size_t i = 0; i < entries.size(); ++i) {
        const std::string& text = entries.at(i).text.text;
        const std::string& rest = element(i).body.value().text;
        ASSERT_GE(text.size(), rest.size());
        EXPECT_EQ(text.substr(text.size() - rest.size()), rest);
    }
}

TEST(DiagramGraphContent, QuotedIdentifiersOfEdgesAndDiagrams) {
    const auto graph = read(diagram(Nodes + "    subsetting 's' (u -> v)\n    annotation-link (c -> s)\n"));
    EXPECT_EQ(graph.find("s").value().type, ElementType::Edge);
    EXPECT_EQ(graph.identifierIndex().count("s"), 1u);

    const std::string self = diagram(Nodes + "    annotation-link k (c -> 'k')\n");
    expectDiagnostics(self, {expected(DiagnosticCode::SelfReferentialEdge, at(self, "'k'"))});

    const std::string defs = "    part-def a { «part def» A }\n    part-def b { «part def» B }\n    n-ary-association-dot o\n";
    const std::string clients = diagram(defs + "    n-ary-dependency-client-link (a -> o)\n"
                                               "    n-ary-dependency-client-link ('a' -> o)\n"
                                               "    n-ary-dependency-supplier-link (o -> b)\n");
    expectDiagnostics(clients, {expected(DiagnosticCode::NaryTooFewEnds, at(clients, "n-ary-association-dot"))});
    const std::string suppliers = diagram(defs + "    n-ary-dependency-client-link (a -> o)\n"
                                                 "    n-ary-dependency-supplier-link (o -> b)\n"
                                                 "    n-ary-dependency-supplier-link (o -> 'b')\n");
    expectDiagnostics(suppliers, {expected(DiagnosticCode::NaryTooFewEnds, at(suppliers, "n-ary-association-dot"))});

    const std::string toDiagram = "diagram 'g' general-view {\n    comment-without-keyword c { /* c */ }\n"
                                  "    annotation-link (c -> g)\n}\n";
    expectDiagnostics(toDiagram, {expected(DiagnosticCode::InvalidEdgeEnd, at(toDiagram, "g)"))});
    const std::string duplicate = "diagram 'g' general-view {\n    part-def g { «part def» G }\n}\n";
    expectDiagnostics(duplicate, {expected(DiagnosticCode::DuplicateIdentifier, at(duplicate, "part-def"))});
}

TEST(DiagramValidationRules, SuppressedLinkCounts) {
    const std::string dots = diagram("    n-ary-association-dot o\n    n-ary-association-dot o\n");
    expectDiagnostics(dots, {expected(DiagnosticCode::DuplicateIdentifier, at(dots, "n-ary-association-dot", 1))});

    const std::string supplier = diagram("    part-def a { «part def» A }\n    n-ary-association-dot o\n"
                                         "    n-ary-dependency-client-link (a -> o)\n"
                                         "    n-ary-dependency-supplier-link (o -> gone)\n");
    expectDiagnostics(supplier, {expected(DiagnosticCode::UnknownEdgeEnd, at(supplier, "gone"))});

    // two valid links violate "exactly one" whatever the invalid link was meant to be
    const std::string two = diagram("    part u { «part» u }\n    documentation-node n { «doc» /* d */ }\n"
                                    "    annotation-link (n -> u)\n    annotation-link (n -> u)\n"
                                    "    annotation-link (n -> gone)\n");
    expectDiagnostics(two, {expected(DiagnosticCode::AnnotationLinkCount, at(two, "documentation-node")),
                            expected(DiagnosticCode::UnknownEdgeEnd, at(two, "gone"))});
    const std::string one = diagram("    part u { «part» u }\n    documentation-node n { «doc» /* d */ }\n"
                                    "    annotation-link (n -> u)\n    annotation-link (n -> gone)\n");
    expectDiagnostics(one, {expected(DiagnosticCode::UnknownEdgeEnd, at(one, "gone"))});
}

namespace {

    /// `short/declared` of the names, each as written; also checks the normalized forms.
    std::string namesOf(const DeclaredNames& names) {
        const auto written = [](const std::optional<Name>& name) {
            if (!name) return std::string();
            EXPECT_EQ(name.value().normalized, normalizeIdentifier(name.value().written.text));
            return name.value().written.text;
        };
        return written(names.shortName) + "/" + written(names.declaredName);
    }

    std::vector<std::string> normalizedSegments(const std::vector<Name>& segments) {
        std::vector<std::string> result;
        for (const Name& segment : segments) result.push_back(segment.normalized);
        return result;
    }

    /// The entries of one compartment of a part definition with the given entries, one per line.
    std::vector<CompartmentEntry> entriesOf(const std::string& compartment, const std::vector<std::string>& inputs) {
        std::string body = "    part-def d {\n        «part def» D\n        " + compartment + " {\n";
        for (const auto& input : inputs) body += "            " + input + "\n";
        const DiagramGraph graph = read(diagram(body + "        }\n    }\n"));
        if (graph.nodes.size() != 1 || graph.nodes[0].compartments.size() != 1) {
            ADD_FAILURE() << "unexpected graph for " << compartment;
            return {};
        }
        return graph.nodes[0].compartments[0].entries;
    }

    struct ElementCase {
        std::string input;
        ItemKind kind;
        ElementDetail detail;
        bool keyword;
        /// `short/declared`
        std::string names;
        /// Any of `b` (bare name), `e` (end), `t` (then), `v` (variant).
        std::string flags = {};
    };

    void expectElements(const std::string& compartment, const std::vector<ElementCase>& cases) {
        std::vector<std::string> inputs;
        for (const auto& item : cases) inputs.push_back(item.input);
        const auto entries = entriesOf(compartment, inputs);
        ASSERT_EQ(entries.size(), cases.size()) << compartment;
        for (size_t i = 0; i < cases.size(); ++i) {
            const std::string where = compartment + ": " + cases[i].input;
            ASSERT_TRUE(entries[i].element.has_value()) << where;
            const TextualElement& element = entries[i].element.value();
            EXPECT_EQ(element.kind, cases[i].kind) << where;
            EXPECT_EQ(element.detail, cases[i].detail) << where;
            EXPECT_EQ(element.hasElementKeyword, cases[i].keyword) << where;
            EXPECT_EQ(namesOf(entries[i].names), cases[i].names) << where;
            const std::string flags = std::string(element.isBareName ? "b" : "") + (element.isEnd ? "e" : "") +
                                      (element.isThen ? "t" : "") + (element.isVariant ? "v" : "");
            EXPECT_EQ(flags, cases[i].flags) << where;
        }
    }

    constexpr auto U = ItemKind::Usage;
    constexpr auto D = ItemKind::Definition;
    constexpr auto O = ItemKind::Other;
    constexpr auto NONE = ElementDetail::None;

    /// Complete textual elements that the members and both variants compartments admit.
    const std::vector<ElementCase>& memberCases() {
        using E = ElementDetail;
        static const std::vector<ElementCase> cases = {
                // without element keyword
                {"part1;", U, NONE, false, "/part1", "b"},
                {"'a::b';", U, NONE, false, "/'a::b'", "b"},
                {"layout;", U, NONE, false, "/layout", "b"},
                {"<s> x;", U, NONE, false, "s/x"},
                {"x { }", U, NONE, false, "/x"},
                {"a : D;", U, NONE, false, "/a"},
                {"c = 3;", U, NONE, false, "/c"},
                {"in d;", U, NONE, false, "/d"},
                {"abstract q;", U, NONE, false, "/q"},
                {"f [2];", U, NONE, false, "/f"},
                {"g :> a;", U, NONE, false, "/g"},
                {":> a;", U, NONE, false, "/"},
                {": D;", U, NONE, false, "/"},
                {"end x;", U, NONE, false, "/x", "e"},
                {"end <e> y : A;", U, NONE, false, "e/y", "e"},
                // redefinition shorthand
                {":>> h = 4;", U, E::RedefinitionShorthand, false, "/"},
                {"redefines h : T;", U, E::RedefinitionShorthand, false, "/"},
                {"in :>> h;", U, E::RedefinitionShorthand, false, "/"},
                {"end :>> h;", U, E::RedefinitionShorthand, false, "/", "e"},
                {"ref :>> h;", U, NONE, true, "/"},
                {"part :>> h;", U, NONE, true, "/"},
                {"#m :>> h;", U, E::ExtendedUsage, true, "/"},
                // with element keyword
                {"part x;", U, NONE, true, "/x"},
                {"attribute <'s t'> 'u v' : Real;", U, NONE, true, "'s t'/'u v'"},
                {"item definition;", U, NONE, true, "/definition"},
                {"ref x;", U, NONE, true, "/x"},
                {"end ref x;", U, NONE, true, "/x", "e"},
                {"end part x;", U, NONE, true, "/x", "e"},
                {"end n part x;", U, NONE, true, "/x", "e"},
                {"individual i;", U, NONE, true, "/i"},
                {"snapshot s;", U, NONE, true, "/s"},
                {"enum e;", U, E::EnumerationUsage, true, "/e"},
                {"enum x : E;", U, E::EnumerationUsage, true, "/x"},
                {"#m x;", U, E::ExtendedUsage, true, "/x"},
                {"ref #m z;", U, E::ExtendedUsage, true, "/z"},
                {"#m part p;", U, NONE, true, "/p"},
                {"perform p;", U, NONE, true, "/"},
                {"perform action p2;", U, NONE, true, "/p2"},
                {"connect a to b;", U, NONE, true, "/"},
                {"binding b2 bind a = b;", U, NONE, true, "/b2"},
                {"message of x : T from a to b;", U, NONE, true, "/"},
                {"flow f of x : T from a to b;", U, NONE, true, "/f"},
                {"satisfy requirement r by s;", U, NONE, true, "/r"},
                {"part def P { part inner; }", D, NONE, false, "/P"},
                // KerML
                {"feature k;", U, E::KerMLFeature, true, "/k"},
                {"end feature k2;", U, E::KerMLFeature, true, "/k2", "e"},
                {"composite feature k3;", U, E::KerMLFeature, true, "/k3"},
                {"composite k4;", U, E::KerMLElement, false, "/k4"},
                {"var k5;", U, E::KerMLElement, false, "/k5"},
                {"const end k6;", U, E::KerMLElement, false, "/k6", "e"},
                {"step <st> s1;", U, E::KerMLElement, true, "st/s1"},
                {"expr ex;", U, E::KerMLElement, true, "/ex"},
                {"class C;", O, E::KerMLElement, false, "/C"},
                {"type T :> A;", O, E::KerMLElement, false, "/T"},
                {"namespace N;", O, E::KerMLElement, false, "/N"},
                // other elements
                {"part def <p> P2;", D, NONE, false, "p/P2"},
                {"metadata def md;", D, NONE, false, "/md"},
                {"#m def X;", D, NONE, false, "/X"},
                {"dependency a to b;", O, E::Dependency, false, "/"},
                {"dependency dn from a to b;", O, E::Dependency, false, "/dn"},
                {"#m dependency a to b;", O, E::Dependency, false, "/"},
                {"package Q { part inner; }", O, E::Package, false, "/Q"},
                {"library package L;", O, E::Package, false, "/L"},
                {"package;", O, E::Package, false, "/"},
                {"import A::*;", ItemKind::Import, NONE, false, "/"},
                {"comment Cn /* c */", ItemKind::Annotation, NONE, false, "/Cn"},
                {"/* c */", ItemKind::Annotation, NONE, false, "/"},
                {"doc Dn /* c */", ItemKind::Annotation, NONE, false, "/Dn"},
                {"language \"c\" /* c */", ItemKind::Annotation, NONE, false, "/"},
        };
        return cases;
    }
}

TEST(DiagramGraphLoweringData, ElementsOfMembersAndVariantsCompartments) {
    for (const std::string compartment :
         {"members-compartment", "variants-compartment", "variant-elementusages-compartment"})
        expectElements(compartment, memberCases());
}

TEST(DiagramGraphLoweringData, ElementsOfDirectedFeatures) {
    using E = ElementDetail;
    expectElements("directed-features-compartment",
                   {{"in x;", U, NONE, false, "/x", "b"},
                    {"in <s> x : T;", U, NONE, false, "s/x"},
                    {"in :>> h;", U, E::RedefinitionShorthand, false, "/"},
                    {"in ref x;", U, NONE, true, "/x"},
                    {"in part w { part inner; }", U, NONE, true, "/w"},
                    {"in enum e;", U, E::EnumerationUsage, true, "/e"},
                    {"in #m x;", U, E::ExtendedUsage, true, "/x"},
                    {"in feature k;", U, E::KerMLFeature, true, "/k"},
                    {"in end part x;", U, NONE, true, "/x", "e"},
                    {"in then part y;", U, NONE, true, "/y", "t"},
                    {"in variant part z;", U, NONE, true, "/z", "v"},
                    {"in variant v2;", U, NONE, false, "/", "v"},
                    {"in part def B;", D, NONE, false, "/B"},
                    {"in alias al for y;", ItemKind::Alias, NONE, false, "/al"},
                    {"in alias <'a s'> for y;", ItemKind::Alias, NONE, false, "'a s'/"},
                    {"in alias <s> 'n m' for Q::y;", ItemKind::Alias, NONE, false, "s/'n m'"},
                    {"in package P;", O, E::Package, false, "/P"},
                    {"in dependency dn from a to b;", O, E::Dependency, false, "/dn"},
                    {"in import A::*;", ItemKind::Import, NONE, false, "/"},
                    {"in doc /* k */", ItemKind::Annotation, NONE, false, "/"}});
}

TEST(DiagramGraphLoweringData, NamesOfUsageEntries) {
    for (const std::string compartment : {"features-compartment", "attributes-compartment", "enums-compartment",
                                          "items-compartment", "parts-compartment"}) {
        const auto entries = entriesOf(compartment, {"x : A;", "<s> y [2];", "'q r' = 3;", "diagram;", "ref <'t'> z;",
                                                     ":>> h;", "[2];", "= 3;", "^ w;", "end n : X;", "end a b : X;"});
        ASSERT_EQ(entries.size(), 11u) << compartment;
        const std::vector<std::string> names = {"/x", "s/y", "/'q r'", "/diagram", "'t'/z", "/", "/", "/", "/w", "/", "/b"};
        for (size_t i = 0; i < entries.size(); ++i) {
            EXPECT_EQ(namesOf(entries[i].names), names[i]) << compartment << ": " << entries[i].text.text;
            EXPECT_EQ(entries[i].hasDeclaration, i != 7) << compartment << ": " << entries[i].text.text;
        }
        EXPECT_EQ(entries[2].names.declaredName.value().normalized, "q r");
        EXPECT_EQ(entries[4].names.shortName.value().normalized, "t");
        EXPECT_POSITION(entries[1].names.declaredName.value().written.position, 6, 16);
    }
}

TEST(DiagramGraphLoweringData, NamesOfPackagesEntries) {
    const auto graph = read(diagram(
            "    package-with-name-in-tab p {\n"
            "        P\n"
            "        packages-compartment { A; <s> 'B c'; ^ layout; }\n"
            "    }\n"));
    const auto& entries = graph.nodes.at(0).compartments.at(0).entries;
    ASSERT_EQ(entries.size(), 3u);
    EXPECT_EQ(namesOf(entries.at(0).names), "/A");
    EXPECT_EQ(namesOf(entries.at(1).names), "s/'B c'");
    EXPECT_EQ(entries.at(1).names.declaredName.value().normalized, "B c");
    EXPECT_EQ(namesOf(entries.at(2).names), "/layout");
}

TEST(DiagramGraphLoweringData, RelationshipNamesAndTargets) {
    const std::vector<std::pair<std::string, RelationshipName>> names = {
            {"defines", RelationshipName::Defines},
            {"defined by", RelationshipName::DefinedBy},
            {"specializes", RelationshipName::Specializes},
            {"specialized by", RelationshipName::SpecializedBy},
            {"connect to", RelationshipName::ConnectTo},
            {"subsets", RelationshipName::Subsets},
            {"subsetted by", RelationshipName::SubsettedBy},
            {"performs", RelationshipName::Performs},
            {"performed by", RelationshipName::PerformedBy},
            {"allocated", RelationshipName::Allocated},
            {"allocated to", RelationshipName::AllocatedTo},
            {"satisfy", RelationshipName::Satisfy},
            {"satisfied by", RelationshipName::SatisfiedBy},
            {"defined \n\t by", RelationshipName::DefinedBy}};
    std::vector<std::string> inputs;
    for (const auto& [text, name] : names) inputs.push_back(text + " 'a::b' :: C;");
    std::string body = "    package-with-name-in-tab p {\n        P\n        relationships-compartment {\n";
    for (const auto& input : inputs) body += "            " + input + "\n";
    const auto graph = read(diagram(body + "        }\n    }\n"));
    const auto& entries = graph.nodes.at(0).compartments.at(0).entries;
    ASSERT_EQ(entries.size(), names.size());
    for (size_t i = 0; i < names.size(); ++i) {
        EXPECT_EQ(entries.at(i).relationship.value(), names[i].second) << names[i].first;
        EXPECT_EQ(namesOf(entries.at(i).names), "/") << names[i].first;
        const QualifiedName& target = entries.at(i).relationshipTarget.value();
        EXPECT_EQ(target.text, "'a::b' :: C");
        EXPECT_EQ(normalizedSegments(target.segments), (std::vector<std::string>{"a::b", "C"}));
        EXPECT_EQ(target.segments.at(0).written.text, "'a::b'");
    }
}

TEST(DiagramGraphLoweringData, SegmentsOfAliasesAndLabels) {
    const auto graph = read(diagram(
            "    part-def a { «part def» A «alias» B, 'x::y'::'z', layout::C::D }\n"
            "    part b { «part» b «alias» Q::'r s' }\n"
            "    binary-dependency d1 (a -> b) { N::'m::n' }\n"
            "    binary-dependency d2 (a -> b) { <s> d }\n"));
    const auto& aliases = graph.nodes.at(0).nameCompartment.value().aliases;
    ASSERT_EQ(aliases.size(), 3u);
    EXPECT_EQ(normalizedSegments(aliases.at(0).segments), (std::vector<std::string>{"B"}));
    EXPECT_EQ(aliases.at(1).text, "'x::y'::'z'");
    EXPECT_EQ(normalizedSegments(aliases.at(1).segments), (std::vector<std::string>{"x::y", "z"}));
    EXPECT_EQ(aliases.at(1).segments.at(1).written.text, "'z'");
    EXPECT_EQ(normalizedSegments(aliases.at(2).segments), (std::vector<std::string>{"layout", "C", "D"}));
    const auto& usageAliases = graph.nodes.at(1).nameCompartment.value().aliases;
    ASSERT_EQ(usageAliases.size(), 1u);
    EXPECT_EQ(normalizedSegments(usageAliases.at(0).segments), (std::vector<std::string>{"Q", "r s"}));
    EXPECT_EQ(normalizedSegments(graph.edges.at(0).label.value().segments), (std::vector<std::string>{"N", "m::n"}));
    EXPECT_TRUE(graph.edges.at(1).label.value().segments.empty());
}

TEST(DiagramGraphLoweringData, EntryPrefixDoesNotChangeTheElement) {
    const auto entries = entriesOf("variants-compartment", {"/ e;", "^ part x;"});
    ASSERT_EQ(entries.size(), 2u);
    EXPECT_EQ(entries.at(0).prefix, EntryPrefix::Derived);
    EXPECT_FALSE(entries.at(0).element.value().hasElementKeyword);
    EXPECT_FALSE(entries.at(0).element.value().isBareName);
    EXPECT_EQ(namesOf(entries.at(0).names), "/e");
    EXPECT_EQ(entries.at(1).prefix, EntryPrefix::Inherited);
    EXPECT_TRUE(entries.at(1).element.value().hasElementKeyword);
    EXPECT_EQ(namesOf(entries.at(1).names), "/x");
}

namespace {

    TEST(DiagramGraphEntries, WhatABodyWouldReadDifferently) {
        const auto graph = read(diagram(
                "part-def d { «part def» D\n"
                "  members-compartment { x :> a; 'y' subsets a.b [2]; end e : T; end : T; v : D :> a; ref r :> a; ordered;\n"
                "      part :>> B::P; z ~T; end w chains a.b; enum k; ref enum l; }\n"
                "  features-compartment { f :> a; ref g :> a; :>> B::'Q R'; }\n"
                "  directed-features-compartment { in h :> a; in a::b :> c; }\n"
                "}\n"
                "part u { «part» :>> B::c.d [1] }\n"));
        const Node& definition = graph.nodes.at(0);
        const auto& members = definition.compartments.at(0).entries;
        const auto offset = [&members](size_t i) { return members.at(i).referenceOffset; };
        EXPECT_EQ(offset(0), std::optional<size_t>(0));
        EXPECT_EQ(offset(1), std::optional<size_t>(0));
        EXPECT_EQ(offset(2), std::optional<size_t>(3));
        EXPECT_EQ(offset(3), std::optional<size_t>(3));
        EXPECT_FALSE(offset(4) || offset(5) || offset(6));
        EXPECT_FALSE(members.at(6).element->isBareName);
        EXPECT_EQ(members.at(7).effectiveName->normalized, "P");
        EXPECT_EQ(members.at(8).element->detail, ElementDetail::KerMLElement);
        EXPECT_EQ(members.at(9).element->detail, ElementDetail::KerMLElement);
        EXPECT_FALSE(members.at(10).element->prefixedEnumeration);
        EXPECT_TRUE(members.at(11).element->prefixedEnumeration);

        const auto& features = definition.compartments.at(1).entries;
        EXPECT_EQ(features.at(0).referenceOffset, std::optional<size_t>(0));
        EXPECT_FALSE(features.at(1).referenceOffset);
        EXPECT_EQ(features.at(2).effectiveName->normalized, "Q R");

        const auto& directed = definition.compartments.at(2).entries;
        EXPECT_EQ(directed.at(0).element->kind, ItemKind::Usage);
        EXPECT_EQ(directed.at(0).element->detail, ElementDetail::None);
        EXPECT_EQ(directed.at(0).element->derivedOffset, std::optional<size_t>(3));
        EXPECT_EQ(directed.at(0).names.declaredName->normalized, "h");
        EXPECT_EQ(directed.at(1).element->detail, ElementDetail::KerMLElement);

        EXPECT_EQ(graph.nodes.at(1).nameCompartment->declaration->effectiveName->normalized, "d");
    }
}
