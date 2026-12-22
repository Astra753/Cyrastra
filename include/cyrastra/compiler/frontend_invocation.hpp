#pragma once

#include "cyrastra/ast/ast_context.hpp"
#include "cyrastra/names/name_table.hpp"
#include "cyrastra/source/source_manager.hpp"

namespace cyrastra::compiler {

// Owns one frontend invocation's AST and interned names.
// The owning CompilationSession must outlive this object.
class FrontendInvocation final {
public:
    FrontendInvocation(const FrontendInvocation&) = delete;
    FrontendInvocation& operator=(const FrontendInvocation&) = delete;
    FrontendInvocation(FrontendInvocation&&) = delete;
    FrontendInvocation& operator=(FrontendInvocation&&) = delete;

    [[nodiscard]] const ast::AstContext& ast() const noexcept;
    [[nodiscard]] bool append_child(ast::AstNodeId parent, ast::AstNodeId child);

    [[nodiscard]] names::NameTable& names() noexcept;
    [[nodiscard]] const names::NameTable& names() const noexcept;

    // Validates source membership and byte-range containment before AST registration.
    // Throws std::invalid_argument for unknown sources or out-of-range spans.
    [[nodiscard]] const ast::AstNodeHeader* create_node_header(source::SourceSpan span);

private:
    friend class CompilationSession;

    explicit FrontendInvocation(const source::SourceManager& sources) noexcept;

    const source::SourceManager& sources_;
    ast::AstContext ast_;
    names::NameTable names_;
};

} // namespace cyrastra::compiler
