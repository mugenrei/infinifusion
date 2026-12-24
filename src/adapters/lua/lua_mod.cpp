#include "lua_mod.hpp"
#include "formats/json.hpp"
#include "infinifusion/sdk.hpp"
extern "C" {
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
}
#include <algorithm>
#include <atomic>
#include <charconv>
#include <chrono>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <new>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace infinifusion::adapters {
namespace {
constexpr const char* definition_type = "infinifusion definition";
constexpr const char* callback_type = "infinifusion callback";
constexpr const char* name_type = "infinifusion name";
constexpr const char* function_type = "infinifusion function";
constexpr const char* call_type = "infinifusion call";

constexpr char null_value{};

IF_String text_at(lua_State* state, int index) {
    size_t length{};
    const char* data = lua_tolstring(state, index, &length);
    return {data, static_cast<uint32_t>(length)};
}

void push_json(lua_State* state, const json::Value& value) {
    luaL_checkstack(state, 4, "the value nests too deep");
    if (const auto* flag = value.boolean())
        lua_pushboolean(state, *flag);
    else if (const auto* text = value.string())
        lua_pushlstring(state, text->data(), text->size());
    else if (const auto* number = value.number()) {
        const auto& digits = number->text;
        lua_Integer whole{};
        const char* end = digits.data() + digits.size();
        if (digits.find_first_of(".eE") != digits.npos)
            lua_pushnumber(state, std::strtod(digits.c_str(), nullptr));
        else if (const auto read = std::from_chars(digits.data(), end, whole);
                 read.ec == std::errc{} && read.ptr == end)
            lua_pushinteger(state, whole);
        else
            lua_pushlstring(state, digits.data(), digits.size());
    } else if (const auto* items = value.array()) {
        lua_createtable(state, static_cast<int>(std::min<size_t>(items->size(), INT_MAX)), 0);
        lua_Integer index{};
        for (const auto& item : *items) {
            if (item.is_null())
                lua_pushlightuserdata(state, const_cast<char*>(&null_value));
            else
                push_json(state, item);
            lua_rawseti(state, -2, ++index);
        }
    } else if (const auto* fields = value.object()) {
        lua_createtable(state, 0, static_cast<int>(std::min<size_t>(fields->size(), INT_MAX)));
        for (const auto& [name, field] : *fields) {
            lua_pushlstring(state, name.data(), name.size());
            push_json(state, field);
            lua_rawset(state, -3);
        }
    } else
        lua_pushnil(state);
}

bool write_json(lua_State* state, int index, std::string& out, std::string& where, unsigned depth,
                std::string& error) {
    const auto at = [&] { return where.empty() ? std::string("the description") : where; };
    switch (lua_type(state, index)) {
    case LUA_TNIL:
        out += "null";
        return true;
    case LUA_TBOOLEAN:
        out += lua_toboolean(state, index) ? "true" : "false";
        return true;
    case LUA_TNUMBER: {
        char text[40];
        if (lua_isinteger(state, index)) {
            out.append(text, std::to_chars(text, text + sizeof(text), lua_tointeger(state, index)).ptr);
            return true;
        }
        const double number = lua_tonumber(state, index);
        if (!std::isfinite(number)) {
            error = at() + (std::isnan(number) ? " is not a number" : " is infinite");
            return false;
        }
        const std::string_view written(text, std::to_chars(text, text + sizeof(text), number).ptr - text);
        out += written;
        if (written.find_first_of(".e") == written.npos)
            out += ".0";
        return true;
    }
    case LUA_TSTRING: {
        size_t length{};
        const char* text = lua_tolstring(state, index, &length);
        out += json::quote({text, length});
        return true;
    }
    case LUA_TTABLE:
        break;
    case LUA_TLIGHTUSERDATA:
        if (lua_touserdata(state, index) == &null_value) {
            out += "null";
            return true;
        }
        [[fallthrough]];
    default:
        error = at() + ": a value is a number, a boolean, a string, a table or infinifusion.null, not a " +
                lua_typename(state, lua_type(state, index));
        return false;
    }
    if (depth >= json::max_depth) {
        error = at() + ": tables nest deeper than " + std::to_string(json::max_depth) +
                " levels; does a table contain itself?";
        return false;
    }
    if (!lua_checkstack(state, 3)) {
        error = "not enough memory";
        return false;
    }
    index = lua_absindex(state, index);
    size_t count{}, names{};
    lua_Integer highest{};
    bool other{};
    lua_pushnil(state);
    while (lua_next(state, index)) {
        ++count;
        if (lua_type(state, -2) == LUA_TSTRING)
            ++names;
        else if (lua_isinteger(state, -2) && lua_tointeger(state, -2) > 0)
            highest = std::max(highest, lua_tointeger(state, -2));
        else
            other = true;
        lua_pop(state, 1);
    }
    if (other || (names && names != count)) {
        error = at() + ": a table is a list (keys 1, 2, 3, ...) or fields by name, not both or other keys";
        return false;
    }
    if (!names) {
        if (static_cast<size_t>(highest) != count) {
            error = at() + ": a list has no gaps; it has " + std::to_string(count) + " entries up to [" +
                    std::to_string(highest) + "]";
            return false;
        }
        out += '[';
        for (lua_Integer i = 1; i <= highest; ++i) {
            if (i > 1)
                out += ',';
            lua_rawgeti(state, index, i);
            const auto size = where.size();
            where += "[" + std::to_string(i) + "]";
            const bool written = write_json(state, -1, out, where, depth + 1, error);
            where.resize(size);
            lua_pop(state, 1);
            if (!written)
                return false;
        }
        out += ']';
        return true;
    }

    std::vector<std::pair<std::string_view, std::string>> fields;
    fields.reserve(count);
    lua_pushnil(state);
    while (lua_next(state, index)) {
        size_t length{};
        const char* name = lua_tolstring(state, -2, &length);
        const auto size = where.size();
        if (!where.empty())
            where += '.';
        where.append(name, length);
        std::string value;
        const bool written = write_json(state, -1, value, where, depth + 1, error);
        where.resize(size);
        lua_pop(state, written ? 1 : 2);
        if (!written)
            return false;
        fields.emplace_back(std::string_view(name, length), std::move(value));
    }
    std::sort(fields.begin(), fields.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    out += '{';
    for (size_t i = 0; i < fields.size(); ++i) {
        if (i)
            out += ',';
        out += json::quote(fields[i].first);
        out += ':';
        out += fields[i].second;
    }
    out += '}';
    return true;
}

json::Value changes(const json::Value& before, const json::Value& after) {
    const auto* old = before.object();
    const auto* now = after.object();
    if (!old || (!now && (!after.array() || !after.array()->empty())))
        return after;
    json::Value::Object out;
    for (const auto& [name, field] : *old) {
        const auto* kept = after.find(name);
        if (!kept)
            out.emplace_back(name, json::Value());
        else if (json::stringify(field) != json::stringify(*kept))
            out.emplace_back(name, changes(field, *kept));
    }
    if (now)
        for (const auto& [name, field] : *now)
            if (!before.find(name))
                out.emplace_back(name, field);
    return json::Value(std::move(out));
}
}

struct LuaMod::Impl {
    lua_State* vm{};
    std::string error;
    IF_Api api{};
    IF_Owner owner{};
    int main_ref{LUA_NOREF};
    bool loaded{}, attempted{}, initialized{}, failed{};
    std::atomic<bool> declared{};

    const char* source{};
    size_t source_size{};
    const char* chunk{};

    std::recursive_mutex mutex;
    IF_Context context{};
    struct Callback {
        int function{LUA_NOREF};
        std::string said;
        std::chrono::steady_clock::time_point next{};
    };
    std::map<IF_Callback, Callback> callbacks;

    struct Registration {
        Impl* mod;
        IF_Callback handle;
    };

    struct Call {
        Impl* mod;
        IF_Context handle;
    };

    enum class Members : unsigned char {
        listed,
        services,
        functions,
    };
    struct Name {
        Impl* mod;
        Members members;
    };

    struct Function {
        Impl* mod;
    };

    struct Definition {
        Impl* mod;
        uint64_t number;
    };
    std::optional<sdk::Definitions> definitions;
    std::string json, call_error;
    sdk::ReadValue reply;
    std::optional<json::Value> parsed;
    Impl() { call_error.reserve(256); }

    ~Impl() {

        for (const auto& [handle, callback] : callbacks)
            if (api.callback_unregister)
                (void)api.callback_unregister(owner, handle);
        if (vm)
            lua_close(vm);
    }
    static IF_String span(std::string_view text) { return {text.data(), static_cast<uint32_t>(text.size())}; }

    template <class Work> bool attempt(Work&& work) {
        call_error.clear();
        try {
            try {
                work();
            } catch (const sdk::Error& error) {
                call_error = error.what();
            }
        } catch (const std::bad_alloc&) {
            call_error = "not enough memory";
        } catch (...) {
            call_error = "the host failed with an exception";
        }
        return call_error.empty();
    }

    bool define(lua_State* state, int description, std::string_view service, uint64_t& number,
                std::string_view where) {
        std::string at;
        return attempt([&] {
            json.clear();
            if (!write_json(state, description, json, at, 0, call_error))
                return;
            if (number)
                definitions->replace(number, json, where);
            else
                number = definitions->define(service, json, where);
        });
    }

    bool to_json(lua_State* state, int first, int last, bool list, std::string_view what) {
        try {
            call_error.clear();
            json = list ? "[" : "";
            for (int index = first; index <= last; ++index) {
                if (index > first)
                    json += ',';
                std::string at(what);
                if (list)
                    at += " " + std::to_string(index - first + 1);
                if (!write_json(state, index, json, at, 0, call_error))
                    return false;
            }
            if (list)
                json += ']';
            if (json.size() > UINT32_MAX)
                call_error = "the value is larger than 4 GiB";
        } catch (...) {
            call_error = "not enough memory";
        }
        return call_error.empty();
    }
    void parse_reply() {
        if (reply.metadata.kind != IF_JSON)
            return;
        parsed = std::move(json::parse(sdk::text_payload(reply)).value);
        if (!parsed)
            call_error = "the host's answer is not JSON";
    }

    template <class Make> bool ask(Make&& make) {
        return attempt([&] {
            reply = sdk::ask(&api, owner, [&](IF_Request* request) {
                const auto code = make(request);
                call_error.clear();
                return code;
            });
            parse_reply();
        });
    }

    bool get(IF_Context handle, std::string_view name) {
        return attempt([&] {
            const auto code = sdk::context_get(&api, handle, name, reply);
            if (code == IF_INVALID_HANDLE)
                call_error = "the call is over; its values are there only inside its callback";
            else if (code != IF_OK)
                throw sdk::refused(&api, code);
            else
                parse_reply();
        });
    }
    bool set(IF_Context handle, std::string_view name, const IF_Value& value) {
        return attempt([&] {
            const auto code = api.context_set(handle, span(name), &value);
            if (code == IF_INVALID_HANDLE)
                call_error = "the call is over; its values can be changed only inside its callback";
            else if (code != IF_OK)
                throw sdk::refused(&api, code);
        });
    }

    bool changed(lua_State* state, int index, std::string_view before) {
        if (!to_json(state, index, index, false, "the value"))
            return false;
        try {
            if (json == before)
                json.clear();
            else
                json = json::stringify(changes(*json::parse(before).value, *json::parse(json).value));
        } catch (...) {
            call_error = "not enough memory";
        }
        return call_error.empty();
    }

    IF_Callback watch(std::string_view point, std::string_view target, int reference) {
        IF_Callback handle{};
        const bool registered = attempt([&] {
            const IF_CallbackSpec spec{sizeof(spec), 0, span(point), span(target), run_callback, this};
            if (const auto code = api.callback_register(owner, &spec, &handle); code != IF_OK)
                throw sdk::refused(&api, code);

            callbacks[handle].function = reference;
        });
        if (registered)
            return handle;
        if (handle)
            (void)api.callback_unregister(owner, handle);
        return 0;
    }
    bool supported(std::string_view name) {
        bool answer{};
        return attempt([&] { answer = sdk::supports(&api, name); }) && answer;
    }
    bool write_log(std::string_view line) {
        try {
            api.log(owner, 1, span(line));
            return true;
        } catch (...) {
            return false;
        }
    }

    bool ask_state(uint64_t number) {
        return attempt([&] { parsed = std::move(json::parse(definitions->state(number).json()).value); });
    }
    bool remove(uint64_t number) {
        return attempt([&] { definitions->remove(number); });
    }

    bool report() {
        try {
            definitions->report();
            return true;
        } catch (const sdk::Error& refusal) {
            return fail(refusal.what());
        }
    }
    bool fail(const char* message) {
        failed = true;
        error = message;
        return false;
    }
    bool invoke(lua_CFunction function) {
        lua_settop(vm, 0);
        lua_pushcfunction(vm, function);
        lua_pushlightuserdata(vm, this);
        const int status = lua_pcall(vm, 1, 0, 0);
        if (status != LUA_OK) {
            fail(lua_type(vm, -1) == LUA_TSTRING ? lua_tostring(vm, -1)
                                                 : "main.lua raised an error that is no text");
            lua_settop(vm, 0);
            return false;
        }
        return true;
    }

    static Impl* upvalue(lua_State* state) {
        return static_cast<Impl*>(lua_touserdata(state, lua_upvalueindex(1)));
    }

    static void push_name(lua_State* state, Impl* mod, Members members, const char* name) {
        auto* made = static_cast<Name*>(lua_newuserdatauv(state, sizeof(Name), 2));
        *made = {mod, members};
        luaL_setmetatable(state, name_type);
        lua_pushstring(state, name);
        lua_setiuservalue(state, -2, 1);
        lua_newtable(state);
        lua_setiuservalue(state, -2, 2);
    }

    static void add_member(lua_State* state, Impl* mod, const char* member, lua_CFunction function) {
        lua_getiuservalue(state, -1, 2);
        lua_pushlightuserdata(state, mod);
        lua_getiuservalue(state, -3, 1);
        lua_pushcclosure(state, function, 2);
        lua_setfield(state, -2, member);
        lua_pop(state, 1);
    }

    static int no_member(lua_State* state, const char* full, const char* member, int members) {
        lua_pushfstring(state, "%s has no %s; it has", full, member);
        const char* between = " ";
        for (lua_pushnil(state); lua_next(state, members); between = ", ") {
            lua_pop(state, 1);
            lua_pushfstring(state, "%s%s%s", lua_tostring(state, -2), between, lua_tostring(state, -1));
            lua_replace(state, -3);
        }
        return luaL_error(state, "%s", lua_tostring(state, -1));
    }
    static int name_index(lua_State* state) {
        auto* name = static_cast<Name*>(luaL_checkudata(state, 1, name_type));
        const char* member = luaL_checkstring(state, 2);
        lua_getiuservalue(state, 1, 1);
        const char* full = lua_tostring(state, -1);
        lua_getiuservalue(state, 1, 2);
        const int members = lua_gettop(state);
        if (lua_getfield(state, members, member) != LUA_TNIL)
            return 1;
        const bool path = full[0] == '/';
        switch (name->members) {
        case Members::listed:
            return no_member(state, full, member, members);
        case Members::services:
            push_name(state, name->mod, Members::functions, lua_pushfstring(state, "%s.%s", full, member));
            add_member(state, name->mod, "on", on_point);
            break;
        case Members::functions:
            static_cast<Function*>(lua_newuserdatauv(state, sizeof(Function), 3))->mod = name->mod;
            luaL_setmetatable(state, function_type);
            lua_pushstring(state, full);
            lua_setiuservalue(state, -2, 1);
            lua_pushstring(state, member);
            lua_setiuservalue(state, -2, 2);
            lua_pushfstring(state, "%s%s%s", full, path ? ":" : ".", member);
            lua_setiuservalue(state, -2, 3);
            break;
        }
        lua_pushvalue(state, -1);
        lua_setfield(state, members, member);
        return 1;
    }

    static int define_service(lua_State* state) {
        auto* mod = static_cast<Name*>(luaL_checkudata(state, 1, name_type))->mod;
        lua_getiuservalue(state, 1, 1);
        const auto service = text_at(state, -1);
        if (!lua_istable(state, 2))
            return luaL_error(state, "%s takes a description: %s { ... }", service.data, service.data);
        luaL_where(state, 1);
        size_t where_length{};
        const char* where = lua_tolstring(state, -1, &where_length);

        auto* handle = static_cast<Definition*>(lua_newuserdatauv(state, sizeof(Definition), 0));
        *handle = {mod, 0};
        luaL_setmetatable(state, definition_type);
        if (!mod->define(state, 2, {service.data, service.length}, handle->number,
                         trimmed(where, where_length)))
            return luaL_error(state, "%s: %s", service.data, mod->call_error.c_str());
        return 1;
    }

    static std::string_view trimmed(const char* where, size_t length) {
        while (length && (where[length - 1] == ' ' || where[length - 1] == ':'))
            --length;
        return {where, length};
    }
    static Definition* definition(lua_State* state) {
        auto* handle = static_cast<Definition*>(luaL_checkudata(state, 1, definition_type));
        if (!handle->number)
            luaL_error(state, "this definition was removed; define a new one");
        return handle;
    }

    static int replace_definition(lua_State* state) {
        auto* handle = definition(state);
        if (!lua_istable(state, 2))
            return luaL_error(state, "replace takes a description: definition:replace { ... }");
        luaL_where(state, 1);
        size_t where_length{};
        const char* where = lua_tolstring(state, -1, &where_length);
        if (!handle->mod->define(state, 2, {}, handle->number, trimmed(where, where_length)))
            return luaL_error(state, "replace: %s", handle->mod->call_error.c_str());
        return 0;
    }

    static int state_of_definition(lua_State* state) {
        auto* mod = definition(state)->mod;
        if (!mod->ask_state(static_cast<Definition*>(lua_touserdata(state, 1))->number))
            return luaL_error(state, "state: %s", mod->call_error.c_str());
        push_json(state, *mod->parsed);
        lua_getfield(state, -1, "state");
        lua_getfield(state, -2, "changes");
        return 2;
    }

    static int remove_definition(lua_State* state) {
        auto* handle = definition(state);
        if (!handle->mod->remove(handle->number))
            return luaL_error(state, "remove: %s", handle->mod->call_error.c_str());
        handle->number = 0;
        return 0;
    }

    static int watch(lua_State* state, Impl* mod, const char* point, IF_String target, int function,
                     const char* what) {
        luaL_checktype(state, function, LUA_TFUNCTION);
        auto* registration = static_cast<Registration*>(lua_newuserdatauv(state, sizeof(Registration), 0));
        *registration = {mod, 0};
        luaL_setmetatable(state, callback_type);
        lua_pushvalue(state, function);
        const int reference = luaL_ref(state, LUA_REGISTRYINDEX);
        registration->handle = mod->watch(point, {target.data, target.length}, reference);
        if (!registration->handle) {
            luaL_unref(state, LUA_REGISTRYINDEX, reference);
            return luaL_error(state, "%s.on: %s", what, mod->call_error.c_str());
        }
        return 1;
    }

    static int on_point(lua_State* state) {
        const char* point = lua_tostring(state, lua_upvalueindex(2));
        if (lua_type(state, 1) == LUA_TSTRING && std::strcmp(point, "infinifusion.tick"))
            return luaL_error(state,
                              "%s.on takes only a function; a library is watched by its functions: "
                              "%s.<Function>.on(\"%s\", function)",
                              point, point, lua_tostring(state, 1));
        if (!lua_isfunction(state, 1))
            return luaL_error(state, "%s.on takes a function", point);
        return watch(state, upvalue(state), point, {"", 0}, 1, point);
    }

    static int on_function(lua_State* state) {
        const char* when = lua_type(state, 1) == LUA_TSTRING ? lua_tostring(state, 1) : "";
        const bool post = !std::strcmp(when, "post");
        const auto target = text_at(state, lua_upvalueindex(2));
        if (!post && std::strcmp(when, "pre"))
            return luaL_error(state, "%s.on takes \"pre\" or \"post\", then a function", target.data);
        return watch(state, upvalue(state), post ? "unreal.function.post" : "unreal.function.pre", target, 2,
                     target.data);
    }

    static int remove_callback(lua_State* state) {
        auto* registration = static_cast<Registration*>(luaL_checkudata(state, 1, callback_type));
        auto* mod = registration->mod;
        const auto found = mod->callbacks.find(registration->handle);
        if (found == mod->callbacks.end())
            return luaL_error(state, "this callback was removed");
        (void)mod->api.callback_unregister(mod->owner, found->first);
        luaL_unref(state, LUA_REGISTRYINDEX, found->second.function);
        mod->callbacks.erase(found);
        registration->handle = 0;
        return 0;
    }

    static uint32_t IF_CALL run_callback(IF_Context handle, IF_Callback callback, void* user_data) {
        auto* mod = static_cast<Impl*>(user_data);
        if (!mod->declared.load(std::memory_order_acquire))
            return IF_OK;
        try {
            std::scoped_lock lock(mod->mutex);
            auto found = mod->callbacks.find(callback);
            if (found == mod->callbacks.end())
                return IF_OK;
            if (mod->failed)
                return IF_CANCELLED_ERROR;
            auto* const state = mod->vm;
            if (!lua_checkstack(state, 4))
                return IF_LIMIT_EXCEEDED;
            const int top = lua_gettop(state);
            lua_pushcfunction(state, callback_chunk);
            lua_pushlightuserdata(state, mod);
            lua_pushinteger(state, found->second.function);
            lua_pushinteger(state, static_cast<lua_Integer>(handle));
            const auto outer = std::exchange(mod->context, handle);
            const int status = lua_pcall(state, 3, 0, 0);
            mod->context = outer;
            if (status == LUA_OK)
                return IF_OK;
            std::string line = "callback error: ";
            line += lua_type(state, -1) == LUA_TSTRING ? lua_tostring(state, -1) : "an error that is no text";
            lua_settop(state, top);

            found = mod->callbacks.find(callback);
            if (found != mod->callbacks.end()) {
                auto& entry = found->second;
                const auto now = std::chrono::steady_clock::now();
                if (entry.said == line || now < entry.next)
                    return IF_INTERNAL;
                entry.said = line;
                entry.next = now + std::chrono::seconds(1);
            }
            mod->api.log(mod->owner, 2, span(line));
            return IF_INTERNAL;
        } catch (...) {
            return IF_INTERNAL;
        }
    }
    static int callback_chunk(lua_State* state) {
        auto* mod = static_cast<Impl*>(lua_touserdata(state, 1));
        const auto handle = static_cast<IF_Context>(lua_tointeger(state, 3));
        auto* call = static_cast<Call*>(lua_newuserdatauv(state, sizeof(Call), 2));
        *call = {mod, handle};
        luaL_setmetatable(state, call_type);
        lua_newtable(state);
        lua_pushvalue(state, 5);
        lua_setiuservalue(state, 4, 1);
        lua_newtable(state);
        lua_pushvalue(state, 6);
        lua_setiuservalue(state, 4, 2);
        lua_rawgeti(state, LUA_REGISTRYINDEX, lua_tointeger(state, 2));
        lua_pushvalue(state, 4);
        lua_call(state, 1, 0);
        lua_pushnil(state);
        while (lua_next(state, 5)) {
            const auto name = text_at(state, -2);
            lua_pushvalue(state, -2);
            lua_rawget(state, 6);
            const auto before = text_at(state, -1);
            if (!mod->changed(state, -2, {before.data, before.length}) ||
                (!mod->json.empty() && !mod->set(handle, {name.data, name.length}, sdk::json(mod->json))))
                return luaL_error(state, "%s, changed in place: %s", name.data, mod->call_error.c_str());
            lua_pop(state, 2);
        }
        return 0;
    }

    static void push_reply(lua_State* state, Impl* mod) {
        const auto& value = mod->reply.metadata;
        switch (value.kind) {
        case IF_BOOL:
            lua_pushboolean(state, value.unsigned_value != 0);
            break;
        case IF_INT64:
            lua_pushinteger(state, value.signed_value);
            break;
        case IF_UINT64:
            if (value.unsigned_value <= static_cast<uint64_t>(LUA_MAXINTEGER))
                lua_pushinteger(state, static_cast<lua_Integer>(value.unsigned_value));
            else {
                char digits[24];
                const auto end = std::to_chars(digits, digits + sizeof(digits), value.unsigned_value).ptr;
                lua_pushlstring(state, digits, static_cast<size_t>(end - digits));
            }
            break;
        case IF_FLOAT64:
            lua_pushnumber(state, value.float_value);
            break;
        case IF_JSON:
            push_json(state, *mod->parsed);
            break;
        default:
            lua_pushlstring(state, reinterpret_cast<const char*>(mod->reply.payload.data()),
                            mod->reply.payload.size());
        }
    }

    static int call_index(lua_State* state) {
        auto* call = static_cast<Call*>(luaL_checkudata(state, 1, call_type));
        luaL_checktype(state, 2, LUA_TSTRING);
        const auto name = text_at(state, 2);
        lua_getiuservalue(state, 1, 1);
        lua_pushvalue(state, 2);
        if (lua_rawget(state, 3) != LUA_TNIL)
            return 1;
        if (!call->mod->get(call->handle, {name.data, name.length}))
            return luaL_error(state, "%s: %s", name.data, call->mod->call_error.c_str());
        push_reply(state, call->mod);
        if (!lua_istable(state, 5))
            return 1;
        if (!call->mod->to_json(state, 5, 5, false, "the value"))
            return luaL_error(state, "%s: %s", name.data, call->mod->call_error.c_str());
        lua_getiuservalue(state, 1, 2);
        lua_pushvalue(state, 2);
        lua_pushlstring(state, call->mod->json.data(), call->mod->json.size());
        lua_rawset(state, 6);
        lua_pushvalue(state, 2);
        lua_pushvalue(state, 5);
        lua_rawset(state, 3);
        lua_settop(state, 5);
        return 1;
    }

    static int call_newindex(lua_State* state) {
        auto* call = static_cast<Call*>(luaL_checkudata(state, 1, call_type));
        auto* mod = call->mod;
        luaL_checktype(state, 2, LUA_TSTRING);
        const auto name = text_at(state, 2);
        IF_Value value{};
        switch (lua_type(state, 3)) {
        case LUA_TBOOLEAN:
            value = sdk::boolean(lua_toboolean(state, 3));
            break;
        case LUA_TSTRING: {
            const auto text = text_at(state, 3);
            value = sdk::string({text.data, text.length});
            break;
        }
        case LUA_TNUMBER:
            if (lua_isinteger(state, 3)) {
                value = sdk::integer(lua_tointeger(state, 3));
                break;
            }
            [[fallthrough]];
        default:
            if (!mod->to_json(state, 3, 3, false, name.data))
                return luaL_error(state, "%s", mod->call_error.c_str());
            value = lua_isnumber(state, 3) ? sdk::floating(lua_tonumber(state, 3)) : sdk::json(mod->json);
        }
        if (!mod->set(call->handle, {name.data, name.length}, value))
            return luaL_error(state, "%s: %s", name.data, mod->call_error.c_str());
        lua_getiuservalue(state, 1, 1);
        lua_pushvalue(state, 2);
        lua_pushnil(state);
        lua_rawset(state, -3);
        return 0;
    }

    static void in_callback(lua_State* state, Impl* mod, const char* what) {
        if (!mod->context)
            luaL_error(state, "%s works only inside a callback, such as infinifusion.tick.on(fn)", what);
    }

    static int call_function(lua_State* state, Impl* mod, IF_String object, IF_String function, int first,
                             const char* what) {
        in_callback(state, mod, what);
        IF_InvokeSpec spec{};
        spec.size = sizeof(spec);
        spec.target.provider = {"unreal.object", 13};
        spec.target.object_path = object;
        spec.function = function;
        if (!mod->to_json(state, first, lua_gettop(state), true, "argument") ||
            !mod->ask([&](IF_Request* request) {
                spec.arguments = span(mod->json);
                return mod->api.context_invoke(mod->context, &spec, request);
            }))
            return luaL_error(state, "%s: %s", what, mod->call_error.c_str());
        const auto* outputs = mod->parsed->find("outputs");
        const auto* values = outputs ? outputs->object() : nullptr;
        if (!values)
            return 0;
        luaL_checkstack(state, static_cast<int>(values->size()), "the function returns too many values");
        for (const auto& [name, value] : *values)
            push_json(state, value);
        return static_cast<int>(values->size());
    }

    static int function_call(lua_State* state) {
        auto* mod = static_cast<Function*>(luaL_checkudata(state, 1, function_type))->mod;
        for (int value = 1; value <= 3; ++value) {
            lua_getiuservalue(state, 1, value);
            lua_insert(state, value + 1);
        }
        return call_function(state, mod, text_at(state, 2), text_at(state, 3), 5, lua_tostring(state, 4));
    }
    static int function_index(lua_State* state) {
        auto* mod = static_cast<Function*>(luaL_checkudata(state, 1, function_type))->mod;
        lua_getiuservalue(state, 1, 3);
        if (lua_type(state, 2) != LUA_TSTRING || std::strcmp(lua_tostring(state, 2), "on"))
            return luaL_error(state,
                              "%s is a function: call it, or watch it with on(\"pre\" or \"post\", fn)",
                              lua_tostring(state, 3));
        lua_pushlightuserdata(state, mod);
        lua_insert(state, 3);
        lua_pushcclosure(state, on_function, 2);
        return 1;
    }

    static int unreal_class(lua_State* state) {
        push_name(state, upvalue(state), Members::functions, luaL_checkstring(state, 1));
        return 1;
    }

    static int object_call(lua_State* state) {
        const char* path = luaL_checkstring(state, 1);
        const char* function = luaL_checkstring(state, 2);
        const char* what = lua_pushfstring(state, "%s:%s", path, function);
        lua_insert(state, 1);
        return call_function(state, upvalue(state), text_at(state, 2), text_at(state, 3), 4, what);
    }

    static int read_value(lua_State* state, IF_String provider, IF_String path,
                          IF_String property = {"Value", 5}, IF_String row = {}) {
        auto* mod = upvalue(state);
        IF_Target target{};
        target.provider = provider;
        target.object_path = path;
        target.row = row;
        if (!mod->ask([&](IF_Request* request) {
                return mod->api.context_read(mod->context, &target, property, request);
            })) {
            const char* part = row.length                            ? row.data
                               : std::strcmp(property.data, "Value") ? property.data
                                                                     : "";
            return luaL_error(state, "%s%s%s: %s", path.data, *part ? ", " : "", part,
                              mod->call_error.c_str());
        }
        push_reply(state, mod);
        return 1;
    }

    static int object_get(lua_State* state) {
        luaL_checkstring(state, 1);
        luaL_checkstring(state, 2);
        in_callback(state, upvalue(state), "unreal.object.get");
        return read_value(state, {"unreal.object", 13}, text_at(state, 1), text_at(state, 2));
    }

    static int console_variable_get(lua_State* state) {
        luaL_checkstring(state, 1);
        in_callback(state, upvalue(state), "unreal.console_variable.get");
        return read_value(state, {"unreal.console_variable", 23}, text_at(state, 1));
    }

    static int material_get(lua_State* state) {
        luaL_checkstring(state, 1);
        const bool all = lua_isnoneornil(state, 2);
        if (!all && !*luaL_checkstring(state, 2))
            return luaL_argerror(state, 2, "a parameter has a name");
        in_callback(state, upvalue(state), "unreal.material.get");
        return read_value(state, {"unreal.material", 15}, text_at(state, 1), {"Value", 5},
                          all ? IF_String{} : text_at(state, 2));
    }

    static int unit_get(lua_State* state) {
        luaL_checkstring(state, 1);
        in_callback(state, upvalue(state), "smtvv.unit.get");
        return read_value(state, {"smtvv.unit", 10}, text_at(state, 1));
    }

    static int object_find(lua_State* state) {
        auto* mod = upvalue(state);
        if (!lua_istable(state, 1))
            return luaL_error(state, "unreal.object.find takes { class = ..., path = ..., defaults = ... }, "
                                     "with a class, a path or both");
        in_callback(state, mod, "unreal.object.find");
        IF_ObjectQuery query{};
        query.size = sizeof(query);
        query.scan_limit = query.result_limit = UINT32_MAX;
        lua_settop(state, 1);
        lua_pushnil(state);
        while (lua_next(state, 1)) {
            const char* key = lua_type(state, 2) == LUA_TSTRING ? lua_tostring(state, 2) : "";
            const bool defaults = !std::strcmp(key, "defaults");
            const bool klass = !std::strcmp(key, "class");
            if (!defaults && !klass && std::strcmp(key, "path"))
                return luaL_error(state, "unreal.object.find takes class, path and defaults, not %s",
                                  luaL_tolstring(state, 2, nullptr));
            if (lua_type(state, 3) != (defaults ? LUA_TBOOLEAN : LUA_TSTRING))
                return luaL_error(state, "unreal.object.find: %s is %s", key,
                                  defaults ? "true or false" : "a text");
            if (defaults)
                query.flags = lua_toboolean(state, 3) ? IF_OBJECT_QUERY_INCLUDE_DEFAULTS : 0;
            else
                (klass ? query.class_path : query.path_contains) = text_at(state, 3);
            lua_pop(state, 1);
        }
        if (!mod->ask(
                [&](IF_Request* request) { return mod->api.context_search(mod->context, &query, request); }))
            return luaL_error(state, "unreal.object.find: %s", mod->call_error.c_str());
        lua_newtable(state);
        lua_Integer index{};
        const auto* found = mod->parsed->find("items");
        if (found && found->array())
            for (const auto& item : *found->array()) {
                push_json(state, *item.find("path"));
                lua_rawseti(state, -2, ++index);
            }
        return 1;
    }

    static int log(lua_State* state) {
        auto* mod = upvalue(state);
        const int count = lua_gettop(state);
        for (int index = 1; index <= count; ++index) {
            const bool null = lua_touserdata(state, index) == &null_value;
            const bool plain = lua_istable(state, index) && !luaL_getmetafield(state, index, "__tostring");
            if (null || (plain && mod->to_json(state, index, index, false, "")))
                lua_pushlstring(state, null ? "null" : mod->json.data(), null ? 4 : mod->json.size());
            else
                luaL_tolstring(state, index, nullptr);
            lua_replace(state, index);
            lua_settop(state, count);
        }
        luaL_Buffer line;
        luaL_buffinit(state, &line);
        for (int index = 1; index <= count; ++index) {
            if (index > 1)
                luaL_addchar(&line, ' ');
            lua_pushvalue(state, index);
            luaL_addvalue(&line);
        }
        luaL_pushresult(&line);
        const auto text = text_at(state, -1);
        if (std::memchr(text.data, 0, text.length))
            return luaL_error(state, "log: a line cannot hold a zero byte");
        if (!mod->write_log({text.data, text.length}))
            return luaL_error(state, "log: the host failed with an exception");
        return 0;
    }
    static int supports(lua_State* state) {
        lua_pushboolean(state, upvalue(state)->supported(luaL_checkstring(state, 1)));
        return 1;
    }

    static int guarded_setmetatable(lua_State* state) {
        lua_settop(state, 2);
        if (lua_istable(state, 2)) {
            lua_pushliteral(state, "__gc");
            if (lua_rawget(state, 2) != LUA_TNIL)
                return luaL_error(state, "setmetatable: __gc finalizers are not available");
            lua_pop(state, 1);
        }
        lua_pushvalue(state, lua_upvalueindex(1));
        lua_insert(state, 1);
        lua_call(state, 2, 1);
        return 1;
    }
    static int load_chunk(lua_State* state) {
        auto* mod = static_cast<Impl*>(lua_touserdata(state, 1));
        const luaL_Reg libraries[] = {{LUA_GNAME, luaopen_base},        {LUA_TABLIBNAME, luaopen_table},
                                      {LUA_STRLIBNAME, luaopen_string}, {LUA_MATHLIBNAME, luaopen_math},
                                      {LUA_UTF8LIBNAME, luaopen_utf8},  {nullptr, nullptr}};
        for (const auto* library = libraries; library->name; ++library) {
            luaL_requiref(state, library->name, library->func, 1);
            lua_pop(state, 1);
        }
        const char* forbidden[] = {"load", "loadfile", "dofile", "collectgarbage", "print", "warn", nullptr};
        for (const char** name = forbidden; *name; ++name) {
            lua_pushnil(state);
            lua_setglobal(state, *name);
        }

        lua_getglobal(state, "setmetatable");
        lua_pushcclosure(state, guarded_setmetatable, 1);
        lua_setglobal(state, "setmetatable");
        if (luaL_loadbufferx(state, mod->source, mod->source_size, mod->chunk, "t") != LUA_OK)
            return lua_error(state);
        mod->main_ref = luaL_ref(state, LUA_REGISTRYINDEX);
        return 0;
    }
    static void new_type(lua_State* state, const char* type, const luaL_Reg* metamethods,
                         const luaL_Reg* methods) {
        luaL_newmetatable(state, type);
        lua_pushstring(state, type);
        lua_setfield(state, -2, "__metatable");
        luaL_setfuncs(state, metamethods, 0);
        if (methods) {
            lua_newtable(state);
            luaL_setfuncs(state, methods, 0);
            lua_setfield(state, -2, "__index");
        }
        lua_pop(state, 1);
    }
    static int initialize_chunk(lua_State* state) {
        auto* mod = static_cast<Impl*>(lua_touserdata(state, 1));
        static constexpr luaL_Reg none[] = {{nullptr, nullptr}};
        static constexpr luaL_Reg definition[] = {{"replace", replace_definition},
                                                  {"remove", remove_definition},
                                                  {"state", state_of_definition},
                                                  {nullptr, nullptr}};
        static constexpr luaL_Reg callback[] = {{"remove", remove_callback}, {nullptr, nullptr}};
        static constexpr luaL_Reg name[] = {
            {"__index", name_index}, {"__call", define_service}, {nullptr, nullptr}};
        static constexpr luaL_Reg function[] = {
            {"__index", function_index}, {"__call", function_call}, {nullptr, nullptr}};
        static constexpr luaL_Reg call[] = {
            {"__index", call_index}, {"__newindex", call_newindex}, {nullptr, nullptr}};
        new_type(state, definition_type, none, definition);
        new_type(state, callback_type, none, callback);
        new_type(state, name_type, name, nullptr);
        new_type(state, function_type, function, nullptr);
        new_type(state, call_type, call, nullptr);

        push_name(state, mod, Members::services, "smtvv");
        lua_getiuservalue(state, -1, 2);
        push_name(state, mod, Members::listed, "smtvv.unit");
        add_member(state, mod, "get", unit_get);
        lua_setfield(state, -2, "unit");
        lua_pop(state, 1);
        lua_setglobal(state, "smtvv");

        push_name(state, mod, Members::services, "unreal");
        add_member(state, mod, "class", unreal_class);
        lua_getiuservalue(state, -1, 2);
        push_name(state, mod, Members::listed, "unreal.data_table");
        add_member(state, mod, "on", on_point);
        lua_setfield(state, -2, "data_table");
        push_name(state, mod, Members::listed, "unreal.console_variable");
        add_member(state, mod, "get", console_variable_get);
        lua_setfield(state, -2, "console_variable");
        push_name(state, mod, Members::listed, "unreal.material");
        add_member(state, mod, "get", material_get);
        lua_setfield(state, -2, "material");
        push_name(state, mod, Members::listed, "unreal.object");
        add_member(state, mod, "find", object_find);
        add_member(state, mod, "get", object_get);
        add_member(state, mod, "call", object_call);
        lua_setfield(state, -2, "object");
        lua_pop(state, 1);
        lua_setglobal(state, "unreal");

        lua_newtable(state);
        for (const luaL_Reg& entry : {luaL_Reg{"log", log}, luaL_Reg{"supports", supports}}) {
            lua_pushlightuserdata(state, mod);
            lua_pushcclosure(state, entry.func, 1);
            lua_setfield(state, -2, entry.name);
        }
        lua_pushlightuserdata(state, const_cast<char*>(&null_value));
        lua_setfield(state, -2, "null");
        push_name(state, mod, Members::listed, "infinifusion.tick");
        add_member(state, mod, "on", on_point);
        lua_setfield(state, -2, "tick");
        lua_setglobal(state, "infinifusion");

        lua_settop(state, 0);
        lua_rawgeti(state, LUA_REGISTRYINDEX, mod->main_ref);
        luaL_unref(state, LUA_REGISTRYINDEX, mod->main_ref);
        lua_call(state, 0, LUA_MULTRET);
        if (lua_gettop(state))
            return luaL_error(state,
                              "main.lua runs once, from top to bottom, and returns nothing; it returned a %s",
                              luaL_typename(state, 1));
        return 0;
    }
};

LuaMod::LuaMod() : impl_(std::make_unique<Impl>()) {}
LuaMod::~LuaMod() = default;
const std::string& LuaMod::error() const {
    return impl_->error;
}
bool LuaMod::load(std::string_view source, std::string_view chunk_name) {
    try {
        if (impl_->vm || impl_->failed)
            return impl_->fail("main.lua is loaded once");
        if (chunk_name.find('\0') != std::string_view::npos)
            return impl_->fail("the name of main.lua holds a zero byte");
        const std::string name(chunk_name);
        impl_->vm = luaL_newstate();
        if (!impl_->vm)
            return impl_->fail("not enough memory for Lua");
        impl_->source = source.data();
        impl_->source_size = source.size();
        impl_->chunk = name.c_str();
        if (!impl_->invoke(Impl::load_chunk))
            return false;
        impl_->source = nullptr;
        impl_->chunk = nullptr;
        impl_->loaded = true;
        return true;
    } catch (...) {
        return impl_->fail("not enough memory for main.lua");
    }
}
bool LuaMod::initialize(const IF_Api& api, IF_Owner owner) {
    try {
        std::scoped_lock lock(impl_->mutex);
        if (!impl_->loaded || impl_->failed || impl_->attempted)
            return impl_->fail("main.lua did not load, or has run already");
        impl_->attempted = true;
        if (api.size != sizeof(IF_Api) || api.version != IF_API_VERSION || !owner)
            return impl_->fail("the host's API is another version");
        impl_->api = api;
        impl_->owner = owner;
        impl_->definitions.emplace(&impl_->api, owner);
        if (!impl_->invoke(Impl::initialize_chunk))
            return false;
        impl_->initialized = true;
        impl_->declared.store(true, std::memory_order_release);
        return true;
    } catch (...) {
        return impl_->fail("the host failed with an exception");
    }
}
bool LuaMod::poll() {
    try {
        std::scoped_lock lock(impl_->mutex);
        return impl_->initialized && !impl_->failed && impl_->report();
    } catch (...) {
        return impl_->fail("the host failed with an exception");
    }
}
}
