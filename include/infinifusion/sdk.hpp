#pragma once

#include "infinifusion/api.h"
#include <cstddef>
#include <stdexcept>
#include <span>
#include <string>
#include <string_view>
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
inline IF_PropertySpec object_field(std::string_view path, std::string_view class_guard,
                                    std::string_view field, uint32_t kind = IF_FLOAT64) {
    return {sizeof(IF_PropertySpec),
            kind,
            {text("unreal.object"), text(path), {}, text(class_guard)},
            text(field)};
}

inline IF_Value property_text(std::string_view expression) {
    if (expression.size() > UINT32_MAX)
        throw std::length_error("bytes exceed the uint32 input span representation");
    IF_Value result{};
    result.size = sizeof(result);
    result.kind = IF_BYTES;
    result.bytes = {reinterpret_cast<const uint8_t*>(expression.data()),
                    static_cast<uint32_t>(expression.size())};
    return result;
}

struct ReadValue {
    IF_ReadResult metadata{sizeof(IF_ReadResult)};
    std::vector<uint8_t> payload;
};

struct PropertyValue {
    IF_PropertyState metadata{sizeof(IF_PropertyState)};
    std::vector<uint8_t> initial_payload;
    std::vector<uint8_t> current_payload;
};

template <typename Input>
using TbcrCompiler = uint32_t(IF_CALL*)(const Input*, IF_TbcrCompiled*, const IF_CopyBuffer*);

struct CompiledTbcr {
    IF_TbcrCompiled metadata{sizeof(IF_TbcrCompiled)};
    std::vector<uint8_t> payload;

    CompiledTbcr() = default;
    CompiledTbcr(const CompiledTbcr&) = delete;
    CompiledTbcr& operator=(const CompiledTbcr&) = delete;
    CompiledTbcr(CompiledTbcr&&) noexcept = default;
    CompiledTbcr& operator=(CompiledTbcr&&) noexcept = default;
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

inline uint32_t context_get(const IF_Api* api, IF_Context context, std::string_view name, ReadValue& output) {
    if (!api || !api->context_get)
        return IF_INVALID_ARGUMENT;
    return copy_value([&](IF_ReadResult* metadata, const IF_CopyBuffer* buffer) {
        return api->context_get(context, text(name), metadata, buffer);
    }, output);
}

inline uint32_t get_property(const IF_Api* api, IF_Owner owner, IF_Property property, PropertyValue& output) {
    if (!api || !api->property_get)
        return IF_INVALID_ARGUMENT;
    PropertyValue copied;
    for (;;) {
        IF_PropertyState metadata{sizeof(IF_PropertyState)};
        const auto queried = api->property_get(owner, property, &metadata, nullptr, nullptr);
        if (queried != IF_OK && queried != IF_LIMIT_EXCEEDED)
            return queried;
        if (queried == IF_LIMIT_EXCEEDED && !metadata.initial.payload_size && !metadata.current.payload_size)
            return queried;
        if (metadata.initial.payload_size > copied.initial_payload.max_size() ||
            metadata.current.payload_size > copied.current_payload.max_size())
            return IF_LIMIT_EXCEEDED;
        copied.initial_payload.resize(static_cast<std::size_t>(metadata.initial.payload_size));
        copied.current_payload.resize(static_cast<std::size_t>(metadata.current.payload_size));
        if (!metadata.initial.payload_size && !metadata.current.payload_size) {
            copied.metadata = metadata;
            output = std::move(copied);
            return IF_OK;
        }
        IF_CopyBuffer initial{copied.initial_payload.empty() ? nullptr : copied.initial_payload.data(),
                              metadata.initial.payload_size};
        IF_CopyBuffer current{copied.current_payload.empty() ? nullptr : copied.current_payload.data(),
                              metadata.current.payload_size};
        const auto result = api->property_get(owner, property, &metadata, &initial, &current);
        if (result == IF_LIMIT_EXCEEDED)
            continue;
        if (result != IF_OK)
            return result;
        if (metadata.initial.payload_size > copied.initial_payload.size() ||
            metadata.current.payload_size > copied.current_payload.size())
            return IF_INTERNAL;
        copied.initial_payload.resize(static_cast<std::size_t>(metadata.initial.payload_size));
        copied.current_payload.resize(static_cast<std::size_t>(metadata.current.payload_size));
        copied.metadata = metadata;
        output = std::move(copied);
        return IF_OK;
    }
}

inline std::string_view text_payload(const ReadValue& value) {
    if (value.metadata.kind != IF_STRING && value.metadata.kind != IF_ENUM)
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

template <typename Input>
inline uint32_t compile_tbcr(TbcrCompiler<Input> compiler, const Input& input, CompiledTbcr& output) {
    if (!compiler)
        return IF_CAPABILITY_UNAVAILABLE;
    output.metadata = {};
    output.metadata.size = sizeof(output.metadata);
    output.payload.clear();
    for (;;) {
        IF_TbcrCompiled metadata{sizeof(IF_TbcrCompiled)};
        const auto queried = compiler(&input, &metadata, nullptr);
        if (queried != IF_OK && queried != IF_LIMIT_EXCEEDED) {
            output.metadata = metadata;
            return queried;
        }
        if (metadata.payload_size > output.payload.max_size()) {
            output.metadata = metadata;
            return IF_LIMIT_EXCEEDED;
        }
        output.payload.resize(static_cast<std::size_t>(metadata.payload_size));
        if (metadata.payload_size == 0) {
            if (queried == IF_LIMIT_EXCEEDED) {
                output.metadata = metadata;
                return IF_LIMIT_EXCEEDED;
            }
            output.metadata = metadata;
            return IF_OK;
        }
        IF_CopyBuffer buffer{output.payload.data(), metadata.payload_size};
        const auto copied = compiler(&input, &metadata, &buffer);
        if (copied == IF_LIMIT_EXCEEDED)
            continue;
        output.metadata = metadata;
        if (copied != IF_OK) {
            output.payload.clear();
            return copied;
        }
        if (metadata.payload_size > output.payload.size()) {
            output.payload.clear();
            return IF_INTERNAL;
        }
        return IF_OK;
    }
}

inline uint32_t compile_tbcr_append(const IF_Api* api, const IF_TbcrAppend& input, CompiledTbcr& output) {
    return api ? compile_tbcr(api->tbcr_compile_append, input, output) : IF_INVALID_ARGUMENT;
}
inline uint32_t compile_tbcr_update(const IF_Api* api, const IF_TbcrUpdate& input, CompiledTbcr& output) {
    return api ? compile_tbcr(api->tbcr_compile_update, input, output) : IF_INVALID_ARGUMENT;
}
inline IF_PropertySpec selected_object_field(std::string_view path, std::string_view selector,
                                             std::string_view class_guard, std::string_view field,
                                             uint32_t kind = IF_BYTES) {
    return {sizeof(IF_PropertySpec),
            kind,
            {text("unreal.object"), text(path), text(selector), text(class_guard)},
            text(field)};
}

inline IF_Assignment definition(std::string_view provider, std::string_view asset, std::string_view row,
                                std::string_view guard, std::string_view property,
                                std::string_view import_text) {
    IF_Assignment result{};
    result.size = sizeof(result);
    result.target = {text(provider), text(asset), text(row), text(guard)};
    result.property = text(property);
    result.value = string(import_text);
    return result;
}
inline IF_Assignment table_operation(std::string_view asset, std::string_view row,
                                     std::string_view operation = "update", std::string_view guard = {}) {
    return definition("unreal.table_definition", asset, row, guard, "Operation", operation);
}
inline IF_Assignment table_definition_field(std::string_view asset, std::string_view row,
                                            std::string_view fields_path, std::string_view import_text,
                                            std::string_view guard = {}) {
    return definition("unreal.table_definition", asset, row, guard, fields_path, import_text);
}
inline IF_Assignment message_operation(std::string_view asset, std::string_view label) {
    return definition("unreal.message_definition", asset, label, {}, "Operation", "update");
}
inline IF_Assignment message_definition_field(std::string_view asset, std::string_view label,
                                              std::string_view fields_path, std::string_view import_text) {
    return definition("unreal.message_definition", asset, label, {}, fields_path, import_text);
}

struct Event {
    IF_Event metadata{sizeof(IF_Event)};
    std::string asset;
};

inline uint32_t read_event(const IF_Api* api, IF_Owner owner, Event& output) {
    if (!api || !api->event_read)
        return IF_CAPABILITY_UNAVAILABLE;
    Event copied;
    for (;;) {
        IF_CopyBuffer buffer{copied.asset.data(), copied.asset.size()};
        const auto result = api->event_read(owner, &copied.metadata, &buffer);
        if (result == IF_LIMIT_EXCEEDED && copied.metadata.payload_size > copied.asset.size() &&
            copied.metadata.payload_size <= copied.asset.max_size()) {
            copied.asset.resize(static_cast<std::size_t>(copied.metadata.payload_size));
            continue;
        }
        if (result != IF_OK)
            return result;
        copied.asset.resize(static_cast<std::size_t>(copied.metadata.payload_size));
        output = std::move(copied);
        return IF_OK;
    }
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

inline std::string_view publication_state_name(uint32_t state) {
    static constexpr std::string_view names[] = {"Waiting", "Applied", "Rejected", "OutcomeUnknown"};
    return state < sizeof(names) / sizeof(names[0]) ? names[state] : "Unknown";
}
inline bool compatible(const IF_Api* api) {
    return api && IF_API_USABLE(api) && api->property_open && api->property_get && api->property_refresh &&
           api->property_set && api->property_reset && api->property_remove && api->property_close &&
           api->property_resume;
}

class Property {
public:
    uint32_t open(const IF_Api* api, IF_Owner owner, const IF_PropertySpec& spec) {
        if (!compatible(api))
            return IF_ABI_MISMATCH;
        if (id_)
            return IF_INVALID_ARGUMENT;
        const auto error = api->property_open(owner, &spec, &id_);
        if (error == IF_OK) {
            api_ = *api;
            owner_ = owner;
        }
        return error;
    }

    uint32_t get(IF_PropertyState& result) const {
        result.size = sizeof(result);
        return id_ ? api_.property_get(owner_, id_, &result, nullptr, nullptr) : IF_INVALID_HANDLE;
    }
    uint32_t get(PropertyValue& result) const {
        return id_ ? get_property(&api_, owner_, id_, result) : IF_INVALID_HANDLE;
    }
    uint32_t set(const IF_Value& value, uint32_t flags = 0, uint64_t revision = 0) const {
        return id_ ? api_.property_set(owner_, id_, &value, flags, revision) : IF_INVALID_HANDLE;
    }
    uint32_t reset(uint32_t flags = 0, uint64_t revision = 0) const {
        return id_ ? api_.property_reset(owner_, id_, flags, revision) : IF_INVALID_HANDLE;
    }
    uint32_t refresh() const { return id_ ? api_.property_refresh(owner_, id_) : IF_INVALID_HANDLE; }
    uint32_t resume(const IF_Value& observed) const {
        return id_ ? api_.property_resume(owner_, id_, &observed) : IF_INVALID_HANDLE;
    }
    uint32_t remove() const { return id_ ? api_.property_remove(owner_, id_) : IF_INVALID_HANDLE; }
    uint32_t close() {
        if (!id_)
            return IF_INVALID_HANDLE;
        const auto error = api_.property_close(owner_, id_);
        if (error == IF_OK)
            id_ = 0;
        return error;
    }
    IF_Property handle() const { return id_; }

private:
    IF_Api api_{};
    IF_Owner owner_{};
    IF_Property id_{};
};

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
}
