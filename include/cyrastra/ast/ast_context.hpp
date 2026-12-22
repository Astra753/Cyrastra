#pragma once

#include "cyrastra/ast/ast_node_header.hpp"
#include "cyrastra/support/arena.hpp"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <span>
#include <stdexcept>
#include <type_traits>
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

enum class AstTraversalError {
    None,
    InvalidRoot,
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

// Owns AST-lifetime storage, context-qualified IDs and ordered child edges.
// This is a generic acyclic graph substrate, not yet a language-specific tree schema.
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

    // Iterative depth-first preorder traversal. Shared nodes are visited once;
    // child insertion order is preserved. Callback exceptions propagate.
    template <typename Visitor>
    [[nodiscard]] AstTraversalResult walk_preorder(AstNodeId root, Visitor&& visitor) const {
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
            return {AstTraversalError::InvalidRoot, root, 0};
        }

        state[root_index] = 1;
        std::forward<Visitor>(visitor)(*root_header);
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
                return {AstTraversalError::InvalidChildReference, child, visited};
            }

            state[child_local] = 1;
            std::forward<Visitor>(visitor)(*child_header);
            ++visited;
            stack.emplace_back(child_local, 0);
        }

        return {AstTraversalError::None, {}, visited};
    }

    // Checks registry/header consistency, child references and graph acyclicity.
    // Shared children are allowed; language-specific parent/arity rules are deferred.
    [[nodiscard]] AstVerificationResult verify_structure() const {
        std::vector<unsigned char> state(headers_.size(), 0);
        using Frame = std::pair<std::size_t, std::size_t>;

        for (std::size_t root = 1; root < headers_.size(); ++root) {
            if (headers_[root] == nullptr) {
                continue;
            }
            if (state[root] == 2) {
                continue;
            }

            const auto& root_header = *headers_[root];
            if (!root_header.is_well_formed() ||
                root_header.id.context_value() != context_identity_ ||
                root_header.id.local_value() != root) {
                return {AstVerificationError::MalformedNodeHeader, root_header.id};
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


    // Visits each reachable node once in deterministic pre-order. Shared children
    // are visited at their first encounter; cycles and invalid references fail.
    // Visitor exceptions propagate to the caller.
    template <typename Visitor>
    [[nodiscard]] AstTraversalResult walk_preorder(AstNodeId root, Visitor&& visitor) const {
        if (!owns(root)) {
            return {AstTraversalError::InvalidRoot, root};
        }

        using Frame = std::pair<std::size_t, std::size_t>;
        std::vector<unsigned char> state(headers_.size(), 0);
        std::vector<Frame> stack;

        const auto root_index = static_cast<std::size_t>(root.local_value());
        const auto* root_header = headers_[root_index];
        if (root_header == nullptr || !root_header->is_well_formed() ||
            root_header->id != root) {
            return {AstTraversalError::MalformedNodeHeader, root};
        }

        state[root_index] = 1;
        std::invoke(visitor, static_cast<const AstNodeHeader&>(*root_header));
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
                return {AstTraversalError::InvalidChildReference, child};
            }

            const auto child_index_value = static_cast<std::size_t>(child.local_value());
            if (state[child_index_value] == 1) {
                return {AstTraversalError::ChildCycle, child};
            }
            if (state[child_index_value] == 2) {
                continue;
            }

            const auto* child_header = headers_[child_index_value];
            if (child_header == nullptr || !child_header->is_well_formed() ||
                child_header->id != child) {
                return {AstTraversalError::MalformedNodeHeader, child};
            }

            state[child_index_value] = 1;
            std::invoke(visitor, static_cast<const AstNodeHeader&>(*child_header));
            stack.emplace_back(child_index_value, 0);
        }

        return {};
    }

    void reset() {
        const auto new_context_identity = allocate_ast_context_identity();
        arena_.reset();
        context_identity_ = new_context_identity;
        headers_.clear();
        headers_.push_back(nullptr);
        children_.clear();
        children_.emplace_back();
        next_id_ = 1;
    }

private:
    support::Arena arena_;
    std::uint64_t context_identity_;
    std::vector<AstNodeHeader*> headers_{1, nullptr};
    std::vector<std::vector<AstNodeId>> children_{1};
    AstNodeId::value_type next_id_{1};
};

} // namespace cyrastra::ast
