#pragma once

#include "cyrastra/support/strong_id.hpp"

namespace cyrastra::ast {

struct AstNodeTag;
using AstNodeId = support::StrongId<AstNodeTag>;

} // namespace cyrastra::ast
