//
// Diagnostics for the diagram description format `.sysmlg` (reading, validation and lowering).
//
#pragma once

#include <cstddef>
#include <string>

namespace SysMLv2::Files::Graphical {

    /// Kind of a problem found while reading, validating or translating a diagram file.
    enum class DiagnosticCode {
        /// The text does not match the grammar.
        SyntaxError,
        /// The input is not valid UTF-8.
        InvalidEncoding,
        /// Two diagrams, nodes or edges use the same identifier.
        DuplicateIdentifier,
        /// An edge end names an identifier that does not exist.
        UnknownEdgeEnd,
        /// An edge end names the edge itself.
        SelfReferentialEdge,
        /// Both ends of an annotation link or of a specialization edge denote the same element.
        SameElementAtBothEnds,
        /// An edge end denotes a kind of element that the edge symbol does not allow.
        InvalidEdgeEnd,
        /// A node has more than one ownership edge.
        MultipleOwners,
        /// The ownership (edges and nesting) is cyclic.
        OwnershipCycle,
        /// An n-ary association dot without client link.
        MissingNaryClient,
        /// An n-ary association dot without supplier link.
        MissingNarySupplier,
        /// An n-ary dependency with only one client and only one supplier.
        NaryTooFewEnds,
        /// A documentation or textual representation node without exactly one annotation link.
        AnnotationLinkCount,
        /// A layout with a negative width or height.
        NegativeLayoutSize,
        /// A layout value that is not a finite number (e.g. `1e999`).
        InvalidLayoutValue,
        /// A construct of a diagram that the translation into the textual notation does not support yet.
        UnsupportedInStage1,
        /// The text exceeds a limit (nesting, look-ahead, size of the lowered text) and is not read.
        LimitExceeded,
        /// The reader failed (a programming error or lack of memory); nothing is read.
        InternalError
    };

    /// One problem in a diagram file.
    struct Diagnostic {
        DiagnosticCode code;
        /// Human readable description (English).
        std::string message;
        /// 1-based line.
        size_t line;
        /// 0-based column, counted in code points.
        size_t column;
        /// UnsupportedInStage1 only: MappingRow::key of the mapping row that says why, else empty.
        std::string row{};
    };
}
