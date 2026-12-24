#pragma once
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace infinifusion::json_mods {
struct Definition {
    std::string service;
    std::string description;
    std::string source;
};
struct Mod {
    std::string folder;
    std::string id, name, version;
    int32_t priority{};
    bool enabled{true};
    std::optional<std::string> script;
    std::vector<Definition> definitions;

    std::string fingerprint;
    std::string error;
};

Mod read(const std::filesystem::path& folder, bool read_disabled = false);

std::vector<std::filesystem::path> folders(const std::filesystem::path& directory);
}
