#include "cyrastra/support/arena.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <stdexcept>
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

TEST(ArenaTest, RejectsInvalidRawAllocationAlignment) {
    cyrastra::support::Arena arena;
    EXPECT_THROW((void)arena.allocate_bytes(8, 0), std::invalid_argument);
    EXPECT_THROW((void)arena.allocate_bytes(8, 3), std::invalid_argument);
}

TEST(ArenaTest, RemainsUsableAfterConstructorThrows) {
    cyrastra::support::Arena arena;
    struct Throwing final {
        explicit Throwing(bool should_throw) {
            if (should_throw) {
                throw std::runtime_error("construction failed");
            }
        }
    };

    EXPECT_THROW((void)arena.create<Throwing>(true), std::runtime_error);
    const auto* value = arena.create<int>(73);
    ASSERT_NE(value, nullptr);
    EXPECT_EQ(*value, 73);
}
