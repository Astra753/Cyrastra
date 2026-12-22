#pragma once

#include "cyrastra/source/source_id.hpp"
#include "cyrastra/source/source_span.hpp"

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace cyrastra::source {

class SourceFile final {
public:
    SourceFile(SourceId id, std::string name, std::string text);

    [[nodiscard]] SourceId id() const noexcept;
    [[nodiscard]] std::string_view name() const noexcept;
    [[nodiscard]] std::string_view text() const noexcept;
    [[nodiscard]] std::size_t size() const noexcept;
    [[nodiscard]] bool contains(SourceSpan span) const noexcept;
    [[nodiscard]] std::string_view slice(SourceSpan span) const noexcept;

    // Returns a zero-based line index for a byte offset in [0, size()].
    // Returns size_t(-1) when offset is outside the file.
    [[nodiscard]] std::size_t line_index(std::size_t byte_offset) const noexcept;

private:
    SourceId id_;
    std::string name_;
    std::string text_;
    std::vector<std::size_t> line_starts_;
};

} // namespace cyrastra::source
