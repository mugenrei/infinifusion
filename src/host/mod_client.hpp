#pragma once
#include "adapters/json/json_mods.hpp"
#include "adapters/lua/lua_mod.hpp"
#include "host/client_session.hpp"
#include "infinifusion/sdk.hpp"
#include <filesystem>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::host {

class ModClient {
public:

    using Log = std::function<void(std::string_view source, uint32_t level, std::string_view message)>;
    ModClient(IF_Api api, Log log);
    ~ModClient();
    ModClient(const ModClient&) = delete;
    ModClient& operator=(const ModClient&) = delete;

    bool start(json_mods::Mod files);

    static std::string script_error(const json_mods::Mod& files);

    bool redefine(json_mods::Mod files);

    bool outdated() { return !files_.scripts.empty() && lua_.outdated(); }

    void poll();
    void stop() { session_.stop(); }
    ClientSession& session() { return session_; }
    const json_mods::Mod& files() const { return files_; }
    std::string error() const;

private:
    struct Defined {
        IF_Request request{};
        std::vector<std::string> sources;
        sdk::DefinitionLog log;
    };
    bool begin();

    std::string define(std::vector<json_mods::Definition> definitions);
    void observe();
    void report(Defined&);
    void release(Defined&);
    std::string source() const { return files_.id.empty() ? files_.folder : files_.id; }
    void log(uint32_t level, std::string_view message) const;

    IF_Api api_{};
    Log log_;
    json_mods::Mod files_;
    adapters::LuaMod lua_;
    ClientSession session_;
    Defined active_, pending_;
    std::string error_;
    bool attempted_{};
};

}
