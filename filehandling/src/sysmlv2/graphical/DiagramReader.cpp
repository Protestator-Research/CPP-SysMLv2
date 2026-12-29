#include <sysmlv2/graphical/DiagramReader.h>

#include <antlr4-runtime/ANTLRInputStream.h>
#include <antlr4-runtime/BaseErrorListener.h>
#include <antlr4-runtime/Exceptions.h>

#include <sysmlv2/graphical/DiagramGraphBuilder.h>
#include <sysmlv2/graphical/DiagramValidation.h>

#include "GraphicalParse.h"

namespace SysMLv2::Files::Graphical {

    namespace {
        class CollectingErrorListener : public antlr4::BaseErrorListener {
        public:
            explicit CollectingErrorListener(std::vector<Diagnostic>& diagnostics) : Diagnostics(diagnostics) {}

            void syntaxError(antlr4::Recognizer*, antlr4::Token*, size_t line, size_t charPositionInLine,
                             const std::string& message, std::exception_ptr) override {
                Diagnostics.push_back({DiagnosticCode::SyntaxError, message, line, charPositionInLine});
            }

        private:
            std::vector<Diagnostic>& Diagnostics;
        };
    }

    namespace {
        /// Where the first byte of @p text that is not valid UTF-8 is: line and column (in code points, a byte order mark not counted).
        /// The start of the text if there is none that this check finds.
        SourcePosition firstInvalidByte(const std::string& text) {
            SourcePosition position{1, 0};
            size_t i = text.rfind("\xEF\xBB\xBF", 0) == 0 ? 3 : 0;
            while (i < text.size()) {
                const auto lead = static_cast<unsigned char>(text[i]);
                const size_t length = lead < 0x80 ? 1 : lead >= 0xC2 && lead <= 0xDF ? 2 : lead >= 0xE0 && lead <= 0xEF ? 3
                                      : lead >= 0xF0 && lead <= 0xF4 ? 4 : 0;
                if (length == 0 || i + length > text.size()) return position;
                for (size_t k = 1; k < length; ++k) {
                    const auto byte = static_cast<unsigned char>(text[i + k]);
                    // (the range of the second byte excludes overlong forms, surrogates and values above U+10FFFF)
                    const unsigned char low = k > 1 ? 0x80 : lead == 0xE0 ? 0xA0 : lead == 0xF0 ? 0x90 : 0x80;
                    const unsigned char high = k > 1 ? 0xBF : lead == 0xED ? 0x9F : lead == 0xF4 ? 0x8F : 0xBF;
                    if (byte < low || byte > high) return position;
                }
                if (lead == '\n') {
                    ++position.line;
                    position.column = 0;
                } else {
                    ++position.column;
                }
                i += length;
            }
            return {1, 0};
        }
    }

    DiagramReadResult Detail::readDiagramWith(const std::string& text, const GuardedParse& parse,
                                              const std::function<void(const char*)>& done) {
        DiagramReadResult result;
        CollectingErrorListener errorListener(result.diagnostics);
        antlr4::ANTLRInputStream input;
        try {
            input.load(text);
        } catch (const antlr4::IllegalArgumentException&) {
            const SourcePosition at = firstInvalidByte(text);
            result.diagnostics.push_back({DiagnosticCode::InvalidEncoding, "The input is not valid UTF-8.", at.line, at.column});
            return result;
        }
        SysMLv2GraphicalLexer lexer(&input);
        lexer.removeErrorListeners();
        lexer.addErrorListener(&errorListener);

        bool built = false;
        const auto limit = parse(lexer, errorListener, [&](SysMLv2GraphicalParser::Diagram_fileContext& tree) {
            if (!result.diagnostics.empty()) return;
            result.graph = buildDiagramGraph(tree);
            done("build");
            built = true;
        });
        if (limit) result.diagnostics.push_back(*limit);
        if (built) {
            result.diagnostics = validate(result.graph);
            done("validate");
        }
        return result;
    }

    DiagramReadResult readDiagram(const std::string& text) {
        return Detail::readDiagramGuarded(text);
    }
}
