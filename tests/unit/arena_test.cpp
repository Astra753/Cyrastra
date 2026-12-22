#include "cyrastra/support/arena.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <string_view>

TEST(ArenaTest, CreatesObjectsWithConstructorArguments) {
    cyrastra::support::Arena arena;
    struct Pair final {
        int first;
        int second;
    };

    const auto* value = arena.create<Pair>(7, 11);
    ASSERT_NE(value, nullptr);
    EXPECT_EQ(value->first, 7);
    EXPECT_EQ(value->second, 11);
}

TEST(ArenaTest, SupportsOverAlignedObjects) {
    cyrastra::support::Arena arena;
    struct alignas(64) Aligned final {
        std::uint64_t value;
    };

    const auto* value = arena.create<Aligned>();
    ASSERT_NE(value, nullptr);
    EXPECT_EQ(reinterpret_cast<std::uintptr_t>(value) % alignof(Aligned), 0U);
}

TEST(ArenaTest, SupportsRawByteAllocations) {
    cyrastra::support::Arena arena;
    auto* bytes = static_cast<unsigned char*>(arena.allocate_bytes(16, alignof(std::max_align_t)));
    ASSERT_NE(bytes, nullptr);
    bytes[0] = 0x2a;
    EXPECT_EQ(bytes[0], 0x2a);
}

TEST(ArenaTest, CanBeResetAndReused) {
    cyrastra::support::Arena arena;
    const auto* first = arena.create<int>(42);
    ASSERT_NE(first, nullptr);
    arena.reset();
    const auto* second = arena.create<int>(9);
    ASSERT_NE(second, nullptr);
    EXPECT_EQ(*second, 9);
}
