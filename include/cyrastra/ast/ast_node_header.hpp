#pragma once

#include "cyrastra/ast/ast_node_id.hpp"
#include "cyrastra/source/source_span.hpp"

namespace cyrastra::ast {

// Identity and source provenance only. This deliberately does not define AST node kinds.
struct AstNodeHeader final {
    AstNodeId id{};
    source::SourceSpan span{};

    [[nodiscard]] constexpr bool is_well_formed() const noexcept {
        return id.is_valid() && span.is_well_formed();
    }
};

} // namespace cyrastra::ast
