#include "host/event_script.hpp"

#include "core/path_identity.hpp"
#include "core/table_patch.hpp"
#include "formats/message_number.hpp"
#include "formats/description.hpp"
#include "host/values.hpp"

#include <cmath>
#include <map>

namespace infinifusion::host::event_script {
namespace {
using namespace description;
using J = json::Value;

constexpr std::string_view row_struct = "/Game/Blueprints/Event/Script/EventScriptStruct";

J number(std::int64_t value) {
    return J(json::Number{std::to_string(value)});
}

void spell(const J& value, std::string& out) {
    if (const auto* object = value.object()) {
        std::map<std::string_view, const J*> fields;
        for (const auto& [name, item] : *object)
            fields.emplace(name, &item);
        out += '{';
        for (const auto& [name, item] : fields) {
            out += json::quote(name) + ':';
            spell(*item, out);
        }
        out += '}';
    } else if (const auto* array = value.array()) {
        out += '[';
        for (const auto& item : *array) {
            spell(item, out);
            out += ',';
        }
        out += ']';
    } else if (const auto* text = value.string())
        out += json::quote(*text);
    else if (const auto* n = value.number())
        out += n->text;
    else
        out += value.boolean() ? (*value.boolean() ? "true" : "false") : "null";
}
std::string prefix_of(std::string_view mod, const J& description) {
    std::string name(mod), text;
    for (auto& c : name)
        if (!core::TablePatchProvider::valid_row(std::string("x") + c) || c == ' ')
            c = '_';
    spell(description, text);
    std::uint32_t hash = 2166136261u;
    for (const char c : text)
        hash = (hash ^ static_cast<unsigned char>(c)) * 16777619u;
    char digits[8];
    const auto end = std::to_chars(digits, digits + sizeof(digits), hash, 16).ptr;
    return name + '_' + std::string(digits, end) + '_';
}

class Script {
public:
    Script(const J& description, std::string_view mod)
        : fields_(description, "smtvv.event_script", {"asset", "messages", "before", "after", "commands"}),
          prefix_(prefix_of(mod, description)) {
        table_ = asset("asset");
        if (fields_.find("messages"))
            messages_ = asset("messages");
        if (fields_.find("before") && fields_.find("after"))
            throw Refused("give before or after, not both");
        const auto* list = fields_.find("commands");
        if (!list || !list->array() || list->array()->empty())
            throw Refused("commands is required: a list of commands, such as { command = \"MESSAGE\", text = ... }");
        const auto& commands = *list->array();
        for (std::size_t i = 0; i < commands.size(); ++i) {
            const auto where = "command " + std::to_string(i + 1);
            within(where, [&] {
                const auto* type = commands[i].object() ? commands[i].find("command") : nullptr;
                if (!type)
                    throw Refused("command is required: its name, such as MESSAGE");
                Command command{upper(text_of(*type, "command")), '#' + std::to_string(i + 1), {}};
                if (const auto* label = commands[i].find("label")) {
                    command.name = text_of(*label, "label");
                    if (!core::TablePatchProvider::valid_row(command.name) || command.name.find('#') != std::string::npos)
                        throw Refused("label " + in_quotes(command.name) +
                                      " is not a name for a row: it is not None and has no . / \\ : \" ' [ ] or #");
                    if (!labels_.emplace(core::name_key(command.name), i).second)
                        throw Refused("label " + in_quotes(command.name) + " appears twice");
                }
                command.where = where + " (" + command.type + ")";
                commands_.push_back(std::move(command));
                return 0;
            });
        }
        for (at_ = 0; at_ < commands.size(); ++at_)
            within(commands_[at_].where, [&] {
                command(commands[at_]);
                return 0;
            });
        finish();
    }
    std::vector<Part> parts() && { return std::move(parts_); }

private:
    struct Command {
        std::string type, name, where;
    };

    static std::string upper(std::string text) {
        for (auto& c : text)
            if (c >= 'a' && c <= 'z')
                c = static_cast<char>(c - 32);
        return text;
    }
    std::string asset(std::string_view key) const { return asset(fields_, key); }
    static std::string asset(const Fields& fields, std::string_view key) {
        auto path = values::asset_path(fields.text(key));
        if (!core::TablePatchProvider::valid_asset(path))
            throw Refused(std::string(key) + " must be a path such as /Game/Folder/Name, not " +
                          in_quotes(fields.text(key)));
        return path;
    }
    std::string row_of(std::size_t command) const { return prefix_ + commands_[command].name; }

    void row(const std::string& name, std::string_view type, J::Object set) {
        set.emplace(set.begin(), "Type", J(std::string(type)));
        J::Object out{{"asset", J(table_)}, {"row_struct", J(std::string(row_struct))}, {"row", J(name)}};
        if (!last_.empty())
            out.emplace_back("after", J(last_));
        else
            for (const std::string side : {"before", "after"})
                if (fields_.find(side))
                    out.emplace_back(side, J(fields_.text(side)));
        out.emplace_back("set", J(std::move(set)));
        if (last_.empty())
            first_part_ = parts_.size();
        last_ = name;
        last_part_ = parts_.size();
        parts_.push_back({at_ < commands_.size() ? commands_[at_].where : std::string("the end"), true, J(std::move(out)), {}});
    }

    std::string target(const std::string& to) {
        if (const auto own = labels_.find(core::name_key(to)); own != labels_.end())
            return row_of(own->second);
        if (!core::TablePatchProvider::valid_row(to))
            throw Refused("to " + in_quotes(to) + " is neither a label of this script nor the name of a row");
        outside_.insert(to);
        return to;
    }
    void jump(const std::string& name, const std::string& to) {
        row(name, "GOTO_LABEL", {{"Text_1", J(to)}});
    }

    static J page(const J& text, const std::string& speaker) {
        const auto say = [&](const J& one) {
            if (!one.string())
                throw Refused("text is a string, or one for each language, such as { en = \"Hi\", ja = \"...\" }");
            return J(speaker + *one.string());
        };
        J::Object out{{"$type", J(std::string("text"))}};
        if (text.object()) {
            J::Object languages;
            for (const auto& [language, one] : *text.object())
                languages.emplace_back(language, say(one));
            out.emplace_back("value", J(std::move(languages)));
        } else
            out.emplace_back("value", say(text));
        return J(std::move(out));
    }

    J line(const std::string& name, const J& text, std::optional<std::int64_t> speaker,
           const std::string& voice = {}) {
        if (messages_.empty())
            throw Refused("text needs messages: the script message asset this script takes its lines from");
        const auto who = speaker ? "<chara " + std::to_string(*speaker) + ">\n" : std::string{};
        const auto heard =
            voice.substr(voice.rfind('.') + 1);
        const auto first = heard.empty() ? who : who + "<voice " + heard + ">\n";
        J::Array pages;
        if (text.array())
            for (const auto& one : *text.array())
                pages.push_back(page(one, pages.empty() ? first : who));
        else
            pages.push_back(page(text, first));
        if (pages.empty())
            throw Refused("text has no page");
        J::Object set;
        if (speaker) {
            J::Array data(pages.size(), J(J::Object{{"Name", J(std::to_string(*speaker))}}));
            if (!heard.empty())
                data[0] = J(
                    J::Object{{"Name", J(std::to_string(*speaker))}, {"Voice", J(heard)}, {"Cue", J(voice)}});
            set.emplace_back("MessagePageData", J(std::move(data)));
        }
        set.emplace_back("MessageTextPages", J(std::move(pages)));
        parts_.push_back({commands_[at_].where, false,
                          J(J::Object{{"asset", J(messages_)}, {"label", J(name)}, {"set", J(std::move(set))}}), {}});
        return number(formats::message_number(name));
    }
    static std::int64_t whole(const Fields& fields, std::string_view key, std::optional<std::int64_t> without = {}) {
        const auto* given = fields.find(key);
        if (!given && without)
            return *without;
        if (!given)
            throw Refused(std::string(key) + " is required");
        return integer(*given, key, 0, INT32_MAX);
    }

    static J hundredths(const Fields& fields) {
        const auto* given = fields.find("seconds");
        const auto* n = given ? given->number() : nullptr;
        double seconds{};
        if (given &&
            (!n ||
             std::from_chars(n->text.data(), n->text.data() + n->text.size(), seconds).ec != std::errc{} ||
             !(seconds >= 0 && seconds <= 1e6)))
            throw Refused("seconds must be a number from 0, such as 0.5");
        return number(std::llround(seconds * 100));
    }
    static J name_value(const std::string& name) {
        return J(J::Object{{"$type", J(std::string("name"))}, {"value", J(name)}});
    }

    void command(const J& given) {
        const auto& type = commands_[at_].type;
        const auto name = row_of(at_);
        const auto takes = [&](std::initializer_list<std::string_view> own) {
            std::vector<std::string_view> all{"command", "label"};
            all.insert(all.end(), own);
            return Fields(given, type, all);
        };

        const auto check = [&](const Fields& fields, J::Object set) {
            const auto to = target(fields.text("to"));
            row(name, type, std::move(set));
            jump(name + "#to", to);
        };
        ends_ = type == "END" || type == "GOTO_LABEL" || type == "GOTO_INDEX";
        if (type == "MESSAGE") {
            const auto fields = takes({"text", "message", "speaker", "voice", "actor"});
            const auto *text = fields.find("text"), *message = fields.find("message");
            if (!text == !message)
                throw Refused("give text for a new line, or message, the number or label of one that is there");
            if (message && fields.find("speaker"))
                throw Refused("speaker goes with text; the line of a message has its own");
            if (fields.find("voice") && !fields.find("speaker"))
                throw Refused("voice needs speaker: whose voice it is");
            J::Object set;
            if (fields.find("actor"))
                set.emplace_back("Text_1", name_value(fields.text("actor")));
            if (message && message->string()) {
                set.emplace_back("Text_2", name_value(fields.text("message")));
                row(name, "MESSAGE_LABEL", std::move(set));
                return;
            }
            const auto speaker = fields.find("speaker") ? std::optional(whole(fields, "speaker")) : std::nullopt;
            set.emplace_back("Value_1",
                             text ? line(name, *text, speaker,
                                         fields.find("voice") ? asset(fields, "voice") : std::string{})
                                  : number(whole(fields, "message")));
            row(name, type, std::move(set));
        } else if (type == "SELECT" || type == "SELECT_WAIT") {
            const auto fields = takes({"choices"});
            const auto* list = fields.find("choices");
            if (!list || !list->array() || list->array()->size() < 2 || list->array()->size() > 3)
                throw Refused("choices is a list of two or three, such as { text = \"Yes\", to = \"accept\" }");
            J::Object set;
            std::vector<std::string> to;
            for (const auto& choice : *list->array()) {
                const auto place = std::to_string(to.size() + 1);
                within("choice " + place, [&] {
                    const Fields one(choice, "a choice", {"text", "message", "to"});
                    const auto* text = one.find("text");
                    if (!text == !one.find("message"))
                        throw Refused("give text for a new line, or message, the number of one that is there");
                    if (text && text->array())
                        throw Refused("a choice has one text, not a list of pages");
                    set.emplace_back("Value_" + place, text ? line(name + '#' + place, *text, {}) : number(whole(one, "message")));
                    if (one.find("to"))
                        to.push_back(target(one.text("to")));
                    else {
                        leaves_ = at_ + 1 == commands_.size();
                        to.push_back(leaves_ ? prefix_ + "#end" : row_of(at_ + 1));
                    }
                    return 0;
                });
            }
            row(name, type, std::move(set));

            for (std::size_t i = 0; i < to.size(); ++i)
                jump(name + "#to" + std::to_string(i + 1), to[i]);
            ends_ = true;
        } else if (type == "GOTO_LABEL")
            jump(name, target(takes({"to"}).text("to")));
        else if (type == "FLAG_CHECK") {
            const auto fields = takes({"flag", "to"});
            check(fields, {{"Text_1", name_value(fields.text("flag"))}});
        } else if (type == "FLAG_SET") {
            const auto fields = takes({"flag", "value"});
            row(name, type,
                {{"Text_1", name_value(fields.text("flag"))}, {"Value_1", number(fields.flag("value").value_or(true))}});
        } else if (type == "TMP_FLAG_CHECK") {
            const auto fields = takes({"mark", "to"});
            check(fields, {{"Value_1", number(whole(fields, "mark"))}});
        } else if (type == "TMP_FLAG_SET") {
            const auto fields = takes({"mark", "value"});
            row(name, type,
                {{"Value_1", number(whole(fields, "mark"))}, {"Value_2", number(fields.flag("value").value_or(true))}});
        } else if (type == "ITEM_CHECK") {
            const auto fields = takes({"item", "count", "to"});
            check(fields, {{"Value_1", number(whole(fields, "item"))}, {"Value_2", number(whole(fields, "count", 1))}});
        } else if (type == "ITEM_ADD" || type == "ITEM_ADD2" || type == "ITEM_ERASE") {
            const auto fields = takes({"item", "count"});
            row(name, type,
                {{"Value_1", number(whole(fields, "item"))}, {"Value_2", number(whole(fields, "count", 1))}});
        } else if (type == "LV_CHECK") {
            const auto fields = takes({"level", "to"});
            check(fields, {{"Value_1", number(whole(fields, "level"))}});
        } else if (type == "SEL_MESSAGE") {
            const auto fields = takes({"text", "message", "speaker"});
            const auto* text = fields.find("text");
            if (!text == !fields.find("message"))
                throw Refused("give text for a new line, or message, the number of one that is there");
            if (!text && fields.find("speaker"))
                throw Refused("speaker goes with text; the line of a message has its own");
            const auto speaker =
                fields.find("speaker") ? std::optional(whole(fields, "speaker")) : std::nullopt;
            row(name, type,
                {{"Value_1", text ? line(name, *text, speaker) : number(whole(fields, "message"))}});
        } else if (type == "MISSION_ENTRY" || type == "MISSION_REPORT") {
            const auto fields = takes({"mission"});
            const auto* mission =
                fields.find("mission");
            row(name, type,
                {{"Value_1", mission && mission->string() ? J(J::Object{{"$id", J(fields.text("mission"))}})
                                                          : number(whole(fields, "mission"))}});
        } else if (type == "PLAY_BGM" || type == "STOP_BGM") {
            const bool plays = type == "PLAY_BGM";
            const auto fields = plays ? takes({"music", "seconds"}) : takes({"seconds"});
            J::Object set{{"Value_1", hundredths(fields)}};
            if (plays) {
                const auto music = fields.text("music");
                set.emplace_back("Sound", J(music.starts_with('/')
                                                ? asset(fields, "music")
                                                : "/Game/Sound/CueSheet/BGM/" + music + '.' + music));
            }
            row(name, type, std::move(set));
        } else if (type == "MOTION" || type == "ONESHOT_MOTION" || type == "STACK_MOTION") {
            const auto fields = type == "STACK_MOTION" ? takes({"motion", "actor", "seconds", "loop"})
                                                       : takes({"motion", "actor", "seconds"});
            J::Object set{{"Motion", J(asset(fields, "motion"))},
                          {"Text_1", name_value(fields.text("actor"))},
                          {"Value_1", hundredths(fields)}};
            if (fields.find("loop"))
                set.emplace_back("Value_2", number(*fields.flag("loop")));
            row(name, type, std::move(set));
        } else {
            (void)takes({"Value_1", "Value_2", "Value_3", "Text_1", "Text_2", "Motion", "Sound"});
            J::Object set;
            for (const auto& [field, value] : *given.object())
                if (field != "command" && field != "label")
                    set.emplace_back(field, value);
            row(name, type, std::move(set));
        }
    }

    void finish() {
        const bool placed = fields_.find("before") || fields_.find("after");
        if (leaves_)
            ends_ = false;

        if (!ends_ && (!placed || leaves_))
            row(prefix_ + "#end", placed ? "WAIT" : "END", {});
        const auto need = [&](std::size_t part, const std::string& what) {
            auto& needs = parts_[part].needs;
            needs += (needs.empty() ? "" : "\n") + what;
        };
        need(first_part_, "row:" + last_);
        for (const auto& name : outside_)
            need(first_part_, "row:" + name);
        if (!ends_ && placed)
            need(last_part_, "next");
    }

    const Fields fields_;
    const std::string prefix_;
    std::string table_, messages_, last_;
    std::vector<Command> commands_;
    std::map<std::string, std::size_t> labels_;
    std::set<std::string> outside_;
    std::vector<Part> parts_;
    std::size_t at_{}, first_part_{}, last_part_{};
    bool ends_{};
    bool leaves_{};
};
}

std::vector<Part> parts(const J& description, std::string_view mod) {
    return Script(description, mod).parts();
}

}
