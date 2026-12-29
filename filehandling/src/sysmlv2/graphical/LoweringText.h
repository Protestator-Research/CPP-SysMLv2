//
// The text the lowering produces, before and while it is written (private header of the sysmlv2parser library).
//
#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <sysmlv2/graphical/DiagramLowering.h>

namespace SysMLv2::Files::Graphical::Detail {

    /// A part of a member: verbatim text of the diagram, or inserted text that stands for the element at `source`.
    struct Fragment {
        std::string text;
        SourcePosition source;
        bool verbatim = false;
    };

    /// The text in front of the body of a member.
    class Line {
    public:
        /// Inserted text (keywords, operators, names).
        Line& glue(std::string_view text, const SourcePosition& element);
        /// Inserted word, separated by a space from what precedes it.
        Line& word(std::string_view text, const SourcePosition& element);
        /// Text of the diagram, separated by a space from what precedes it.
        Line& copy(const TextPiece& piece);
        /**
         * The text of the diagram with words inserted at byte offsets (ascending), each separated by spaces from the text
         * around it.
         */
        Line& copy(const TextPiece& piece, const std::vector<std::pair<size_t, std::string_view>>& insertions,
                   const SourcePosition& element);

        const std::vector<Fragment>& fragments() const { return Fragments; }

    private:
        std::vector<Fragment> Fragments;

        void separate(const SourcePosition& element);
    };

    /// A member of a namespace or of a relationship body.
    struct Member {
        /// Position of the construct that produces the member; members are written in this order.
        SourcePosition order;
        Line head;
        /// The member ends with `;` or with a body (comments and copied elements do neither).
        bool terminated = false;
        /// Index of the member list that forms the body.
        std::optional<size_t> body;
    };

    /// Member lists by index; list 0 is the root namespace.
    struct Outline {
        std::vector<Member> members;
        std::vector<std::vector<size_t>> lists;

        void add(size_t list, Member member);
    };

    /// Writes the members of list 0 and of their bodies (without recursion). If the text would be larger than @p maximumSize bytes,
    /// writing stops and the position of the member that does not fit is returned (text and positions are incomplete then).
    std::optional<SourcePosition> write(Outline& outline, std::string& text, PositionMap& positions, size_t maximumSize);

    /// PositionMap::toSource() for many positions: they have to be asked for in ascending order, and all of them together cost one pass
    /// over the map.
    class PositionCursor {
    public:
        explicit PositionCursor(const PositionMap& positions) : Segments(positions.segments) {}
        std::optional<SourcePosition> at(const SourcePosition& target);

    private:
        const std::vector<PositionSegment>& Segments;
        /// The segment of the last position, and how far it has been walked (verbatim segments).
        size_t Segment = 0;
        size_t Offset = 0;
        bool Entered = false;
        SourcePosition Output, Source, Result;
    };

    /// Position of the character that follows @p text if it starts at @p start.
    SourcePosition advancePosition(SourcePosition start, std::string_view text);

    /// Byte offset in the text of @p piece of the position @p position, the size of the text if it is not inside.
    size_t offsetOf(const TextPiece& piece, const SourcePosition& position);
}
