#include "cyrastra/ast/ast_context.hpp"

#include <gtest/gtest.h>

#include <stdexcept>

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

TEST(AstContextTest, ResetStartsANewIdentityEpoch) {
    cyrastra::ast::AstContext context;
    const auto first = context.create_header({cyrastra::source::SourceId::from_raw(1), 0, 1});
    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first->id.value(), 1U);

    context.reset();

    const auto second = context.create_header({cyrastra::source::SourceId::from_raw(1), 1, 2});
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(second->id.value(), 1U);
}
