#pragma once

#include "cyrastra/ast/ast_node_header.hpp"
#include "cyrastra/support/arena.hpp"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace cyrastra::ast {

// Owns AST-lifetime storage and assigns IDs within one context.
// Lookup only returns nodes registered by this context.
class AstContext final {
public:
    explicit AstContext(std::size_t initial_arena_size = 4096)
        : arena_(initial_arena_size) {}

    AstContext(const AstContext&) = delete;
    AstContext& operator=(const AstContext&) = delete;
    AstContext(AstContext&&) = delete;
    AstContext& operator=(AstContext&&) = delete;

    [[nodiscard]] AstNodeHeader* create_header(source::SourceSpan span) {
        if (!span.is_well_formed()) {
            throw std::invalid_argument("AST node source span is not well-formed");
        }
        if (next_id_ == 0) {
            throw std::overflow_error("AST node identifier space exhausted");
        }

        const auto id = AstNodeId::from_raw(next_id_);
        auto* header = arena_.create<AstNodeHeader>(AstNodeHeader{id, span});
        if (headers_.size() <= static_cast<std::size_t>(id.value())) {
            headers_.resize(static_cast<std::size_t>(id.value()) + 1, nullptr);
        }
        headers_[id.value()] = header;

        if (next_id_ == std::numeric_limits<AstNodeId::value_type>::max()) {
            next_id_ = 0;
        } else {
            ++next_id_;
        }
        return header;
    }

    [[nodiscard]] AstNodeHeader* get(AstNodeId id) noexcept {
        if (!id.is_valid() || static_cast<std::size_t>(id.value()) >= headers_.size()) {
            return nullptr;
        }
        return headers_[id.value()];
    }

    [[nodiscard]] const AstNodeHeader* get(AstNodeId id) const noexcept {
        if (!id.is_valid() || static_cast<std::size_t>(id.value()) >= headers_.size()) {
            return nullptr;
        }
        return headers_[id.value()];
    }

    [[nodiscard]] bool owns(AstNodeId id) const noexcept {
        return get(id) != nullptr;
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return headers_.size() - 1;
    }

    void reset() noexcept {
        arena_.reset();
        headers_.clear();
        headers_.push_back(nullptr);
        next_id_ = 1;
    }

private:
    support::Arena arena_;
    std::vector<AstNodeHeader*> headers_{1, nullptr};
    AstNodeId::value_type next_id_{1};
};

} // namespace cyrastra::ast
