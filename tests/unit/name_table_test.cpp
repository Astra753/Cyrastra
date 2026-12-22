#include "cyrastra/names/name_table.hpp"

#include <gtest/gtest.h>

#include <string>
#include <string_view>

TEST(NameTableTest, InternsIdenticalByteSequencesToSameId) {
    cyrastra::names::NameTable names;
    const auto first = names.intern("alpha");
    const auto second = names.intern(std::string_view{"alpha"});

    EXPECT_TRUE(first.is_valid());
    EXPECT_EQ(first, second);
    EXPECT_EQ(names.size(), 1U);
}

TEST(NameTableTest, PreservesDistinctSpellingsWithoutCaseFolding) {
    cyrastra::names::NameTable names;
    const auto lower = names.intern("alpha");
    const auto upper = names.intern("Alpha");

    EXPECT_NE(lower, upper);
    EXPECT_EQ(names.spelling(lower), "alpha");
    EXPECT_EQ(names.spelling(upper), "Alpha");
}

TEST(NameTableTest, PreservesExactUtf8ByteSequences) {
    cyrastra::names::NameTable names;
    const std::string_view spelling = "имя";
    const auto id = names.intern(spelling);

    EXPECT_EQ(names.spelling(id), spelling);
}

TEST(NameTableTest, ExistingSpellingViewsRemainStableWhenInterningMoreNames) {
    cyrastra::names::NameTable names;
    const auto id = names.intern("short");
    const auto view = names.spelling(id);

    for (int index = 0; index < 128; ++index) {
        (void)names.intern("a-longer-name-that-forces-container-growth-" + std::to_string(index));
    }

    EXPECT_EQ(view, "short");
    EXPECT_EQ(names.spelling(id), "short");
}

TEST(NameTableTest, InvalidOrUnknownIdsReturnEmptySpelling) {
    cyrastra::names::NameTable names;
    EXPECT_TRUE(names.spelling(cyrastra::names::NameId{}).empty());
    const auto known = names.intern("known");
    EXPECT_TRUE(names.spelling(cyrastra::names::NameId::from_parts(known.table_value(), 100)).empty());
}

TEST(NameTableTest, RejectsIdentifiersIssuedByAnotherTable) {
    cyrastra::names::NameTable first;
    cyrastra::names::NameTable second;

    const auto first_id = first.intern("alpha");
    const auto second_id = second.intern("beta");

    EXPECT_EQ(first_id.local_value(), second_id.local_value());
    EXPECT_NE(first_id, second_id);
    EXPECT_EQ(first.spelling(second_id), "");
    EXPECT_EQ(second.spelling(first_id), "");
}

TEST(NameTableTest, PreservesEmbeddedNullBytes) {
    cyrastra::names::NameTable names;
    const std::string spelling{"alpha\0beta", 10};
    const auto id = names.intern(spelling);
    const std::string_view expected{spelling.data(), spelling.size()};

    ASSERT_TRUE(id.is_valid());
    EXPECT_EQ((names.spelling(id)), (expected));
    const auto same_id = names.intern(expected);
    EXPECT_EQ(same_id, id);
}

TEST(NameTableTest, ReinterningAnExistingSpellingViewIsStable) {
    cyrastra::names::NameTable names;
    const auto id = names.intern("stable-name");
    const auto view = names.spelling(id);

    const auto same_id = names.intern(view);

    EXPECT_EQ(same_id, id);
    EXPECT_EQ(names.spelling(id), "stable-name");
    EXPECT_EQ(names.size(), 1U);
}
