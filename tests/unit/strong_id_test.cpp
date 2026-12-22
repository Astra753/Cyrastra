#include "cyrastra/names/name_id.hpp"
#include "cyrastra/symbols/symbol_id.hpp"

#include <gtest/gtest.h>

#include <type_traits>

TEST(StrongIdTest, DifferentDomainsAreDifferentTypes) {
    static_assert(!std::is_same_v<cyrastra::names::NameId, cyrastra::symbols::SymbolId>);
    static_assert(!std::is_convertible_v<cyrastra::names::NameId, cyrastra::symbols::SymbolId>);
    static_assert(!std::is_convertible_v<cyrastra::symbols::SymbolId, cyrastra::names::NameId>);

    const auto name = cyrastra::names::NameId::from_raw(1);
    const auto symbol = cyrastra::symbols::SymbolId::from_raw(1);
    EXPECT_EQ(name.value(), symbol.value());
}
