#pragma once

#include "cyrastra/support/strong_id.hpp"

namespace cyrastra::names {

struct NameTag;
using NameId = support::StrongId<NameTag>;

} // namespace cyrastra::names
