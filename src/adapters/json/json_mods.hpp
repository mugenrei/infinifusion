#pragma once
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::json_mods {
struct Definition {
    std::string service;
    std::string description;
    std::string source;
};
struct Script {
    std::string file, text;
    std::string name;
    bool operator==(const Script&) const = default;
};

struct Need {
    std::string id, version;
    bool operator==(const Need&) const = default;
};
struct Mod {
    std::string folder;
    std::string
        order;
    std::string id, name, version;
    int32_t priority{};
    bool enabled{true};
    std::vector<Need> needs;
    std::vector<Script> scripts;
    std::vector<Definition> definitions;

    std::string fingerprint;
    std::string error;
};

bool lower_version(std::string_view version, std::string_view than);

Mod read(const std::filesystem::path& folder, bool read_disabled = false);

std::vector<std::filesystem::path> folders(const std::filesystem::path& directory);
}
