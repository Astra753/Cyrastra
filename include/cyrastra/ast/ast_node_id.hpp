#pragma once

#include <atomic>
#include <compare>
#include <cstdint>
#include <stdexcept>

namespace cyrastra::ast {

// An AST ID is unique across contexts in this process, not merely within one context.
class AstNodeId final {
public:
    using value_type = std::uint32_t;

    constexpr AstNodeId() noexcept = default;

    [[nodiscard]] static constexpr AstNodeId from_parts(
        std::uint64_t context, value_type local) noexcept {
        return AstNodeId(context, local);
    }

    [[nodiscard]] constexpr std::uint64_t context_value() const noexcept {
        return context_;
    }

    [[nodiscard]] constexpr value_type local_value() const noexcept {
        return local_;
    }

    [[nodiscard]] constexpr bool is_valid() const noexcept {
        return context_ != 0 && local_ != 0;
    }

    auto operator<=>(const AstNodeId&) const = default;

private:
    constexpr AstNodeId(std::uint64_t context, value_type local) noexcept
        : context_(context), local_(local) {}

    std::uint64_t context_{0};
    value_type local_{0};
};

[[nodiscard]] inline std::uint64_t allocate_ast_context_identity() {
    static std::atomic<std::uint64_t> next{1};
    auto current = next.load(std::memory_order_relaxed);
    for (;;) {
        if (current == 0 || current == UINT64_MAX) {
            throw std::overflow_error("AST context identity space exhausted");
        }
        if (next.compare_exchange_weak(
                current, current + 1,
                std::memory_order_relaxed,
                std::memory_order_relaxed)) {
            return current;
        }
    }
}

} // namespace cyrastra::ast
