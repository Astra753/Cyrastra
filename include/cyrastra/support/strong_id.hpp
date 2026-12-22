#pragma once

#include <compare>
#include <cstdint>

namespace cyrastra::support {

template <typename Tag>
class StrongId final {
public:
    using value_type = std::uint32_t;

    constexpr StrongId() noexcept = default;

    [[nodiscard]] static constexpr StrongId from_raw(value_type value) noexcept {
        return StrongId(value);
    }

    [[nodiscard]] constexpr value_type value() const noexcept {
        return value_;
    }

    [[nodiscard]] constexpr bool is_valid() const noexcept {
        return value_ != 0;
    }

    auto operator<=>(const StrongId&) const = default;

private:
    explicit constexpr StrongId(value_type value) noexcept : value_(value) {}
    value_type value_{0};
};

} // namespace cyrastra::support
