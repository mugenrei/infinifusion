#pragma once
#include "host/mod_client.hpp"
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::host {

class Mods {
public:

    using Others = std::function<std::optional<std::string>(std::string_view id)>;
    Mods(IF_Api api, std::filesystem::path directory, ModClient::Log log, Others others = {});
    ~Mods();
    Mods(const Mods&) = delete;
    Mods& operator=(const Mods&) = delete;

    bool start();

    void poll(bool reload, bool scan);

    ModClient* find(std::string_view folder);

private:
    struct Entry {
        std::unique_ptr<ModClient> client;
        std::string id;
        std::string seen;
        bool outdated{};
        bool enabled{true};
    };

    struct Waiting {
        json_mods::Mod files;
        std::string told;
    };
    std::vector<json_mods::Mod> read(std::string& fingerprint);
    void apply(std::vector<json_mods::Mod> next, bool reload);
    void start_waiting();
    void launch(const std::string& folder, json_mods::Mod files);
    void retire(Entry& entry, std::string_view reason);
    std::string unmet(const json_mods::Mod& files) const;
    bool running(const Entry& entry) const;
    void log(std::string_view source, uint32_t level, std::string_view message) const;

    IF_Api api_{};
    std::filesystem::path directory_;
    ModClient::Log log_;
    Others others_;
    std::map<std::string, Entry, std::less<>> mods_;
    std::vector<std::unique_ptr<ModClient>> stopping_;
    std::map<std::string, Waiting> waiting_;
    std::string active_, pending_, last_error_;
    bool have_active_{}, have_pending_{}, reload_{};
};

}
