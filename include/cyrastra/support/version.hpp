#pragma once

#include <string_view>

namespace cyrastra::support {

[[nodiscard]] std::string_view compiler_version() noexcept;

} // namespace cyrastra::support
