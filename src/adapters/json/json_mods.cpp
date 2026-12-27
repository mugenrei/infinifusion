#include "adapters/json/json_mods.hpp"
#include "formats/json.hpp"
#include "platform/filesystem.hpp"
#include <algorithm>
#include <charconv>
#include <fstream>
#include <limits>
#include <stdexcept>

namespace infinifusion::json_mods {
namespace {
namespace j = infinifusion::json;
std::string lower(std::string s) {
    for (auto& c : s)
        if (c >= 'A' && c <= 'Z')
            c += 32;
    return s;
}
using platform::path_text;
bool within(const std::filesystem::path& file, const std::filesystem::path& root) {
    const auto relative = platform::canonical_path(file).lexically_relative(platform::canonical_path(root));
    return !relative.empty() && !relative.is_absolute() && *relative.begin() != "..";
}

std::string read_text(const std::filesystem::path& p, std::string& fingerprint, std::string name = {}) {
    const auto size = std::filesystem::file_size(p);
    if (size > std::numeric_limits<std::size_t>::max() ||
        size > static_cast<std::uintmax_t>(std::numeric_limits<std::streamsize>::max()))
        throw std::length_error("the file is too large for this filesystem reader");
    std::ifstream stream(p, std::ios::binary);
    if (!stream)
        throw std::runtime_error("cannot open the file");
    std::string text(static_cast<std::size_t>(size), '\0');
    stream.read(text.data(), static_cast<std::streamsize>(text.size()));
    if (!stream || stream.peek() != std::char_traits<char>::eof())
        throw std::runtime_error("the file changed while it was read");
    if (name.empty())
        name = path_text(p.filename());
    fingerprint.append(std::to_string(name.size())).append(":").append(name);
    fingerprint.append(std::to_string(text.size())).append(":");
    fingerprint.append(std::to_string(std::hash<std::string>{}(text))).append(";");
    return text;
}
j::Value read_file(const std::filesystem::path& p, std::string& fingerprint) {
    auto parsed = j::parse(read_text(p, fingerprint));
    if (!parsed.value)
        throw std::runtime_error(parsed.error ? parsed.error->message + " at line " +
                                                    std::to_string(parsed.error->line)
                                              : "not JSON");
    return std::move(*parsed.value);
}
constexpr std::string_view needs_form = "{\"author.mod\": \"1.2\"}";

std::pair<std::vector<std::string_view>, std::size_t> numbers(std::string_view version) {
    std::vector<std::string_view> found;
    std::size_t length{};
    for (std::size_t at{}; at < version.size(); ++at) {
        const auto end = std::min(version.find_first_not_of("0123456789", at), version.size());
        if (end == at)
            break;
        const auto digits = version.substr(at, end - at);
        found.push_back(digits.substr(std::min(digits.find_first_not_of('0'), digits.size())));
        length = at = end;
        if (end == version.size() || version[end] != '.')
            break;
    }
    return {std::move(found), length};
}
void identity(const j::Value& manifest, Mod& mod) {
    if (!manifest.object())
        throw std::runtime_error("mod.json must be an object: {\"id\": \"author.mod\", \"name\": \"...\"}");
    for (const auto& [key, ignored] : *manifest.object())
        if (key != "id" && key != "name" && key != "version" && key != "priority" && key != "enabled" &&
            key != "needs")
            throw std::runtime_error("unknown field \"" + key +
                                     "\"; mod.json takes id, name, version, priority, enabled and needs, and "
                                     "every other .json file in the folder is read as definitions");
    const auto* id = manifest.find("id");
    if (!id || !id->string() || id->string()->empty() || id->string()->find('\0') != std::string::npos)
        throw std::runtime_error("id is required: the mod's unique name, such as \"author.mod\"");
    mod.id = lower(*id->string());
    if (const auto* name = manifest.find("name")) {
        if (!name->string() || name->string()->find('\0') != std::string::npos)
            throw std::runtime_error("name must be a string");
        mod.name = *name->string();
    }
    if (mod.name.empty())
        mod.name = mod.id;
    if (const auto* version = manifest.find("version")) {
        if (!version->string() || version->string()->find('\0') != std::string::npos)
            throw std::runtime_error("version must be a string, such as \"1.2.0\"");
        mod.version = *version->string();
    }
    if (const auto* priority = manifest.find("priority")) {
        const auto* n = priority->number();
        int32_t value{};
        const auto end = n ? n->text.data() + n->text.size() : nullptr;
        const auto read = n ? std::from_chars(n->text.data(), end, value) : std::from_chars_result{};
        if (!n || read.ec != std::errc{} || read.ptr != end)
            throw std::runtime_error("priority must be a whole number from " +
                                     std::to_string(std::numeric_limits<int32_t>::min()) + " to " +
                                     std::to_string(std::numeric_limits<int32_t>::max()));
        mod.priority = value;
    }
    if (const auto* enabled = manifest.find("enabled")) {
        if (!enabled->boolean())
            throw std::runtime_error("enabled must be true or false");
        mod.enabled = *enabled->boolean();
    }
    if (const auto* needs = manifest.find("needs")) {
        if (!needs->object() && !(needs->array() && needs->array()->empty()))
            throw std::runtime_error("needs is an object of mods and their lowest versions: " +
                                     std::string(needs_form));
        for (const auto& [name, version] : needs->object() ? *needs->object() : j::Value::Object{}) {
            const auto other = lower(name);
            if (other.empty() || other == mod.id)
                throw std::runtime_error("needs names other mods by their id: " + std::string(needs_form));
            if (std::ranges::find(mod.needs, other, &Need::id) != mod.needs.end())
                throw std::runtime_error("needs names " + other + " twice");
            if (!version.string() || version.string()->empty() ||
                numbers(*version.string()).second != version.string()->size())
                throw std::runtime_error("needs: " + other +
                                         ": the lowest version is a text of numbers with dots, such as "
                                         "\"1.2\"; \"0\" takes any");
            mod.needs.push_back({other, *version.string()});
        }
    }
}

j::Value also(const j::Value& description, const j::Value& when, const std::string& source) {
    if (!description.object())
        return description;
    auto fields = *description.object();
    const auto own = std::ranges::find(fields, "when", &std::pair<std::string, j::Value>::first);
    if (own == fields.end()) {
        fields.emplace_back("when", when);
        return j::Value(std::move(fields));
    }
    if (!own->second.object())
        return description;
    auto both = *own->second.object();
    for (const auto& condition : *when.object()) {
        if (own->second.find(condition.first))
            throw std::runtime_error(source + ": when has \"" + condition.first +
                                     "\", and so has the one of the whole file; one of them says it");
        both.push_back(condition);
    }
    own->second = j::Value(std::move(both));
    return j::Value(std::move(fields));
}
void definitions(const j::Value& file, const std::string& name, Mod& mod) {
    if (!file.object())
        throw std::runtime_error("a definition file is an object keyed by service: {\"unreal.data_table\": [ ... ]}");
    if (file.find("asset_type") || file.find("schema_version"))
        throw std::runtime_error("this is a patch file for Infinifusion 1.x; files are now keyed by service: "
                                 "{\"unreal.data_table\": [ ... ]}");
    const auto* when = file.find("when");
    if (when && !when->object())
        throw std::runtime_error("when is an object of settings and the values they must have: "
                                 "{\"difficulty\": \"hard\"}");
    for (const auto& [service, list] : *file.object()) {
        if (&list == when)
            continue;
        if (!list.array())
            throw std::runtime_error(service + " must be a list of definitions: [ { ... } ]");
        std::size_t index{};
        for (const auto& description : *list.array()) {
            auto source = service + "[" + std::to_string(index++) + "]";
            mod.definitions.push_back({service,
                                       j::stringify(when ? also(description, *when, source) : description),
                                       name + ": " + source});
        }
    }
}

void scripts(const std::filesystem::path& folder, const std::string& inside, std::vector<Script>& out) {
    for (const auto& entry : std::filesystem::directory_iterator(folder)) {
        const auto name = path_text(entry.path().filename());
        if (entry.is_directory()) {
            if (platform::canonical_path(entry.path()) ==
                platform::canonical_path(folder) / entry.path().filename())
                scripts(entry.path(), inside + name + "/", out);
        } else if (entry.is_regular_file() && lower(path_text(entry.path().extension())) == ".lua" &&
                   lower(inside + name) != "main.lua") {
            Script script{inside + name, {}, inside + name.substr(0, name.size() - 4)};
            std::ranges::replace(script.name, '/', '.');
            out.push_back(std::move(script));
        }
    }
}
}

bool lower_version(std::string_view version, std::string_view than) {
    const auto a = numbers(version).first, b = numbers(than).first;
    for (std::size_t i = 0; i < std::max(a.size(), b.size()); ++i) {
        const auto x = i < a.size() ? a[i] : std::string_view{}, y = i < b.size() ? b[i] : std::string_view{};
        if (x != y)
            return x.size() != y.size() ? x.size() < y.size() : x < y;
    }
    return false;
}

Mod read(const std::filesystem::path& folder, bool read_disabled) {
    Mod mod;
    mod.order = mod.folder = lower(path_text(folder.filename()));
    std::string file = "mod.json";
    try {
        std::error_code error;
        if (!std::filesystem::is_regular_file(folder / "mod.json", error))
            throw std::runtime_error("missing; a mod folder needs one naming the mod: {\"id\": \"author.mod\"}");
        if (!within(folder / "mod.json", folder))
            throw std::runtime_error("leads outside the mod folder");
        identity(read_file(folder / "mod.json", mod.fingerprint), mod);
        if (!mod.enabled && !read_disabled)
            return mod;
        if (std::filesystem::is_regular_file(folder / "main.lua", error)) {
            file = "main.lua";
            if (!within(folder / file, folder))
                throw std::runtime_error("leads outside the mod folder");
            mod.scripts.push_back({file, {}, "main"});
            scripts(folder, {}, mod.scripts);
            std::sort(mod.scripts.begin() + 1, mod.scripts.end(),
                      [](const auto& a, const auto& b) { return a.name < b.name; });
            for (auto& script : mod.scripts) {
                file = script.file;
                const auto path = folder / platform::path_from(file);
                if (!within(path, folder))
                    throw std::runtime_error("leads outside the mod folder");
                script.text = read_text(path, mod.fingerprint, file);
            }
        }

        std::vector<std::filesystem::path> files;
        for (const auto& entry : std::filesystem::directory_iterator(folder)) {
            const auto name = lower(path_text(entry.path().filename()));
            if (name != "mod.json" && lower(path_text(entry.path().extension())) == ".json" &&
                entry.is_regular_file())
                files.push_back(entry.path());
        }
        std::sort(files.begin(), files.end());
        for (const auto& path : files) {
            file = path_text(path.filename());
            if (!within(path, folder))
                throw std::runtime_error("leads outside the mod folder");
            definitions(read_file(path, mod.fingerprint), file, mod);
        }
    } catch (const std::exception& e) {
        mod.definitions.clear();
        mod.scripts.clear();
        mod.error = file + ": " + e.what();
    }
    return mod;
}

std::vector<std::filesystem::path> folders(const std::filesystem::path& directory) {
    std::filesystem::create_directories(directory);
    std::vector<std::filesystem::path> out;
    for (const auto& entry : std::filesystem::directory_iterator(directory))
        if (entry.is_directory() && (std::filesystem::is_regular_file(entry.path() / "mod.json") ||
                                     std::filesystem::is_regular_file(entry.path() / "main.lua")))
            out.push_back(entry.path());
    std::sort(out.begin(), out.end());
    return out;
}
}
