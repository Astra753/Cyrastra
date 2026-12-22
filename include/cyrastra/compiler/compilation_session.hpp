#pragma once

#include "cyrastra/compiler/frontend_invocation.hpp"
#include "cyrastra/diagnostics/diagnostic_engine.hpp"
#include "cyrastra/source/source_manager.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace cyrastra::compiler {

// Owns per-compilation source/diagnostic state and all frontend invocations.
// FrontendInvocation objects cannot outlive this session.
class CompilationSession final {
public:
    [[nodiscard]] source::SourceManager& sources() noexcept;
    [[nodiscard]] const source::SourceManager& sources() const noexcept;

    [[nodiscard]] const diagnostics::DiagnosticEngine& diagnostics() const noexcept;
    void report_diagnostic(diagnostics::Severity severity, std::string code, std::string message);
    [[nodiscard]] bool report_diagnostic(
        diagnostics::Severity severity, std::string code, std::string message,
        source::SourceSpan primary_span);
    void clear_diagnostics() noexcept;

    [[nodiscard]] FrontendInvocation& create_frontend_invocation();
    [[nodiscard]] FrontendInvocation* frontend_invocation(std::size_t index) noexcept;
    [[nodiscard]] const FrontendInvocation* frontend_invocation(std::size_t index) const noexcept;
    [[nodiscard]] std::size_t frontend_invocation_count() const noexcept;

private:
    source::SourceManager sources_;
    diagnostics::DiagnosticEngine diagnostics_;
    std::vector<std::unique_ptr<FrontendInvocation>> frontend_invocations_;
};

} // namespace cyrastra::compiler
