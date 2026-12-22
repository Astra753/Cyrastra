#include "cyrastra/source/source_manager.hpp"

#include <gtest/gtest.h>

#include <string_view>

using cyrastra::source::SourceManager;
using cyrastra::source::SourceSpan;

TEST(SourceManagerTest, AssignsStableNonzeroIds) {
    SourceManager sources;
    const auto first = sources.add_source("first.cy", "alpha");
    const auto second = sources.add_source("second.cy", "beta");

    EXPECT_TRUE(first.is_valid());
    EXPECT_TRUE(second.is_valid());
    EXPECT_NE(first, second);
    EXPECT_EQ(sources.get(first)->name(), "first.cy");
    EXPECT_EQ(sources.get(second)->name(), "second.cy");
}

TEST(SourceManagerTest, SlicesOnlyMatchingInBoundsSpans) {
    SourceManager sources;
    const auto id = sources.add_source("sample.cy", "abcdef");
    const auto* file = sources.get(id);
    ASSERT_NE(file, nullptr);

    EXPECT_EQ(file->slice(SourceSpan{id, 1, 4}), "bcd");
    EXPECT_TRUE(file->slice(SourceSpan{id, 4, 4}).empty());
    EXPECT_TRUE(file->slice(SourceSpan{id, 2, 7}).empty());
    EXPECT_TRUE(file->slice(SourceSpan{cyrastra::source::SourceId{}, 0, 1}).empty());
}

TEST(SourceManagerTest, ComputesZeroBasedLineIndicesFromByteOffsets) {
    SourceManager sources;
    const auto id = sources.add_source("lines.cy", "one\ntwo\n");
    const auto* file = sources.get(id);
    ASSERT_NE(file, nullptr);

    EXPECT_EQ(file->line_index(0), 0U);
    EXPECT_EQ(file->line_index(3), 0U);
    EXPECT_EQ(file->line_index(4), 1U);
    EXPECT_EQ(file->line_index(7), 1U);
    EXPECT_EQ(file->line_index(8), 2U);
    EXPECT_EQ(file->line_index(9), static_cast<std::size_t>(-1));
}

TEST(SourceManagerTest, KeepsSourceTextStableWhenMoreFilesAreAdded) {
    SourceManager sources;
    const auto first = sources.add_source("first.cy", "first source");
    const auto* first_file = sources.get(first);
    ASSERT_NE(first_file, nullptr);
    const auto first_text = first_file->text().data();

    for (int index = 0; index < 32; ++index) {
        (void)sources.add_source("extra.cy", "extra");
    }

    EXPECT_EQ(sources.get(first)->text().data(), first_text);
    EXPECT_EQ(sources.get(first)->text(), "first source");
}
