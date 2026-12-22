#pragma once

#include "cyrastra/names/name_id.hpp"

#include <cstddef>
#include <deque>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace cyrastra::names {

// Interns exact byte sequences. IDs are table-qualified; no Unicode normalization or case folding.
class NameTable final {
public:
    NameTable();

    [[nodiscard]] NameId intern(std::string_view spelling);
    [[nodiscard]] std::string_view spelling(NameId id) const noexcept;
    [[nodiscard]] std::size_t size() const noexcept;\n\n    NameTable(const NameTable&) = delete;\n    NameTable& operator=(const NameTable&) = delete;\n    NameTable(NameTable&&) = delete;\n    NameTable& operator=(NameTable&&) = delete;

private:
    std::unordered_map<std::string, NameId> ids_by_spelling_;
    std::deque<std::string> spellings_{1};
};

} // namespace cyrastra::names
