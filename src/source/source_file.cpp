#include "cyrastra/source/source_file.hpp"

#include <algorithm>
#include <iterator>
#include <utility>

namespace cyrastra::source {

SourceFile::SourceFile(SourceId id, std::string name, std::string text)
    : id_(id), name_(std::move(name)), text_(std::move(text)), line_starts_{0} {
    for (std::size_t index = 0; index < text_.size(); ++index) {
        if (text_[index] == '\n') {
            line_starts_.push_back(index + 1);
        }
    }
}

SourceId SourceFile::id() const noexcept {
    return id_;
}

std::string_view SourceFile::name() const noexcept {
    return name_;
}

std::string_view SourceFile::text() const noexcept {
    return text_;
}

std::size_t SourceFile::size() const noexcept {
    return text_.size();
}

bool SourceFile::contains(SourceSpan span) const noexcept {
    return span.source_id == id_ && span.begin <= span.end && span.end <= text_.size();
}

std::string_view SourceFile::slice(SourceSpan span) const noexcept {
    if (!contains(span)) {
        return {};
    }
    return std::string_view{text_}.substr(span.begin, span.size());
}

std::size_t SourceFile::line_index(std::size_t byte_offset) const noexcept {
    if (byte_offset > text_.size()) {
        return static_cast<std::size_t>(-1);
    }
    const auto position = std::upper_bound(line_starts_.begin(), line_starts_.end(), byte_offset);
    return static_cast<std::size_t>(std::distance(line_starts_.begin(), position) - 1);
}

std::optional<SourceLocation> SourceFile::location(std::size_t byte_offset) const noexcept {
    const auto line = line_index(byte_offset);
    if (line == static_cast<std::size_t>(-1)) {
        return std::nullopt;
    }

    const auto line_start = line_starts_[line];
    return SourceLocation{line + 1, byte_offset - line_start + 1};
}

} // namespace cyrastra::source
