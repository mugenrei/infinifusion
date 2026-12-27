#include "host/save_data.hpp"
#include "formats/description.hpp"
#include <stdexcept>
#include <utility>

namespace infinifusion::host {
namespace {
const json::Value::Object& object(const json::Value& value, std::string_view what) {
    if (!value.object())
        throw std::runtime_error(std::string(what) + " must be an object");
    return *value.object();
}
std::string kilobytes(std::size_t bytes) {
    return std::to_string((bytes + 1023) / 1024) + " KB";
}
const core::Error only_named = core::make_error(core::ErrorCode::InvalidArgument,
                                                "a value in the save is no definition; infinifusion.save.get "
                                                "and infinifusion.save.set read and change it");
}

void SaveData::set(const std::string& mod, const json::Value& description) {
    const description::Fields fields(description, set_action, {"name", "value"});
    const auto name = fields.text("name");
    const auto* value = fields.find("value");
    std::scoped_lock lock(mutex_);
    if (!playing_)
        throw description::Refused("no game is running yet; infinifusion.save.loaded says when one is",
                                   core::ErrorCode::NotReady);
    auto& mine = values_[mod];
    auto before = mine.extract(name);
    std::size_t size{};
    if (value && !value->is_null()) {
        mine.emplace(name, json::stringify(*value));
        size = room_ ? write_text(false).size() : 0;
    }
    if (size > room_) {
        mine.erase(name);
        if (before)
            mine.insert(std::move(before));
    }
    if (mine.empty())
        values_.erase(mod);
    if (size > room_)
        throw description::Refused("a save has room for " + kilobytes(room_) +
                                       " of what mods keep, and with this it is " + kilobytes(size),
                                   core::ErrorCode::LimitExceeded);
}

void SaveData::defined(const formats::ids::Entry& name) {
    std::scoped_lock lock(mutex_);
    defined_.insert_or_assign({name.space, name.mod, name.name}, name.value);
}

SaveData::Text SaveData::text() const {
    std::scoped_lock lock(mutex_);
    Text out{write_text(true), {}};
    if (room_ && out.text.size() > room_)
        out = {write_text(false),
               "a save has room for " + kilobytes(room_) +
                   " of what mods keep, which the names behind the numbers of their entries "
                   "do not fit into; the values are in it"};
    return out;
}
std::string SaveData::write_text(bool with_names) const {

    auto names = with_names ? carried_ : Names{};
    std::set<std::pair<std::string_view, std::uint64_t>> taken;
    for (const auto& [key, number] : carried_)
        taken.emplace(std::get<0>(key), number);
    for (const auto& [key, number] : with_names ? defined_ : Names{})
        if (!taken.contains({std::get<0>(key), number}))
            names.try_emplace(key, number);
    if (names.empty() && values_.empty())
        return {};

    std::string out = "{\"schema_version\":1,\"values\":{";
    const auto member = [&](std::string_view key) {
        if (out.back() != '{')
            out += ',';
        out += json::quote(key) + ':';
    };
    for (const auto& [mod, values] : values_) {
        member(mod);
        out += '{';
        for (const auto& [name, value] : values) {
            member(name);
            out += value;
        }
        out += '}';
    }
    out += "},\"names\":{";
    std::string_view space, mod;
    for (const auto& [key, number] : names) {
        const auto& [of, by, name] = key;
        const bool other = space != of || space.empty();
        if (!space.empty() && (other || mod != by))
            out += other ? "}}" : "}";
        if (other) {
            member(space = of);
            out += '{';
        }
        if (other || mod != by) {
            member(mod = by);
            out += '{';
        }
        member(name);
        out += std::to_string(number);
    }
    return out + (names.empty() ? "}}" : "}}}}");
}

SaveData::Loaded SaveData::load(std::string_view text) {
    Values values;
    Names names;
    Loaded loaded;
    std::string failure;
    std::map<std::pair<std::string, std::uint64_t>, std::size_t> holders;
    if (!text.empty())
        try {
            const auto parsed = json::parse(text);
            if (!parsed.value)
                throw std::runtime_error(parsed.error->message);
            const auto* version = parsed.value->find("schema_version");
            if (!version || !version->number() || version->number()->text != "1")
                throw std::runtime_error("it is not of a kind this version of Infinifusion knows");
            if (const auto* list = parsed.value->find("values"))
                for (const auto& [mod, held] : object(*list, "values")) {
                    for (const auto& [name, value] : object(held, mod))
                        values[mod].insert_or_assign(name, json::stringify(value));
                    loaded.mods.insert(mod);
                }
            if (const auto* list = parsed.value->find("names"))
                for (const auto& [space, mods] : object(*list, "names"))
                    for (const auto& [mod, held] : object(mods, space))
                        for (const auto& [name, value] : object(held, mod)) {
                            std::uint64_t number{};
                            if (!value.number() || !description::decimal(value.number()->text, number))
                                throw std::runtime_error(space + " of " + name + " is no number");
                            if (!holders.try_emplace({space, number}, loaded.names.size()).second)
                                throw std::runtime_error(space + " " + std::to_string(number) +
                                                         " has two names");
                            names.insert_or_assign({space, mod, name}, number);
                            loaded.names.push_back({mod, space, name, number});
                            loaded.mods.insert(mod);
                        }
        } catch (const std::runtime_error& error) {
            failure = error.what();
            values.clear();
            names.clear();
        }
    {
        std::scoped_lock lock(mutex_);
        values_.swap(values);
        carried_.swap(names);
        playing_ = true;
        for (const auto& [key, number] : defined_) {
            const auto& [space, mod, name] = key;
            const formats::ids::Entry now{mod, space, name, number};
            if (const auto same = carried_.find(key); same != carried_.end()) {
                if (same->second != number)
                    loaded.moved.push_back({now, {mod, space, name, same->second}});
            } else if (const auto holder = holders.find({space, number}); holder != holders.end())
                loaded.moved.push_back({now, loaded.names[holder->second]});
        }
    }
    if (!failure.empty())
        throw std::runtime_error(failure);
    return loaded;
}

std::optional<core::Result<core::ReadResult>> SaveData::read_value(const core::ResourceLocator& locator,
                                                                   const core::PropertyPath& path,
                                                                   std::string_view mod) {
    if (locator.target.empty() || !locator.row.empty() || !locator.class_guard.empty() ||
        path.string() != "Value")
        return core::make_error(core::ErrorCode::InvalidArgument,
                                "a value in the save has a name and its Value");
    core::ReadResult result;
    result.region.canonical_path = "Value";
    std::scoped_lock lock(mutex_);
    const auto mine = values_.find(mod);
    const auto found = mine == values_.end() ? nullptr : [&]() -> const std::string* {
        const auto at = mine->second.find(locator.target);
        return at == mine->second.end() ? nullptr : &at->second;
    }();
    result.value = core::Value::json(found ? *found : "null");
    return result;
}
core::Result<core::Region> SaveData::bind(const core::ResourceLocator&, const core::PropertyPath&) {
    return only_named;
}
core::Error SaveData::validate(const core::Region&) {
    return only_named;
}
core::Result<std::vector<std::uint8_t>> SaveData::read(const core::Region&) {
    return only_named;
}
core::Error SaveData::write(const core::Region&, std::span<const std::uint8_t>) {
    return only_named;
}

}
