#include "LoweringText.h"

#include <algorithm>
#include <cctype>
#include <tuple>

namespace SysMLv2::Files::Graphical {

    namespace {
        bool before(const SourcePosition& left, const SourcePosition& right) {
            return std::tie(left.line, left.column) < std::tie(right.line, right.column);
        }

        /// The byte starts a code point of UTF-8.
        bool startsCharacter(char byte) { return (static_cast<unsigned char>(byte) & 0xC0) != 0x80; }

        bool isSpace(char byte) { return std::isspace(static_cast<unsigned char>(byte)) != 0; }
    }

    std::optional<SourcePosition> PositionMap::toSource(size_t line, size_t column) const {
        return Detail::PositionCursor(*this).at({line, column});
    }

    namespace Detail {

        std::optional<SourcePosition> PositionCursor::at(const SourcePosition& target) {
            if (Segments.empty()) return std::nullopt;
            if (before(target, Segments.front().start)) return Segments.front().source;
            // the last segment that does not start behind the target; searched from that of the previous position on
            const auto next = std::upper_bound(Segments.begin() + static_cast<std::ptrdiff_t>(Segment), Segments.end(), target,
                                               [](const SourcePosition& position, const PositionSegment& segment) {
                                                   return before(position, segment.start);
                                               });
            const size_t found = static_cast<size_t>(next - Segments.begin()) - 1;
            const PositionSegment& segment = Segments[found];
            if (found != Segment || !Entered) {
                Segment = found;
                Entered = true;
                Offset = 0;
                Output = segment.start;
                Source = Result = segment.source;
            }
            if (!segment.verbatim) return segment.source;
            while (Offset < segment.text.size() && !before(target, Output)) {
                Result = Source;
                size_t end = Offset + 1;
                while (end < segment.text.size() && !startsCharacter(segment.text[end])) ++end;
                const std::string_view character(segment.text.data() + Offset, end - Offset);
                Output = advancePosition(Output, character);
                Source = advancePosition(Source, character);
                Offset = end;
            }
            return Result;
        }

        SourcePosition advancePosition(SourcePosition start, std::string_view text) {
            for (const char byte : text) {
                if (byte == '\n') {
                    ++start.line;
                    start.column = 0;
                } else if (startsCharacter(byte)) {
                    ++start.column;
                }
            }
            return start;
        }

        size_t offsetOf(const TextPiece& piece, const SourcePosition& position) {
            SourcePosition current = piece.position;
            for (size_t i = 0; i < piece.text.size(); ++i) {
                if (startsCharacter(piece.text[i]) && !before(current, position)) return i;
                current = advancePosition(current, std::string_view(piece.text.data() + i, 1));
            }
            return piece.text.size();
        }

        void Line::separate(const SourcePosition& element) {
            if (!Fragments.empty() && !Fragments.back().text.empty() && !isSpace(Fragments.back().text.back()))
                Fragments.push_back({" ", element, false});
        }

        Line& Line::glue(std::string_view text, const SourcePosition& element) {
            if (!text.empty()) Fragments.push_back({std::string(text), element, false});
            return *this;
        }

        Line& Line::word(std::string_view text, const SourcePosition& element) {
            separate(element);
            return glue(text, element);
        }

        Line& Line::copy(const TextPiece& piece) {
            separate(piece.position);
            Fragments.push_back({piece.text, piece.position, true});
            return *this;
        }

        Line& Line::copy(const TextPiece& piece, const std::vector<std::pair<size_t, std::string_view>>& insertions,
                         const SourcePosition& element) {
            if (insertions.empty()) return copy(piece);
            separate(element);
            const std::string& text = piece.text;
            size_t done = 0;
            const auto copyUpTo = [this, &piece, &text, &done](size_t end) {
                if (end > done)
                    Fragments.push_back({text.substr(done, end - done),
                                         advancePosition(piece.position, std::string_view(text).substr(0, done)), true});
                done = end;
            };
            for (const auto& [offset, inserted] : insertions) {
                copyUpTo(std::min(offset, text.size()));
                separate(element);
                glue(inserted, element);
                if (done < text.size() && !isSpace(text[done])) glue(" ", element);
            }
            copyUpTo(text.size());
            return *this;
        }

        void Outline::add(size_t list, Member member) {
            lists[list].push_back(members.size());
            members.push_back(std::move(member));
        }

        namespace {
            class Writer {
            public:
                Writer(std::string& text, PositionMap& positions, size_t maximumSize)
                        : Text(text), Positions(positions), MaximumSize(maximumSize) {}

                bool full() const { return Full; }

                void append(const std::string& text, const SourcePosition& source, bool verbatim) {
                    if (text.empty() || Full) return;
                    if (text.size() > MaximumSize - Text.size()) {
                        Full = true;
                        return;
                    }
                    Positions.segments.push_back({Current, source, verbatim ? text : std::string(), verbatim});
                    Text += text;
                    Current = advancePosition(Current, text);
                }

                void glue(const std::string& text, const SourcePosition& source) { append(text, source, false); }

            private:
                std::string& Text;
                PositionMap& Positions;
                size_t MaximumSize;
                bool Full = false;
                SourcePosition Current{1, 0};
            };

            /// The indentation stops growing here, so that the size of the text stays linear in the nesting depth.
            constexpr size_t MaximumIndentation = 32;

            std::string indentation(size_t depth) { return std::string(4 * std::min(depth, MaximumIndentation), ' '); }
        }

        std::optional<SourcePosition> write(Outline& outline, std::string& text, PositionMap& positions, size_t maximumSize) {
            for (auto& list : outline.lists)
                std::stable_sort(list.begin(), list.end(), [&outline](size_t left, size_t right) {
                    return before(outline.members[left].order, outline.members[right].order);
                });

            struct Frame {
                size_t list;
                size_t next;
                /// Position of the element whose body is written.
                SourcePosition element;
            };
            Writer writer(text, positions, maximumSize);
            std::vector<Frame> frames{{0, 0, {1, 0}}};
            while (!frames.empty()) {
                Frame& frame = frames.back();
                if (frame.next == outline.lists[frame.list].size()) {
                    const SourcePosition element = frame.element;
                    frames.pop_back();
                    if (!frames.empty()) writer.glue(indentation(frames.size() - 1) + "}\n", element);
                    if (writer.full()) return element;
                    continue;
                }
                const Member& member = outline.members[outline.lists[frame.list][frame.next++]];
                writer.glue(indentation(frames.size() - 1), member.order);
                for (const Fragment& fragment : member.head.fragments())
                    writer.append(fragment.text, fragment.source, fragment.verbatim);
                if (member.body && !outline.lists[*member.body].empty()) {
                    writer.glue(" {\n", member.order);
                    frames.push_back({*member.body, 0, member.order});
                } else {
                    writer.glue(member.terminated ? ";\n" : "\n", member.order);
                }
                if (writer.full()) return member.order;
            }
            return std::nullopt;
        }
    }
}
