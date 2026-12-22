#include "cyrastra/names/name_table.hpp"

#include <limits>
#include <stdexcept>

namespace cyrastra::names {

NameId NameTable::intern(std::string_view spelling) {
    const auto found = ids_by_spelling_.find(std::string{spelling});
    if (found != ids_by_spelling_.end()) {
        return found->second;
    }

    if (spellings_.size() > static_cast<std::size_t>(std::numeric_limits<NameId::value_type>::max())) {
        throw std::overflow_error("name identifier space exhausted");
    }

    std::string owned{spelling};
    const auto id = NameId::from_raw(static_cast<NameId::value_type>(spellings_.size()));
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
    if (!id.is_valid() || static_cast<std::size_t>(id.value()) >= spellings_.size()) {
        return {};
    }
    return spellings_[id.value()];
}

std::size_t NameTable::size() const noexcept {
    return spellings_.size() - 1;
}

} // namespace cyrastra::names
