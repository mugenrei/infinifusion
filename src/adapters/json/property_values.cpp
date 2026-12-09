#include "adapters/json/property_values.hpp"
#include "formats/text_languages.hpp"
#include <charconv>
#include <cmath>
#include <map>
#include <stdexcept>
#include <set>
namespace infinifusion::json_mods {
namespace {
using J = infinifusion::json::Value;

struct Languages {
    const std::string* pick{};
    bool missing{};
    std::set<std::string> seen;
};
const J& member(const J& value, const char* key) {
    const auto* result = value.find(key);
    if (!result)
        throw std::runtime_error(std::string("missing property value member: ") + key);
    return *result;
}
std::string string(const J& value) {
    if (!value.string())
        throw std::runtime_error("property value requires string");
    return *value.string();
}
void keys(const J& value, std::initializer_list<std::string_view> allowed) {
    std::set<std::string> seen;
    for (const auto& [key, ignored] : *value.object()) {
        if (!seen.insert(key).second)
            throw std::runtime_error("duplicate property value member: " + key);
        bool match = false;
        for (auto name : allowed)
            match |= key == name;
        if (!match)
            throw std::runtime_error("unknown property value member: " + key);
    }
}
std::optional<std::string> reference(const J& value) {
    if (value.is_null())
        return {};
    refuse_localized_path(string(value));
    return string(value);
}
std::string text_value(const J& input, Languages* languages) {
    if (input.string())
        return *input.string();
    if (!input.object())
        throw std::runtime_error("text value must be a string or a map of language to string");
    if (!languages)
        throw std::runtime_error("text with languages works in data_table rows and script_message "
                                 "definitions; give one string here");
    const std::string* chosen{};
    for (const auto& [culture, text] : *input.object()) {
        if (!text.string())
            throw std::runtime_error("text for language \"" + culture + "\" must be a string");
        if (culture != "default" && !formats::languages::culture_code(culture))
            throw std::runtime_error("\"" + culture + "\" is not a language name such as \"en\" or \"zh-Hans\"");
        if (culture != "default")
            languages->seen.insert(culture);
        if (culture == (languages->pick->empty() ? std::string("default") : *languages->pick))
            chosen = text.string();
    }
    if (input.object()->empty())
        throw std::runtime_error("text language map is empty");
    if (chosen)
        return *chosen;
    languages->missing = true;
    return {};
}
unreal::PropertyValue convert(const J& value, unsigned depth, Languages* languages) {
    using namespace unreal;
    if (const auto* boolean = value.boolean())
        return {{*boolean}};
    if (const auto* text = value.string()) {
        refuse_localized_path(*text);
        return {{PropertyString{*text}}};
    }
    if (const auto* number = value.number()) {
        const auto* begin = number->text.data();
        const auto* end = begin + number->text.size();
        if (number->text.find_first_of(".eE") != std::string::npos) {
            double n{};
            const auto r = std::from_chars(begin, end, n);
            if (r.ec != std::errc{} || r.ptr != end || !std::isfinite(n))
                throw std::runtime_error("invalid finite property number");
            return {{n}};
        }
        if (number->text.starts_with('-')) {
            std::int64_t n{};
            const auto r = std::from_chars(begin, end, n);
            if (r.ec != std::errc{} || r.ptr != end)
                throw std::runtime_error("property signed integer overflow");
            return {{n}};
        }
        std::uint64_t n{};
        const auto r = std::from_chars(begin, end, n);
        if (r.ec != std::errc{} || r.ptr != end)
            throw std::runtime_error("property unsigned integer overflow");
        return {{n}};
    }
    if (const auto* array = value.array()) {
        PropertyArray out;
        for (const auto& item : *array)
            out.elements.push_back(convert(item, depth + 1, languages));
        return {{std::move(out)}};
    }
    if (!value.object())
        throw std::runtime_error("null property needs a typed reference wrapper");
    const auto* tag = value.find("$type");
    if (!tag) {
        PropertyStruct out;
        for (const auto& [name, field] : *value.object())
            out.fields.emplace_back(name, convert(field, depth + 1, languages));
        return {{std::move(out)}};
    }
    const auto type = string(*tag);
    if (type == "localized_text") {
        keys(value, {"$type", "namespace", "key", "source"});
        return {{PropertyLocalizedText{string(member(value, "namespace")), string(member(value, "key")),
                                       string(member(value, "source"))}}};
    }
    keys(value, {"$type", "value"});
    const auto& input = member(value, "value");
    if (type == "name")
        return {{PropertyName{string(input)}}};
    if (type == "string")
        return {{PropertyString{string(input)}}};
    if (type == "enum")
        return {{PropertyEnum{string(input)}}};
    if (type == "text")
        return {{PropertyInvariantText{text_value(input, languages)}}};
    if (type == "object" || type == "class")
        return {{PropertyObjectReference{reference(input)}}};
    if (type == "soft_object" || type == "soft_class")
        return {{PropertySoftReference{reference(input)}}};
    if (type == "struct") {
        if (!input.object() || input.find("$type"))
            throw std::runtime_error("struct value requires field object");
        return convert(input, depth + 1, languages);
    }
    if (type == "array" || type == "set") {
        auto nested = convert(input, depth + 1, languages);
        auto* array = std::get_if<PropertyArray>(&nested.value);
        if (!array)
            throw std::runtime_error("array/set requires array value");
        if (type == "array")
            return nested;
        return {{PropertySet{std::move(array->elements)}}};
    }
    if (type == "map") {
        if (!input.array())
            throw std::runtime_error("map requires [key,value] pairs");
        PropertyMap out;
        for (const auto& pair : *input.array()) {
            if (!pair.array() || pair.array()->size() != 2)
                throw std::runtime_error("map entry requires [key,value]");
            out.entries.emplace_back(convert((*pair.array())[0], depth + 1, languages),
                                     convert((*pair.array())[1], depth + 1, languages));
        }
        return {{std::move(out)}};
    }
    throw std::runtime_error("unknown property value type: " + type);
}
}
void refuse_localized_path(std::string_view path) {
    std::string start(path.substr(0, 11));
    for (auto& c : start)
        if (c >= 'A' && c <= 'Z')
            c = static_cast<char>(c + 32);
    if (start == "/game/l10n/")
        throw std::runtime_error(std::string(path) +
                                 " is a localized copy; name the original asset; the game picks the language");
}
unreal::PropertyValue property_value(const J& value, unsigned depth) {
    return convert(value, depth, nullptr);
}
namespace {
std::string render(const J& value, Languages* languages) {
    auto result = unreal::to_property_text(convert(value, 0, languages));
    if (!result)
        throw std::runtime_error(result.error().message);
    return std::move(result.value());
}
}
std::string property_text(const J& value) {
    return render(value, nullptr);
}
std::string field_text(const J& value) {
    static const std::string fallback;
    Languages first{&fallback};
    auto text = render(value, &first);
    if (first.seen.empty())
        return text;
    std::map<std::string, std::string> variants;
    for (const auto& culture : first.seen) {
        Languages one{&culture};
        auto rendered = render(value, &one);
        if (!one.missing)
            variants.emplace(culture, std::move(rendered));
    }
    return formats::languages::envelope(variants, first.missing ? std::nullopt : std::optional(std::move(text)));
}
}
