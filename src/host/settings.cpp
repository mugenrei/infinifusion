#include "host/settings.hpp"
#include "core/suggest.hpp"
#include "formats/description.hpp"
#include "formats/ini.hpp"
#include <charconv>
#include <cmath>
#include <ranges>

namespace infinifusion::host {
namespace {
using description::in_quotes, description::Refused, description::within;
using J = json::Value;

std::optional<double> number(std::string_view text) {
    double out{};
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), out);
    return error == std::errc{} && end == text.data() + text.size() && std::isfinite(out) ? std::optional(out)
                                                                                          : std::nullopt;
}
std::optional<double> number(const J& value) {
    return value.number() ? number(value.number()->text) : std::nullopt;
}
std::string digits(double value) {
    char text[32];
    return {text, std::to_chars(text, text + sizeof(text), value).ptr};
}
bool counted(const J* value) {
    return !value || (value->number() && value->number()->text.find_first_of(".eE") == std::string::npos);
}

std::string plain(const J& value) {
    if (!value.string())
        return json::stringify(value);
    const auto& text = *value.string();
    return text.empty() || ini::trim(text) != text || ini::unquoted(text) != text ||
                   ini::lower(text) == "default"
               ? "\"" + text + "\""
               : text;
}
bool same(const J& a, const J& b) {
    if (const auto x = number(a), y = number(b); x || y)
        return x == y;
    return a.string()    ? b.string() && *a.string() == *b.string()
           : a.boolean() ? b.boolean() && *a.boolean() == *b.boolean()
                         : false;
}
bool one_line(std::string_view text) {
    return text.find_first_of("\r\n") == text.npos;
}
const Settings::Present::value_type& find(const Settings::Present& present, std::string_view name) {
    const auto found = present.find(name);
    if (found != present.end())
        return *found;
    std::vector<std::string> names;
    for (const auto& [known, ignored] : present)
        names.push_back(known);
    throw Refused("this mod has no setting " + in_quotes(name) + core::known_names(name, names),
                  core::ErrorCode::NotFound);
}
}

Settings::Setting Settings::Setting::read(const J& description) {
    const description::Fields fields(
        description, service, {"setting", "name", "description", "default", "min", "max", "step", "choices"});
    Setting out;
    out.name = fields.text("setting");
    if (!one_line(out.name) || out.name.find('=') != out.name.npos || ini::trim(out.name) != out.name ||
        std::string_view("[;#").find(out.name.front()) != std::string_view::npos)
        throw Refused(
            "setting " + in_quotes(out.name) +
            " cannot stand in the player's file: it is one line without =, does not begin with [, ; "
            "or #, and has no blank before or after it");
    out.shown = fields.optional_text("name");
    out.description = fields.optional_text("description");
    const auto* standard = fields.find("default");
    if (!standard || !(standard->boolean() || standard->string() || number(*standard)))
        throw Refused(
            "default is the mod's own value: true or false, a number or a text; it says what kind of "
            "setting this is");
    out.standard = *standard;
    for (auto [key, into] : {std::pair{"min", &out.min}, {"max", &out.max}, {"step", &out.step}})
        if (const auto* value = fields.find(key)) {
            if (!standard->number())
                throw Refused(std::string(key) + " is for a number, and default is none");
            if (!(*into = number(*value)))
                throw Refused(std::string(key) + " must be a number");
        }
    if (out.step && *out.step <= 0)
        throw Refused("step must be more than 0");
    out.whole = counted(standard) && counted(fields.find("min")) && counted(fields.find("max")) &&
                counted(fields.find("step"));
    if (const auto* choices = fields.find("choices")) {
        if (standard->boolean() || out.min || out.max || out.step)
            throw Refused(
                "choices is for a number or a text, and says all by itself: without min, max and step");
        if (!choices->array() || choices->array()->empty())
            throw Refused("choices must be a list of values");
        out.choices = *choices->array();
    }
    const auto fits = [&](const J& value, const std::string& field) {
        if (value.string() ? !out.standard.string() : !number(value) || !out.standard.number())
            throw Refused(field + " must be of the same kind as default");
        if (value.string() && !one_line(*value.string()))
            throw Refused(field + " must be one line");
    };
    for (std::size_t i = 0; i < out.choices.size(); ++i)
        fits(out.choices[i], "choices[" + std::to_string(i) + "]");
    if (out.standard.string())
        fits(out.standard, "default");
    if (!out.takes(out.standard))
        throw Refused("default " + plain(out.standard) + " is not possible itself: " + out.possible());
    return out;
}

std::string Settings::Setting::possible() const {
    std::string out;
    if (!choices.empty()) {
        for (const auto& choice : choices)
            out += (out.empty() ? "one of: " : " | ") + plain(choice);
        return out;
    }
    if (standard.boolean())
        return "true or false";
    if (standard.string())
        return "a text";
    out = whole ? "a whole number" : "a number";
    if (min)
        out += " from " + digits(*min);
    if (max)
        out += (min ? " to " : " up to ") + digits(*max);
    else if (min)
        out += " on";
    if (step && !(whole && *step == 1))
        out += ", in steps of " + digits(*step);
    return out;
}

bool Settings::Setting::takes(const J& value) const {
    if (!choices.empty())
        return std::ranges::any_of(choices, [&](const J& choice) { return same(choice, value); });
    if (!standard.number())
        return standard.string() ? value.string() != nullptr : value.boolean() != nullptr;
    const auto n = number(value);
    if (!n || (min && *n < *min) || (max && *n > *max) || (whole && *n != std::floor(*n)))
        return false;
    if (!step)
        return true;
    const auto steps = (*n - (min ? *min : *number(standard))) / *step;
    return std::abs(steps - std::round(steps)) < 1e-6;
}

std::optional<J> Settings::Setting::chosen(std::string_view written) const {
    const auto word = ini::lower(written);
    const auto text = ini::unquoted(written);
    std::optional<J> out;
    if (word.empty() || word == "default")
        return {};
    if (!choices.empty()) {
        const auto n = number(text);
        for (const auto& choice : choices)
            if (!out &&
                (choice.string() ? ini::lower(*choice.string()) == ini::lower(text) : n == number(choice)))
                out = choice;
        for (const auto& choice : choices)
            if (choice.string() && *choice.string() == text)
                out = choice;
        return out;
    }
    if (standard.boolean()) {
        const auto is = [&](std::initializer_list<std::string_view> words) {
            return std::ranges::find(words, ini::lower(text)) != words.end();
        };
        if (is({"true", "yes", "on", "1"}))
            out = J(true);
        else if (is({"false", "no", "off", "0"}))
            out = J(false);
    } else if (standard.number()) {
        if (const auto n = number(text)) {
            auto as = whole && std::abs(*n) < 1e15 ? std::to_string(static_cast<int64_t>(std::floor(*n)))
                                                   : digits(*n);
            if (!whole && as.find_first_of(".e") == as.npos)
                as += ".0";
            if (!whole || *n == std::floor(*n))
                out = J(json::Number{std::move(as)});
        }
    } else
        out = J(std::string(text));
    return out && takes(*out) ? out : std::nullopt;
}

std::string_view Settings::written(std::string_view mod, std::string_view setting) const {
    std::string_view out;
    for (const auto& section : written_)
        if (ini::lower(section.name) == ini::lower(mod))
            for (const auto& [key, value] : section.values)
                if (ini::lower(key) == ini::lower(setting))
                    out = value;
    return out;
}
J Settings::now(std::string_view mod, const Setting& setting) const {
    return setting.chosen(written(mod, setting.name)).value_or(setting.standard);
}

void Settings::start(IF_Owner owner, std::string id, std::string name) {
    std::scoped_lock lock(mutex_);
    auto& owned = owners_[owner];
    owned.id = std::move(id);
    owned.name = std::move(name);
}
void Settings::retire(IF_Owner owner) {
    std::scoped_lock lock(mutex_);
    owners_.erase(owner);
}

Settings::Present Settings::present(IF_Owner owner, std::string_view set,
                                    const std::vector<Setting>& own) const {
    std::scoped_lock lock(mutex_);
    Present out;
    const auto& owned = owners_.at(owner);
    const auto add = [&](const std::vector<Setting>& settings) {
        for (const auto& setting : settings) {
            for (const auto& [name, other] : out)
                if (ini::lower(name) == ini::lower(setting.name))
                    throw Refused("setting " + in_quotes(setting.name) +
                                  " is there twice; each needs its own name, and capitals do not count");
            out.try_emplace(setting.name, setting, now(owned.id, setting));
        }
    };
    for (const auto& [id, settings] : owned.sets)
        if (id != set)
            add(settings);
    add(own);
    return out;
}

void Settings::refresh(Owned& owned) {
    owned.values.clear();
    owned.known = true;
    auto& known = known_[ini::lower(owned.id)];
    known = {owned.id, owned.name, {}};
    for (const auto& [id, settings] : owned.sets)
        for (const auto& setting : settings) {
            owned.values.emplace(setting.name, json::stringify(now(owned.id, setting)));
            known.settings.push_back(setting);
        }
    dirty_ = true;
}
void Settings::define(IF_Owner owner, std::string_view set, std::vector<Setting> settings) {
    std::scoped_lock lock(mutex_);
    const auto found = owners_.find(owner);
    if (found == owners_.end())
        return;
    auto& owned = found->second;
    const auto mine =
        std::ranges::find(owned.sets, set, &std::pair<std::string, std::vector<Setting>>::first);
    if (mine == owned.sets.end() && settings.empty() && owned.known)
        return;
    if (mine == owned.sets.end())
        owned.sets.emplace_back(set, std::move(settings));
    else
        mine->second = std::move(settings);
    std::erase_if(owned.sets, [](const auto& item) { return item.second.empty(); });
    refresh(owned);
}

std::string Settings::value(IF_Owner owner, std::string_view name) const {
    std::scoped_lock lock(mutex_);
    std::vector<std::string> names;
    if (const auto found = owners_.find(owner); found != owners_.end()) {
        if (const auto value = found->second.values.find(name); value != found->second.values.end())
            return value->second;
        for (const auto& [known, ignored] : found->second.values)
            names.push_back(known);
    }
    throw Refused("this mod has no setting " + in_quotes(name) + core::known_names(name, names),
                  core::ErrorCode::NotFound);
}

std::vector<Settings::Changed> Settings::take(std::string_view text) {
    std::scoped_lock lock(mutex_);
    text_ = text;
    std::erase(text_, '\r');
    dirty_ = true;
    written_.clear();
    ini::read(text, [&](std::string_view section, std::string_view key, std::string_view value) {
        auto found = std::ranges::find(written_, ini::lower(section),
                                       [](const Section& one) { return ini::lower(one.name); });
        if (found == written_.end())
            found = written_.insert(written_.end(), {std::string(section), {}});
        const auto line = std::ranges::find(found->values, ini::lower(key),
                                            [](const auto& one) { return ini::lower(one.first); });
        if (line == found->values.end())
            found->values.emplace_back(key, value);
        else
            line->second = value;
    });
    std::vector<Changed> out;
    for (auto& [owner, owned] : owners_) {
        const auto before = std::exchange(owned.values, {});
        refresh(owned);
        Changed changed{owner, {}};
        for (const auto& [name, value] : owned.values)
            if (before.at(name) != value)
                changed.values.emplace(name, value);
        if (!changed.values.empty())
            out.push_back(std::move(changed));
    }
    return out;
}

Settings::File Settings::file() {
    std::scoped_lock lock(mutex_);
    File out;
    if (!std::exchange(dirty_, false))
        return out;
    const auto told = std::exchange(told_, {});
    const auto note = [&](const Known& mod, uint32_t level, std::string text) {
        auto line = mod.id + "\n" + text;
        if (!told.contains(line))
            out.notes.push_back({mod.id, level, std::move(text)});
        told_.insert(std::move(line));
    };
    std::string text = R"(; What you can choose in your mods: write a value after the = and save this file.
; default is the mod's own value.
; With HotReload in infinifusion.ini a running game takes a change too. What it has loaded already changes
; when it loads that again, at the latest at its next start.
; What you write stays when a mod is updated or gone for a while. Infinifusion writes the lines between.
)";
    const auto comment = [&](std::string_view lines) {
        while (!lines.empty()) {
            const auto end = std::min(lines.find('\n'), lines.size());
            text += "; " + std::string(ini::trim(lines.substr(0, end))) + "\n";
            lines.remove_prefix(std::min(end + 1, lines.size()));
        }
    };
    bool any = !written_.empty();
    for (const auto& [id, mod] : known_) {
        const auto section =
            std::ranges::find(written_, id, [](const Section& one) { return ini::lower(one.name); });
        if (mod.settings.empty() && section == written_.end())
            continue;
        any = true;
        text += "\n[" + mod.id + "]\n";
        if (mod.name != mod.id)
            comment(mod.name);
        std::string chosen;
        std::vector<std::string> names;
        for (const auto& setting : mod.settings) {
            names.push_back(setting.name);
            const std::string value(written(mod.id, setting.name));
            const auto taken = setting.chosen(value);
            auto possible = setting.possible();
            const auto own = plain(setting.standard);
            text += "\n";
            comment(setting.shown);
            comment(setting.description);
            if (taken)
                chosen += (chosen.empty() ? "" : ", ") + setting.name + " = " + plain(*taken);
            else if (!value.empty() && ini::lower(value) != "default") {
                comment("This is not possible, so the mod's own value counts:");
                note(mod, 2,
                     std::string(file_name) + ": " + setting.name + " = " + value +
                         " is not possible; it can be " + possible +
                         (setting.standard.number() && value.find(',') != value.npos
                              ? ", written with a point, such as 1.5"
                              : "") +
                         ". The mod's own value counts: " + own);
            }
            possible.front() = static_cast<char>(std::toupper(static_cast<unsigned char>(possible.front())));
            comment(possible + ". The mod's own value: " + own);
            text += setting.name + " = " + (value.empty() ? "default" : value) + "\n";
        }
        if (!chosen.empty())
            note(mod, 1, "the player chose " + chosen);
        std::string left;
        if (section != written_.end())
            for (const auto& [key, value] : section->values)
                if (std::ranges::none_of(
                        names, [&](const auto& name) { return ini::lower(name) == ini::lower(key); })) {
                    left += key + " = " + value + "\n";
                    note(mod, 2,
                         std::string(file_name) + ": this mod has no setting " + in_quotes(key) +
                             core::known_names(key, names));
                }
        if (!left.empty())
            text += "\n; This mod has no such setting now:\n" + left;
    }
    for (const auto& section : written_)
        if (!known_.contains(ini::lower(section.name))) {
            text += "\n[" + section.name + "]\n; This mod does not run now.\n";
            for (const auto& [key, value] : section.values)
                text += key + " = " + value + "\n";
        }
    if (any && text != text_)
        out.text = text_ = std::move(text);
    return out;
}

void asked(const J& description, std::set<std::string, std::less<>>& names) {
    const auto look = [&](const auto& self, const J& value) -> void {
        if (const auto* list = value.array())
            for (const auto& item : *list)
                self(self, item);
        if (const auto* object = value.object())
            for (const auto& [key, member] : *object)
                if (key == "$setting" && member.string())
                    names.insert(*member.string());
                else
                    self(self, member);
    };
    look(look, description);
    const auto* when = description.find("when");
    if (when && (!when->object() || when->object()->empty()))
        throw Refused(
            "when takes settings and the values they must have, such as {\"difficulty\": \"hard\"}");
    if (when)
        for (const auto& [name, ignored] : *when->object())
            names.insert(name);
}

bool counts(const J& when, const Settings::Present& present) {
    return within("when", [&] {
        bool all = true;
        for (const auto& [name, wanted] : *when.object()) {
            const auto& [setting, value] = find(present, name).second;
            const auto list = wanted.array() ? *wanted.array() : J::Array{wanted};
            if (list.empty())
                throw Refused(name + ": the list is empty");
            bool one{};
            for (const auto& item : list) {
                if (!setting.takes(item))
                    throw Refused(name + ": it is never " + json::stringify(item) + "; it can be " +
                                  setting.possible());
                one |= same(item, value);
            }
            all &= one;
        }
        return all;
    });
}

J filled(const J& description, const Settings::Present& present) {
    const auto fill = [&](const auto& self, const J& value) -> J {
        if (const auto* list = value.array()) {
            J::Array out;
            for (const auto& item : *list)
                out.push_back(self(self, item));
            return J(std::move(out));
        }
        if (!value.object())
            return value;
        if (const auto* name = value.find("$setting")) {
            if (value.object()->size() != 1 || !name->string())
                throw Refused("$setting stands alone, with the name of the setting: {\"$setting\": \"fov\"}");
            return find(present, *name->string()).second.second;
        }
        J::Object out;
        for (const auto& [key, member] : *value.object())
            out.emplace_back(key, within(key, [&] { return self(self, member); }));
        return J(std::move(out));
    };
    if (!description.object())
        return description;
    J::Object out;
    for (const auto& [key, member] : *description.object())
        if (key != "when")
            out.emplace_back(key, within(key, [&] { return fill(fill, member); }));
    return J(std::move(out));
}

}
