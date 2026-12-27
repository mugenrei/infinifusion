#include "unreal/property_import.hpp"
#include <algorithm>
#include <charconv>
#include <map>
#include <set>
#include <stdexcept>

namespace infinifusion::unreal {
namespace {
[[noreturn]] void invalid(const std::string& reason) {
    throw std::invalid_argument(reason);
}
bool whitespace(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}
std::string_view trim(std::string_view text) {
    while (!text.empty() && whitespace(text.front()))
        text.remove_prefix(1);
    while (!text.empty() && whitespace(text.back()))
        text.remove_suffix(1);
    return text;
}
bool identifier(std::string_view text) {
    const auto alpha = [](char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
    };
    if (text.empty() || !alpha(text.front()))
        return false;
    for (char c : text)
        if (!alpha(c) && !(c >= '0' && c <= '9'))
            return false;
    return true;
}

bool plain_token(std::string_view text) {
    return !text.empty() && std::all_of(text.begin(), text.end(), [](char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
               std::string_view("_-+./:").find(c) != std::string_view::npos;
    });
}

void scan(std::string_view text) {
    std::size_t depth{};
    bool quoted = false;
    for (std::size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        if (!c)
            invalid("property import contains NUL");
        if (quoted) {
            if (c == '\n' || c == '\r')
                invalid("property import contains a raw quoted newline");
            if (c == '\\') {
                if (++i == text.size() || !text[i])
                    invalid("property import ends in a quoted escape");
                if (text[i] == '\n' || text[i] == '\r')
                    invalid("property import contains a raw quoted newline");
            } else if (c == '"')
                quoted = false;
        } else if (c == '"')
            quoted = true;
        else if (c == '(')
            ++depth;
        else if (c == ')') {
            if (!depth)
                invalid("property import has an unmatched closing parenthesis");
            --depth;
        }
    }
    if (quoted)
        invalid("property import has an unterminated quote");
    if (depth)
        invalid("property import has an unmatched opening parenthesis");
}

std::vector<std::string_view> split(std::string_view body, char delimiter) {
    std::vector<std::string_view> result;
    std::size_t start{}, depth{};
    bool quoted = false;
    for (std::size_t i = 0; i < body.size(); ++i) {
        char c = body[i];
        if (quoted) {
            if (c == '\\')
                ++i;
            else if (c == '"')
                quoted = false;
        } else if (c == '"')
            quoted = true;
        else if (c == '(')
            ++depth;
        else if (c == ')')
            --depth;
        else if (c == delimiter && !depth) {
            result.push_back(trim(body.substr(start, i - start)));
            start = i + 1;
        }
    }
    result.push_back(trim(body.substr(start)));
    return result;
}

std::string_view tuple(std::string_view text) {
    if (text.empty() || text.front() != '(')
        invalid("this takes a list or named fields, not " + std::string(text));

    std::size_t depth{};
    bool quoted = false;
    for (std::size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        if (quoted) {
            if (c == '\\')
                ++i;
            else if (c == '"')
                quoted = false;
        } else if (c == '"')
            quoted = true;
        else if (c == '(')
            ++depth;
        else if (c == ')' && !--depth && i != text.size() - 1)
            invalid("property import has trailing tuple tokens");
    }
    return trim(text.substr(1, text.size() - 2));
}

void quoted_literal(std::string_view text) {
    for (std::size_t i = 1; i < text.size(); ++i) {
        if (text[i] == '\\')
            ++i;
        else if (text[i] == '"') {
            if (i != text.size() - 1)
                invalid("property import has trailing quoted tokens");
            return;
        }
    }
    invalid("property import has an unterminated quote");
}

void literal(std::string_view text, bool native_struct) {
    if (text.empty())
        invalid("a value is missing");
    if (!native_struct && text.front() == '(')
        invalid("this takes one value, not a list or named fields: " + std::string(text.substr(0, 80)));
    if (text.front() == '"')
        return quoted_literal(text);

    const auto mark = text.find_first_of("'\"(),= \t");
    if (!native_struct && mark && mark < text.size() - 1 && text[mark] == '\'' && text.back() == '\'') {
        const auto path = text.substr(mark + 1, text.size() - mark - 2);
        if (path.starts_with('"'))
            return quoted_literal(path);
        if (path.empty() || path.find_first_of("'\"") != std::string_view::npos)
            invalid("property import has an invalid object reference");
        return;
    }
    const auto open = text.find('(');
    if (open != std::string_view::npos) {

        if (!identifier(trim(text.substr(0, open))))
            invalid("property import has an invalid literal call");
        (void)tuple(text.substr(open));
        return;
    }
    if (!native_struct)
        for (char c : text)
            if (whitespace(c) || c == ',' || c == '=' || c == '"')
                invalid("property import has multiple scalar tokens");
}

class Prepare {
public:
    explicit Prepare(const ImportCallbacks& callbacks) : callbacks_(callbacks) {}
    std::vector<std::string> run(std::uintptr_t property, std::string_view text, std::string_view current) {
        scan(text);
        scan(current);
        if (!callbacks_.describe)
            invalid("property import requires describe callback");
        auto result = property_values(property, trim(text), 1, trim(current));
        return result;
    }

private:

    const ImportSchema& schema(std::uintptr_t property) {
        const auto known = schemas_.find(property);
        return known != schemas_.end() ? known->second : schemas_.emplace(property, described(property)).first->second;
    }
    ImportSchema described(std::uintptr_t property) {
        if (!property)
            invalid("property import requires a valid property token");
        auto result = callbacks_.describe(property);
        if (!result.fixed_count)
            invalid("property import static count is zero");
        switch (result.kind) {
        case ImportKind::Scalar:
        case ImportKind::Struct:
            break;
        case ImportKind::Array:
        case ImportKind::Set:
            if (!result.inner)
                invalid("property import container has no element schema");
            break;
        case ImportKind::Map:
            if (!result.key || !result.value)
                invalid("property import map has no key/value schema");
            break;
        default:
            invalid("property import has an invalid schema kind");
        }
        return result;
    }
    static void append(std::string& target, std::string_view text) { target.append(text); }

    std::vector<std::string> property_values(std::uintptr_t property, std::string_view text,
                                             std::size_t depth, std::string_view current = {}) {
        const auto& type = schema(property);
        if (type.fixed_count == 1)
            return {element(property, type, text, depth, current)};
        auto entries = split(tuple(text), ',');
        if (entries.size() != type.fixed_count)
            invalid("property import static cardinality differs from reflection");
        std::vector<std::string> result;
        result.reserve(entries.size());
        for (auto entry : entries)
            result.push_back(element(property, type, entry, depth + 1));
        return result;
    }

    std::string nested(std::uintptr_t property, std::string_view text, std::size_t depth) {
        auto result = property_values(property, text, depth);
        if (result.size() == 1)
            return std::move(result.front());

        std::string joined{"("};
        for (std::size_t i = 0; i < result.size(); ++i) {
            if (i)
                append(joined, ",");
            append(joined, result[i]);
        }
        append(joined, ")");
        return joined;
    }

    std::string structure(std::uintptr_t property, const ImportSchema& own, std::string_view text,
                          std::size_t depth, std::string_view current) {
        if (text.empty())
            return "()";
        if (text.front() != '(') {
            if (!own.own_text)
                invalid("this takes named fields, not " + (text == "None" ? "null" : std::string(text)));
            literal(text, true);
            const bool quoted = text.starts_with('"');
            const auto inside = quoted ? text.substr(1, text.size() - 2) : text;

            if (!inside.empty() && !plain_token(inside))
                return quoted ? std::string(text) : '"' + std::string(text) + '"';
            return std::string(quoted && inside.empty() ? text : inside.substr(0, own.text_length));
        }
        auto body = tuple(text);
        if (body.empty())
            return "()";
        if (!callbacks_.member)
            invalid("property import struct requires member callback");
        std::set<std::pair<std::uintptr_t, std::size_t>> assigned;
        std::map<std::string_view, std::string_view> held;
        if (current.starts_with('('))
            for (const auto assignment : split(tuple(current), ','))
                if (const auto equal = assignment.find('='); equal != std::string_view::npos)
                    held.emplace(trim(assignment.substr(0, equal)), trim(assignment.substr(equal + 1)));
        std::string result{"("};
        bool first = true;
        for (auto assignment : split(body, ',')) {
            auto equal = assignment.find('=');
            if (equal == std::string_view::npos)
                invalid("property import struct requires named field assignments");
            auto name = trim(assignment.substr(0, equal));

            std::optional<std::size_t> index;
            if (const auto open = name.find('['); open != std::string_view::npos) {
                const auto* end = name.data() + name.size() - 1;
                if (*end != ']')
                    invalid("property import has an invalid element index");
                const auto parsed = std::from_chars(name.data() + open + 1, end, index.emplace());
                if (parsed.ec != std::errc{} || parsed.ptr != end)
                    invalid("property import has an invalid element index");
                name = trim(name.substr(0, open));
            }
            const auto known = members_.find({property, name});
            const auto& member = known != members_.end()
                                     ? known->second
                                     : members_.emplace(std::pair{property, name}, callbacks_.member(property, name)).first->second;
            if (!member.field)
                throw std::invalid_argument("struct field '" + std::string(name) + "' was not found");
            const auto& type = schema(member.field);
            if (index && (type.fixed_count == 1 || *index >= type.fixed_count))
                invalid("property import struct field has no such element");
            const auto start = index.value_or(0);
            for (auto i = start; i < (index ? start + 1 : type.fixed_count); ++i)
                if (!assigned.emplace(member.field, i).second)
                    invalid("property import struct field is duplicated");
            auto value = trim(assignment.substr(equal + 1));
            const auto now = held.find(trim(assignment.substr(0, equal)));

            if (type.kind == ImportKind::Scalar && type.unset && value == "None") {
                if (now != held.end() && now->second != *type.unset)
                    throw std::invalid_argument("the engine cannot empty '" + std::string(name) + "'");
                value = *type.unset;
            }
            if ((type.unset && value == *type.unset) || (now != held.end() && now->second == value))
                continue;
            const auto beside = now == held.end() ? std::string_view{} : now->second;
            const auto values = index ? std::vector{element(member.field, type, value, depth + 1, beside)}
                                      : property_values(member.field, value, depth + 1, beside);
            for (std::size_t i = 0; i < values.size(); ++i) {
                if (!first)
                    append(result, ",");
                first = false;
                append(result, member.name);
                if (type.fixed_count > 1) {
                    append(result, "(");
                    append(result, std::to_string(start + i));
                    append(result, ")");
                }
                append(result, "=");
                append(result, values[i]);
            }
        }
        append(result, ")");
        return result;
    }

    std::string sequence(const ImportSchema& type, std::string_view text, std::size_t depth) {
        if (type.kind == ImportKind::Array && text.empty())
            return {};
        if (text.empty())
            return "()";
        auto body = tuple(text);
        if (type.kind == ImportKind::Set && body.empty())
            return "()";
        std::string result{"("};
        auto entries = split(body, ',');
        for (std::size_t i = 0; i < entries.size(); ++i) {
            if (i)
                append(result, ",");
            append(result, nested(type.inner, entries[i], depth + 1));
        }
        append(result, ")");
        return result;
    }

    std::string map(const ImportSchema& type, std::string_view text, std::size_t depth) {
        if (text.empty())
            return "()";
        auto body = tuple(text);
        if (body.empty())
            return "()";
        std::string result{"("};
        bool first = true;
        for (auto pair : split(body, ',')) {
            auto entries = split(tuple(pair), ',');
            if (entries.size() != 2)
                invalid("property import map pair requires key and value");
            if (!first)
                append(result, ",");
            first = false;
            append(result, "(");
            append(result, nested(type.key, entries[0], depth + 1));
            append(result, ",");
            append(result, nested(type.value, entries[1], depth + 1));
            append(result, ")");
        }
        append(result, ")");
        return result;
    }

    std::string element(std::uintptr_t property, const ImportSchema& type, std::string_view text,
                        std::size_t depth, std::string_view current = {}) {
        switch (type.kind) {
        case ImportKind::Scalar:
            literal(text, false);
            if (callbacks_.scalar_validation)
                callbacks_.scalar_validation(property, text);
            return std::string(text);
        case ImportKind::Struct:
            return structure(property, type, text, depth, current);
        case ImportKind::Array:
        case ImportKind::Set:
            return sequence(type, text, depth);
        case ImportKind::Map:
            return map(type, text, depth);
        }
        invalid("property import has an invalid schema kind");
    }

    const ImportCallbacks& callbacks_;
    std::map<std::uintptr_t, ImportSchema> schemas_;
    std::map<std::pair<std::uintptr_t, std::string_view>, ImportMember> members_;
};
}

std::vector<std::string> prepare_property_import(std::uintptr_t property, std::string_view text,
                                                 const ImportCallbacks& callbacks, std::string_view current) {
    return Prepare(callbacks).run(property, text, current);
}

}
