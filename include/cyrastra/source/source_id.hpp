#pragma once

#include <compare>
#include <cstdint>

namespace cyrastra::source {

class SourceManager;

class SourceId final {
public:
    using value_type = std::uint32_t;
    using manager_identity_type = std::uint64_t;

    constexpr SourceId() noexcept = default;

    // Creates an intentionally unqualified ID. It is always invalid and is useful
    // only for malformed-input tests and sentinel construction.
    [[nodiscard]] static constexpr SourceId from_raw(value_type value) noexcept {
        return SourceId(0, value);
    }

    [[nodiscard]] constexpr value_type value() const noexcept {
        return local_value_;
    }

    [[nodiscard]] constexpr value_type local_value() const noexcept {
        return local_value_;
    }

    [[nodiscard]] constexpr manager_identity_type manager_value() const noexcept {
        return manager_identity_;
    }

    [[nodiscard]] constexpr bool is_valid() const noexcept {
        return manager_identity_ != 0 && local_value_ != 0;
    }

    auto operator<=>(const SourceId&) const = default;

private:
    friend class SourceManager;

    [[nodiscard]] static constexpr SourceId from_parts(
        manager_identity_type manager, value_type local) noexcept {
        return SourceId(manager, local);
    }

    explicit constexpr SourceId(manager_identity_type manager, value_type local) noexcept
        : manager_identity_(manager), local_value_(local) {}

    manager_identity_type manager_identity_{0};
    value_type local_value_{0};
};

} // namespace cyrastra::source
