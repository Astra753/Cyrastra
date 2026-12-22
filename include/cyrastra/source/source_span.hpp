#pragma once

#include "cyrastra/source/source_id.hpp"

#include <cstddef>

namespace cyrastra::source {

// Half-open byte range [begin, end) within one immutable source file.
struct SourceSpan final {
    SourceId source_id{};
    std::size_t begin{0};
    std::size_t end{0};

    [[nodiscard]] constexpr bool is_well_formed() const noexcept {
        return source_id.is_valid() && begin <= end;
    }

    [[nodiscard]] constexpr std::size_t size() const noexcept {
        return end >= begin ? end - begin : 0;
    }

    auto operator<=>(const SourceSpan&) const = default;
};

} // namespace cyrastra::source
