#include "host/lua_client.hpp"
#include "infinifusion/sdk.hpp"
#include "platform/filesystem.hpp"
#include <fstream>
#include <iterator>

namespace infinifusion::host {
bool LuaClient::load(const std::filesystem::path& root, const std::string& folder) {
    if (attempted_) {
        load_error_ = "Lua client can only be loaded once";
        return false;
    }
    attempted_ = true;
    try {
        const std::filesystem::path basename(
            std::u8string_view(reinterpret_cast<const char8_t*>(folder.data()), folder.size()));
        if (basename.empty() || basename.has_parent_path() || basename.has_root_path() || basename == "." ||
            basename == ".." || folder.find_first_of("/\\") != std::string::npos) {
            load_error_ = "LuaMods entries must be folder basenames";
            return false;
        }
        const auto canonical_root = platform::canonical_path(root);
        const auto path = platform::canonical_path(canonical_root / basename / "main.lua");
        const auto relative = path.lexically_relative(canonical_root);
        if (relative.empty() || relative.is_absolute() || *relative.begin() == "..") {
            load_error_ = "Lua entry escapes configured LuaDirectory";
            return false;
        }
        std::ifstream file(path, std::ios::binary);
        if (!file) {
            load_error_ = "Cannot open Lua entry";
            return false;
        }
        std::string source{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
        if (file.bad()) {
            load_error_ = "Lua entry read failed";
            return false;
        }
        if (!mod_.load(source, "@" + folder + "/main.lua"))
            return false;
        const auto& metadata = mod_.metadata();
        IF_OwnerInfo owner{sizeof(IF_OwnerInfo), metadata.priority, sdk::text(metadata.id),
                           sdk::text(metadata.name.empty() ? metadata.id : metadata.name), sdk::text(folder)};
        return session_.start(
                   owner,
                   [this](const IF_Api& api, IF_Owner token) {
                       return mod_.initialize(api, token) ? IF_OK : static_cast<uint32_t>(IF_INTERNAL);
                   },
                   [this](const IF_Api&, IF_Owner) { return mod_.poll(); }) == IF_OK;
    } catch (const std::exception& e) {
        load_error_ = e.what();
        return false;
    }
}
std::string LuaClient::error() const {
    if (!load_error_.empty())
        return load_error_;
    if (!mod_.error().empty())
        return mod_.error();
    return session_.error();
}
}
