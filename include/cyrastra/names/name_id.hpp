#pragma once

#include <compare>
#include <cstdint>

namespace cyrastra::names {

// A name identifier is qualified by the NameTable that issued it.
// The local numeric component is meaningful only within that table.
class NameId final {
public:
    using value_type = std::uint32_t;

    constexpr NameId() noexcept = default;

    [[nodiscard]] static constexpr NameId from_raw(value_type value) noexcept {
        return NameId(0, value);
    }

    [[nodiscard]] static constexpr NameId from_parts(
        value_type table, value_type local) noexcept {
        return NameId(table, local);
    }

    [[nodiscard]] constexpr value_type value() const noexcept {
        return local_;
    }

    [[nodiscard]] constexpr value_type table_value() const noexcept {
        return table_;
    }

    [[nodiscard]] constexpr value_type local_value() const noexcept {
        return local_;
    }

    [[nodiscard]] constexpr bool is_valid() const noexcept {
        return table_ != 0 && local_ != 0;
    }

    auto operator<=>(const NameId&) const = default;

private:
    constexpr NameId(value_type table, value_type local) noexcept
        : table_(table), local_(local) {}

    value_type table_{0};
    value_type local_{0};
};

} // namespace cyrastra::names
