#pragma once

#include "cyrastra/names/name_id.hpp"

#include <cstddef>
#include <deque>
#include <string>
#include <string_view>
#include <unordered_map>

namespace cyrastra::names {

// Interns exact byte sequences. IDs are table-qualified; no Unicode normalization or case folding.
class NameTable final {
public:
    NameTable();

    [[nodiscard]] NameId intern(std::string_view spelling);
    [[nodiscard]] std::string_view spelling(NameId id) const noexcept;
    [[nodiscard]] std::size_t size() const noexcept;

    NameTable(const NameTable&) = delete;
    NameTable& operator=(const NameTable&) = delete;
    NameTable(NameTable&&) = delete;
    NameTable& operator=(NameTable&&) = delete;

private:
    static NameId::value_type allocate_table_identity();

    NameId::value_type table_identity_;
    std::unordered_map<std::string, NameId> ids_by_spelling_;
    std::deque<std::string> spellings_{1};
};

} // namespace cyrastra::names
