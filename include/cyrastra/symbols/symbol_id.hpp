#pragma once

#include "cyrastra/support/strong_id.hpp"

namespace cyrastra::symbols {

struct SymbolTag;
using SymbolId = support::StrongId<SymbolTag>;

} // namespace cyrastra::symbols
