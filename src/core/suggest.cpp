#include "core/suggest.hpp"

#include <algorithm>
#include <numeric>
#include <utility>

namespace infinifusion::core {
namespace {
std::string plain(std::string_view name) {
    if (name.starts_with("m_") && name.size() > 2)
        name.remove_prefix(2);
    std::string out(name);
    for (auto& c : out)
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
    return out;
}

std::size_t letters_off(std::string_view a, std::string_view b) {
    std::vector<std::size_t> row(b.size() + 1);
    std::iota(row.begin(), row.end(), std::size_t{});
    for (std::size_t i = 0; i < a.size(); ++i) {
        auto before = std::exchange(row[0], i + 1);
        for (std::size_t j = 0; j < b.size(); ++j)
            before = std::exchange(row[j + 1],
                                   std::min({row[j + 1] + 1, row[j] + 1, before + (a[i] != b[j])}));
    }
    return row.back();
}
std::string joined(const std::vector<std::string>& names) {
    std::string out;
    for (std::size_t i = 0; i < names.size(); ++i)
        out += (i == 0 ? "" : i + 1 == names.size() ? " or " : ", ") + names[i];
    return out;
}
}

std::string known_names(std::string_view wrong, const std::vector<std::string>& names) {
    if (const auto all = joined(names); !all.empty() && all.size() <= 200)
        return " (" + all + ")";
    const auto given = plain(wrong);
    std::vector<std::pair<std::size_t, std::string>> near;
    for (const auto& name : names) {
        const auto known = plain(name);
        const auto shorter = std::min(given.size(), known.size()), longer = std::max(given.size(), known.size());
        const bool part = shorter > 2 && (known.find(given) != known.npos || given.find(known) != given.npos);

        if (part)
            near.emplace_back(1 + (longer - shorter) / 2, name);
        else if (const auto off = letters_off(given, known); off < longer && off <= 1 + shorter / 4)
            near.emplace_back(2 * off, name);
    }
    std::sort(near.begin(), near.end());
    near.erase(std::unique(near.begin(), near.end()), near.end());
    std::vector<std::string> best;
    for (std::size_t i = 0; i < near.size() && i < 3; ++i)
        best.push_back(std::move(near[i].second));
    return best.empty() ? "" : " (did you mean " + joined(best) + "?)";
}

std::string no_enum_value(std::string_view wrong, std::string_view enumeration,
                          const std::vector<EnumEntry>& entries) {
    std::vector<std::string> names;
    for (const auto& entry : entries) {
        const auto scope = entry.name.rfind("::");
        auto name = !entry.authored.empty()   ? entry.authored
                    : scope == entry.name.npos ? entry.name
                                               : entry.name.substr(scope + 2);
        if (!name.ends_with("_MAX"))
            names.push_back(std::move(name));
    }
    return "\"" + std::string(wrong) + "\" is not a value of " + std::string(enumeration) +
           known_names(wrong, names);
}
}
