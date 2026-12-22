#include "cyrastra/compiler/compilation_session.hpp"

#include <gtest/gtest.h>

#include <stdexcept>

using cyrastra::compiler::CompilationSession;

TEST(FrontendInvocationTest, OwnsIndependentAstAndNameTables) {
    CompilationSession session;
    const auto first_source = session.sources().add_source("first.cy", "alpha");
    const auto second_source = session.sources().add_source("second.cy", "beta");

    auto& first = session.create_frontend_invocation();
    auto& second = session.create_frontend_invocation();

    const auto* first_node = first.create_node_header({first_source, 0, 5});
    const auto* second_node = second.create_node_header({second_source, 0, 4});
    ASSERT_NE(first_node, nullptr);
    ASSERT_NE(second_node, nullptr);

    EXPECT_EQ(first.ast().size(), 1U);
    EXPECT_EQ(second.ast().size(), 1U);
    EXPECT_FALSE(first.ast().owns(second_node->id));
    EXPECT_FALSE(second.ast().owns(first_node->id));

    const auto first_name = first.names().intern("alpha");
    const auto second_name = second.names().intern("beta");
    EXPECT_EQ(first.names().spelling(first_name), "alpha");
    EXPECT_EQ(second.names().spelling(second_name), "beta");
    EXPECT_EQ(first.names().size(), 1U);
    EXPECT_EQ(second.names().size(), 1U);
}

TEST(FrontendInvocationTest, RejectsSourceIdsFromAnotherSession) {
    CompilationSession first_session;
    CompilationSession second_session;
    const auto foreign_source = first_session.sources().add_source("foreign.cy", "abc");
    (void)second_session.sources().add_source("local.cy", "xyz");
    auto& invocation = second_session.create_frontend_invocation();

    EXPECT_EQ(foreign_source.local_value(), 1U);
    EXPECT_THROW(
        (void)invocation.create_node_header({foreign_source, 0, 1}),
        std::invalid_argument);
}

TEST(FrontendInvocationTest, RejectsOutOfRangeSpans) {
    CompilationSession session;
    const auto source = session.sources().add_source("unit.cy", "abc");
    auto& invocation = session.create_frontend_invocation();

    EXPECT_THROW(
        (void)invocation.create_node_header({source, 0, 4}),
        std::invalid_argument);
    EXPECT_THROW(
        (void)invocation.create_node_header({source, 2, 1}),
        std::invalid_argument);
    EXPECT_EQ(invocation.ast().size(), 0U);
}

TEST(FrontendInvocationTest, InvocationAddressesRemainStableAsSessionGrows) {
    CompilationSession session;
    auto& first = session.create_frontend_invocation();
    auto* first_address = &first;

    for (int index = 0; index < 128; ++index) {
        (void)session.create_frontend_invocation();
    }

    EXPECT_EQ(session.frontend_invocation(0), first_address);
    EXPECT_EQ(session.frontend_invocation_count(), 129U);
}

TEST(FrontendInvocationTest, InvocationsAreOwnedBySessionAndIndexed) {
    CompilationSession session;

    EXPECT_EQ(session.frontend_invocation_count(), 0U);
    auto& first = session.create_frontend_invocation();
    auto& second = session.create_frontend_invocation();

    EXPECT_EQ(session.frontend_invocation_count(), 2U);
    EXPECT_EQ(session.frontend_invocation(0), &first);
    EXPECT_EQ(session.frontend_invocation(1), &second);
    EXPECT_EQ(session.frontend_invocation(2), nullptr);
}

TEST(FrontendInvocationTest, AddsChildEdgesThroughInvocationBoundary) {
    CompilationSession session;
    const auto source = session.sources().add_source("tree.cy", "root child");
    auto& invocation = session.create_frontend_invocation();

    const auto* root = invocation.create_node_header({source, 0, 4});
    const auto* child = invocation.create_node_header({source, 5, 10});
    ASSERT_NE(root, nullptr);
    ASSERT_NE(child, nullptr);

    EXPECT_TRUE(invocation.append_child(root->id, child->id));
    EXPECT_EQ(invocation.ast().children(root->id).size(), 1U);
    EXPECT_FALSE(invocation.append_child(root->id, cyrastra::ast::AstNodeId{}));
}
