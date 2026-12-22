#pragma once

#include "cyrastra/diagnostics/diagnostic_engine.hpp"
#include "cyrastra/source/source_manager.hpp"

namespace cyrastra::compiler {

// Owns per-compilation source and diagnostic state. No process-global state is used.
class CompilationSession final {
public:
    [[nodiscard]] source::SourceManager& sources() noexcept;
    [[nodiscard]] const source::SourceManager& sources() const noexcept;

    [[nodiscard]] diagnostics::DiagnosticEngine& diagnostics() noexcept;
    [[nodiscard]] const diagnostics::DiagnosticEngine& diagnostics() const noexcept;

private:
    source::SourceManager sources_;
    diagnostics::DiagnosticEngine diagnostics_;
};

} // namespace cyrastra::compiler
