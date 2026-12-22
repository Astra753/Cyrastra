#pragma once

#include "cyrastra/source/source_span.hpp"

#include <optional>
#include <string>

namespace cyrastra::diagnostics {

enum class Severity {
    note,
    warning,
    error,
    fatal
};

struct Diagnostic final {
    Severity severity{Severity::error};
    std::string code;
    std::string message;
    std::optional<source::SourceSpan> primary_span;
};

} // namespace cyrastra::diagnostics
