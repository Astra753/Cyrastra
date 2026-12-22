#pragma once

#include "cyrastra/ast/ast_node_header.hpp"
#include "cyrastra/support/arena.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cyrastra::ast {

enum class AstTraversalError {
    None,
    InvalidRoot,
    MalformedNodeHeader,
    InvalidChildReference,
    ChildCycle
};

struct AstTraversalResult final {
    AstTraversalError error{AstTraversalError::None};
    AstNodeId node{};
    std::size_t visited_count{0};

    [[nodiscard]] constexpr bool is_valid() const noexcept {
        return error == AstTraversalError::None;
    }
};

enum class AstVerificationError {
    None,
    MalformedNodeHeader,
    InvalidChildReference,
    ChildCycle
};

struct AstVerificationResult final {
    AstVerificationError error{AstVerificationError::None};
    AstNodeId node{};

    [[nodiscard]] constexpr bool is_valid() const noexcept {
        return error == AstVerificationError::None;
    }
};

// Owns AST-lifetime storage, context-qualified IDs and ordered child edges.
// This is a generic acyclic graph substrate, not a language-specific AST schema.
// A context is single-thread-confined; concurrent access requires external synchronization.
class AstContext final {
public:
    explicit AstContext(std::size_t initial_arena_size = 4096)
        : arena_(initial_arena_size),
          context_identity_(allocate_ast_context_identity()) {}

    AstContext(const AstContext&) = delete;
    AstContext& operator=(const AstContext&) = delete;
    AstContext(AstContext&&) = delete;
    AstContext& operator=(AstContext&&) = delete;

    // Returned header pointers remain valid until reset() or context destruction.\n    [[nodiscard]] const AstNodeHeader* create_header(source::SourceSpan span) {
        ensure_not_traversing();
        if (!span.is_well_formed()) {
            throw std::invalid_argument("AST node source span is not well-formed");
        }
        if (next_id_ == 0) {
            throw std::overflow_error("AST node identifier space exhausted");
        }

        const auto id = AstNodeId::from_parts(context_identity_, next_id_);
        const auto required = static_cast<std::size_t>(next_id_) + 1;
        const auto previous_size = headers_.size();
        try {
            if (previous_size < required) {
                headers_.resize(required, nullptr);
                children_.resize(required);
            }
        } catch (...) {
            headers_.resize(previous_size);
            children_.resize(previous_size);
            throw;
        }

        AstNodeHeader* header = nullptr;
        try {
            header = arena_.create<AstNodeHeader>(AstNodeHeader{id, span});
        } catch (...) {
            headers_.resize(previous_size);
            children_.resize(previous_size);
            throw;
        }

        headers_[next_id_] = header;
        if (next_id_ == std::numeric_limits<AstNodeId::value_type>::max()) {
            next_id_ = 0;
        } else {
            ++next_id_;
        }
        return header;
    }

    [[nodiscard]] const AstNodeHeader* get(AstNodeId id) noexcept {
        return owns(id) ? headers_[id.local_value()] : nullptr;
    }

    [[nodiscard]] const AstNodeHeader* get(AstNodeId id) const noexcept {
        return owns(id) ? headers_[id.local_value()] : nullptr;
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
        if (active_traversals_ != 0 || !owns(parent) || !owns(child)) {
            return false;
        }
        children_[parent.local_value()].push_back(child);
        return true;
    }

    // The returned view is non-owning and is invalidated by mutation of this\n    // parent's child list, reset(), or context destruction.\n    [[nodiscard]] std::span<const AstNodeId> children(AstNodeId parent) const noexcept {
        if (!owns(parent)) {
            return {};
        }
        const auto& list = children_[parent.local_value()];
        return {list.data(), list.size()};
    }

    // Iterative depth-first preorder. Child order is stable and shared nodes are visited once.
    template <typename Visitor>
    [[nodiscard]] AstTraversalResult walk_preorder(AstNodeId root, Visitor&& visitor) const {
        TraversalGuard guard(*this);
        if (!owns(root)) {
            return {AstTraversalError::InvalidRoot, root, 0};
        }

        using Frame = std::pair<std::size_t, std::size_t>;
        std::vector<unsigned char> state(headers_.size(), 0);
        std::vector<Frame> stack;

        const auto root_index = static_cast<std::size_t>(root.local_value());
        const auto* root_header = headers_[root_index];
        if (root_header == nullptr || !root_header->is_well_formed() ||
            root_header->id != root) {
            return {AstTraversalError::MalformedNodeHeader, root, 0};
        }

        state[root_index] = 1;
        std::invoke(visitor, static_cast<const AstNodeHeader&>(*root_header));
        std::size_t visited = 1;
        stack.emplace_back(root_index, 0);

        while (!stack.empty()) {
            auto& [node_index, child_index] = stack.back();
            const auto& node_children = children_[node_index];
            if (child_index == node_children.size()) {
                state[node_index] = 2;
                stack.pop_back();
                continue;
            }

            const auto child = node_children[child_index++];
            if (!owns(child)) {
                return {AstTraversalError::InvalidChildReference, child, visited};
            }

            const auto child_local = static_cast<std::size_t>(child.local_value());
            if (state[child_local] == 1) {
                return {AstTraversalError::ChildCycle, child, visited};
            }
            if (state[child_local] == 2) {
                continue;
            }

            const auto* child_header = headers_[child_local];
            if (child_header == nullptr || !child_header->is_well_formed() ||
                child_header->id != child) {
                return {AstTraversalError::MalformedNodeHeader, child, visited};
            }

            state[child_local] = 1;
            std::invoke(visitor, static_cast<const AstNodeHeader&>(*child_header));
            ++visited;
            stack.emplace_back(child_local, 0);
        }

        return {AstTraversalError::None, {}, visited};
    }

    // Verifies every registered node and every edge, including disconnected components.
    // Shared children are allowed; cycles and stale/foreign references are rejected.
    [[nodiscard]] AstVerificationResult verify_structure() const {
        if (headers_.empty() || children_.size() != headers_.size()) {
            return {AstVerificationError::MalformedNodeHeader, {}};
        }

        std::vector<unsigned char> state(headers_.size(), 0);
        using Frame = std::pair<std::size_t, std::size_t>;

        for (std::size_t root = 1; root < headers_.size(); ++root) {
            const auto* root_header = headers_[root];
            if (root_header == nullptr) {
                continue;
            }
            if (!root_header->is_well_formed() ||
                root_header->id.context_value() != context_identity_ ||
                root_header->id.local_value() != root) {
                return {AstVerificationError::MalformedNodeHeader, root_header->id};
            }
            if (state[root] == 2) {
                continue;
            }

            std::vector<Frame> stack;
            state[root] = 1;
            stack.emplace_back(root, 0);

            while (!stack.empty()) {
                auto& [node_index, child_index] = stack.back();
                const auto& node_children = children_[node_index];
                if (child_index == node_children.size()) {
                    state[node_index] = 2;
                    stack.pop_back();
                    continue;
                }

                const auto child = node_children[child_index++];
                if (!owns(child)) {
                    return {AstVerificationError::InvalidChildReference, child};
                }

                const auto child_local = static_cast<std::size_t>(child.local_value());
                if (state[child_local] == 1) {
                    return {AstVerificationError::ChildCycle, child};
                }
                if (state[child_local] == 2) {
                    continue;
                }

                const auto* child_header = headers_[child_local];
                if (child_header == nullptr || !child_header->is_well_formed() ||
                    child_header->id != child) {
                    return {AstVerificationError::MalformedNodeHeader, child};
                }

                state[child_local] = 1;
                stack.emplace_back(child_local, 0);
            }
        }

        return {};
    }

    // Reset starts a fresh identity epoch. Old IDs cannot resolve to new nodes.\n    // All previously returned header pointers and child spans are invalidated.
    void reset() {
        ensure_not_traversing();
        const auto new_context_identity = allocate_ast_context_identity();
        std::vector<AstNodeHeader*> new_headers(1, nullptr);
        std::vector<std::vector<AstNodeId>> new_children(1);

        arena_.reset();
        headers_.swap(new_headers);
        children_.swap(new_children);
        context_identity_ = new_context_identity;
        next_id_ = 1;
    }

private:
    class TraversalGuard final {
    public:
        explicit TraversalGuard(const AstContext& context) : context_(context) {
            if (context_.active_traversals_ == std::numeric_limits<std::size_t>::max()) {
                throw std::overflow_error("AST traversal nesting limit exceeded");
            }
            ++context_.active_traversals_;
        }
        ~TraversalGuard() { --context_.active_traversals_; }
        TraversalGuard(const TraversalGuard&) = delete;
        TraversalGuard& operator=(const TraversalGuard&) = delete;
    private:
        const AstContext& context_;
    };

    void ensure_not_traversing() const {
        if (active_traversals_ != 0) {
            throw std::logic_error("AST context cannot be mutated during traversal");
        }
    }

    support::Arena arena_;
    std::uint64_t context_identity_;
    std::vector<AstNodeHeader*> headers_{1, nullptr};
    std::vector<std::vector<AstNodeId>> children_{1};
    AstNodeId::value_type next_id_{1};
    mutable std::size_t active_traversals_{0};
};

} // namespace cyrastra::ast
