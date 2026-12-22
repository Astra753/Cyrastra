#pragma once

#include "cyrastra/diagnostics/diagnostic.hpp"

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace cyrastra::diagnostics {

class DiagnosticEngine final {
public:
    void report(Severity severity, std::string code, std::string message);
    void report(Severity severity, std::string code, std::string message,
                source::SourceSpan primary_span);

    [[nodiscard]] const std::vector<Diagnostic>& diagnostics() const noexcept;
    [[nodiscard]] std::size_t error_count() const noexcept;
    [[nodiscard]] bool has_errors() const noexcept;
    void clear() noexcept;

private:
    std::vector<Diagnostic> diagnostics_;
    std::size_t error_count_{0};
};

} // namespace cyrastra::diagnostics
