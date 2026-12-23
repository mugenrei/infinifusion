#pragma once
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::game {

inline std::vector<std::string> library_classes(std::string_view name) {
    constexpr std::string_view prefix = "smtvv.";
    if (!name.starts_with(prefix) || name.size() == prefix.size())
        return {};
    name.remove_prefix(prefix.size());
    std::vector<std::string> classes(1, "/Script/Project.BPL_");
    for (const char c : name)
        if (c != '_')
            classes[0] += c;
    if (const auto last = name.rfind('_'); last != std::string_view::npos) {
        classes.push_back(classes[0]);
        classes[1].insert(classes[1].size() - (name.size() - last - 1), 1, '_');
    }
    return classes;
}
}
