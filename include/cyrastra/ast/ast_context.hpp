#pragma once

#include "cyrastra/ast/ast_node_header.hpp"
#include "cyrastra/support/arena.hpp"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace cyrastra::ast {

// Owns AST-lifetime storage, context-qualified IDs and ordered child edges.
// Edge policy beyond context membership and insertion order is intentionally deferred.
class AstContext final {
public:
    explicit AstContext(std::size_t initial_arena_size = 4096)
        : arena_(initial_arena_size),
          context_identity_(allocate_ast_context_identity()) {}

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

        const auto id = AstNodeId::from_parts(context_identity_, next_id_);
        auto* header = arena_.create<AstNodeHeader>(AstNodeHeader{id, span});
        const auto required = static_cast<std::size_t>(next_id_) + 1;
        if (headers_.size() < required) {
            headers_.resize(required, nullptr);
            children_.resize(required);
        }
        headers_[next_id_] = header;

        if (next_id_ == std::numeric_limits<AstNodeId::value_type>::max()) {
            next_id_ = 0;
        } else {
            ++next_id_;
        }
        return header;
    }

    [[nodiscard]] AstNodeHeader* get(AstNodeId id) noexcept {
        if (!owns(id)) {
            return nullptr;
        }
        return headers_[id.local_value()];
    }

    [[nodiscard]] const AstNodeHeader* get(AstNodeId id) const noexcept {
        if (!owns(id)) {
            return nullptr;
        }
        return headers_[id.local_value()];
    }

    [[nodiscard]] bool owns(AstNodeId id) const noexcept {
        return id.is_valid() &&
               id.context_value() == context_identity_ &&
               static_cast<std::size_t>(id.local_value()) < headers_.size() &&
               headers_[id.local_value()] != nullptr;
    }

    [[nodiscard]] std::size_t size() const noexcept {
        return headers_.size() - 1;
    }

    [[nodiscard]] bool append_child(AstNodeId parent, AstNodeId child) {
        if (!owns(parent) || !owns(child)) {
            return false;
        }
        children_[parent.local_value()].push_back(child);
        return true;
    }

    [[nodiscard]] std::span<const AstNodeId> children(AstNodeId parent) const noexcept {
        if (!owns(parent)) {
            return {};
        }
        const auto& list = children_[parent.local_value()];
        return {list.data(), list.size()};
    }

    void reset() noexcept {
        arena_.reset();
        headers_.clear();
        headers_.push_back(nullptr);
        children_.clear();
        children_.emplace_back();
        next_id_ = 1;
    }

private:
    support::Arena arena_;
    const std::uint64_t context_identity_;
    std::vector<AstNodeHeader*> headers_{1, nullptr};
    std::vector<std::vector<AstNodeId>> children_{1};
    AstNodeId::value_type next_id_{1};
};

} // namespace cyrastra::ast
