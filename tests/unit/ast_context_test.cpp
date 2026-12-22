#include "cyrastra/ast/ast_context.hpp"

#include <gtest/gtest.h>

#include <stdexcept>\n#include <vector>
#include <vector>

TEST(AstContextTest, AssignsUniqueNonzeroNodeIds) {
    cyrastra::ast::AstContext context;
    const auto first = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 3});
    const auto second = context.create_header({cyrastra::source::SourceId::from_raw(1), 4, 8});

    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    EXPECT_TRUE(first->is_well_formed());
    EXPECT_TRUE(second->is_well_formed());
    EXPECT_TRUE(first->id.is_valid());
    EXPECT_NE(first->id, second->id);
}

TEST(AstContextTest, PreservesSourceProvenance) {
    cyrastra::ast::AstContext context;
    const auto header = context.create_header({cyrastra::source::SourceId::from_raw(7), 12, 19});

    ASSERT_NE(header, nullptr);
    EXPECT_EQ(header->span.source_id.value(), 7U);
    EXPECT_EQ(header->span.begin, 12U);
    EXPECT_EQ(header->span.end, 19U);
}

TEST(AstContextTest, RejectsMalformedSourceSpans) {
    cyrastra::ast::AstContext context;
    EXPECT_THROW(
        (void)context.create_header({cyrastra::source::SourceId{}, 0, 1}),
        std::invalid_argument
    );
    EXPECT_THROW(
        (void)context.create_header({cyrastra::source::SourceId::from_raw(1), 9, 2}),
        std::invalid_argument
    );
}

TEST(AstContextTest, ContextQualifiedIdsPreventCrossContextCollisions) {
    cyrastra::ast::AstContext first;
    cyrastra::ast::AstContext second;
    const auto* first_header =
        first.create_header({cyrastra::source::SourceId::from_raw(1), 0, 3});
    const auto* second_header =
        second.create_header({cyrastra::source::SourceId::from_raw(1), 4, 8});

    ASSERT_NE(first_header, nullptr);
    ASSERT_NE(second_header, nullptr);
    EXPECT_EQ(first_header->id.local_value(), second_header->id.local_value());
    EXPECT_NE(first_header->id, second_header->id);
    EXPECT_EQ(first.get(first_header->id), first_header);
    EXPECT_EQ(second.get(first_header->id), nullptr);
    EXPECT_FALSE(second.owns(first_header->id));
}

TEST(AstContextTest, ReportsRegisteredNodeCountAndClearsRegistryOnReset) {
    cyrastra::ast::AstContext context;
    const auto* first = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 1});
    const auto* second = context.create_header({cyrastra::source::SourceId::from_raw(1), 1, 2});

    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(context.size(), 2U);

    const auto old_id = first->id;
    context.reset();

    EXPECT_EQ(context.size(), 0U);
    EXPECT_FALSE(context.owns(old_id));
}

TEST(AstContextTest, ResetStartsANewLocalIdentitySequenceWithoutReusingContextIdentity) {
    cyrastra::ast::AstContext context;
    const auto* first = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 1});
    ASSERT_NE(first, nullptr);
    const auto first_id = first->id;
    EXPECT_EQ(first_id.local_value(), 1U);

    context.reset();
    EXPECT_FALSE(context.owns(first_id));

    const auto* second = context.create_header({cyrastra::source::SourceId::from_raw(1), 1, 2});
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(second->id.local_value(), 1U);
    EXPECT_NE(first_id, second->id);
}

TEST(AstContextTest, StoresOrderedChildEdges) {
    cyrastra::ast::AstContext context;
    const auto* parent = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 8});
    const auto* first = context.create_header({cyrastra::source::SourceId::from_raw(1), 1, 2});
    const auto* second = context.create_header({cyrastra::source::SourceId::from_raw(1), 3, 5});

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

TEST(AstContextTest, RejectsChildEdgesWithForeignOrUnknownIds) {
    cyrastra::ast::AstContext first;
    cyrastra::ast::AstContext second;
    const auto* parent = first.create_header({cyrastra::source::SourceId::from_raw(1), 0, 4});
    const auto* local_child = first.create_header({cyrastra::source::SourceId::from_raw(1), 1, 2});
    const auto* foreign_child = second.create_header({cyrastra::source::SourceId::from_raw(1), 1, 2});

    ASSERT_NE(parent, nullptr);
    ASSERT_NE(local_child, nullptr);
    ASSERT_NE(foreign_child, nullptr);
    EXPECT_FALSE(first.append_child(parent->id, foreign_child->id));
    EXPECT_FALSE(first.append_child(cyrastra::ast::AstNodeId{}, local_child->id));
    EXPECT_TRUE(first.children(parent->id).empty());
}

TEST(AstContextTest, VerifiesEmptyAndAcyclicContexts) {
    cyrastra::ast::AstContext context;
    EXPECT_TRUE(context.verify_structure().is_valid());

    const auto* root = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 5});
    const auto* left = context.create_header({cyrastra::source::SourceId::from_raw(1), 1, 2});
    const auto* right = context.create_header({cyrastra::source::SourceId::from_raw(1), 3, 4});
    ASSERT_NE(root, nullptr);
    ASSERT_NE(left, nullptr);
    ASSERT_NE(right, nullptr);

    ASSERT_TRUE(context.append_child(root->id, left->id));
    ASSERT_TRUE(context.append_child(root->id, right->id));
    EXPECT_TRUE(context.verify_structure().is_valid());
}

TEST(AstContextTest, VerifierRejectsDirectAndIndirectCycles) {
    cyrastra::ast::AstContext direct;
    const auto* only = direct.create_header({cyrastra::source::SourceId::from_raw(1), 0, 1});
    ASSERT_NE(only, nullptr);
    ASSERT_TRUE(direct.append_child(only->id, only->id));
    EXPECT_EQ(direct.verify_structure().error, cyrastra::ast::AstVerificationError::ChildCycle);

    cyrastra::ast::AstContext indirect;
    const auto* first = indirect.create_header({cyrastra::source::SourceId::from_raw(1), 0, 3});
    const auto* second = indirect.create_header({cyrastra::source::SourceId::from_raw(1), 1, 2});
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    ASSERT_TRUE(indirect.append_child(first->id, second->id));
    ASSERT_TRUE(indirect.append_child(second->id, first->id));
    EXPECT_EQ(indirect.verify_structure().error, cyrastra::ast::AstVerificationError::ChildCycle);
}

TEST(AstContextTest, VerifierRejectsMutatedNodeIdentity) {
    cyrastra::ast::AstContext context;
    auto* header = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 1});
    ASSERT_NE(header, nullptr);

    header->id = cyrastra::ast::AstNodeId{};
    const auto result = context.verify_structure();
    EXPECT_FALSE(result.is_valid());
    EXPECT_EQ(result.error, cyrastra::ast::AstVerificationError::MalformedNodeHeader);
}

TEST(AstContextTest, VerifierAllowsSharedChildrenWithoutCycles) {
    cyrastra::ast::AstContext context;
    const auto* first_parent = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 5});
    const auto* second_parent = context.create_header({cyrastra::source::SourceId::from_raw(1), 1, 4});
    const auto* child = context.create_header({cyrastra::source::SourceId::from_raw(1), 2, 3});
    ASSERT_NE(first_parent, nullptr);
    ASSERT_NE(second_parent, nullptr);
    ASSERT_NE(child, nullptr);

    ASSERT_TRUE(context.append_child(first_parent->id, child->id));
    ASSERT_TRUE(context.append_child(second_parent->id, child->id));
    EXPECT_TRUE(context.verify_structure().is_valid());
}

TEST(AstContextTest, PreorderTraversalPreservesChildOrder) {
    cyrastra::ast::AstContext context;
    const auto* root = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 8});
    const auto* first = context.create_header({cyrastra::source::SourceId::from_raw(1), 1, 2});
    const auto* second = context.create_header({cyrastra::source::SourceId::from_raw(1), 3, 4});
    const auto* grandchild = context.create_header({cyrastra::source::SourceId::from_raw(1), 5, 6});

    ASSERT_NE(root, nullptr);
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    ASSERT_NE(grandchild, nullptr);
    ASSERT_TRUE(context.append_child(root->id, first->id));
    ASSERT_TRUE(context.append_child(root->id, second->id));
    ASSERT_TRUE(context.append_child(first->id, grandchild->id));

    std::vector<cyrastra::ast::AstNodeId> visited;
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
    cyrastra::ast::AstContext context;
    const auto* root = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 8});
    const auto* left = context.create_header({cyrastra::source::SourceId::from_raw(1), 1, 3});
    const auto* right = context.create_header({cyrastra::source::SourceId::from_raw(1), 4, 6});
    const auto* shared = context.create_header({cyrastra::source::SourceId::from_raw(1), 2, 5});

    ASSERT_NE(root, nullptr);
    ASSERT_NE(left, nullptr);
    ASSERT_NE(right, nullptr);
    ASSERT_NE(shared, nullptr);
    ASSERT_TRUE(context.append_child(root->id, left->id));
    ASSERT_TRUE(context.append_child(root->id, right->id));
    ASSERT_TRUE(context.append_child(left->id, shared->id));
    ASSERT_TRUE(context.append_child(right->id, shared->id));

    std::vector<cyrastra::ast::AstNodeId> visited;
    const auto result = context.walk_preorder(root->id, [&](const auto& header) {
        visited.push_back(header.id);
    });

    ASSERT_TRUE(result.is_valid());
    EXPECT_EQ(result.visited_count, 4U);
    EXPECT_EQ(visited.size(), 4U);
}

TEST(AstContextTest, PreorderTraversalReportsInvalidRootAndCycles) {
    cyrastra::ast::AstContext context;
    EXPECT_EQ(
        context.walk_preorder(cyrastra::ast::AstNodeId{}, [](const auto&) {}).error,
        cyrastra::ast::AstTraversalError::InvalidRoot
    );

    const auto* first = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 2});
    const auto* second = context.create_header({cyrastra::source::SourceId::from_raw(1), 1, 2});
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    ASSERT_TRUE(context.append_child(first->id, second->id));
    ASSERT_TRUE(context.append_child(second->id, first->id));

    const auto result = context.walk_preorder(first->id, [](const auto&) {});
    EXPECT_EQ(result.error, cyrastra::ast::AstTraversalError::ChildCycle);
    EXPECT_EQ(result.visited_count, 2U);
}

TEST(AstContextTest, ResetClearsChildEdges) {
    cyrastra::ast::AstContext context;
    const auto* parent = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 3});
    const auto* child = context.create_header({cyrastra::source::SourceId::from_raw(1), 1, 2});

    ASSERT_NE(parent, nullptr);
    ASSERT_NE(child, nullptr);
    ASSERT_TRUE(context.append_child(parent->id, child->id));
    EXPECT_EQ(context.children(parent->id).size(), 1U);

    context.reset();

    EXPECT_TRUE(context.children(parent->id).empty());
}

TEST(AstContextTest, WalksReachableNodesInDeterministicPreorder) {
    cyrastra::ast::AstContext context;
    const auto* root = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 8});
    const auto* left = context.create_header({cyrastra::source::SourceId::from_raw(1), 1, 3});
    const auto* right = context.create_header({cyrastra::source::SourceId::from_raw(1), 4, 7});
    const auto* leaf = context.create_header({cyrastra::source::SourceId::from_raw(1), 2, 3});
    ASSERT_NE(root, nullptr);
    ASSERT_NE(left, nullptr);
    ASSERT_NE(right, nullptr);
    ASSERT_NE(leaf, nullptr);

    ASSERT_TRUE(context.append_child(root->id, left->id));
    ASSERT_TRUE(context.append_child(root->id, right->id));
    ASSERT_TRUE(context.append_child(left->id, leaf->id));

    std::vector<cyrastra::ast::AstNodeId> visited;
    const auto result = context.walk_preorder(root->id, [&](const auto& header) {
        visited.push_back(header.id);
    });

    ASSERT_TRUE(result.is_valid());
    ASSERT_EQ(visited.size(), 4U);
    EXPECT_EQ(visited[0], root->id);
    EXPECT_EQ(visited[1], left->id);
    EXPECT_EQ(visited[2], leaf->id);
    EXPECT_EQ(visited[3], right->id);
}

TEST(AstContextTest, WalksSharedChildrenOnlyOnce) {
    cyrastra::ast::AstContext context;
    const auto* root = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 8});
    const auto* left = context.create_header({cyrastra::source::SourceId::from_raw(1), 1, 3});
    const auto* right = context.create_header({cyrastra::source::SourceId::from_raw(1), 4, 7});
    const auto* shared = context.create_header({cyrastra::source::SourceId::from_raw(1), 2, 5});
    ASSERT_NE(root, nullptr);
    ASSERT_NE(left, nullptr);
    ASSERT_NE(right, nullptr);
    ASSERT_NE(shared, nullptr);

    ASSERT_TRUE(context.append_child(root->id, left->id));
    ASSERT_TRUE(context.append_child(root->id, right->id));
    ASSERT_TRUE(context.append_child(left->id, shared->id));
    ASSERT_TRUE(context.append_child(right->id, shared->id));

    std::vector<cyrastra::ast::AstNodeId> visited;
    const auto result = context.walk_preorder(root->id, [&](const auto& header) {
        visited.push_back(header.id);
    });

    ASSERT_TRUE(result.is_valid());
    ASSERT_EQ(visited.size(), 4U);
    EXPECT_EQ(visited[0], root->id);
    EXPECT_EQ(visited[1], left->id);
    EXPECT_EQ(visited[2], shared->id);
    EXPECT_EQ(visited[3], right->id);
}

TEST(AstContextTest, TraversalRejectsInvalidRootAndCycles) {
    cyrastra::ast::AstContext context;
    EXPECT_EQ(context.walk_preorder(cyrastra::ast::AstNodeId{}, [](const auto&) {}).error,
              cyrastra::ast::AstTraversalError::InvalidRoot);

    const auto* first = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 3});
    const auto* second = context.create_header({cyrastra::source::SourceId::from_raw(1), 1, 2});
    ASSERT_NE(first, nullptr);
    ASSERT_NE(second, nullptr);
    ASSERT_TRUE(context.append_child(first->id, second->id));
    ASSERT_TRUE(context.append_child(second->id, first->id));

    const auto result = context.walk_preorder(first->id, [](const auto&) {});
    EXPECT_EQ(result.error, cyrastra::ast::AstTraversalError::ChildCycle);
}
