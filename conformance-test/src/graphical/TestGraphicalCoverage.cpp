//
// Rule coverage of the graphical grammar by the example diagrams: every rule that is specific to SysMLv2Graphical.g4 (the
// rules of the productions of the standard, as pinned in the manifest, the rules of the carrier format and the overridden
// rules of the textual grammars) has to be used by at least one example, except those the deviations file lists as
// unreachable.
//
#include <gtest/gtest.h>

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include <antlr4-runtime/ANTLRInputStream.h>
#include <antlr4-runtime/CommonTokenStream.h>
#include <antlr4-runtime/ParserRuleContext.h>

#include <nlohmann/json.hpp>

#include <sysmlv2/graphical/parser/SysMLv2GraphicalLexer.h>
#include <sysmlv2/graphical/parser/SysMLv2GraphicalParser.h>

namespace {

    namespace fs = std::filesystem;

    nlohmann::json readJson(const std::string& name) {
        std::ifstream stream(fs::path(CONFORMANCE_GRAPHICAL_GRAMMAR_DIR) / name, std::ios::binary);
        EXPECT_TRUE(stream) << name;
        return nlohmann::json::parse(stream);
    }

    /// The diagrams that are meant to parse: valid/, the pairs of lowering/ and lowering/unsupported/.
    std::vector<fs::path> examples() {
        const fs::path data(CONFORMANCE_GRAPHICAL_DIR);
        std::vector<fs::path> files;
        for (const fs::path& directory : {data / "valid", data / "lowering", data / "lowering" / "unsupported"})
            for (const auto& entry : fs::directory_iterator(directory))
                if (entry.path().extension() == ".sysmlg") files.push_back(entry.path());
        std::sort(files.begin(), files.end());
        return files;
    }

    void collect(const antlr4::tree::ParseTree* tree, const std::vector<std::string>& names, std::set<std::string>& used) {
        const auto* context = dynamic_cast<const antlr4::ParserRuleContext*>(tree);
        if (context == nullptr) return;
        used.insert(names.at(context->getRuleIndex()));
        for (const auto* child : context->children) collect(child, names, used);
    }

    TEST(GraphicalGrammarCoverage, EveryGraphicalRuleIsUsedByAnExample) {
        std::set<std::string> used;
        std::set<std::string> known;
        for (const fs::path& file : examples()) {
            std::ifstream stream(file, std::ios::binary);
            ASSERT_TRUE(stream) << file;
            std::ostringstream content;
            content << stream.rdbuf();

            antlr4::ANTLRInputStream input(content.str());
            SysMLv2GraphicalLexer lexer(&input);
            antlr4::CommonTokenStream tokens(&lexer);
            SysMLv2GraphicalParser parser(&tokens);
            auto* tree = parser.diagram_file();
            ASSERT_EQ(lexer.getNumberOfSyntaxErrors(), 0u) << file;
            ASSERT_EQ(parser.getNumberOfSyntaxErrors(), 0u) << file;
            collect(tree, parser.getRuleNames(), used);
            if (known.empty()) known.insert(parser.getRuleNames().begin(), parser.getRuleNames().end());
        }

        std::set<std::string> graphical;
        const auto manifest = readJson("SysMLv2Graphical.manifest.json");
        for (const auto& productions : manifest.at("clauses"))
            for (const auto& rule : productions)
                if (!rule.is_null()) graphical.insert(rule.get<std::string>());
        const auto deviations = readJson("SysMLv2Graphical.deviations.json");
        for (const char* section : {"added_rules", "intended_overrides"})
            for (const auto& entry : deviations.at(section)) graphical.insert(entry.at("rule").get<std::string>());
        std::set<std::string> unreachable;
        for (const auto& entry : deviations.at("unreachable_rules")) unreachable.insert(entry.at("rule").get<std::string>());

        ASSERT_GT(graphical.size(), 100u);
        std::string uncovered;
        for (const std::string& rule : graphical) {
            EXPECT_EQ(known.count(rule), 1u) << "the generated parser has no rule " << rule;
            if (unreachable.count(rule) > 0) {
                EXPECT_EQ(used.count(rule), 0u) << rule << " is listed as unreachable";
            } else if (used.count(rule) == 0) {
                uncovered += " " + rule;
            }
        }
        EXPECT_EQ(uncovered, "") << "rules without an example";
    }
}
