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

TEST(SourceManagerTest, RejectsIdsIssuedByAnotherManager) {
    SourceManager first;
    SourceManager second;

    const auto first_id = first.add_source("first.cy", "alpha");
    const auto second_id = second.add_source("second.cy", "beta");

    ASSERT_EQ(first_id.local_value(), second_id.local_value());
    EXPECT_NE(first_id.manager_value(), second_id.manager_value());
    EXPECT_NE(first_id, second_id);
    EXPECT_NE(first.get(first_id), nullptr);
    EXPECT_EQ(first.get(second_id), nullptr);
    EXPECT_NE(second.get(second_id), nullptr);
    EXPECT_EQ(second.get(first_id), nullptr);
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


TEST(SourceManagerTest, ComputesOneBasedByteLocationsForLfAndCrLf) {
    SourceManager sources;
    const auto lf_id = sources.add_source("lf.cy", "one\ntwo");
    const auto* lf = sources.get(lf_id);
    ASSERT_NE(lf, nullptr);

    ASSERT_TRUE(lf->location(0).has_value());
    EXPECT_EQ(lf->location(0)->line, 1U);
    EXPECT_EQ(lf->location(0)->column, 1U);
    EXPECT_EQ(lf->location(3)->line, 1U);
    EXPECT_EQ(lf->location(3)->column, 4U);
    EXPECT_EQ(lf->location(4)->line, 2U);
    EXPECT_EQ(lf->location(4)->column, 1U);
    EXPECT_EQ(lf->location(7)->line, 2U);
    EXPECT_EQ(lf->location(7)->column, 4U);
    EXPECT_FALSE(lf->location(8).has_value());

    const auto crlf_id = sources.add_source("crlf.cy", "a\r\nb");
    const auto* crlf = sources.get(crlf_id);
    ASSERT_NE(crlf, nullptr);
    EXPECT_EQ(crlf->location(1)->line, 1U);
    EXPECT_EQ(crlf->location(1)->column, 2U);
    EXPECT_EQ(crlf->location(2)->line, 1U);
    EXPECT_EQ(crlf->location(2)->column, 3U);
    EXPECT_EQ(crlf->location(3)->line, 2U);
    EXPECT_EQ(crlf->location(3)->column, 1U);
}

TEST(SourceManagerTest, CountsHorizontalTabAsOneSourceByteColumn) {
    SourceManager sources;
    const auto id = sources.add_source("tab.cy", "a\tb");
    const auto* file = sources.get(id);
    ASSERT_NE(file, nullptr);

    EXPECT_EQ(file->location(1)->column, 2U);
    EXPECT_EQ(file->location(2)->column, 3U);
    EXPECT_EQ(file->location(3)->column, 4U);
}


TEST(SourceManagerTest, MapsEmptySourceAndTrailingNewlineEof) {
    SourceManager sources;
    const auto empty_id = sources.add_source("empty.cy", "");
    const auto* empty = sources.get(empty_id);
    ASSERT_NE(empty, nullptr);
    ASSERT_TRUE(empty->location(0).has_value());
    EXPECT_EQ(empty->location(0)->line, 1U);
    EXPECT_EQ(empty->location(0)->column, 1U);

    const auto trailing_id = sources.add_source("trailing.cy", "x\n");
    const auto* trailing = sources.get(trailing_id);
    ASSERT_NE(trailing, nullptr);
    ASSERT_TRUE(trailing->location(2).has_value());
    EXPECT_EQ(trailing->location(2)->line, 2U);
    EXPECT_EQ(trailing->location(2)->column, 1U);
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
