#include "cyrastra/compiler/frontend_invocation.hpp"

#include <stdexcept>

namespace cyrastra::compiler {

FrontendInvocation::FrontendInvocation(const source::SourceManager& sources) noexcept
    : sources_(sources) {}

const ast::AstContext& FrontendInvocation::ast() const noexcept {
    return ast_;
}

bool FrontendInvocation::append_child(ast::AstNodeId parent, ast::AstNodeId child) {
    return ast_.append_child(parent, child);
}

names::NameTable& FrontendInvocation::names() noexcept {
    return names_;
}

const names::NameTable& FrontendInvocation::names() const noexcept {
    return names_;
}

const ast::AstNodeHeader* FrontendInvocation::create_node_header(source::SourceSpan span) {
    if (!span.is_well_formed()) {
        throw std::invalid_argument("frontend AST source span is not well-formed");
    }

    const auto* file = sources_.get(span.source_id);
    if (file == nullptr || !file->contains(span)) {
        throw std::invalid_argument("frontend AST source span does not belong to this session");
    }

    return ast_.create_header(span);
}

} // namespace cyrastra::compiler
