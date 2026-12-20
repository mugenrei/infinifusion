#include "lua_mod.hpp"
#include "formats/json.hpp"
extern "C" {
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
}
#include <cmath>
#include <cstdio>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <map>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

namespace infinifusion::adapters {
namespace {
constexpr const char* property_type = "Infinifusion.Property";
constexpr const char* request_type = "Infinifusion.Request";
constexpr const char* context_type = "Infinifusion.Context";

int api_error(lua_State* state, uint32_t error, const char* operation) {
    return luaL_error(state, "%s: API error %d", operation, static_cast<int>(error));
}

void raw_field(lua_State* state, int table, const char* field) {
    table = lua_absindex(state, table);
    lua_pushstring(state, field);
    lua_rawget(state, table);
}
IF_String string_arg(lua_State* state, int index, bool optional = false) {
    if (optional && lua_isnoneornil(state, index))
        return {"", 0};
    if (lua_type(state, index) != LUA_TSTRING) {
        api_error(state, IF_TYPE_MISMATCH, "expected string");
        return {};
    }
    size_t length{};
    const char* data = lua_tolstring(state, index, &length);
    if (length > UINT32_MAX || std::memchr(data, 0, length)) {
        api_error(state, IF_INVALID_ARGUMENT, "string contains NUL or is too long");
        return {};
    }
    return {data, static_cast<uint32_t>(length)};
}
IF_String string_field(lua_State* state, int table, const char* field, bool optional = false) {
    raw_field(state, table, field);
    return string_arg(state, -1, optional);
}
void integer_field(lua_State* state, const char* key, lua_Integer value) {
    lua_pushinteger(state, value);
    lua_setfield(state, -2, key);
}
void bool_field(lua_State* state, const char* key, bool value) {
    lua_pushboolean(state, value);
    lua_setfield(state, -2, key);
}
void text_field(lua_State* state, const char* key, const char* value, size_t capacity) {
    size_t length{};
    while (length < capacity && value[length])
        ++length;
    lua_pushlstring(state, value, length);
    lua_setfield(state, -2, key);
}
void unsigned_field(lua_State* state, const char* key, uint64_t value) {
    if (value <= static_cast<uint64_t>(LUA_MAXINTEGER))
        lua_pushinteger(state, static_cast<lua_Integer>(value));
    else {
        char decimal[32];
        std::snprintf(decimal, sizeof(decimal), "%llu", static_cast<unsigned long long>(value));
        lua_pushstring(state, decimal);
    }
    lua_setfield(state, -2, key);
}
uint32_t flags_arg(lua_State* state, int index) {
    if (lua_isnoneornil(state, index))
        return 0;
    if (!lua_istable(state, index)) {
        api_error(state, IF_TYPE_MISMATCH, "options");
        return 0;
    }
    uint32_t result{};
    const char* names[2] = {"persistent", "no_restore"};
    const uint32_t bits[2] = {IF_PERSISTENT_OVERLAY, IF_NO_RESTORE};
    for (int i = 0; i < 2; ++i) {
        raw_field(state, index, names[i]);
        if (!lua_isnil(state, -1) && !lua_isboolean(state, -1)) {
            api_error(state, IF_TYPE_MISMATCH, "option must be boolean");
            return 0;
        }
        if (lua_toboolean(state, -1))
            result |= bits[i];
        lua_pop(state, 1);
    }
    return result;
}

uint32_t kind_named(IF_String kind) {
    const std::string_view name(kind.data ? kind.data : "", kind.length);
    if (name == "float")
        return IF_FLOAT64;
    if (name == "bool")
        return IF_BOOL;
    if (name == "int")
        return IF_INT64;
    if (name == "uint")
        return IF_UINT64;
    if (name == "enum")
        return IF_ENUM;
    if (name == "string")
        return IF_STRING;
    if (name == "property_text")
        return IF_BYTES;
    return UINT32_MAX;
}
IF_Value value_arg(lua_State* state, int index, uint32_t kind) {
    IF_Value result{};
    result.size = sizeof(result);
    result.kind = kind;
    switch (kind) {
    case IF_BOOL:
        if (!lua_isboolean(state, index)) {
            api_error(state, IF_TYPE_MISMATCH, "bool value");
            return {};
        }
        result.unsigned_value = lua_toboolean(state, index);
        break;
    case IF_INT64:
        if (!lua_isinteger(state, index)) {
            api_error(state, IF_TYPE_MISMATCH, "int value must be a Lua integer");
            return {};
        }
        result.signed_value = lua_tointeger(state, index);
        break;
    case IF_UINT64:
        if (lua_isinteger(state, index)) {
            const auto number = lua_tointeger(state, index);
            if (number < 0) {
                api_error(state, IF_OUT_OF_RANGE, "uint value");
                return {};
            }
            result.unsigned_value = static_cast<uint64_t>(number);
        } else if (lua_type(state, index) == LUA_TSTRING) {
            const auto decimal = string_arg(state, index);
            if (!decimal.length) {
                api_error(state, IF_OUT_OF_RANGE, "uint decimal");
                return {};
            }
            for (uint32_t i = 0; i < decimal.length; ++i) {
                const unsigned digit = static_cast<unsigned>(decimal.data[i] - '0');
                if (digit > 9 || result.unsigned_value > (UINT64_MAX - digit) / 10) {
                    api_error(state, IF_OUT_OF_RANGE, "uint decimal");
                    return {};
                }
                result.unsigned_value = result.unsigned_value * 10 + digit;
            }
        } else {
            api_error(state, IF_TYPE_MISMATCH, "uint requires integer or exact decimal string");
            return {};
        }
        break;
    case IF_FLOAT64:
        if (lua_type(state, index) != LUA_TNUMBER) {
            api_error(state, IF_TYPE_MISMATCH, "float value");
            return {};
        }
        result.float_value = lua_tonumber(state, index);
        if (!std::isfinite(result.float_value)) {
            api_error(state, IF_NOT_FINITE, "float value");
            return {};
        }
        break;
    case IF_STRING:
    case IF_ENUM:
        result.text = string_arg(state, index);
        break;
    case IF_BYTES: {
        const auto text = string_arg(state, index);
        result.bytes = {reinterpret_cast<const uint8_t*>(text.data), text.length};
        break;
    }
    default:
        api_error(state, IF_TYPE_MISMATCH, "unsupported kind");
    }
    return result;
}
void push_read(lua_State* state, const IF_ReadResult& read, const void* payload) {
    lua_createtable(state, 0, 8);
    integer_field(state, "kind", read.kind);
    switch (read.kind) {
    case IF_BOOL:
        lua_pushboolean(state, read.unsigned_value != 0);
        break;
    case IF_INT64:
        lua_pushinteger(state, read.signed_value);
        break;
    case IF_UINT64:
        unsigned_field(state, "value", read.unsigned_value);
        goto value_done;
    case IF_FLOAT64:
        lua_pushnumber(state, read.float_value);
        break;
    case IF_BYTES:
    case IF_ENUM:
    case IF_STRING:
        lua_pushlstring(state, read.payload_size ? static_cast<const char*>(payload) : "",
                        static_cast<size_t>(read.payload_size));
        break;
    default:
        api_error(state, IF_TYPE_MISMATCH, "typed value is not supported by this Lua binding");
        break;
    }
    lua_setfield(state, -2, "value");
value_done:
    unsigned_field(state, "object_index", read.object_index);
    unsigned_field(state, "object_serial", read.object_serial);
    integer_field(state, "identity_tracking", read.identity_tracking);
    bool_field(state, "restorable", read.restorable != 0);
    text_field(state, "canonical_path", read.canonical_path, sizeof(read.canonical_path));
}
void push_status(lua_State* state, const IF_Status& status) {
    lua_createtable(state, 0, 16);
    integer_field(state, "state", status.state);
    integer_field(state, "error", status.error);
    bool_field(state, "settled", status.settled != 0);
    bool_field(state, "observed", status.observed != 0);
    integer_field(state, "operation_count", status.operation_count);
    integer_field(state, "pending_count", status.pending_count);
    integer_field(state, "rejected_count", status.rejected_count);
    unsigned_field(state, "revision", status.revision);
    unsigned_field(state, "effective_owner", status.effective_owner);
    unsigned_field(state, "object_index", status.object_index);
    unsigned_field(state, "object_serial", status.object_serial);
    bool_field(state, "baseline_restore_skipped", status.baseline_restore_skipped != 0);
    bool_field(state, "drift_detected", status.drift_detected != 0);
    text_field(state, "message", status.message, sizeof(status.message));
    text_field(state, "canonical_path", status.canonical_path, sizeof(status.canonical_path));
}

uint64_t unsigned_option(lua_State* state, int table, const char* field, uint64_t fallback,
                         uint64_t maximum) {
    raw_field(state, table, field);
    uint64_t result = fallback;
    if (!lua_isnil(state, -1)) {
        if (!lua_isinteger(state, -1) || lua_tointeger(state, -1) < 0 ||
            static_cast<uint64_t>(lua_tointeger(state, -1)) > maximum) {
            api_error(state, IF_OUT_OF_RANGE, field);
            return 0;
        }
        result = static_cast<uint64_t>(lua_tointeger(state, -1));
    }
    lua_pop(state, 1);
    return result;
}

IF_String json_object_field(lua_State* state, int table, const char* field, bool required) {
    raw_field(state, table, field);
    if (lua_isnil(state, -1)) {
        if (required)
            return {"{}", 2};
        return {"", 0};
    }
    if (!lua_istable(state, -1)) {
        api_error(state, IF_TYPE_MISMATCH, field);
        return {};
    }
    const int map = lua_absindex(state, -1);
    size_t size = 2, count = 0;
    lua_pushnil(state);
    while (lua_next(state, map)) {
        if (lua_type(state, -2) != LUA_TSTRING || lua_type(state, -1) != LUA_TSTRING) {
            api_error(state, IF_TYPE_MISMATCH, "names and values must be strings");
            return {};
        }
        size_t name_length{}, value_length{};
        const char* name = lua_tolstring(state, -2, &name_length);
        const char* value = lua_tolstring(state, -1, &value_length);
        size += infinifusion::json::quoted_size({name, name_length}) + 1 +
                infinifusion::json::quoted_size({value, value_length}) +
                (count ? 1 : 0);
        ++count;
        lua_pop(state, 1);
    }
    if (size > UINT32_MAX) {
        api_error(state, IF_OUT_OF_RANGE, field);
        return {};
    }
    char* text = static_cast<char*>(lua_newuserdatauv(state, size, 0));
    char* out = text;
    *out++ = '{';
    count = 0;
    lua_pushnil(state);
    while (lua_next(state, map)) {
        size_t name_length{}, value_length{};
        const char* name = lua_tolstring(state, -2, &name_length);
        const char* value = lua_tolstring(state, -1, &value_length);
        if (count++)
            *out++ = ',';
        out = infinifusion::json::write_quoted(out, {name, name_length});
        *out++ = ':';
        out = infinifusion::json::write_quoted(out, {value, value_length});
        lua_pop(state, 1);
    }
    *out++ = '}';
    return {text, static_cast<uint32_t>(out - text)};
}

struct JsonCursor {
    char* at;
    char* end;
};
void json_skip_space(JsonCursor& cursor) {
    while (cursor.at < cursor.end &&
           (*cursor.at == ' ' || *cursor.at == '\t' || *cursor.at == '\r' || *cursor.at == '\n'))
        ++cursor.at;
}
int json_malformed(lua_State* state) {
    return luaL_error(state, "result is not valid JSON");
}
unsigned json_hex4(lua_State* state, JsonCursor& cursor) {
    if (cursor.end - cursor.at < 4)
        json_malformed(state);
    unsigned value = 0;
    for (int i = 0; i < 4; ++i) {
        const char ch = *cursor.at++;
        value <<= 4;
        if (ch >= '0' && ch <= '9')
            value |= static_cast<unsigned>(ch - '0');
        else if (ch >= 'a' && ch <= 'f')
            value |= static_cast<unsigned>(ch - 'a' + 10);
        else if (ch >= 'A' && ch <= 'F')
            value |= static_cast<unsigned>(ch - 'A' + 10);
        else
            json_malformed(state);
    }
    return value;
}

void json_push_string(lua_State* state, JsonCursor& cursor) {
    if (cursor.at >= cursor.end || *cursor.at != '"')
        json_malformed(state);
    char* out = ++cursor.at;
    char* const begin = out;
    for (;;) {
        if (cursor.at >= cursor.end)
            json_malformed(state);
        char ch = *cursor.at++;
        if (ch == '"')
            break;
        if (ch != '\\') {
            *out++ = ch;
            continue;
        }
        if (cursor.at >= cursor.end)
            json_malformed(state);
        ch = *cursor.at++;
        switch (ch) {
        case 'b':
            *out++ = '\b';
            break;
        case 'f':
            *out++ = '\f';
            break;
        case 'n':
            *out++ = '\n';
            break;
        case 'r':
            *out++ = '\r';
            break;
        case 't':
            *out++ = '\t';
            break;
        case 'u': {
            unsigned code = json_hex4(state, cursor);
            if (code >= 0xD800 && code <= 0xDBFF && cursor.end - cursor.at >= 6 && cursor.at[0] == '\\' &&
                cursor.at[1] == 'u') {
                cursor.at += 2;
                const unsigned low = json_hex4(state, cursor);
                code = 0x10000 + ((code - 0xD800) << 10) + (low - 0xDC00);
            }
            if (code < 0x80) {
                *out++ = static_cast<char>(code);
            } else if (code < 0x800) {
                *out++ = static_cast<char>(0xC0 | (code >> 6));
                *out++ = static_cast<char>(0x80 | (code & 0x3F));
            } else if (code < 0x10000) {
                *out++ = static_cast<char>(0xE0 | (code >> 12));
                *out++ = static_cast<char>(0x80 | ((code >> 6) & 0x3F));
                *out++ = static_cast<char>(0x80 | (code & 0x3F));
            } else {
                *out++ = static_cast<char>(0xF0 | (code >> 18));
                *out++ = static_cast<char>(0x80 | ((code >> 12) & 0x3F));
                *out++ = static_cast<char>(0x80 | ((code >> 6) & 0x3F));
                *out++ = static_cast<char>(0x80 | (code & 0x3F));
            }
            break;
        }
        default:
            *out++ = ch;
        }
    }
    lua_pushlstring(state, begin, static_cast<size_t>(out - begin));
}
void json_push_value(lua_State* state, JsonCursor& cursor, int depth) {
    luaL_checkstack(state, 4, "result nesting");
    json_skip_space(cursor);
    if (depth > 64 || cursor.at >= cursor.end)
        json_malformed(state);
    const char first = *cursor.at;
    if (first == '{' || first == '[') {
        const char close = first == '{' ? '}' : ']';
        ++cursor.at;
        lua_newtable(state);
        lua_Integer index = 0;
        json_skip_space(cursor);
        if (cursor.at < cursor.end && *cursor.at == close) {
            ++cursor.at;
            return;
        }
        for (;;) {
            if (first == '{') {
                json_skip_space(cursor);
                json_push_string(state, cursor);
                json_skip_space(cursor);
                if (cursor.at >= cursor.end || *cursor.at++ != ':')
                    json_malformed(state);
                json_push_value(state, cursor, depth + 1);
                lua_rawset(state, -3);
            } else {
                json_push_value(state, cursor, depth + 1);
                lua_rawseti(state, -2, ++index);
            }
            json_skip_space(cursor);
            if (cursor.at >= cursor.end)
                json_malformed(state);
            const char next = *cursor.at++;
            if (next == close)
                return;
            if (next != ',')
                json_malformed(state);
        }
    }
    if (first == '"') {
        json_push_string(state, cursor);
        return;
    }
    const auto remaining = static_cast<size_t>(cursor.end - cursor.at);
    if (remaining >= 4 && !std::memcmp(cursor.at, "true", 4)) {
        cursor.at += 4;
        lua_pushboolean(state, 1);
    } else if (remaining >= 5 && !std::memcmp(cursor.at, "false", 5)) {
        cursor.at += 5;
        lua_pushboolean(state, 0);
    } else if (remaining >= 4 && !std::memcmp(cursor.at, "null", 4)) {
        cursor.at += 4;
        lua_pushnil(state);
    } else {

        char* number_end = cursor.at;
        while (number_end < cursor.end &&
               ((*number_end >= '0' && *number_end <= '9') || *number_end == '-' || *number_end == '+' ||
                *number_end == '.' || *number_end == 'e' || *number_end == 'E'))
            ++number_end;
        if (number_end == cursor.at)
            json_malformed(state);
        const bool fractional = std::memchr(cursor.at, '.', static_cast<size_t>(number_end - cursor.at)) ||
                                std::memchr(cursor.at, 'e', static_cast<size_t>(number_end - cursor.at)) ||
                                std::memchr(cursor.at, 'E', static_cast<size_t>(number_end - cursor.at));
        errno = 0;
        char* parsed{};
        const long long integer = fractional ? 0 : std::strtoll(cursor.at, &parsed, 10);
        if (!fractional && errno == 0 && parsed == number_end) {
            lua_pushinteger(state, static_cast<lua_Integer>(integer));
        } else {
            const double number = std::strtod(cursor.at, &parsed);
            if (parsed != number_end)
                json_malformed(state);
            lua_pushnumber(state, number);
        }
        cursor.at = number_end;
    }
}
}

struct LuaMod::Impl {
    lua_State* vm{};
    LuaMetadata metadata;
    std::string error;
    IF_Api api{};
    IF_Owner owner{};
    int initialize_ref{LUA_NOREF}, poll_ref{LUA_NOREF};
    bool loaded{}, attempted{}, initialized{}, failed{};
    const char* source{};
    size_t source_size{};
    const char* chunk{};
    IF_String descriptor_id{}, descriptor_name{};
    int32_t descriptor_priority{};

    std::recursive_mutex mutex;
    std::map<IF_Callback, int> callbacks;

    std::map<IF_Callback, std::string> callback_errors;

    struct Context {
        Impl* mod;
        IF_Context handle;
    };
    struct Property {
        Impl* mod;
        IF_Property handle;
        uint32_t kind;
    };

    struct Request {
        Impl* mod;
        IF_Request handle;
        bool typed_read;
    };

    std::vector<IF_Property> dropped;
    void close_dropped() {
        std::erase_if(dropped, [this](IF_Property handle) {
            if (api.property_close(owner, handle) != IF_REVISION_CONFLICT)
                return true;
            IF_PropertyState state{};
            state.size = sizeof(state);
            const auto code = api.property_get(owner, handle, &state, nullptr, nullptr);

            return (code != IF_OK && code != IF_LIMIT_EXCEEDED) || !state.removing;
        });
    }

    ~Impl() {

        for (const auto& [handle, function] : callbacks)
            if (api.callback_unregister)
                (void)api.callback_unregister(owner, handle);
        if (vm)
            lua_close(vm);
    }
    static Impl* context(lua_State* state) {
        return static_cast<Impl*>(lua_touserdata(state, lua_upvalueindex(1)));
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
            const char* message = lua_type(vm, -1) == LUA_TSTRING ? lua_tostring(vm, -1)
                                                                  : "Lua callback raised a non-string error";
            fail(message);
            lua_settop(vm, 0);
            return false;
        }
        return true;
    }
    static Property* property(lua_State* state) {
        auto* value = static_cast<Property*>(luaL_testudata(state, 1, property_type));
        if (!value) {
            api_error(state, IF_TYPE_MISMATCH, "expected property userdata");
            return nullptr;
        }
        if (!value->handle) {
            api_error(state, IF_INVALID_HANDLE, "closed property");
            return nullptr;
        }
        return value;
    }
    static int open(lua_State* state) {
        auto* mod = context(state);
        if (!lua_istable(state, 1))
            return api_error(state, IF_TYPE_MISMATCH, "property specification");
        IF_PropertySpec spec{};
        spec.size = sizeof(spec);
        spec.target.provider = string_field(state, 1, "provider");
        if (!((spec.target.provider.length == 13 &&
               !std::memcmp(spec.target.provider.data, "unreal.object", 13)) ||
              (spec.target.provider.length == 23 &&
               !std::memcmp(spec.target.provider.data, "unreal.table_definition", 23)) ||
              (spec.target.provider.length == 25 &&
               !std::memcmp(spec.target.provider.data, "unreal.message_definition", 25))))
            return api_error(state, IF_PROVIDER_UNKNOWN, "property provider");
        spec.target.object_path = string_field(state, 1, "object");
        spec.target.row = string_field(state, 1, "row", true);
        spec.target.class_guard = string_field(state, 1, "class", true);
        spec.property = string_field(state, 1, "path");
        spec.kind = kind_named(string_field(state, 1, "kind"));
        if (spec.kind == UINT32_MAX)
            return api_error(state, IF_TYPE_MISMATCH, "property kind");
        if (spec.target.provider.length != 13 && spec.kind != IF_STRING)
            return api_error(state, IF_TYPE_MISMATCH, "definition requires string import text");

        auto* binding = static_cast<Property*>(lua_newuserdatauv(state, sizeof(Property), 0));
        *binding = {mod, 0, spec.kind};
        luaL_setmetatable(state, property_type);
        uint32_t code{};
        try {
            code = mod->api.property_open(mod->owner, &spec, &binding->handle);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK)
            return api_error(state, code, "property.open");
        return 1;
    }
    static int set(lua_State* state) {
        auto* binding = property(state);
        const auto value = value_arg(state, 2, binding->kind);
        const auto flags = flags_arg(state, 3);
        uint32_t code{};
        try {
            code = binding->mod->api.property_set(binding->mod->owner, binding->handle, &value, flags, 0);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK)
            return api_error(state, code, "property.set");
        return 0;
    }
    static int get(lua_State* state) {
        auto* binding = property(state);
        IF_PropertyState snapshot{};
        snapshot.size = sizeof(snapshot);
        uint32_t code{};
        try {
            code = binding->mod->api.property_get(binding->mod->owner, binding->handle, &snapshot, nullptr,
                                                  nullptr);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK && code != IF_LIMIT_EXCEEDED)
            return api_error(state, code, "property.get");
        void* initial_payload{};
        void* current_payload{};
        const int payload_stack = lua_gettop(state);
        for (;;) {
            if (!snapshot.initial.payload_size && !snapshot.current.payload_size) {
                if (code != IF_OK)
                    return api_error(state, code, "property.get");
                break;
            }
            if (snapshot.initial.payload_size > std::numeric_limits<size_t>::max() ||
                snapshot.current.payload_size > std::numeric_limits<size_t>::max())
                return api_error(state, IF_LIMIT_EXCEEDED, "property.get payload size");
            initial_payload =
                snapshot.initial.payload_size
                    ? lua_newuserdatauv(state, static_cast<size_t>(snapshot.initial.payload_size), 0)
                    : nullptr;
            current_payload =
                snapshot.current.payload_size
                    ? lua_newuserdatauv(state, static_cast<size_t>(snapshot.current.payload_size), 0)
                    : nullptr;
            IF_CopyBuffer initial_buffer{initial_payload, snapshot.initial.payload_size};
            IF_CopyBuffer current_buffer{current_payload, snapshot.current.payload_size};
            try {
                code = binding->mod->api.property_get(binding->mod->owner, binding->handle, &snapshot,
                                                      &initial_buffer, &current_buffer);
            } catch (...) {
                code = IF_INTERNAL;
            }
            if (code == IF_LIMIT_EXCEEDED) {

                lua_settop(state, payload_stack);
                continue;
            }
            if (code != IF_OK)
                return api_error(state, code, "property.get");
            break;
        }
        lua_createtable(state, 0, 12);
        integer_field(state, "read_state", snapshot.read_state);
        integer_field(state, "read_error", snapshot.read_error);
        bool_field(state, "has_initial", snapshot.has_initial != 0);
        bool_field(state, "has_current", snapshot.has_current != 0);
        bool_field(state, "has_intent", snapshot.has_intent != 0);
        bool_field(state, "removing", snapshot.removing != 0);
        unsigned_field(state, "revision", snapshot.revision);
        unsigned_field(state, "read_generation", snapshot.read_generation);
        if (snapshot.has_initial) {
            push_read(state, snapshot.initial, initial_payload);
            lua_setfield(state, -2, "initial");
        }
        if (snapshot.has_current) {
            push_read(state, snapshot.current, current_payload);
            lua_setfield(state, -2, "current");
        }
        push_status(state, snapshot.edit);
        lua_setfield(state, -2, "edit");
        push_status(state, snapshot.acknowledgement);
        lua_setfield(state, -2, "acknowledgement");
        return 1;
    }
    static int refresh(lua_State* state) {
        auto* binding = property(state);
        uint32_t code{};
        try {
            code = binding->mod->api.property_refresh(binding->mod->owner, binding->handle);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK)
            return api_error(state, code, "property.refresh");
        return 0;
    }
    static int reset(lua_State* state) {
        auto* binding = property(state);
        const auto flags = flags_arg(state, 2);
        uint32_t code{};
        try {
            code = binding->mod->api.property_reset(binding->mod->owner, binding->handle, flags, 0);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK)
            return api_error(state, code, "property.reset");
        return 0;
    }
    static int remove(lua_State* state) {
        auto* binding = property(state);
        uint32_t code{};
        try {
            code = binding->mod->api.property_remove(binding->mod->owner, binding->handle);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK)
            return api_error(state, code, "property.remove");
        return 0;
    }
    static int close(lua_State* state) {
        auto* binding = property(state);
        uint32_t code{};
        try {
            code = binding->mod->api.property_close(binding->mod->owner, binding->handle);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK)
            return api_error(state, code, "property.close");
        binding->handle = 0;
        return 0;
    }

    static int property_gc(lua_State* state) {
        auto* binding = static_cast<Property*>(luaL_testudata(state, 1, property_type));
        if (!binding || !binding->handle)
            return 0;
        const auto handle = binding->handle;
        binding->handle = 0;
        try {
            if (binding->mod->api.property_close(binding->mod->owner, handle) == IF_REVISION_CONFLICT)
                binding->mod->dropped.push_back(handle);
        } catch (...) {
        }
        return 0;
    }
    static int resume(lua_State* state) {
        auto* binding = property(state);
        const auto observed = value_arg(state, 2, binding->kind);
        uint32_t code{};
        try {
            code = binding->mod->api.property_resume(binding->mod->owner, binding->handle, &observed);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK)
            return api_error(state, code, "property.resume");
        return 0;
    }
    static int log(lua_State* state) {
        auto* mod = context(state);
        const auto message = string_arg(state, 1);
        bool thrown{};
        try {
            mod->api.log(mod->owner, 1, message);
        } catch (...) {
            thrown = true;
        }
        if (thrown)
            return api_error(state, IF_INTERNAL, "log");
        return 0;
    }

    static int subscribe(lua_State* state) {
        auto* mod = context(state);
        uint32_t kinds{};
        for (int index = 1; index <= lua_gettop(state); ++index) {
            const auto name = string_arg(state, index);
            if (name.length == 5 && !std::memcmp(name.data, "table", 5))
                kinds |= IF_EVENT_TABLE_PUBLICATION;
            else if (name.length == 4 && !std::memcmp(name.data, "tbcr", 4))
                kinds |= IF_EVENT_TBCR_PUBLICATION;
            else
                return api_error(state, IF_INVALID_ARGUMENT, "event kind must be \"table\" or \"tbcr\"");
        }
        if (!mod->api.event_subscribe)
            return api_error(state, IF_CAPABILITY_UNAVAILABLE, "subscribe");
        uint32_t code{};
        try {
            code = mod->api.event_subscribe(mod->owner, kinds);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK)
            return api_error(state, code, "subscribe");
        return 0;
    }

    static int next_event(lua_State* state) {
        auto* mod = context(state);
        if (!mod->api.event_read)
            return api_error(state, IF_CAPABILITY_UNAVAILABLE, "next_event");
        IF_Event event{};
        event.size = sizeof(event);
        uint32_t code{};
        try {
            code = mod->api.event_read(mod->owner, &event, nullptr);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code == IF_NOT_FOUND) {
            lua_pushnil(state);
            return 1;
        }
        if (code != IF_LIMIT_EXCEEDED || event.payload_size > std::numeric_limits<size_t>::max())
            return api_error(state, code == IF_OK ? IF_INTERNAL : code, "next_event");

        void* asset = lua_newuserdatauv(state, static_cast<size_t>(event.payload_size), 0);
        IF_CopyBuffer buffer{asset, event.payload_size};
        try {
            code = mod->api.event_read(mod->owner, &event, &buffer);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK)
            return api_error(state, code, "next_event");
        lua_createtable(state, 0, 7);
        lua_pushstring(state, event.kind == IF_EVENT_TBCR_PUBLICATION ? "tbcr" : "table");
        lua_setfield(state, -2, "kind");
        lua_pushlstring(state, static_cast<const char*>(asset), static_cast<size_t>(event.payload_size));
        lua_setfield(state, -2, "asset");
        integer_field(state, "state", event.state);
        integer_field(state, "error", event.error);
        unsigned_field(state, "application", event.application);
        unsigned_field(state, "sequence", event.sequence);
        text_field(state, "message", event.message, sizeof(event.message));
        return 1;
    }

    static Request* new_request(lua_State* state, Impl* mod, bool typed_read) {
        auto* request = static_cast<Request*>(lua_newuserdatauv(state, sizeof(Request), 0));
        *request = {mod, 0, typed_read};
        luaL_setmetatable(state, request_type);
        return request;
    }

    static int read(lua_State* state) {
        auto* mod = context(state);
        if (!lua_istable(state, 1))
            return api_error(state, IF_TYPE_MISMATCH, "read specification");
        if (!mod->api.read || !mod->api.status || !mod->api.copy_read || !mod->api.release)
            return api_error(state, IF_CAPABILITY_UNAVAILABLE, "read");
        IF_Target target{};
        target.provider = string_field(state, 1, "provider");
        target.object_path = string_field(state, 1, "object");
        target.row = string_field(state, 1, "row", true);
        target.class_guard = string_field(state, 1, "class", true);
        const auto path = string_field(state, 1, "path");
        auto* request = new_request(state, mod, true);
        uint32_t code{};
        try {
            code = mod->api.read(mod->owner, &target, path, &request->handle);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK)
            return api_error(state, code, "read");
        return 1;
    }

    static int search(lua_State* state) {
        auto* mod = context(state);
        if (!lua_istable(state, 1))
            return api_error(state, IF_TYPE_MISMATCH, "search specification");
        if (!mod->api.object_search || !mod->api.status || !mod->api.copy_read || !mod->api.release)
            return api_error(state, IF_CAPABILITY_UNAVAILABLE, "search");
        IF_ObjectQuery query{};
        query.size = sizeof(query);
        query.path_contains = string_field(state, 1, "path", true);
        query.class_path = string_field(state, 1, "class", true);
        query.start_index = static_cast<uint32_t>(unsigned_option(state, 1, "start", 0, UINT32_MAX));
        query.scan_limit = static_cast<uint32_t>(unsigned_option(state, 1, "scan", 4096, UINT32_MAX));
        query.result_limit = static_cast<uint32_t>(unsigned_option(state, 1, "limit", 16, UINT32_MAX));
        raw_field(state, 1, "defaults");
        if (lua_toboolean(state, -1))
            query.flags |= IF_OBJECT_QUERY_INCLUDE_DEFAULTS;
        lua_pop(state, 1);
        auto* request = new_request(state, mod, false);
        uint32_t code{};
        try {
            code = mod->api.object_search(mod->owner, &query, &request->handle);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK)
            return api_error(state, code, "search");
        return 1;
    }

    static IF_InvokeSpec invoke_spec(lua_State* state, int table) {
        if (!lua_istable(state, table)) {
            api_error(state, IF_TYPE_MISMATCH, "invoke specification");
            return {};
        }
        table = lua_absindex(state, table);
        IF_InvokeSpec spec{};
        spec.size = sizeof(spec);
        spec.target.provider = {"unreal.object", 13};
        spec.target.object_path = string_field(state, table, "object");
        spec.target.row = string_field(state, table, "row", true);
        spec.target.class_guard = string_field(state, table, "class", true);
        spec.function = string_field(state, table, "name");
        spec.arguments = json_object_field(state, table, "arguments", true);
        spec.expected_properties = json_object_field(state, table, "expect", false);
        raw_field(state, table, "index");
        raw_field(state, table, "serial");
        if (lua_isnil(state, -1) != lua_isnil(state, -2)) {
            api_error(state, IF_INVALID_ARGUMENT, "give both index and serial, or neither");
            return {};
        }
        const bool identity = !lua_isnil(state, -1);
        lua_pop(state, 2);
        if (identity) {
            spec.flags |= IF_INVOKE_EXPECT_IDENTITY;
            spec.expected_object_index = unsigned_option(state, table, "index", 0, LUA_MAXINTEGER);
            spec.expected_object_serial = unsigned_option(state, table, "serial", 0, LUA_MAXINTEGER);
        }
        return spec;
    }

    static int invoke_function(lua_State* state) {
        auto* mod = context(state);
        if (!mod->api.invoke || !mod->api.status || !mod->api.copy_read || !mod->api.release)
            return api_error(state, IF_CAPABILITY_UNAVAILABLE, "invoke");
        const auto spec = invoke_spec(state, 1);
        auto* request = new_request(state, mod, false);
        uint32_t code{};
        try {
            code = mod->api.invoke(mod->owner, &spec, &request->handle);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK)
            return api_error(state, code, "invoke");
        return 1;
    }

    static int request_get(lua_State* state) {
        auto* request = static_cast<Request*>(luaL_testudata(state, 1, request_type));
        if (!request)
            return api_error(state, IF_TYPE_MISMATCH, "expected request");
        if (!request->handle)
            return api_error(state, IF_INVALID_HANDLE, "request was already read or closed");
        return request_result(state, request);
    }

    static int request_result(lua_State* state, Request* request) {
        auto& api = request->mod->api;
        const auto owner = request->mod->owner;
        IF_Status status{};
        status.size = sizeof(status);
        uint32_t code{};
        try {
            code = api.status(owner, request->handle, IF_STATUS_SUMMARY, &status);
        } catch (...) {
            code = IF_INTERNAL;
        }
        if (code != IF_OK)
            return api_error(state, code, "request.get");
        if (!status.settled) {
            lua_pushnil(state);
            return 1;
        }
        push_status(state, status);
        const int result = lua_gettop(state);
        IF_ReadResult read{};
        read.size = sizeof(read);
        try {
            code = api.copy_read(owner, request->handle, &read, nullptr);
        } catch (...) {
            code = IF_INTERNAL;
        }

        if (code == IF_OK || code == IF_LIMIT_EXCEEDED) {
            if (read.payload_size >= std::numeric_limits<size_t>::max())
                return api_error(state, IF_LIMIT_EXCEEDED, "request.get payload size");
            const auto size = static_cast<size_t>(read.payload_size);

            char* payload = static_cast<char*>(lua_newuserdatauv(state, size + 1, 0));
            payload[size] = 0;
            if (size) {
                IF_CopyBuffer buffer{payload, read.payload_size};
                try {
                    code = api.copy_read(owner, request->handle, &read, &buffer);
                } catch (...) {
                    code = IF_INTERNAL;
                }
                if (code != IF_OK)
                    return api_error(state, code, "request.get");
            }
            if (request->typed_read) {
                push_read(state, read, payload);
                lua_getfield(state, -1, "value");
            } else {
                JsonCursor cursor{payload, payload + size};
                json_push_value(state, cursor, 0);
            }
            lua_setfield(state, result, "value");
        }
        try {
            api.release(owner, request->handle);
        } catch (...) {
        }
        request->handle = 0;
        lua_settop(state, result);
        return 1;
    }

    static int request_close(lua_State* state) {
        auto* request = static_cast<Request*>(luaL_testudata(state, 1, request_type));
        if (!request || !request->handle)
            return 0;
        try {
            request->mod->api.cancel(request->mod->owner, request->handle);
            request->mod->api.release(request->mod->owner, request->handle);
        } catch (...) {
        }
        request->handle = 0;
        return 0;
    }

    static int register_callback(lua_State* state) {
        auto* mod = context(state);
        const bool targeted = lua_gettop(state) >= 3;
        const auto point = string_arg(state, 1);
        const auto target = targeted ? string_arg(state, 2) : IF_String{"", 0};
        const int function = targeted ? 3 : 2;
        luaL_checktype(state, function, LUA_TFUNCTION);
        lua_pushvalue(state, function);
        const int reference = luaL_ref(state, LUA_REGISTRYINDEX);
        IF_CallbackSpec spec{sizeof(spec), 0, point, target, run_callback, mod};
        IF_Callback handle{};
        uint32_t code{};
        try {
            code = mod->api.callback_register(mod->owner, &spec, &handle);
            if (code == IF_OK)
                mod->callbacks.emplace(handle, reference);
        } catch (...) {
            if (code == IF_OK && handle)
                (void)mod->api.callback_unregister(mod->owner, handle);
            code = IF_INTERNAL;
        }
        if (code != IF_OK) {
            luaL_unref(state, LUA_REGISTRYINDEX, reference);
            return api_error(state, code, "register");
        }
        lua_pushinteger(state, static_cast<lua_Integer>(handle));
        return 1;
    }

    static int unregister_callback(lua_State* state) {
        auto* mod = context(state);
        const auto found = mod->callbacks.find(static_cast<IF_Callback>(luaL_checkinteger(state, 1)));
        if (found == mod->callbacks.end())
            return api_error(state, IF_INVALID_HANDLE, "unregister");
        const auto code = mod->api.callback_unregister(mod->owner, found->first);
        luaL_unref(state, LUA_REGISTRYINDEX, found->second);
        mod->callback_errors.erase(found->first);
        mod->callbacks.erase(found);
        if (code != IF_OK)
            return api_error(state, code, "unregister");
        return 0;
    }

    static uint32_t IF_CALL run_callback(IF_Context handle, IF_Callback callback, void* user_data) {
        auto* mod = static_cast<Impl*>(user_data);
        try {
            std::scoped_lock lock(mod->mutex);
            const auto found = mod->callbacks.find(callback);
            if (found == mod->callbacks.end())
                return IF_OK;
            if (mod->failed || !mod->vm)
                return IF_CANCELLED_ERROR;
            if (!lua_checkstack(mod->vm, 4))
                return IF_LIMIT_EXCEEDED;
            const int top = lua_gettop(mod->vm);
            lua_pushcfunction(mod->vm, callback_chunk);
            lua_pushlightuserdata(mod->vm, mod);
            lua_pushinteger(mod->vm, found->second);
            lua_pushinteger(mod->vm, static_cast<lua_Integer>(handle));
            if (lua_pcall(mod->vm, 3, 0, 0) == LUA_OK) {
                mod->callback_errors.erase(callback);
                return IF_OK;
            }
            const char* message = lua_type(mod->vm, -1) == LUA_TSTRING ? lua_tostring(mod->vm, -1)
                                                                       : "callback raised a non-string error";
            const std::string line = std::string("callback error: ") + message;
            lua_settop(mod->vm, top);
            if (mod->callbacks.contains(callback) &&
                std::exchange(mod->callback_errors[callback], line) == line)
                return IF_INTERNAL;
            mod->api.log(mod->owner, 2, {line.data(), static_cast<uint32_t>(line.size())});
            return IF_INTERNAL;
        } catch (...) {
            return IF_INTERNAL;
        }
    }
    static int callback_chunk(lua_State* state) {
        auto* mod = static_cast<Impl*>(lua_touserdata(state, 1));
        const auto reference = static_cast<int>(lua_tointeger(state, 2));
        const auto handle = static_cast<IF_Context>(lua_tointeger(state, 3));
        lua_rawgeti(state, LUA_REGISTRYINDEX, reference);
        auto* context = static_cast<Context*>(lua_newuserdatauv(state, sizeof(Context), 0));
        *context = {mod, handle};
        luaL_setmetatable(state, context_type);
        lua_call(state, 1, 0);
        return 0;
    }
    static Context* call_context(lua_State* state) {
        auto* context = static_cast<Context*>(luaL_testudata(state, 1, context_type));
        if (!context)
            api_error(state, IF_TYPE_MISMATCH, "expected callback context");
        return context;
    }

    static IF_Value context_value(lua_State* state, int index) {
        if (!lua_isnoneornil(state, index + 1)) {
            const auto kind = kind_named(string_arg(state, index + 1));
            if (kind == UINT32_MAX)
                api_error(state, IF_TYPE_MISMATCH, "value kind");
            return value_arg(state, index, kind);
        }
        switch (lua_type(state, index)) {
        case LUA_TBOOLEAN:
            return value_arg(state, index, IF_BOOL);
        case LUA_TNUMBER:
            return value_arg(state, index, lua_isinteger(state, index) ? IF_INT64 : IF_FLOAT64);
        case LUA_TSTRING:
            return value_arg(state, index, IF_STRING);
        default:
            api_error(state, IF_TYPE_MISMATCH, "value needs a kind");
            return {};
        }
    }

    static int context_get(lua_State* state) {
        auto* context = call_context(state);
        const auto name = string_arg(state, 2, true);
        auto& api = context->mod->api;
        IF_ReadResult read{};
        read.size = sizeof(read);
        auto code = api.context_get(context->handle, name, &read, nullptr);
        void* payload{};
        if (code == IF_LIMIT_EXCEEDED && read.payload_size < std::numeric_limits<size_t>::max()) {
            payload = lua_newuserdatauv(state, static_cast<size_t>(read.payload_size), 0);
            IF_CopyBuffer buffer{payload, read.payload_size};
            code = api.context_get(context->handle, name, &read, &buffer);
        }
        if (code != IF_OK)
            return api_error(state, code, "context.get");
        push_read(state, read, payload);
        lua_getfield(state, -1, "value");
        return 1;
    }

    static int context_set(lua_State* state) {
        auto* context = call_context(state);
        const auto name = string_arg(state, 2, true);
        const auto value = context_value(state, 3);
        const auto code = context->mod->api.context_set(context->handle, name, &value);
        if (code != IF_OK)
            return api_error(state, code, "context.set");
        return 0;
    }
    static int context_result(lua_State* state) {
        lua_settop(state, 1);
        lua_pushnil(state);
        return context_get(state);
    }
    static int context_set_result(lua_State* state) {
        lua_settop(state, 3);
        lua_pushnil(state);
        lua_insert(state, 2);
        return context_set(state);
    }

    static int context_read(lua_State* state) {
        auto* context = call_context(state);
        luaL_checktype(state, 2, LUA_TTABLE);
        IF_Target target{};
        target.provider = string_field(state, 2, "provider");
        target.object_path = string_field(state, 2, "object");
        target.row = string_field(state, 2, "row", true);
        target.class_guard = string_field(state, 2, "class", true);
        const auto path = string_field(state, 2, "path");
        auto* request = new_request(state, context->mod, true);
        const auto code = context->mod->api.context_read(context->handle, &target, path, &request->handle);
        if (code != IF_OK)
            return api_error(state, code, "context.read");
        return request_result(state, request);
    }

    static int context_invoke(lua_State* state) {
        auto* context = call_context(state);
        const auto spec = invoke_spec(state, 2);
        auto* request = new_request(state, context->mod, false);
        const auto code = context->mod->api.context_invoke(context->handle, &spec, &request->handle);
        if (code != IF_OK)
            return api_error(state, code, "context.invoke");
        return request_result(state, request);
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
        lua_call(state, 0, 1);
        if (!lua_istable(state, -1))
            return luaL_error(state, "descriptor must return a table");
        const int descriptor = lua_absindex(state, -1);
        mod->descriptor_id = string_field(state, descriptor, "id");
        if (!mod->descriptor_id.length)
            return luaL_error(state, "descriptor id must be nonempty");
        mod->descriptor_name = string_field(state, descriptor, "name", true);
        raw_field(state, descriptor, "priority");
        if (!lua_isnil(state, -1)) {
            if (!lua_isinteger(state, -1) || lua_tointeger(state, -1) < INT32_MIN ||
                lua_tointeger(state, -1) > INT32_MAX)
                return luaL_error(state, "descriptor priority must be int32 integer");
            mod->descriptor_priority = static_cast<int32_t>(lua_tointeger(state, -1));
        }
        raw_field(state, descriptor, "initialize");
        if (!lua_isfunction(state, -1))
            return luaL_error(state, "descriptor initialize must be a function");
        mod->initialize_ref = luaL_ref(state, LUA_REGISTRYINDEX);
        raw_field(state, descriptor, "poll");
        if (!lua_isnil(state, -1) && !lua_isfunction(state, -1))
            return luaL_error(state, "descriptor poll must be a function");
        mod->poll_ref = luaL_ref(state, LUA_REGISTRYINDEX);

        lua_pushvalue(state, descriptor);
        lua_setfield(state, LUA_REGISTRYINDEX, "Infinifusion.Descriptor");
        return 0;
    }
    static int initialize_chunk(lua_State* state) {
        auto* mod = static_cast<Impl*>(lua_touserdata(state, 1));
        luaL_newmetatable(state, property_type);
        lua_pushliteral(state, "protected Infinifusion property");
        lua_setfield(state, -2, "__metatable");
        lua_pushcfunction(state, property_gc);
        lua_setfield(state, -2, "__gc");
        lua_newtable(state);
        const luaL_Reg methods[] = {{"set", set},       {"get", get},       {"refresh", refresh},
                                    {"reset", reset},   {"remove", remove}, {"close", close},
                                    {"resume", resume}, {nullptr, nullptr}};
        luaL_setfuncs(state, methods, 0);
        lua_setfield(state, -2, "__index");
        lua_pop(state, 1);
        luaL_newmetatable(state, request_type);
        lua_pushliteral(state, "protected Infinifusion request");
        lua_setfield(state, -2, "__metatable");
        lua_pushcfunction(state, request_close);
        lua_setfield(state, -2, "__gc");
        lua_newtable(state);
        const luaL_Reg request_methods[] = {
            {"get", request_get}, {"close", request_close}, {nullptr, nullptr}};
        luaL_setfuncs(state, request_methods, 0);
        lua_setfield(state, -2, "__index");
        lua_pop(state, 1);
        luaL_newmetatable(state, context_type);
        lua_pushliteral(state, "protected Infinifusion context");
        lua_setfield(state, -2, "__metatable");
        lua_newtable(state);
        const luaL_Reg context_methods[] = {{"get", context_get},       {"set", context_set},
                                            {"result", context_result}, {"set_result", context_set_result},
                                            {"read", context_read},     {"invoke", context_invoke},
                                            {nullptr, nullptr}};
        luaL_setfuncs(state, context_methods, 0);
        lua_setfield(state, -2, "__index");
        lua_pop(state, 1);
        lua_newtable(state);
        lua_pushlightuserdata(state, mod);
        lua_pushcclosure(state, open, 1);
        lua_setfield(state, -2, "property");
        lua_pushlightuserdata(state, mod);
        lua_pushcclosure(state, log, 1);
        lua_setfield(state, -2, "log");
        lua_pushlightuserdata(state, mod);
        lua_pushcclosure(state, subscribe, 1);
        lua_setfield(state, -2, "subscribe");
        lua_pushlightuserdata(state, mod);
        lua_pushcclosure(state, next_event, 1);
        lua_setfield(state, -2, "next_event");
        lua_pushlightuserdata(state, mod);
        lua_pushcclosure(state, read, 1);
        lua_setfield(state, -2, "read");
        lua_pushlightuserdata(state, mod);
        lua_pushcclosure(state, search, 1);
        lua_setfield(state, -2, "search");
        lua_pushlightuserdata(state, mod);
        lua_pushcclosure(state, invoke_function, 1);
        lua_setfield(state, -2, "invoke");
        lua_pushlightuserdata(state, mod);
        lua_pushcclosure(state, register_callback, 1);
        lua_setfield(state, -2, "register");
        lua_pushlightuserdata(state, mod);
        lua_pushcclosure(state, unregister_callback, 1);
        lua_setfield(state, -2, "unregister");
        lua_setglobal(state, "infinifusion");
        lua_rawgeti(state, LUA_REGISTRYINDEX, mod->initialize_ref);
        lua_call(state, 0, 0);
        return 0;
    }
    static int poll_chunk(lua_State* state) {
        auto* mod = static_cast<Impl*>(lua_touserdata(state, 1));
        lua_rawgeti(state, LUA_REGISTRYINDEX, mod->poll_ref);
        lua_call(state, 0, 0);
        return 0;
    }
};

LuaMod::LuaMod() : impl_(std::make_unique<Impl>()) {}
LuaMod::~LuaMod() = default;
const LuaMetadata& LuaMod::metadata() const {
    return impl_->metadata;
}
const std::string& LuaMod::error() const {
    return impl_->error;
}
bool LuaMod::load(std::string_view source, std::string_view chunk_name) {
    try {
        if (impl_->vm || impl_->failed)
            return impl_->fail("Lua descriptor load is allowed once");
        if (chunk_name.find('\0') != std::string_view::npos)
            return impl_->fail("Lua chunk name contains NUL");
        const std::string name(chunk_name);
        impl_->vm = luaL_newstate();
        if (!impl_->vm)
            return impl_->fail("Lua state allocation failed");
        impl_->source = source.data();
        impl_->source_size = source.size();
        impl_->chunk = name.c_str();
        if (!impl_->invoke(Impl::load_chunk))
            return false;
        impl_->metadata.id.assign(impl_->descriptor_id.data, impl_->descriptor_id.length);
        impl_->metadata.name.assign(impl_->descriptor_name.data, impl_->descriptor_name.length);
        impl_->metadata.priority = impl_->descriptor_priority;
        impl_->source = nullptr;
        impl_->chunk = nullptr;
        impl_->loaded = true;
        return true;
    } catch (...) {
        return impl_->fail("Lua descriptor host exception");
    }
}
bool LuaMod::initialize(const IF_Api& api, IF_Owner owner) {
    try {
        std::scoped_lock lock(impl_->mutex);
        if (!impl_->loaded || impl_->failed || impl_->attempted)
            return impl_->fail("Lua mod is unavailable or initialization already attempted");
        impl_->attempted = true;
        if (api.size != sizeof(IF_Api) || api.version != IF_API_VERSION || !owner || !api.log ||
            !api.property_open || !api.property_get || !api.property_set || !api.property_refresh ||
            !api.property_reset || !api.property_remove || !api.property_close || !api.property_resume)
            return impl_->fail("Lua initialization: API error 31 (ABI mismatch)");
        impl_->api = api;
        impl_->owner = owner;
        if (!impl_->invoke(Impl::initialize_chunk))
            return false;
        impl_->initialized = true;
        return true;
    } catch (...) {
        return impl_->fail("Lua initialization host exception");
    }
}
bool LuaMod::poll() {
    try {
        std::scoped_lock lock(impl_->mutex);
        if (!impl_->initialized || impl_->failed)
            return false;
        impl_->close_dropped();
        if (impl_->poll_ref == LUA_REFNIL || impl_->poll_ref == LUA_NOREF)
            return true;
        return impl_->invoke(Impl::poll_chunk);
    } catch (...) {
        return impl_->fail("Lua polling host exception");
    }
}
}
