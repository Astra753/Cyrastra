#include "cyrastra/ast/ast_context.hpp"
#include "cyrastra/source/source_manager.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

using cyrastra::ast::AstContext;
using cyrastra::ast::AstNodeId;
using cyrastra::ast::AstTraversalError;
using cyrastra::ast::AstVerificationError;
using cyrastra::source::SourceId;
using cyrastra::source::SourceSpan;

cyrastra::source::SourceManager test_sources;
const SourceId test_source_id =
    test_sources.add_source("ast-test.cy", std::string(8192, 'x'));

SourceSpan span(std::uint32_t begin, std::uint32_t end) {
    return {test_source_id, begin, end};
}

} // namespace

TEST(AstContextTest, AssignsUniqueNonzeroNodeIds) {
    AstContext context;
    const auto* first = context.create_header(span(0, 3));
    const auto* second = context.create_header(span(4, 8));

    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    EXPECT_TRUE(first->is_well_formed());
    EXPECT_TRUE(second->is_well_formed());
    EXPECT_TRUE(first->id.is_valid());
    EXPECT_NE(first->id, second->id);
}

TEST(AstContextTest, PreservesSourceProvenance) {
    AstContext context;
    const auto* header = context.create_header(
        {test_source_id, 12, 19});

    ASSERT_NE(header, nullptr);
    EXPECT_EQ(header->span.source_id, test_source_id);
    EXPECT_EQ(header->span.begin, 12U);
    EXPECT_EQ(header->span.end, 19U);
}

TEST(AstContextTest, RejectsMalformedSourceSpans) {
    AstContext context;
    EXPECT_THROW((void)context.create_header({SourceId{}, 0, 1}), std::invalid_argument);
    EXPECT_THROW(
        (void)context.create_header({test_source_id, 9, 2}),
        std::invalid_argument);
}

TEST(AstContextTest, ContextQualifiedIdsPreventCrossContextCollisions) {
    AstContext first;
    AstContext second;
    const auto* first_header = first.create_header(span(0, 3));
    const auto* second_header = second.create_header(span(4, 8));

    ASSERT_NE(first_header, nullptr);
    ASSERT_NE(second_header, nullptr);
    EXPECT_EQ(first_header->id.local_value(), second_header->id.local_value());
    EXPECT_NE(first_header->id, second_header->id);
    EXPECT_EQ(first.get(first_header->id), first_header);
    EXPECT_EQ(second.get(first_header->id), nullptr);
    EXPECT_FALSE(second.owns(first_header->id));
}

TEST(AstContextTest, ResetInvalidatesOldIdsAndStartsNewEpoch) {
    AstContext context;
    const auto* first = context.create_header(span(0, 1));
    ASSERT_NE(first, nullptr);
    const auto old_id = first->id;

    context.reset();

    EXPECT_EQ(context.size(), 0U);
    EXPECT_FALSE(context.owns(old_id));
    const auto* second = context.create_header(span(1, 2));
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(second->id.local_value(), 1U);
    EXPECT_NE(old_id, second->id);
}

TEST(AstContextTest, StoresOrderedChildEdges) {
    AstContext context;
    const auto* parent = context.create_header(span(0, 8));
    const auto* first = context.create_header(span(1, 2));
    const auto* second = context.create_header(span(3, 5));
    ASSERT_NE(parent, nullptr);
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);

    ASSERT_TRUE(context.append_child(parent->id, first->id));
    ASSERT_TRUE(context.append_child(parent->id, second->id));
    const auto children = context.children(parent->id);
    ASSERT_EQ(children.size(), 2U);
    EXPECT_EQ(children[0], first->id);
    EXPECT_EQ(children[1], second->id);
}

TEST(AstContextTest, RejectsForeignAndUnknownChildIds) {
    AstContext first;
    AstContext second;
    const auto* parent = first.create_header(span(0, 4));
    const auto* local_child = first.create_header(span(1, 2));
    const auto* foreign_child = second.create_header(span(1, 2));
    ASSERT_NE(parent, nullptr);
    ASSERT_NE(local_child, nullptr);
    ASSERT_NE(foreign_child, nullptr);

    EXPECT_FALSE(first.append_child(parent->id, foreign_child->id));
    EXPECT_FALSE(first.append_child(AstNodeId{}, local_child->id));
    EXPECT_TRUE(first.children(parent->id).empty());
}

TEST(AstContextTest, VerifiesEmptyAndAcyclicContexts) {
    AstContext context;
    EXPECT_TRUE(context.verify_structure().is_valid());

    const auto* root = context.create_header(span(0, 5));
    const auto* left = context.create_header(span(1, 2));
    const auto* right = context.create_header(span(3, 4));
    ASSERT_NE(root, nullptr);
    ASSERT_NE(left, nullptr);
    ASSERT_NE(right, nullptr);
    ASSERT_TRUE(context.append_child(root->id, left->id));
    ASSERT_TRUE(context.append_child(root->id, right->id));
    EXPECT_TRUE(context.verify_structure().is_valid());
}

TEST(AstContextTest, VerifierRejectsDirectAndIndirectCycles) {
    AstContext direct;
    const auto* only = direct.create_header(span(0, 1));
    ASSERT_NE(only, nullptr);
    ASSERT_TRUE(direct.append_child(only->id, only->id));
    EXPECT_EQ(direct.verify_structure().error, AstVerificationError::ChildCycle);

    AstContext indirect;
    const auto* first = indirect.create_header(span(0, 3));
    const auto* second = indirect.create_header(span(1, 2));
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    ASSERT_TRUE(indirect.append_child(first->id, second->id));
    ASSERT_TRUE(indirect.append_child(second->id, first->id));
    EXPECT_EQ(indirect.verify_structure().error, AstVerificationError::ChildCycle);
}

TEST(AstContextTest, VerifierAllowsSharedChildrenWithoutCycles) {
    AstContext context;
    const auto* first_parent = context.create_header(span(0, 5));
    const auto* second_parent = context.create_header(span(1, 4));
    const auto* child = context.create_header(span(2, 3));
    ASSERT_NE(first_parent, nullptr);
    ASSERT_NE(second_parent, nullptr);
    ASSERT_NE(child, nullptr);

    ASSERT_TRUE(context.append_child(first_parent->id, child->id));
    ASSERT_TRUE(context.append_child(second_parent->id, child->id));
    EXPECT_TRUE(context.verify_structure().is_valid());
}

TEST(AstContextTest, PreorderTraversalPreservesChildOrder) {
    AstContext context;
    const auto* root = context.create_header(span(0, 8));
    const auto* first = context.create_header(span(1, 2));
    const auto* second = context.create_header(span(3, 4));
    const auto* grandchild = context.create_header(span(5, 6));
    ASSERT_NE(root, nullptr);
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    ASSERT_NE(grandchild, nullptr);

    ASSERT_TRUE(context.append_child(root->id, first->id));
    ASSERT_TRUE(context.append_child(root->id, second->id));
    ASSERT_TRUE(context.append_child(first->id, grandchild->id));

    std::vector<AstNodeId> visited;
    const auto result = context.walk_preorder(root->id, [&](const auto& header) {
        visited.push_back(header.id);
    });

    ASSERT_TRUE(result.is_valid());
    EXPECT_EQ(result.visited_count, 4U);
    ASSERT_EQ(visited.size(), 4U);
    EXPECT_EQ(visited[0], root->id);
    EXPECT_EQ(visited[1], first->id);
    EXPECT_EQ(visited[2], grandchild->id);
    EXPECT_EQ(visited[3], second->id);
}

TEST(AstContextTest, PreorderTraversalVisitsSharedChildOnlyOnce) {
    AstContext context;
    const auto* root = context.create_header(span(0, 8));
    const auto* left = context.create_header(span(1, 3));
    const auto* right = context.create_header(span(4, 6));
    const auto* shared = context.create_header(span(2, 5));
    ASSERT_NE(root, nullptr);
    ASSERT_NE(left, nullptr);
    ASSERT_NE(right, nullptr);
    ASSERT_NE(shared, nullptr);

    ASSERT_TRUE(context.append_child(root->id, left->id));
    ASSERT_TRUE(context.append_child(root->id, right->id));
    ASSERT_TRUE(context.append_child(left->id, shared->id));
    ASSERT_TRUE(context.append_child(right->id, shared->id));

    std::vector<AstNodeId> visited;
    const auto result = context.walk_preorder(root->id, [&](const auto& header) {
        visited.push_back(header.id);
    });

    ASSERT_TRUE(result.is_valid());
    EXPECT_EQ(result.visited_count, 4U);
    ASSERT_EQ(visited.size(), 4U);
    EXPECT_EQ(visited[0], root->id);
    EXPECT_EQ(visited[1], left->id);
    EXPECT_EQ(visited[2], shared->id);
    EXPECT_EQ(visited[3], right->id);
}

TEST(AstContextTest, TraversalRejectsInvalidRootAndCycles) {
    AstContext context;
    EXPECT_EQ(
        context.walk_preorder(AstNodeId{}, [](const auto&) {}).error,
        AstTraversalError::InvalidRoot);

    const auto* first = context.create_header(span(0, 3));
    const auto* second = context.create_header(span(1, 2));
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    ASSERT_TRUE(context.append_child(first->id, second->id));
    ASSERT_TRUE(context.append_child(second->id, first->id));

    const auto result = context.walk_preorder(first->id, [](const auto&) {});
    EXPECT_EQ(result.error, AstTraversalError::ChildCycle);
    EXPECT_EQ(result.visited_count, 2U);
}

TEST(AstContextTest, TraversalRejectsMutationThroughContextApi) {
    AstContext context;
    const auto* root = context.create_header(span(0, 2));
    const auto* child = context.create_header(span(1, 2));
    ASSERT_NE(root, nullptr);
    ASSERT_NE(child, nullptr);

    bool callback_ran = false;
    const auto result = context.walk_preorder(root->id, [&](const auto&) {
        callback_ran = true;
        EXPECT_FALSE(context.append_child(root->id, child->id));
        EXPECT_THROW((void)context.create_header(span(2, 3)), std::logic_error);
        EXPECT_THROW(context.reset(), std::logic_error);
    });

    EXPECT_TRUE(callback_ran);
    EXPECT_TRUE(result.is_valid());
    EXPECT_EQ(result.visited_count, 1U);
    EXPECT_TRUE(context.children(root->id).empty());
}

TEST(AstContextTest, NestedReadOnlyTraversalIsSupported) {
    AstContext context;
    const auto* root = context.create_header(span(0, 3));
    const auto* child = context.create_header(span(1, 2));
    ASSERT_NE(root, nullptr);
    ASSERT_NE(child, nullptr);
    ASSERT_TRUE(context.append_child(root->id, child->id));

    std::size_t outer_visits = 0;
    const auto outer = context.walk_preorder(root->id, [&](const auto&) {
        ++outer_visits;
        const auto inner = context.walk_preorder(child->id, [](const auto&) {});
        EXPECT_TRUE(inner.is_valid());
        EXPECT_EQ(inner.visited_count, 1U);
    });

    EXPECT_TRUE(outer.is_valid());
    EXPECT_EQ(outer.visited_count, 2U);
    EXPECT_EQ(outer_visits, 2U);
}

TEST(AstContextTest, TraversalAndVerifierHandleDeepAcyclicGraph) {
    constexpr std::uint32_t node_count = 4096;
    AstContext context;
    AstNodeId root{};
    AstNodeId previous{};

    for (std::uint32_t index = 0; index < node_count; ++index) {
        const auto* node = context.create_header(span(index, index + 1));
        ASSERT_NE(node, nullptr);
        if (index == 0) {
            root = node->id;
        }
        if (previous.is_valid()) {
            ASSERT_TRUE(context.append_child(previous, node->id));
        }
        previous = node->id;
    }

    std::size_t callbacks = 0;
    const auto traversal = context.walk_preorder(
        root, [&](const auto&) { ++callbacks; });

    EXPECT_TRUE(traversal.is_valid());
    EXPECT_EQ(traversal.visited_count, node_count);
    EXPECT_EQ(callbacks, node_count);
    EXPECT_TRUE(context.verify_structure().is_valid());
}

TEST(AstContextTest, TraversalGuardIsReleasedAfterVisitorException) {
    AstContext context;
    const auto* root = context.create_header(span(0, 1));
    ASSERT_NE(root, nullptr);

    EXPECT_THROW(
        (void)context.walk_preorder(root->id, [](const auto&) {
            throw std::runtime_error("visitor failure");
        }),
        std::runtime_error);

    EXPECT_NO_THROW((void)context.create_header(span(1, 2)));
}

