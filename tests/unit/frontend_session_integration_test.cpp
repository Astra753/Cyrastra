#include "cyrastra/compiler/compilation_session.hpp"

#include <gtest/gtest.h>

#include <stdexcept>

TEST(FrontendSessionIntegrationTest, SharesSessionSourcesAndDiagnosticsAcrossInvocations) {
    cyrastra::compiler::CompilationSession session;
    const auto source_a = session.sources().add_source("a.cy", "alpha");
    const auto source_b = session.sources().add_source("b.cy", "beta");

    auto& first = session.create_frontend_invocation();
    auto& second = session.create_frontend_invocation();

    const auto* node_a = first.create_node_header({source_a, 0, 5});
    const auto* node_b = second.create_node_header({source_b, 0, 4});
    ASSERT_NE(node_a, nullptr);
    ASSERT_NE(node_b, nullptr);

    EXPECT_EQ(session.sources().get(node_a->span.source_id)->slice(node_a->span), "alpha");
    EXPECT_EQ(session.sources().get(node_b->span.source_id)->slice(node_b->span), "beta");

    ASSERT_TRUE(session.report_diagnostic(
        cyrastra::diagnostics::Severity::error, "E1001", "first source error", node_a->span));
    ASSERT_TRUE(session.report_diagnostic(
        cyrastra::diagnostics::Severity::warning, "W1001", "second source warning", node_b->span));

    const auto& diagnostics = session.diagnostics().diagnostics();
    ASSERT_EQ(diagnostics.size(), 2U);
    ASSERT_TRUE(diagnostics[0].primary_span.has_value());
    ASSERT_TRUE(diagnostics[1].primary_span.has_value());
    EXPECT_EQ(session.sources().get(diagnostics[0].primary_span->source_id)->slice(
                  *diagnostics[0].primary_span), "alpha");
    EXPECT_EQ(session.sources().get(diagnostics[1].primary_span->source_id)->slice(
                  *diagnostics[1].primary_span), "beta");
    EXPECT_EQ(session.diagnostics().error_count(), 1U);
}

TEST(FrontendSessionIntegrationTest, KeepsSessionStateIsolated) {
    cyrastra::compiler::CompilationSession first;
    cyrastra::compiler::CompilationSession second;

    const auto first_source = first.sources().add_source("first.cy", "same");
    const auto second_source = second.sources().add_source("second.cy", "same");
    auto& first_invocation = first.create_frontend_invocation();
    auto& second_invocation = second.create_frontend_invocation();

    EXPECT_EQ(first_source.local_value(), second_source.local_value());
    EXPECT_NE(first_source, second_source);
    EXPECT_NE(first_invocation.create_node_header({first_source, 0, 4}), nullptr);
    EXPECT_THROW(
        (void)second_invocation.create_node_header({first_source, 0, 4}),
        std::invalid_argument);

    first.report_diagnostic(cyrastra::diagnostics::Severity::error, "E1", "first");
    EXPECT_TRUE(first.diagnostics().has_errors());
    EXPECT_FALSE(second.diagnostics().has_errors());
}

TEST(FrontendSessionIntegrationTest, ClearingDiagnosticsDoesNotInvalidateSourcesOrAst) {
    cyrastra::compiler::CompilationSession session;
    const auto source = session.sources().add_source("clear.cy", "node");
    auto& invocation = session.create_frontend_invocation();
    const auto* node = invocation.create_node_header({source, 0, 4});
    ASSERT_NE(node, nullptr);

    ASSERT_TRUE(session.report_diagnostic(
        cyrastra::diagnostics::Severity::error, "E1", "temporary", node->span));
    session.clear_diagnostics();

    EXPECT_FALSE(session.diagnostics().has_errors());
    EXPECT_EQ(session.diagnostics().diagnostics().size(), 0U);
    EXPECT_TRUE(invocation.ast().owns(node->id));
    EXPECT_EQ(session.sources().get(source)->slice(node->span), "node");
}

TEST(FrontendSessionIntegrationTest, RejectsForeignAndOutOfRangeDiagnosticSpans) {
    cyrastra::compiler::CompilationSession first;
    cyrastra::compiler::CompilationSession second;
    const auto foreign = first.sources().add_source("foreign.cy", "abc");
    const auto local = second.sources().add_source("local.cy", "abc");

    EXPECT_FALSE(second.report_diagnostic(
        cyrastra::diagnostics::Severity::error, "E-FOREIGN", "foreign", {foreign, 0, 1}));
    EXPECT_FALSE(second.report_diagnostic(
        cyrastra::diagnostics::Severity::error, "E-RANGE", "range", {local, 0, 4}));
    EXPECT_FALSE(second.report_diagnostic(
        cyrastra::diagnostics::Severity::error, "E-REVERSED", "reversed", {local, 2, 1}));
    EXPECT_TRUE(second.diagnostics().diagnostics().empty());
    EXPECT_FALSE(second.diagnostics().has_errors());
}


TEST(FrontendSessionIntegrationTest, AcceptsEmptyDiagnosticSpanAtEndOfEmptySource) {
    cyrastra::compiler::CompilationSession session;
    const auto source = session.sources().add_source("empty.cy", "");

    ASSERT_TRUE(session.report_diagnostic(
        cyrastra::diagnostics::Severity::error, "E-EMPTY", "empty source diagnostic",
        {source, 0, 0}));

    const auto& diagnostics = session.diagnostics().diagnostics();
    ASSERT_EQ(diagnostics.size(), 1U);
    ASSERT_TRUE(diagnostics.front().primary_span.has_value());
    EXPECT_EQ(diagnostics.front().primary_span->begin, 0U);
    EXPECT_EQ(diagnostics.front().primary_span->end, 0U);
}
