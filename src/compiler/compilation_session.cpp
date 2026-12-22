#include "cyrastra/compiler/compilation_session.hpp"

#include <memory>

namespace cyrastra::compiler {

source::SourceManager& CompilationSession::sources() noexcept {
    return sources_;
}

const source::SourceManager& CompilationSession::sources() const noexcept {
    return sources_;
}

diagnostics::DiagnosticEngine& CompilationSession::diagnostics() noexcept {
    return diagnostics_;
}

const diagnostics::DiagnosticEngine& CompilationSession::diagnostics() const noexcept {
    return diagnostics_;
}

FrontendInvocation& CompilationSession::create_frontend_invocation() {
    auto invocation = std::unique_ptr<FrontendInvocation>(new FrontendInvocation(sources_));
    auto& result = *invocation;
    frontend_invocations_.push_back(std::move(invocation));
    return result;
}

FrontendInvocation* CompilationSession::frontend_invocation(std::size_t index) noexcept {
    return index < frontend_invocations_.size() ? frontend_invocations_[index].get() : nullptr;
}

const FrontendInvocation* CompilationSession::frontend_invocation(std::size_t index) const noexcept {
    return index < frontend_invocations_.size() ? frontend_invocations_[index].get() : nullptr;
}

std::size_t CompilationSession::frontend_invocation_count() const noexcept {
    return frontend_invocations_.size();
}

} // namespace cyrastra::compiler
