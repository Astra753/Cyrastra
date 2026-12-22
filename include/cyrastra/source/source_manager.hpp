#pragma once

#include "cyrastra/source/source_file.hpp"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace cyrastra::source {

class SourceManager final {
public:
    SourceManager();
    SourceManager(const SourceManager&) = delete;
    SourceManager& operator=(const SourceManager&) = delete;
    SourceManager(SourceManager&&) = delete;
    SourceManager& operator=(SourceManager&&) = delete;

    [[nodiscard]] SourceId add_source(std::string name, std::string text);

    [[nodiscard]] const SourceFile* get(SourceId id) const noexcept;
    [[nodiscard]] std::size_t size() const noexcept;
    [[nodiscard]] std::uint64_t identity() const noexcept;

private:
    [[nodiscard]] static std::uint64_t allocate_identity();

    const std::uint64_t identity_;
    // Index zero is reserved for invalid SourceId. Files are immutable after insertion.
    std::vector<std::unique_ptr<SourceFile>> files_{1};
};

} // namespace cyrastra::source
