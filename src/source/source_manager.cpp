#include "cyrastra/source/source_manager.hpp"

#include <atomic>
#include <limits>
#include <stdexcept>
#include <utility>

namespace cyrastra::source {
namespace {

std::atomic<std::uint64_t> next_source_manager_identity{1};

} // namespace

std::uint64_t SourceManager::allocate_identity() {
    auto current = next_source_manager_identity.load(std::memory_order_relaxed);
    for (;;) {
        if (current == 0 || current == std::numeric_limits<std::uint64_t>::max()) {
            throw std::overflow_error("source manager identity space exhausted");
        }
        if (next_source_manager_identity.compare_exchange_weak(
                current, current + 1,
                std::memory_order_relaxed, std::memory_order_relaxed)) {
            return current;
        }
    }
}

SourceManager::SourceManager()
    : identity_(allocate_identity()) {}

std::uint64_t SourceManager::identity() const noexcept {
    return identity_;
}

SourceId SourceManager::add_source(std::string name, std::string text) {
    if (files_.size() > static_cast<std::size_t>(std::numeric_limits<SourceId::value_type>::max())) {
        throw std::overflow_error("source file identifier space exhausted");
    }

    const auto id = SourceId::from_parts(
        identity_, static_cast<SourceId::value_type>(files_.size()));
    files_.push_back(std::make_unique<SourceFile>(id, std::move(name), std::move(text)));
    return id;
}

const SourceFile* SourceManager::get(SourceId id) const noexcept {
    if (!id.is_valid() || id.manager_value() != identity_ ||
        static_cast<std::size_t>(id.local_value()) >= files_.size()) {
        return nullptr;
    }
    return files_[id.local_value()].get();
}

std::size_t SourceManager::size() const noexcept {
    return files_.size() - 1;
}

} // namespace cyrastra::source
