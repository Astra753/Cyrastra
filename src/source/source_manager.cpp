#include "cyrastra/source/source_manager.hpp"

#include <limits>
#include <stdexcept>
#include <utility>

namespace cyrastra::source {

SourceId SourceManager::add_source(std::string name, std::string text) {
    if (files_.size() > static_cast<std::size_t>(std::numeric_limits<SourceId::value_type>::max())) {
        throw std::overflow_error("source file identifier space exhausted");
    }

    const auto id = SourceId::from_raw(static_cast<SourceId::value_type>(files_.size()));
    files_.push_back(std::make_unique<SourceFile>(id, std::move(name), std::move(text)));
    return id;
}

const SourceFile* SourceManager::get(SourceId id) const noexcept {
    if (!id.is_valid() || static_cast<std::size_t>(id.value()) >= files_.size()) {
        return nullptr;
    }
    return files_[id.value()].get();
}

std::size_t SourceManager::size() const noexcept {
    return files_.size() - 1;
}

} // namespace cyrastra::source
