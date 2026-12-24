#pragma once

#include "infinifusion/api.h"
#include <algorithm>
#include <charconv>
#include <chrono>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <functional>
#include <initializer_list>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace infinifusion::sdk {
inline IF_String text(std::string_view value) {
    if (value.size() > UINT32_MAX)
        throw std::length_error("text exceeds the uint32 input span representation");
    return {value.data(), static_cast<uint32_t>(value.size())};
}
inline IF_Value floating(double value) {
    IF_Value result{};
    result.size = sizeof(result);
    result.kind = IF_FLOAT64;
    result.float_value = value;
    return result;
}
inline IF_Value boolean(bool value) {
    IF_Value result{};
    result.size = sizeof(result);
    result.kind = IF_BOOL;
    result.unsigned_value = value;
    return result;
}
inline IF_Value string(std::string_view value) {
    IF_Value result{};
    result.size = sizeof(result);
    result.kind = IF_STRING;
    result.text = text(value);
    return result;
}

inline IF_Value json(std::string_view value) {
    auto result = string(value);
    result.kind = IF_JSON;
    return result;
}
inline IF_Value integer(int64_t value) {
    IF_Value result{};
    result.size = sizeof(result);
    result.kind = IF_INT64;
    result.signed_value = value;
    return result;
}
inline IF_Value unsigned_integer(uint64_t value) {
    IF_Value result{};
    result.size = sizeof(result);
    result.kind = IF_UINT64;
    result.unsigned_value = value;
    return result;
}

inline std::string_view error_name(uint32_t code) {
    static constexpr std::string_view names[] = {"None",
                                                 "InvalidArgument",
                                                 "DuplicateOwner",
                                                 "StaleToken",
                                                 "UnknownOwner",
                                                 "StaleRevision",
                                                 "RevisionConflict",
                                                 "TypeMismatch",
                                                 "OutOfRange",
                                                 "NotFinite",
                                                 "UnknownEnumSymbol",
                                                 "PathNotFound",
                                                 "AmbiguousPath",
                                                 "GuardMismatch",
                                                 "CapabilityUnavailable",
                                                 "ExpectationFailed",
                                                 "LifetimeUnverifiable",
                                                 "LimitExceeded",
                                                 "QueueFull",
                                                 "WriteFailed",
                                                 "RestoreFailed",
                                                 "ReadFailed",
                                                 "TargetExpired",
                                                 "GroupInvalid",
                                                 "GroupTooLarge",
                                                 "Faulted",
                                                 "Cancelled",
                                                 "NotFound",
                                                 "ProviderUnknown",
                                                 "ExternalChange",
                                                 "InvalidHandle",
                                                 "AbiMismatch",
                                                 "NotReady",
                                                 "Internal"};
    return code < sizeof(names) / sizeof(names[0]) ? names[code] : "Unknown";
}
inline std::string_view state_name(uint32_t state) {
    static constexpr std::string_view names[] = {
        "Accepted",         "WaitingForRuntime", "WaitingForTarget", "Prepared",  "Applied",
        "AlreadyEffective", "Shadowed",          "Rejected",         "Drifted",   "Removing",
        "Removed",          "RestoreFailed",     "TargetExpired",    "Cancelled", "Faulted",
        "OutcomeUnknown",   "Completed"};
    return state < sizeof(names) / sizeof(names[0]) ? names[state] : "Unknown";
}

inline std::string last_message(const IF_Api* api) {
    std::string text;
    uint64_t size{};
    if (!api || !api->last_message || api->last_message(nullptr, &size) != IF_LIMIT_EXCEEDED)
        return text;
    text.resize(static_cast<std::size_t>(size));
    const IF_CopyBuffer buffer{text.data(), size};
    if (api->last_message(&buffer, &size) != IF_OK)
        text.clear();
    return text;
}

inline std::string message_of(const IF_Api* api, const IF_Status& status) {
    auto text = last_message(api);
    return text.empty() ? status.message : text;
}

class Error : public std::runtime_error {
public:
    Error(uint32_t code, const std::string& reason) : std::runtime_error(reason), code_(code) {}
    uint32_t code() const noexcept { return code_; }

private:
    uint32_t code_;
};

inline Error refused(const IF_Api* api, uint32_t code) {
    const auto reason = last_message(api);
    return {code, reason.empty() ? std::string(error_name(code)) : reason};
}

class Value {
public:
    Value(bool value) : json_(value ? "true" : "false") {}
    template <std::integral Integer>
        requires(!std::same_as<Integer, bool>)
    Value(Integer value) : json_(std::to_string(value)) {}
    Value(double value) {
        if (!std::isfinite(value))
            return;
        char text[40];
        const auto end = std::to_chars(text, text + sizeof(text), value).ptr;
        json_.assign(text, end);
        if (json_.find_first_of(".e") == json_.npos)
            json_ += ".0";
    }
    Value(std::string_view value) {
        json_ += '"';
        for (const char c : value) {
            if (c == '"' || c == '\\') {
                json_ += '\\';
                json_ += c;
            } else if (static_cast<unsigned char>(c) < 0x20) {
                static constexpr char hex[] = "0123456789abcdef";
                json_ += "\\u00";
                json_ += hex[c >> 4];
                json_ += hex[c & 15];
            } else
                json_ += c;
        }
        json_ += '"';
    }

    Value(std::nullptr_t) : json_("null") {}
    Value(const char* value) : Value(std::string_view(value)) {}
    Value(const std::string& value) : Value(std::string_view(value)) {}

    const std::string& json() const noexcept { return json_; }

    static Value parse(std::string_view json) {
        Value result;
        result.json_ = trimmed(json);
        return result;
    }

    bool is_null() const noexcept { return json_ == "null"; }

    template <class T> T as() const {
        const auto* end = json_.data() + json_.size();
        if constexpr (std::same_as<T, bool>) {
            if (json_ == "true" || json_ == "false")
                return json_ == "true";
        } else if constexpr (std::same_as<T, std::string>) {
            if (json_.starts_with('"'))
                return unquoted(json_);
        } else {
            static_assert(std::is_arithmetic_v<T>, "a value is read as a bool, a number or a std::string");
            T number{};
            if (const auto read = std::from_chars(json_.data(), end, number);
                read.ec == std::errc{} && read.ptr == end)
                return number;
            if constexpr (std::integral<T>) {
                double real{};
                if (const auto read = std::from_chars(json_.data(), end, real);
                    read.ec == std::errc{} && read.ptr == end && real == std::trunc(real) &&
                    real >= static_cast<double>((std::numeric_limits<T>::min)()) &&
                    real - 1 < static_cast<double>((std::numeric_limits<T>::max)()))
                    return static_cast<T>(real);
            }
        }
        throw Error(IF_TYPE_MISMATCH, shown() + (std::same_as<T, bool>          ? " is not true or false"
                                                 : std::same_as<T, std::string> ? " is not a text"
                                                 : std::integral<T> ? " is not a whole number that fits"
                                                                    : " is not a number that fits"));
    }

    std::optional<Value> find(std::string_view name) const {
        for (auto& [key, value] : fields())
            if (key == name)
                return std::move(value);
        return {};
    }
    Value operator[](std::string_view name) const {
        if (auto value = find(name))
            return *std::move(value);
        throw Error(IF_NOT_FOUND, shown() + " has no " + std::string(name));
    }

    std::vector<std::pair<std::string, Value>> fields() const {
        std::vector<std::pair<std::string, Value>> result;
        each('{', [&](std::string_view key, std::string_view value) {
            result.emplace_back(unquoted(key), parse(value));
        });
        return result;
    }

    std::vector<Value> items() const {
        std::vector<Value> result;
        each('[', [&](std::string_view, std::string_view value) { result.push_back(parse(value)); });
        return result;
    }

private:
    Value() = default;
    static std::string_view trimmed(std::string_view text) {
        const auto first = text.find_first_not_of(" \t\r\n");
        return first == text.npos ? std::string_view{}
                                  : text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
    }

    std::string shown() const { return json_.size() > 60 ? json_.substr(0, 60) + "..." : json_; }

    std::size_t end_of(std::size_t at) const {
        for (int depth = 0; at < json_.size(); ++at) {
            const char c = json_[at];
            if (c == '"')
                for (++at; at < json_.size() && json_[at] != '"'; ++at)
                    at += json_[at] == '\\';
            else if (c == '{' || c == '[')
                ++depth;
            else if (!depth && (c == ',' || c == ':' || c == '}' || c == ']'))
                break;
            else if (c == '}' || c == ']')
                --depth;
        }
        return at < json_.size() ? at : json_.size();
    }

    template <class Take> void each(char open, Take&& take) const {
        if (!json_.starts_with(open))
            throw Error(IF_TYPE_MISMATCH, shown() + (open == '{' ? " is not an object" : " is not a list"));
        const std::string_view text = json_;
        for (std::size_t at = 1; at < text.size();) {
            auto end = end_of(at);
            auto value = trimmed(text.substr(at, end - at));
            std::string_view key;
            if (open == '{' && end < text.size() && text[end] == ':') {
                key = value;
                at = end + 1;
                end = end_of(at);
                value = trimmed(text.substr(at, end - at));
            }
            if (!value.empty())
                take(key, value);
            at = end + 1;
        }
    }
    static void append_utf8(std::string& out, uint32_t code) {
        if (code < 0x80)
            out += static_cast<char>(code);
        else if (code < 0x800) {
            out += static_cast<char>(0xC0 | code >> 6);
            out += static_cast<char>(0x80 | (code & 0x3F));
        } else if (code < 0x10000) {
            out += static_cast<char>(0xE0 | code >> 12);
            out += static_cast<char>(0x80 | (code >> 6 & 0x3F));
            out += static_cast<char>(0x80 | (code & 0x3F));
        } else {
            out += static_cast<char>(0xF0 | code >> 18);
            out += static_cast<char>(0x80 | (code >> 12 & 0x3F));
            out += static_cast<char>(0x80 | (code >> 6 & 0x3F));
            out += static_cast<char>(0x80 | (code & 0x3F));
        }
    }

    static std::string unquoted(std::string_view text) {
        std::string result;
        const auto unit = [&](std::size_t at) {
            uint32_t code{};
            if (at + 4 <= text.size())
                (void)std::from_chars(text.data() + at, text.data() + at + 4, code, 16);
            return code;
        };
        for (std::size_t i = 1; i + 1 < text.size(); ++i) {
            if (text[i] != '\\') {
                result += text[i];
                continue;
            }
            switch (const char c = text[++i]) {
            case 'b':
                result += '\b';
                break;
            case 'f':
                result += '\f';
                break;
            case 'n':
                result += '\n';
                break;
            case 'r':
                result += '\r';
                break;
            case 't':
                result += '\t';
                break;
            case 'u': {
                auto code = unit(i + 1);
                i += 4;
                if (code >= 0xD800 && code < 0xDC00 && text.substr(i + 1).starts_with("\\u")) {
                    code = 0x10000 + ((code - 0xD800) << 10) + (unit(i + 3) - 0xDC00);
                    i += 6;
                }
                append_utf8(result, code);
                break;
            }
            default:
                result += c;
            }
        }
        return result;
    }
    friend Value object(std::initializer_list<std::pair<std::string_view, Value>>);
    friend Value list(std::initializer_list<Value>);
    std::string json_;
};

inline Value object(std::initializer_list<std::pair<std::string_view, Value>> fields) {
    Value result;
    result.json_ = "{";
    for (const auto& [name, value] : fields) {
        if (value.json_.empty())
            return {};
        if (result.json_.size() > 1)
            result.json_ += ',';
        result.json_ += Value(name).json_ + ':' + value.json_;
    }
    result.json_ += '}';
    return result;
}
inline Value list(std::initializer_list<Value> items) {
    Value result;
    result.json_ = "[";
    for (const auto& item : items) {
        if (item.json_.empty())
            return {};
        if (result.json_.size() > 1)
            result.json_ += ',';
        result.json_ += item.json_;
    }
    result.json_ += ']';
    return result;
}

struct Definition {
    std::string_view service;
    Value description;
};

inline uint32_t define(const IF_Api* api, IF_Owner owner, std::string_view set,
                       const std::vector<Definition>& definitions, IF_Request* request, int64_t order = 0) {
    std::vector<IF_Definition> list;
    list.reserve(definitions.size());
    for (const auto& definition : definitions) {
        if (definition.description.json().empty())
            return IF_NOT_FINITE;
        list.push_back(
            {sizeof(IF_Definition), 0, text(definition.service), text(definition.description.json())});
    }
    const IF_DefinitionSet input{sizeof(input), static_cast<uint32_t>(list.size()), text(set), 0, order,
                                 list.data()};
    if (const auto error = api->define(owner, &input, request); error != IF_OK)
        return error;
    IF_Status status{};
    status.size = sizeof(status);
    if (api->status(owner, *request, IF_STATUS_SUMMARY, &status) == IF_OK && status.state == IF_REJECTED &&
        !status.operation_count)
        return status.error ? status.error : static_cast<uint32_t>(IF_INVALID_ARGUMENT);
    return IF_OK;
}

inline std::string refusal(const IF_Api* api, IF_Owner owner, IF_Request request) {
    IF_Status status{};
    status.size = sizeof(status);
    if (api->status(owner, request, IF_STATUS_SUMMARY, &status) != IF_OK || status.state != IF_REJECTED ||
        status.operation_count)
        return {};
    return (status.definition ? "definition " + std::to_string(status.definition) + ": " : std::string{}) +
           message_of(api, status);
}

struct ReadValue {
    IF_ReadResult metadata{sizeof(IF_ReadResult)};
    std::vector<uint8_t> payload;
};

template <typename Copy>
inline uint32_t copy_value(Copy copy, ReadValue& output) {
    ReadValue copied;
    for (;;) {
        IF_ReadResult metadata{sizeof(IF_ReadResult)};
        const auto queried = copy(&metadata, nullptr);
        if (queried != IF_OK && queried != IF_LIMIT_EXCEEDED)
            return queried;
        if (queried == IF_LIMIT_EXCEEDED && !metadata.payload_size)
            return queried;
        if (metadata.payload_size > copied.payload.max_size())
            return IF_LIMIT_EXCEEDED;
        copied.payload.resize(static_cast<std::size_t>(metadata.payload_size));
        if (metadata.payload_size == 0) {
            copied.metadata = metadata;
            output = std::move(copied);
            return IF_OK;
        }
        IF_CopyBuffer buffer{copied.payload.data(), metadata.payload_size};
        const auto result = copy(&metadata, &buffer);
        if (result == IF_LIMIT_EXCEEDED)
            continue;
        if (result != IF_OK)
            return result;
        if (metadata.payload_size > copied.payload.size())
            return IF_INTERNAL;
        copied.payload.resize(static_cast<std::size_t>(metadata.payload_size));
        copied.metadata = metadata;
        output = std::move(copied);
        return IF_OK;
    }
}

inline uint32_t copy_read(const IF_Api* api, IF_Owner owner, IF_Request request, ReadValue& output) {
    if (!api || !api->copy_read)
        return IF_INVALID_ARGUMENT;
    return copy_value([&](IF_ReadResult* metadata, const IF_CopyBuffer* buffer) {
        return api->copy_read(owner, request, metadata, buffer);
    }, output);
}

inline uint32_t copy_capture(const IF_Api* api, IF_Owner owner, IF_Request request, std::string& output) {
    if (!api || !api->copy_capture)
        return IF_INVALID_ARGUMENT;
    uint32_t copied{};
    uint64_t total{};
    if (const auto error = api->copy_capture(owner, request, 0, nullptr, 0, &copied, &total))
        return error;
    output.resize(static_cast<size_t>(total));
    for (uint64_t at = 0; at < total; at += copied) {
        const auto room = static_cast<uint32_t>(std::min<uint64_t>(total - at, UINT32_MAX));
        if (const auto error =
                api->copy_capture(owner, request, at, output.data() + at, room, &copied, &total))
            return error;
        if (!copied)
            return IF_READ_FAILED;
    }
    return IF_OK;
}

inline uint32_t context_get(const IF_Api* api, IF_Context context, std::string_view name, ReadValue& output) {
    if (!api || !api->context_get)
        return IF_INVALID_ARGUMENT;
    return copy_value([&](IF_ReadResult* metadata, const IF_CopyBuffer* buffer) {
        return api->context_get(context, text(name), metadata, buffer);
    }, output);
}

inline std::string_view text_payload(const ReadValue& value) {
    if (value.metadata.kind != IF_STRING && value.metadata.kind != IF_ENUM && value.metadata.kind != IF_JSON)
        throw std::invalid_argument("read payload is not text");
    if (value.payload.empty())
        return {};
    return {reinterpret_cast<const char*>(value.payload.data()), value.payload.size()};
}

inline std::span<const uint8_t> bytes_payload(const ReadValue& value) {
    if (value.metadata.kind != IF_BYTES)
        throw std::invalid_argument("read payload is not bytes");
    return value.payload;
}

inline std::string_view publication_state_name(uint32_t state) {
    static constexpr std::string_view names[] = {"Waiting", "Applied", "Rejected", "OutcomeUnknown"};
    return state < sizeof(names) / sizeof(names[0]) ? names[state] : "Unknown";
}

class DefinitionLog {
public:
    template <class Name, class Write>
    void update(const IF_Api& api, IF_Owner owner, IF_Request request, std::string_view what, Name&& name,
                Write&& write) {
        IF_Status summary{};
        summary.size = sizeof(summary);
        if (api.status(owner, request, IF_STATUS_SUMMARY, &summary) != IF_OK || !summary.observed)
            return;
        if (request != request_)
            change_ = 0;
        request_ = request;

        auto line = std::string(what) + " " +
                    outcome(summary, summary.operation_count ? "" : message_of(&api, summary)) +
                    " pending=" + std::to_string(summary.pending_count) +
                    " rejected=" + std::to_string(summary.rejected_count);

        if (line == summary_ && summary.change == change_)
            return;
        change_ = summary.change;
        if (line != summary_) {
            summary_ = line;
            write(level(summary), std::string_view(line));
        }
        outcomes_.resize(summary.operation_count);
        std::string before;
        for (uint32_t i = 0; i < summary.operation_count; ++i) {
            IF_Status operation{};
            operation.size = sizeof(operation);
            if (api.status(owner, request, i, &operation) != IF_OK)
                continue;
            const auto said = outcome(operation, message_of(&api, operation));
            const auto seen = std::hash<std::string>{}(said);

            const bool told = outcomes_[i] == seen || (!outcomes_[i] && said == outcome(summary, {}));
            outcomes_[i] = seen;
            if (told)
                continue;
            auto text = std::string(name(operation.definition));
            if (operation.path[0])
                text += std::string(operation.path) + ": ";
            text += said;
            if (text != before)
                write(level(operation), std::string_view(text));
            before = std::move(text);
        }
    }

private:
    static uint32_t level(const IF_Status& status) {
        return status.error && status.state != IF_WAITING_TARGET && status.state != IF_WAITING_RUNTIME ? 2u : 1u;
    }
    static std::string outcome(const IF_Status& status, const std::string& message) {
        return "state=" + std::string(state_name(status.state)) +
               " error=" + std::string(error_name(status.error)) + (message.empty() ? "" : " ") + message;
    }
    std::string summary_;
    std::vector<std::size_t> outcomes_;
    IF_Request request_{};
    uint32_t change_{};
};

inline Value value_of(const ReadValue& read) {
    switch (read.metadata.kind) {
    case IF_BOOL:
        return read.metadata.unsigned_value != 0;
    case IF_INT64:
        return read.metadata.signed_value;
    case IF_UINT64:
        return read.metadata.unsigned_value;
    case IF_FLOAT64:
        return read.metadata.float_value;
    case IF_JSON:
        return Value::parse(text_payload(read));
    default:
        return std::string_view(reinterpret_cast<const char*>(read.payload.data()), read.payload.size());
    }
}

template <class Make> ReadValue ask(const IF_Api* api, IF_Owner owner, Make&& make) {
    struct Asked {
        const IF_Api* api;
        IF_Owner owner;
        IF_Request request{};
        ~Asked() {
            if (request)
                (void)api->release(owner, request);
        }
    } asked{api, owner};
    if (const auto code = make(&asked.request); code != IF_OK)
        throw refused(api, code);
    IF_Status status{};
    status.size = sizeof(status);
    if (const auto code = api->status(owner, asked.request, IF_STATUS_SUMMARY, &status); code != IF_OK)
        throw refused(api, code);
    ReadValue answer;
    if (status.error == IF_OK) {
        if (const auto code = copy_read(api, owner, asked.request, answer); code != IF_OK)
            throw refused(api, code);
        return answer;
    }
    std::string reason = refused(api, status.error).what();
    if (copy_read(api, owner, asked.request, answer) == IF_OK && answer.metadata.kind == IF_JSON &&
        text_payload(answer).starts_with("{\"dispatched\":true"))
        reason += " (the function ran)";
    throw Error(status.error, reason);
}

inline bool supports(const IF_Api* api, std::string_view name) {
    uint32_t count{};
    (void)api->capabilities(nullptr, 0, &count);
    std::vector<IF_Capability> list(count);
    return api->capabilities(list.data(), count, &count) == IF_OK &&
           std::any_of(list.begin(), list.end(),
                       [&](const auto& entry) { return entry.supported && name == entry.id; });
}

class Definitions {
public:
    Definitions(const IF_Api* api, IF_Owner owner) : api_(api), owner_(owner) {}
    Definitions(const Definitions&) = delete;
    Definitions& operator=(const Definitions&) = delete;
    ~Definitions() {
        for (const auto& [number, entry] : entries_)
            (void)api_->release(owner_, entry.request);
    }

    uint64_t define(std::string_view service, std::string_view description, std::string_view where = {}) {
        Entry entry;
        entry.service = service;
        submit(last_ + 1, entry, description, where);
        entries_.emplace(last_ + 1, std::move(entry));
        return ++last_;
    }

    void replace(uint64_t number, std::string_view description, std::string_view where = {}) {
        submit(number, at(number), description, where);
    }

    void remove(uint64_t number) {
        auto& entry = at(number);
        IF_Request request{};
        if (const auto code = api_->remove_set(owner_, text(set_of(number)), &request); code != IF_OK)
            throw refused(api_, code);
        entry.take(api_, owner_, request);
        entry.removed = true;
    }

    Value state(uint64_t number) const {
        const auto request = at(number).request;
        IF_Status status{};
        status.size = sizeof(status);
        if (const auto code = api_->status(owner_, request, IF_STATUS_SUMMARY, &status); code != IF_OK)
            throw refused(api_, code);
        auto json = "{\"state\":" + Value(state_name(status.state)).json() + ",\"changes\":[";
        const auto count = status.operation_count;
        for (uint32_t i = 0; i < count && api_->status(owner_, request, i, &status) == IF_OK; ++i) {
            const auto message = message_of(api_, status);
            json += (i ? ",{\"path\":" : "{\"path\":") + Value(status.path).json();
            json += ",\"state\":" + Value(state_name(status.state)).json();
            if (status.error)
                json += ",\"error\":" + Value(error_name(status.error)).json();
            if (!message.empty())
                json += ",\"message\":" + Value(message).json();
            json += '}';
        }
        return Value::parse(json + "]}");
    }

    void report() {
        for (auto it = entries_.begin(); it != entries_.end();)
            if (report(it->second)) {
                (void)api_->release(owner_, it->second.request);
                it = entries_.erase(it);
            } else
                ++it;
    }

private:
    struct Entry {
        std::string service, label;
        IF_Request request{};
        DefinitionLog log;
        bool admitted{}, removed{};
        void take(const IF_Api* api, IF_Owner owner, IF_Request next) {
            if (request)
                (void)api->release(owner, request);
            request = next;
        }
    };

    bool report(Entry& entry) {
        IF_Status status{};
        status.size = sizeof(status);
        if (api_->status(owner_, entry.request, IF_STATUS_SUMMARY, &status) != IF_OK)
            return false;
        const bool refused =
            status.observed && !status.operation_count &&
            (status.state == IF_REJECTED || status.state == IF_CANCELLED || status.state == IF_FAULTED);
        if (refused && !entry.admitted && !entry.removed)
            throw Error(status.error, entry.label + ": " + message_of(api_, status));
        entry.admitted |= status.observed && !refused;
        entry.log.update(
            *api_, owner_, entry.request, entry.label,
            [&](uint32_t definition) { return entry.label + (definition ? ": " : ": removal "); },
            [&](uint32_t level, std::string_view line) { api_->log(owner_, level, text(line)); });
        return entry.removed && status.settled;
    }
    static std::string set_of(uint64_t number) { return "definition:" + std::to_string(number); }
    const Entry& at(uint64_t number) const {
        const auto found = entries_.find(number);
        if (found == entries_.end() || found->second.removed)
            throw Error(IF_NOT_FOUND, "this definition was removed");
        return found->second;
    }
    Entry& at(uint64_t number) { return const_cast<Entry&>(std::as_const(*this).at(number)); }
    void submit(uint64_t number, Entry& entry, std::string_view description, std::string_view where) {
        if (description.empty())
            throw Error(IF_NOT_FINITE, "the description holds a number that is not finite");
        if (description.size() > UINT32_MAX)
            throw Error(IF_LIMIT_EXCEEDED, "the description is larger than 4 GiB");
        if (entry.request)
            (void)report(entry);
        const auto set = set_of(number);
        const IF_Definition definition{sizeof(definition), 0, text(entry.service), text(description)};
        const IF_DefinitionSet input{sizeof(input), 1, text(set), 0, static_cast<int64_t>(number),
                                     &definition};
        IF_Request request{};
        if (const auto code = api_->define(owner_, &input, &request); code != IF_OK)
            throw refused(api_, code);
        IF_Status status{};
        status.size = sizeof(status);
        if (api_->status(owner_, request, IF_STATUS_SUMMARY, &status) == IF_OK && status.settled &&
            status.state == IF_REJECTED && !status.operation_count) {
            const auto error = refused(api_, status.error);
            (void)api_->release(owner_, request);
            throw error;
        }
        entry.take(api_, owner_, request);
        entry.label = (where.empty() ? std::string{} : std::string(where) + ": ") + entry.service;
    }
    const IF_Api* api_;
    IF_Owner owner_;
    std::map<uint64_t, Entry> entries_;
    uint64_t last_{};
};

class Context {
public:
    Context(const IF_Api* api, IF_Owner owner, IF_Context handle)
        : api_(api), owner_(owner), handle_(handle) {}

    Value operator[](std::string_view name) const {
        ReadValue value;
        if (const auto code = context_get(api_, handle_, name, value); code != IF_OK)
            throw named(name, refused(api_, code));
        return value_of(value);
    }

    void set(std::string_view name, const Value& value) const {
        const auto& json = value.json();
        const char first = json.empty() ? '\0' : json.front();
        std::string held;
        IF_Value input{};
        if (first == '{' || first == '[' || first == 'n')
            input = sdk::json(json);
        else if (first == 't' || first == 'f')
            input = boolean(first == 't');
        else if (first == '"')
            input = string(held = value.as<std::string>());
        else if (json.find_first_of(".eE") != json.npos || json.empty())
            input = floating(json.empty() ? std::numeric_limits<double>::quiet_NaN() : value.as<double>());
        else if (int64_t whole{};
                 std::from_chars(json.data(), json.data() + json.size(), whole).ec == std::errc{})
            input = integer(whole);
        else
            input = unsigned_integer(value.as<uint64_t>());
        if (const auto code = api_->context_set(handle_, text(name), &input); code != IF_OK)
            throw named(name, refused(api_, code));
    }

    template <class... Values> Value call(std::string_view function, const Values&... inputs) const {
        const auto dot = function.find_last_of(".:");
        if (dot == function.npos)
            throw Error(IF_INVALID_ARGUMENT,
                        std::string(function) + " is not a function such as smtvv.map_data.GetMapID");
        return invoke(function, function.substr(0, dot), function.substr(dot + 1), list({Value(inputs)...}));
    }

    Value object_get(std::string_view path, std::string_view property) const {
        return read("unreal.object", path, property);
    }
    template <class... Values>
    Value object_call(std::string_view path, std::string_view function, const Values&... inputs) const {
        return invoke(std::string(path) + ":" + std::string(function), path, function,
                      list({Value(inputs)...}));
    }
    struct Objects {
        std::string_view class_path{}, path{};
        bool defaults{};
    };
    std::vector<std::string> object_find(const Objects& wanted) const {
        IF_ObjectQuery query{};
        query.size = sizeof(query);
        query.flags = wanted.defaults ? IF_OBJECT_QUERY_INCLUDE_DEFAULTS : 0;
        query.scan_limit = query.result_limit = UINT32_MAX;
        query.path_contains = text(wanted.path);
        query.class_path = text(wanted.class_path);
        std::vector<std::string> paths;
        for (const auto& item : asked("unreal.object.find",
                                      [&](IF_Request* request) {
                                          return api_->context_search(handle_, &query, request);
                                      })["items"]
                                    .items())
            paths.push_back(item["path"].as<std::string>());
        return paths;
    }

    Value console_variable_get(std::string_view name) const { return read("unreal.console_variable", name); }

    Value material_get(std::string_view actor, std::string_view parameter = {}) const {
        return read("unreal.material", actor, "Value", parameter);
    }

    Value unit_get(std::string_view player) const { return read("smtvv.unit", player); }
    Value unit_get(int nkm_index) const { return unit_get(std::to_string(nkm_index)); }

private:
    static Error named(std::string_view what, const Error& error) {
        return {error.code(), std::string(what) + ": " + error.what()};
    }
    template <class Make> Value asked(std::string_view what, Make&& make) const {
        try {
            return value_of(ask(api_, owner_, make));
        } catch (const Error& error) {
            throw named(what, error);
        }
    }
    Value read(std::string_view service, std::string_view path, std::string_view property = "Value",
               std::string_view row = {}) const {
        const IF_Target target{text(service), text(path), text(row), {}};
        const auto part = !row.empty() ? row : property == "Value" ? row : property;
        return asked(std::string(path) + (part.empty() ? "" : ", ") + std::string(part),
                     [&](IF_Request* request) {
                         return api_->context_read(handle_, &target, text(property), request);
                     });
    }
    Value invoke(std::string_view what, std::string_view object, std::string_view function,
                 const Value& inputs) const {
        IF_InvokeSpec spec{};
        spec.size = sizeof(spec);
        spec.target = {text("unreal.object"), text(object), {}, {}};
        spec.function = text(function);
        spec.arguments = text(inputs.json());
        return asked(what, [&](IF_Request* request) { return api_->context_invoke(handle_, &spec, request); })
            .find("outputs")
            .value_or(sdk::object({}));
    }
    const IF_Api* api_;
    IF_Owner owner_;
    IF_Context handle_;
};

class Mod {
public:

    class Defined {
    public:
        void replace(const Value& description) const {
            std::scoped_lock lock(mod_->mutex_);
            mod_->definitions_.replace(number_, description.json());
        }

        Value state() const {
            std::scoped_lock lock(mod_->mutex_);
            return mod_->definitions_.state(number_);
        }
        void remove() const {
            std::scoped_lock lock(mod_->mutex_);
            mod_->definitions_.remove(number_);
        }

    private:
        friend class Mod;
        Defined(Mod* mod, uint64_t number) : mod_(mod), number_(number) {}
        Mod* mod_;
        uint64_t number_;
    };
    class Callback {
    public:

        void remove() const {
            std::scoped_lock lock(mod_->callbacks_mutex_);
            (void)mod_->api_->callback_unregister(mod_->owner_, handle_);
            mod_->callbacks_.erase(handle_);
        }

    private:
        friend class Mod;
        Callback(Mod* mod, IF_Callback handle) : mod_(mod), handle_(handle) {}
        Mod* mod_;
        IF_Callback handle_;
    };
    using Run = std::function<void(Context&)>;

    Mod(const IF_Api* api, IF_Owner owner) : api_(api), owner_(owner), definitions_(api, owner) {}
    Mod(const Mod&) = delete;
    Mod& operator=(const Mod&) = delete;

    Defined define(std::string_view service, const Value& description) {
        std::scoped_lock lock(mutex_);
        try {
            return {this, definitions_.define(service, description.json())};
        } catch (const Error& error) {
            throw Error(error.code(), std::string(service) + ": " + error.what());
        }
    }

    Callback on(std::string_view point, Run run) { return watch(point, {}, point, std::move(run)); }

    Callback on(std::string_view function, std::string_view when, Run run) {
        if (when != "pre" && when != "post")
            throw Error(IF_INVALID_ARGUMENT, std::string(function) + ": on takes \"pre\" or \"post\"");
        return watch("unreal.function." + std::string(when), function, function, std::move(run));
    }
    bool supports(std::string_view name) const { return sdk::supports(api_, name); }
    void log(std::string_view line) const { api_->log(owner_, 1, text(line)); }

    void poll() {
        std::scoped_lock lock(mutex_);
        definitions_.report();
    }

private:
    struct Watch {
        Run run;
        std::string said;
        std::chrono::steady_clock::time_point next{};
    };
    Callback watch(std::string_view point, std::string_view target, std::string_view what, Run run) {
        std::scoped_lock lock(callbacks_mutex_);
        const IF_CallbackSpec spec{sizeof(spec), 0, text(point), text(target), called, this};
        IF_Callback handle{};
        if (const auto code = api_->callback_register(owner_, &spec, &handle); code != IF_OK) {
            const auto error = refused(api_, code);
            throw Error(code, std::string(what) + ".on: " + error.what());
        }
        callbacks_.emplace(handle, std::make_shared<Watch>(Watch{std::move(run)}));
        return {this, handle};
    }
    static uint32_t IF_CALL called(IF_Context handle, IF_Callback callback, void* user_data) {
        auto& mod = *static_cast<Mod*>(user_data);
        std::shared_ptr<Watch> watch;
        {
            std::scoped_lock lock(mod.callbacks_mutex_);
            const auto found = mod.callbacks_.find(callback);
            if (found == mod.callbacks_.end())
                return IF_OK;
            watch = found->second;
        }
        std::string line = "callback error: ";
        uint32_t code = IF_INTERNAL;
        try {
            Context context(mod.api_, mod.owner_, handle);
            watch->run(context);
            return IF_OK;
        } catch (const Error& error) {
            line += error.what();
            code = error.code();
        } catch (const std::exception& error) {
            line += error.what();
        } catch (...) {
            line += "an exception that is no std::exception";
        }

        if (const auto now = std::chrono::steady_clock::now(); watch->said != line && now >= watch->next) {
            watch->said = line;
            watch->next = now + std::chrono::seconds(1);
            mod.api_->log(mod.owner_, 2, text(line));
        }
        return code;
    }
    const IF_Api* api_;
    IF_Owner owner_;
    std::mutex mutex_;
    Definitions definitions_;

    std::mutex callbacks_mutex_;
    std::map<IF_Callback, std::shared_ptr<Watch>> callbacks_;
};

inline bool compatible(const IF_Api* api) {
    return api && IF_API_USABLE(api) && api->define && api->status && api->release && api->log;
}

inline uint32_t plugin(const IF_Api* api, IF_Plugin* output, const char* id, const char* name,
                       int32_t priority, uint32_t(IF_CALL* initialize)(const IF_Api*, IF_Owner),
                       void(IF_CALL* poll)(const IF_Api*, IF_Owner) = nullptr) {
    if (!compatible(api) || !output || output->size != sizeof(*output))
        return IF_ABI_MISMATCH;
    *output = {};
    output->size = sizeof(*output);
    output->required_api_version = IF_API_VERSION;
    output->owner = {sizeof(IF_OwnerInfo), priority, text(id), text(name), text(id)};
    output->initialize = initialize;
    output->poll = poll;
    return IF_OK;
}

template <void (*Start)(Mod&)>
inline uint32_t plugin(const IF_Api* api, IF_Plugin* output, const char* id, const char* name,
                       int32_t priority) {
    static Mod* mod{};

    static constexpr auto step = [](const IF_Api* host, IF_Owner owner, auto&& run) -> uint32_t {
        try {
            run();
            return IF_OK;
        } catch (const Error& error) {
            host->log(owner, 2, text(error.what()));
            return error.code() ? error.code() : static_cast<uint32_t>(IF_INTERNAL);
        } catch (const std::exception& error) {
            host->log(owner, 2, text(error.what()));
            return IF_INTERNAL;
        }
    };
    return plugin(
        api, output, id, name, priority,
        [](const IF_Api* host, IF_Owner owner) -> uint32_t {
            return step(host, owner, [&] {
                mod = new Mod(host, owner);
                Start(*mod);
            });
        },
        [](const IF_Api* host, IF_Owner owner) {
            if (mod && step(host, owner, [] { mod->poll(); }) != IF_OK) {
                mod = nullptr;
                IF_Request request{};
                (void)host->disable_owner(owner, &request);
            }
        });
}
}
