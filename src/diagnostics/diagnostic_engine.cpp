#include "cyrastra/diagnostics/diagnostic_engine.hpp"

#include <utility>

namespace cyrastra::diagnostics {

void DiagnosticEngine::report(Severity severity, std::string code, std::string message) {
    report(severity, std::move(code), std::move(message), std::nullopt);
}

void DiagnosticEngine::report(Severity severity, std::string code, std::string message,
                              source::SourceSpan primary_span) {
    report(severity, std::move(code), std::move(message),
           std::optional<source::SourceSpan>{primary_span});
}

const std::vector<Diagnostic>& DiagnosticEngine::diagnostics() const noexcept {
    return diagnostics_;
}

std::size_t DiagnosticEngine::error_count() const noexcept {
    return error_count_;
}

bool DiagnosticEngine::has_errors() const noexcept {
    return error_count_ != 0;
}

void DiagnosticEngine::clear() noexcept {
    diagnostics_.clear();
    error_count_ = 0;
}

} // namespace cyrastra::diagnostics
