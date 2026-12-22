#pragma once

#include <compare>
#include <cstdint>
#include <limits>

namespace cyrastra::source {

class SourceId final {
public:
    using value_type = std::uint32_t;

    constexpr SourceId() noexcept = default;

    [[nodiscard]] static constexpr SourceId from_raw(value_type value) noexcept {
        return SourceId(value);
    }

    [[nodiscard]] constexpr value_type value() const noexcept {
        return value_;
    }

    [[nodiscard]] constexpr bool is_valid() const noexcept {
        return value_ != 0;
    }

    auto operator<=>(const SourceId&) const = default;

private:
    explicit constexpr SourceId(value_type value) noexcept : value_(value) {}

    value_type value_{0};
};

} // namespace cyrastra::source
