#pragma once
#include "formats/json.hpp"
#include "infinifusion/api.h"
#include <cstdint>
#include <map>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace infinifusion::host {

class Settings {
public:
    static constexpr std::string_view service = "infinifusion.setting", file_name = "infinifusion-mods.ini";

    struct Setting {
        std::string name, shown, description;
        json::Value standard;
        bool whole{};
        std::optional<double> min, max, step;
        std::vector<json::Value> choices;

        static Setting read(const json::Value& description);
        std::string possible() const;
        bool takes(const json::Value&) const;

        std::optional<json::Value> chosen(std::string_view written) const;
    };

    using Present = std::map<std::string, std::pair<Setting, json::Value>, std::less<>>;

    void start(IF_Owner, std::string id, std::string name);
    void retire(IF_Owner);

    Present present(IF_Owner, std::string_view set, const std::vector<Setting>& own) const;

    void define(IF_Owner, std::string_view set, std::vector<Setting>);
    void remove(IF_Owner owner, std::string_view set) { define(owner, set, {}); }

    std::string value(IF_Owner, std::string_view name) const;

    struct Changed {
        IF_Owner owner{};
        std::map<std::string, std::string, std::less<>> values;
    };
    std::vector<Changed> take(std::string_view text);
    struct Note {
        std::string mod;
        uint32_t level{};
        std::string text;
    };
    struct File {
        std::optional<std::string> text;
        std::vector<Note> notes;
    };

    File file();

private:
    struct Known {
        std::string id, name;
        std::vector<Setting> settings;
    };
    struct Owned {
        std::string id, name;
        std::vector<std::pair<std::string, std::vector<Setting>>> sets;
        std::map<std::string, std::string, std::less<>> values;
        bool known{};
    };
    struct Section {
        std::string name;
        std::vector<std::pair<std::string, std::string>> values;
    };

    std::string_view written(std::string_view mod, std::string_view setting) const;
    json::Value now(std::string_view mod, const Setting&) const;
    void refresh(Owned&);

    mutable std::mutex mutex_;
    std::map<IF_Owner, Owned> owners_;
    std::map<std::string, Known> known_;
    std::vector<Section> written_;
    std::string text_;
    std::set<std::string> told_;
    bool dirty_{};
};

void asked(const json::Value& description, std::set<std::string, std::less<>>& names);

bool counts(const json::Value& when, const Settings::Present&);

json::Value filled(const json::Value& description, const Settings::Present&);

}
