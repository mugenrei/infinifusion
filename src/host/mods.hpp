#pragma once
#include "host/mod_client.hpp"
#include <filesystem>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace infinifusion::host {

class Mods {
public:
    Mods(IF_Api api, std::filesystem::path directory, ModClient::Log log);
    ~Mods();
    Mods(const Mods&) = delete;
    Mods& operator=(const Mods&) = delete;

    bool start();

    void poll(bool reload, bool scan);

    ModClient* find(std::string_view folder);

private:
    struct Entry {
        std::unique_ptr<ModClient> client;
        std::string seen;
    };
    struct Read {
        std::filesystem::path path;
        json_mods::Mod files;
    };
    std::vector<Read> read(std::string& fingerprint);
    void apply(std::vector<Read> next, bool reload);
    void launch(const std::string& folder, Read read);
    void retire(Entry& entry, std::string_view reason);
    bool running(const Entry& entry) const;
    void log(std::string_view source, uint32_t level, std::string_view message) const;

    IF_Api api_{};
    std::filesystem::path directory_;
    ModClient::Log log_;
    std::map<std::string, Entry, std::less<>> mods_;
    std::vector<std::unique_ptr<ModClient>> stopping_;
    std::map<std::string, Read> waiting_;
    std::string active_, pending_, last_error_;
    bool have_active_{}, have_pending_{}, reload_{};
};

}
