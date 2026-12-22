#pragma once

#include "cyrastra/ast/ast_node_header.hpp"
#include "cyrastra/support/arena.hpp"

#include <cstdint>
#include <limits>
#include <stdexcept>

namespace cyrastra::ast {

// Owns AST-lifetime storage and assigns IDs within one context.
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
        if (next_id_ == std::numeric_limits<AstNodeId::value_type>::max()) {
            next_id_ = 0;
        } else {
            ++next_id_;
        }
        return arena_.create<AstNodeHeader>(AstNodeHeader{id, span});
    }

    void reset() noexcept {
        arena_.reset();
        next_id_ = 1;
    }

private:
    support::Arena arena_;
    AstNodeId::value_type next_id_{1};
};

} // namespace cyrastra::ast
