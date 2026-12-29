//
// Reads the text of a `.sysmlg` file.
//
#pragma once

#include <string>
#include <vector>

#include <sysmlv2/graphical/Diagnostic.h>
#include <sysmlv2/graphical/DiagramGraph.h>
#include <sysmlv2/sysmlv2file_global.h>

namespace SysMLv2::Files::Graphical {

    struct DiagramReadResult {
        /// Empty if the text could not be parsed.
        DiagramGraph graph;
        std::vector<Diagnostic> diagnostics;
    };

    /**
     * Parses a diagram file, builds its graph (only without syntax errors) and validates it. Writes nothing to the console.
     * The parse runs under the same guards as the textual parsers of a Workspace (see "Limits of a text" in Workspace.h): on a
     * thread with a large stack, and a text that is nested too deeply or needs too much look-ahead gives one diagnostic
     * (DiagnosticCode::LimitExceeded) and an empty graph. There is no deadline here: the time grows with the square of the number of
     * typed entries of one usage compartment (roughly 15 s for the about 9000 that the look-ahead budget allows); a caller that needs
     * to stop it uses a Workspace. An exception inside the reader becomes a diagnostic (DiagnosticCode::InternalError).
     * @param text content of the file, UTF-8 (a byte order mark is allowed).
     */
    SYSMLV2FILE_EXPORT DiagramReadResult readDiagram(const std::string& text);
}
