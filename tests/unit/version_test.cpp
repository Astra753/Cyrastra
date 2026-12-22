#include "cyrastra/support/version.hpp"

#include <gtest/gtest.h>

TEST(VersionTest, IsNotEmpty) {
    EXPECT_FALSE(cyrastra::support::compiler_version().empty());
}

TEST(VersionTest, IsMarkedAsDevelopmentBuild) {
    EXPECT_EQ(cyrastra::support::compiler_version(), "0.0.0-dev");
}
