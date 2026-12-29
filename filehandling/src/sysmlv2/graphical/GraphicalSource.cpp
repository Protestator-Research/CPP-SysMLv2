#include "GraphicalSource.h"

#include <algorithm>

#include <boost/uuid/uuid_generators.hpp>

#include "LoweringText.h"

namespace SysMLv2::Files::Graphical::Detail {

    std::optional<LoweringResult> lowerSource(const DiagramReadResult& read, const std::string& sourceName,
                                              std::vector<std::shared_ptr<ParserError>>& errors, size_t maximumTextSize,
                                              std::string (*shorten)(const std::string&)) {
        LoweringResult lowered;
        const std::vector<Diagnostic>* diagnostics = &read.diagnostics;
        if (diagnostics->empty()) {
            lowered = lowerDiagram(read.graph, maximumTextSize);
            diagnostics = &lowered.diagnostics;
        }
        if (diagnostics->empty()) return lowered;
        for (const Diagnostic& diagnostic : *diagnostics) {
            // (InternalError does not get here today: the reading behind a Workspace lets exceptions through, only readDiagram() turns
            // them into that diagnostic; it is mapped so that it is not taken for a problem of the diagram if that changes)
            const bool syntax = diagnostic.code == DiagnosticCode::SyntaxError || diagnostic.code == DiagnosticCode::InvalidEncoding ||
                                diagnostic.code == DiagnosticCode::LimitExceeded;
            const ErrorType type = syntax ? ErrorType::SYNTAX_ERROR
                                   : diagnostic.code == DiagnosticCode::InternalError ? ErrorType::INTERNAL_ERROR : ErrorType::LOGICAL_ERROR;
            errors.push_back(std::make_shared<ParserError>(
                    boost::uuids::random_generator()(), "", type,
                    diagnostic.code == DiagnosticCode::SyntaxError ? shorten(diagnostic.message) : diagnostic.message,
                    static_cast<int>(diagnostic.line), static_cast<int>(diagnostic.column), sourceName));
        }
        return std::nullopt;
    }

    void mapToDiagram(const PositionMap& positions, std::vector<std::shared_ptr<ParserError>>& errors, ResolutionData& data,
                      const std::function<void()>& check) {
        struct Target {
            int* line;
            int* column;
        };
        std::vector<Target> targets;
        const auto add = [&targets](int& line, int& column) {
            if (line < 0 || column < 0) {
                line = -1;
                column = -1;
            } else {
                targets.push_back({&line, &column});
            }
        };
        // (the errors are immutable: their positions are mapped in a copy, and they are made anew)
        std::vector<std::pair<int, int>> errorPositions;
        errorPositions.reserve(errors.size());
        for (const auto& error : errors) errorPositions.emplace_back(error->getLine(), error->getColumn());
        for (auto& [line, column] : errorPositions) add(line, column);
        for (auto& reference : data.references) add(reference.line, reference.column);
        for (auto& record : data.imports) add(record->line, record->column);
        for (auto& record : data.aliases) add(record->line, record->column);
        for (auto& diagnostic : data.diagnostics) add(diagnostic.line, diagnostic.column);

        std::sort(targets.begin(), targets.end(), [](const Target& left, const Target& right) {
            return *left.line != *right.line ? *left.line < *right.line : *left.column < *right.column;
        });
        check();
        PositionCursor cursor(positions);
        size_t done = 0;
        for (const Target& target : targets) {
            const auto source = cursor.at({static_cast<size_t>(*target.line), static_cast<size_t>(*target.column)});
            *target.line = source ? static_cast<int>(source->line) : -1;
            *target.column = source ? static_cast<int>(source->column) : -1;
            if (++done % 256 == 0) check();
        }

        for (size_t i = 0; i < errors.size(); ++i) {
            auto& error = errors[i];
            std::string message = error->description();
            // (the diagram itself was parsed without errors: these are about the generated text)
            if (error->errorType() == ErrorType::SYNTAX_ERROR || error->errorType() == ErrorType::KEYWORD_MISUSE) {
                message = "in the SysML text generated from this diagram: " + message;
            }
            error = std::make_shared<ParserError>(error->getElementID(), error->getProjectName(), error->errorType(), message,
                                                  errorPositions[i].first, errorPositions[i].second, error->getSource());
        }
    }
}
