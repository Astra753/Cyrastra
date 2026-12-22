#pragma once

#include "cyrastra/source/source_file.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace cyrastra::source {

class SourceManager final {
public:
    [[nodiscard]] SourceId add_source(std::string name, std::string text);

    [[nodiscard]] const SourceFile* get(SourceId id) const noexcept;
    [[nodiscard]] std::size_t size() const noexcept;

private:
    // Index zero is reserved for invalid SourceId. Files are immutable after insertion.
    std::vector<std::unique_ptr<SourceFile>> files_{1};
};

} // namespace cyrastra::source
