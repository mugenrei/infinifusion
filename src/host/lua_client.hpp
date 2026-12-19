#pragma once
#include "adapters/lua/lua_mod.hpp"
#include "host/client_session.hpp"
#include <filesystem>

namespace infinifusion::host {

class LuaClient {
public:
    explicit LuaClient(IF_Api api) : session_(api) {}
    bool load(const std::filesystem::path& root, const std::string& folder);
    void poll() { session_.poll(); }
    ClientSession& session() { return session_; }
    const adapters::LuaMetadata& metadata() const { return mod_.metadata(); }
    std::string error() const;

private:
    adapters::LuaMod mod_;
    ClientSession session_;
    std::string load_error_;
    bool attempted_{};
};

}
