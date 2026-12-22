#include "cyrastra/compiler/compilation_session.hpp"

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

} // namespace cyrastra::compiler
