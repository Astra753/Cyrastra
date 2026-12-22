#include "cyrastra/compiler/compilation_session.hpp"

#include <memory>
#include <utility>

namespace cyrastra::compiler {

source::SourceManager& CompilationSession::sources() noexcept {
    return sources_;
}

const source::SourceManager& CompilationSession::sources() const noexcept {
    return sources_;
}

const diagnostics::DiagnosticEngine& CompilationSession::diagnostics() const noexcept {
    return diagnostics_;
}

void CompilationSession::report_diagnostic(
    diagnostics::Severity severity, std::string code, std::string message) {
    diagnostics_.report(severity, std::move(code), std::move(message));
}

bool CompilationSession::report_diagnostic(
    diagnostics::Severity severity, std::string code, std::string message,
    source::SourceSpan primary_span) {
    const auto* file = sources_.get(primary_span.source_id);
    if (file == nullptr || !file->contains(primary_span)) {
        return false;
    }
    diagnostics_.report(severity, std::move(code), std::move(message), primary_span);
    return true;
}

void CompilationSession::clear_diagnostics() noexcept {
    diagnostics_.clear();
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
