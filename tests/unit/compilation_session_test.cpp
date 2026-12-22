#include "cyrastra/compiler/compilation_session.hpp"

#include <gtest/gtest.h>

TEST(CompilationSessionTest, OwnsIndependentSourceAndDiagnosticState) {
    cyrastra::compiler::CompilationSession first;
    cyrastra::compiler::CompilationSession second;

    const auto source_id = first.sources().add_source("first.cy", "fn");
    first.diagnostics().report(cyrastra::diagnostics::Severity::error, "E0001", "test");

    EXPECT_EQ(first.sources().size(), 1U);
    EXPECT_EQ(second.sources().size(), 0U);
    EXPECT_TRUE(first.diagnostics().has_errors());
    EXPECT_FALSE(second.diagnostics().has_errors());
    EXPECT_NE(first.sources().get(source_id), nullptr);
}

TEST(CompilationSessionTest, ExposesConstViews) {
    const cyrastra::compiler::CompilationSession session;

    EXPECT_EQ(session.sources().size(), 0U);
    EXPECT_FALSE(session.diagnostics().has_errors());
}
