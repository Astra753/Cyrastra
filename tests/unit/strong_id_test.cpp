#include "cyrastra/names/name_id.hpp"
#include "cyrastra/names/name_table.hpp"
#include "cyrastra/symbols/symbol_id.hpp"

#include <gtest/gtest.h>

#include <type_traits>

TEST(StrongIdTest, DifferentDomainsAreDifferentTypes) {
    static_assert(!std::is_same_v<cyrastra::names::NameId, cyrastra::symbols::SymbolId>);
    static_assert(!std::is_convertible_v<cyrastra::names::NameId, cyrastra::symbols::SymbolId>);
    static_assert(!std::is_convertible_v<cyrastra::symbols::SymbolId, cyrastra::names::NameId>);

    cyrastra::names::NameTable names;
    const auto name = names.intern("alpha");
    const auto symbol = cyrastra::symbols::SymbolId::from_raw(1);
    EXPECT_EQ(name.local_value(), symbol.value());
}
