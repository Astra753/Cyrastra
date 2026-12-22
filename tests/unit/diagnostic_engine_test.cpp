#include "cyrastra/diagnostics/diagnostic_engine.hpp"
#include "cyrastra/source/source_manager.hpp"

#include <gtest/gtest.h>

#include <optional>

using cyrastra::diagnostics::DiagnosticEngine;
using cyrastra::diagnostics::Severity;
using cyrastra::source::SourceId;
using cyrastra::source::SourceSpan;

TEST(DiagnosticEngineTest, PreservesReportOrderAndPayload) {
    DiagnosticEngine diagnostics;
    cyrastra::source::SourceManager sources;
    const auto source_id = sources.add_source("diagnostic.cy", "abcdef");
    diagnostics.report(Severity::warning, "W0001", "first warning");
    diagnostics.report(Severity::error, "E0001", "second message", SourceSpan{source_id, 2, 5});

    ASSERT_EQ(diagnostics.diagnostics().size(), 2U);
    EXPECT_EQ(diagnostics.diagnostics()[0].code, "W0001");
    EXPECT_EQ(diagnostics.diagnostics()[1].message, "second message");
    ASSERT_TRUE(diagnostics.diagnostics()[1].primary_span.has_value());
    EXPECT_EQ(diagnostics.diagnostics()[1].primary_span->begin, 2U);
}

TEST(DiagnosticEngineTest, CountsErrorsAndFatalDiagnosticsOnly) {
    DiagnosticEngine diagnostics;
    diagnostics.report(Severity::note, "N0001", "note");
    diagnostics.report(Severity::warning, "W0001", "warning");
    diagnostics.report(Severity::error, "E0001", "error");
    diagnostics.report(Severity::fatal, "F0001", "fatal");

    EXPECT_TRUE(diagnostics.has_errors());
    EXPECT_EQ(diagnostics.error_count(), 2U);
}

TEST(DiagnosticEngineTest, ClearResetsStoredDiagnosticsAndErrorCount) {
    DiagnosticEngine diagnostics;
    diagnostics.report(Severity::error, "E0001", "error");
    diagnostics.clear();

    EXPECT_TRUE(diagnostics.diagnostics().empty());
    EXPECT_EQ(diagnostics.error_count(), 0U);
    EXPECT_FALSE(diagnostics.has_errors());
}

TEST(DiagnosticEngineTest, AllowsDiagnosticsWithoutSourceLocation) {
    DiagnosticEngine diagnostics;
    diagnostics.report(Severity::fatal, "F0001", "configuration failure");

    ASSERT_EQ(diagnostics.diagnostics().size(), 1U);
    EXPECT_FALSE(diagnostics.diagnostics().front().primary_span.has_value());
}
