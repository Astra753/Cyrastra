#include "cyrastra/names/name_table.hpp"

#include <atomic>
#include <limits>
#include <stdexcept>
#include <utility>

namespace cyrastra::names {
namespace {

std::atomic<std::uint64_t> next_table_identity{1};

} // namespace

NameId::value_type NameTable::allocate_table_identity() {
    auto current = next_table_identity.load(std::memory_order_relaxed);
    for (;;) {
        if (current == 0 || current > std::numeric_limits<NameId::value_type>::max()) {
            throw std::overflow_error("name table identity space exhausted");
        }
        if (next_table_identity.compare_exchange_weak(
                current, current + 1,
                std::memory_order_relaxed, std::memory_order_relaxed)) {
            return static_cast<NameId::value_type>(current);
        }
    }
}

NameTable::NameTable()
    : table_identity_(allocate_table_identity()) {}

NameId NameTable::intern(std::string_view spelling) {
    const auto found = ids_by_spelling_.find(std::string{spelling});
    if (found != ids_by_spelling_.end()) {
        return found->second;
    }

    if (spellings_.size() > static_cast<std::size_t>(std::numeric_limits<NameId::value_type>::max())) {
        throw std::overflow_error("name identifier space exhausted");
    }

    std::string owned{spelling};
    const auto local_id = static_cast<NameId::value_type>(spellings_.size());
    const auto id = NameId::from_parts(table_identity_, local_id);
    spellings_.push_back(owned);
    try {
        ids_by_spelling_.emplace(std::move(owned), id);
    } catch (...) {
        spellings_.pop_back();
        throw;
    }
    return id;
}

std::string_view NameTable::spelling(NameId id) const noexcept {
    if (!id.is_valid() || id.table_value() != table_identity_ ||
        static_cast<std::size_t>(id.local_value()) >= spellings_.size()) {
        return {};
    }
    return spellings_[id.local_value()];
}

std::size_t NameTable::size() const noexcept {
    return spellings_.size() - 1;
}

} // namespace cyrastra::names
