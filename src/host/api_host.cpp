#include "host/api_host.hpp"
#include "host/tbcr_service.hpp"
#include "formats/json.hpp"
#include "infinifusion/sdk.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstring>
#include <deque>
#include <map>
#include <limits>
#include <mutex>
#include <new>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>

namespace infinifusion::host {
namespace {
std::atomic<Host*> active_host{};
struct ExecutorContext {
    Host* host;
    bool logical_ready = false;

    bool locked = true;
    ExecutorContext* previous;
    static thread_local ExecutorContext* current;
    explicit ExecutorContext(Host* owner) : host(owner), previous(current) { current = this; }
    ~ExecutorContext() { current = previous; }
};
thread_local ExecutorContext* ExecutorContext::current{};
ExecutorContext* executor_context(Host* host) {
    auto* context = ExecutorContext::current;
    return context && context->host == host ? context : nullptr;
}

std::unique_lock<std::timed_mutex> host_lock(Host* host, std::timed_mutex& mutex) {
    const auto* context = executor_context(host);
    return context && context->locked ? std::unique_lock<std::timed_mutex>(mutex, std::defer_lock)
                                      : std::unique_lock<std::timed_mutex>(mutex);
}
constexpr std::string_view property_set_prefix = "__infinifusion_property/";

std::string copy_string(IF_String input) {
    if (input.length && !input.data)
        throw std::invalid_argument("invalid UTF-8 span");
    std::string value(input.length ? input.data : "", input.length);
    if (value.find('\0') != std::string::npos)
        throw std::invalid_argument("embedded NUL");
    return value;
}

std::string source_line(std::string_view source, uint32_t level, std::string_view message) {
    return std::string(source) + (level >= 2 ? ": error: " : ": ") + std::string(message);
}
core::Value copy_value(const IF_Value& value) {
    if (value.size != sizeof(value))
        throw std::invalid_argument("value size");
    switch (value.kind) {
    case IF_BOOL:
        if (value.unsigned_value > 1)
            throw std::invalid_argument("boolean range");
        return core::Value::boolean(value.unsigned_value != 0);
    case IF_INT64:
        return core::Value::signed_integer(value.signed_value);
    case IF_UINT64:
        return core::Value::unsigned_integer(value.unsigned_value);
    case IF_FLOAT64:
        return core::Value::floating(value.float_value);
    case IF_STRING:
        return core::Value::string(copy_string(value.text));
    case IF_ENUM:
        return core::Value::enum_symbol(copy_string(value.enum_type), copy_string(value.text));
    case IF_BYTES:
        if (!value.bytes.data || !value.bytes.length)
            throw std::invalid_argument("invalid byte span");
        return core::Value::bytes({value.bytes.data, value.bytes.data + value.bytes.length});
    default:
        throw std::invalid_argument("unknown value tag");
    }
}
core::ResourceLocator copy_target(const IF_Target& target) {
    return {copy_string(target.provider), copy_string(target.object_path), copy_string(target.row),
            copy_string(target.class_guard)};
}
template <std::size_t N> void text_copy(char (&destination)[N], std::string_view source) {
    const auto count = std::min(source.size(), N - 1);
    std::memcpy(destination, source.data(), count);
    destination[count] = 0;
}

template <std::size_t N> void path_copy(char (&destination)[N], std::string_view source) {
    text_copy(destination, source.size() < N ? source : std::string_view{});
}

std::span<const uint8_t> copied_payload(const core::Value& value) {
    const std::string* text{};
    if (value.kind() == core::ValueKind::String)
        text = &value.as_string();
    else if (value.kind() == core::ValueKind::EnumSymbol)
        text = &value.as_enum().symbol;
    else if (value.kind() == core::ValueKind::Bytes)
        return value.as_bytes();
    return text ? std::span<const uint8_t>(reinterpret_cast<const uint8_t*>(text->data()), text->size())
                : std::span<const uint8_t>{};
}
uint32_t copy_buffer_status(const IF_CopyBuffer* output, std::size_t required) {
    if (output && output->capacity && !output->data)
        return IF_INVALID_ARGUMENT;
    return required && (!output || output->capacity < required) ? IF_LIMIT_EXCEEDED : IF_OK;
}
void copy_payload(const IF_CopyBuffer* output, std::span<const uint8_t> payload) {
    if (!payload.empty())
        std::memcpy(output->data, payload.data(), payload.size());
}

IF_ReadResult copied_metadata(const core::Value& value) {
    IF_ReadResult copied{};
    copied.size = sizeof(copied);
    copied.kind = static_cast<uint32_t>(value.kind());
    copied.payload_size = copied_payload(value).size();
    switch (value.kind()) {
    case core::ValueKind::Boolean:
        copied.unsigned_value = value.as_bool();
        break;
    case core::ValueKind::SignedInteger:
        copied.signed_value = value.as_signed();
        break;
    case core::ValueKind::UnsignedInteger:
        copied.unsigned_value = value.as_unsigned();
        break;
    case core::ValueKind::Float:
        copied.float_value = value.as_float();
        break;
    case core::ValueKind::String:
    case core::ValueKind::EnumSymbol:
    case core::ValueKind::Bytes:
        break;
    }
    return copied;
}

struct CallbackContext {
    IF_Context id;
    IF_Owner owner;
    CallbackFrame* frame;
    std::map<std::string, core::Value, std::less<>> writes;
    CallbackContext* previous;
    static thread_local CallbackContext* current;
    CallbackContext(IF_Context handle, IF_Owner caller, CallbackFrame* call)
        : id(handle), owner(caller), frame(call), previous(current) {
        current = this;
    }
    ~CallbackContext() { current = previous; }
    static CallbackContext* find(IF_Context handle) {
        for (auto* context = current; context; context = context->previous)
            if (context->id == handle)
                return context;
        return nullptr;
    }
};
thread_local CallbackContext* CallbackContext::current{};
template <class Function> uint32_t guarded(Function&& function) noexcept {
    try {
        return function();
    } catch (const std::invalid_argument&) {
        return IF_INVALID_ARGUMENT;
    } catch (...) {
        return static_cast<uint32_t>(core::ErrorCode::Internal);
    }
}
}

struct Host::Impl {
    struct Request {
        IF_Owner owner{};
        IF_Request id{};
        uint64_t core_id{};
        uint64_t core_sequence{};
        bool cancelled{};
        bool released{};
        bool removal{};
        bool disabling{};
        bool service_owned{};
        IF_Status summary{};
        std::vector<IF_Status> operations;
        std::optional<IF_ReadResult> read;
#ifdef INFINIFUSION_DEVELOPMENT
        std::string capture_payload;
#endif
        std::optional<core::Value> read_value;
    };
    struct Work {
        enum Kind { Submit, Read, Remove, Disable, Resume, Catalog, ObjectSearch, Invoke, Capture, Reflection } kind{};
        std::shared_ptr<Request> request;
        core::PatchSet set;
        std::vector<core::CatalogEntry> catalog;
        core::ResourceLocator target;
        core::PropertyPath path;
        std::string set_id;
        uint64_t revision{};
        uint32_t operation_index{};
        core::Value observed = core::Value::boolean(false);
        ObjectQuery query;
        FunctionCall call;

        core::Engine::CatalogFault fault;
        core::Error fault_error;
#ifdef INFINIFUSION_DEVELOPMENT
        CaptureQuery capture_query;
        ReflectionQuery reflection_query;
#endif
    };
    struct Property {
        IF_Owner owner{};
        core::ResourceLocator target;
        core::PropertyPath path;
        uint32_t kind{};
        std::string set_id;
        IF_Request read_request{}, edit_request{}, ack_request{};
        IF_PropertyState state{sizeof(IF_PropertyState)};
        std::optional<core::Value> desired;
        std::shared_ptr<const core::Value> initial_value;
        std::shared_ptr<const core::Value> current_value;
        uint32_t flags{};
        bool deferred{};
    };
    std::timed_mutex mutex;
    core::Engine engine;
    std::shared_ptr<core::TbcrPatchProvider> tbcr = std::make_shared<core::TbcrPatchProvider>();
    std::shared_ptr<core::TablePatchProvider> tables = std::make_shared<core::TablePatchProvider>();
    std::shared_ptr<core::TablePatchProvider> messages =
        std::make_shared<core::TablePatchProvider>("unreal.message_definition");
    std::map<std::string, IF_TableState> table_observations;
    std::map<std::string, IF_TbcrState> tbcr_observations;
    std::map<IF_Request, std::shared_ptr<Request>> requests;
    std::map<IF_Property, Property> properties;
    std::deque<Work> queue;
    std::deque<std::string> logs;
    std::vector<uint64_t> released_core_results;
    std::map<IF_Owner, bool> owners;
    std::map<IF_Owner, std::string> owner_ids;
    std::set<IF_Owner> disabling_owners;
    std::set<std::string> providers;
    std::set<std::string, std::less<>> logical;
    struct Event {
        IF_Event header{sizeof(IF_Event)};
        std::string asset;
    };
    struct Subscription {
        uint32_t kinds{};
        std::deque<Event> queue;
    };
    std::map<IF_Owner, Subscription> subscriptions;
    uint64_t next_event = 1;

    struct Callback {
        IF_Callback id{};
        IF_Owner owner{};
        std::string point, target;
        IF_CallbackFunction function{};
        void* user_data{};
        int32_t priority{};
        std::string ordering_key, owner_id;
        std::atomic<bool> active{true};
        std::atomic<uint32_t> failures{};

        std::int64_t frame_us{};
        std::uint32_t frame_runs{};
        bool frame_failed{};
    };

    using CallbackList = std::vector<std::shared_ptr<Callback>>;
    using CallbackTable = std::map<std::string, std::map<std::string, CallbackList, std::less<>>, std::less<>>;
    std::mutex callback_mutex;
    CallbackList callbacks;
    std::shared_ptr<const CallbackTable> table;
    std::deque<std::string> callback_logs;
    std::atomic<std::size_t> callback_count{};
    std::atomic<std::uint64_t> callback_generation{};
    std::atomic<bool> dispatch_open{};
    std::set<std::string, std::less<>> available_services;
    std::map<std::string, bool, std::less<>> callback_points{{"infinifusion.tick", false}};
    IF_Callback next_callback = 1;
    std::atomic<IF_Context> next_context{1};

    void end_callback_frame() {
        if (!callback_count.load(std::memory_order_relaxed))
            return;
        std::scoped_lock lock(callback_mutex);
        for (const auto& callback : callbacks) {
            if (callback->frame_us > 8000)
                callback_logs.push_back("API PERF-WARN callback=" + std::to_string(callback->id) + " owner=" +
                                        callback->owner_id + " point=" + callback->point +
                                        " frame_us=" + std::to_string(callback->frame_us) +
                                        " runs=" + std::to_string(callback->frame_runs));
            callback->frame_us = 0;
            callback->frame_runs = 0;
            callback->frame_failed = false;
        }
    }
    std::map<IF_Owner, std::pair<int32_t, std::string>> owner_order;
    std::shared_ptr<GameServices> game_services;
#ifdef INFINIFUSION_DEVELOPMENT
    std::shared_ptr<CaptureService> capture_service;
#endif
    PublicationSupport publication_support;
    IF_BackendInfo backend{sizeof(IF_BackendInfo)};
    IF_Request next_request = 1;
    IF_Property next_property = 1;
    bool ready{};
    bool faulted{};
    bool dirty{};
    bool definitions_dirty{true};
    std::chrono::steady_clock::time_point next_reconcile{};
    IF_Metrics telemetry{sizeof(IF_Metrics)};
    std::vector<uint64_t> timing_samples;
    uint64_t timing_dropped{};
    uint64_t prefix_max_us{}, reconcile_max_us{}, status_max_us{};
    uint64_t bind_max_us{}, prepare_max_us{};
    uint64_t admission_max_us{}, dispatch_max_us{}, properties_max_us{};

    uint64_t definitions_generation{1};

    bool polling_idle{};

    void log(std::string value) noexcept {
        try {
            logs.push_back(std::move(value));
        } catch (...) {
            ++telemetry.dropped_logs;
        }
    }

    struct SlowWork {
        Impl& impl;
        Work::Kind kind;
        IF_Owner owner;
        std::chrono::steady_clock::time_point started = std::chrono::steady_clock::now();
        SlowWork(Impl& host, const Work& work)
            : impl(host), kind(work.kind), owner(work.request ? work.request->owner : 0) {}
        ~SlowWork() {
            const auto us =
                std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - started)
                    .count();
            if (us <= 8000)
                return;
            static constexpr const char* kinds[] = {"submit",  "read",          "remove", "disable", "resume",
                                                    "catalog", "object_search", "invoke", "capture",
                                                    "reflection"};
            try {
                impl.log("API PERF-WARN work=" + std::string(kinds[kind]) + " owner=" + std::to_string(owner) +
                         " us=" + std::to_string(us));
            } catch (...) {
                ++impl.telemetry.dropped_logs;
            }
        }
    };

    void emit(uint32_t kind, std::string_view asset, uint32_t state, uint32_t error, uint64_t application,
              const char* message) {
        Event event;
        event.header.kind = kind;
        event.header.sequence = next_event++;
        event.header.state = state;
        event.header.error = error;
        event.header.application = application;
        text_copy(event.header.message, message);
        event.asset = asset;
        event.header.payload_size = event.asset.size();
        for (auto& [owner, subscription] : subscriptions) {
            (void)owner;
            if (subscription.kinds & kind)
                subscription.queue.push_back(event);
        }
    }

    std::size_t unrestored_definition(const core::PatchSet& patch) const {
        for (std::size_t i = 0; i < patch.assignments.size(); ++i)
            if (patch.assignments[i].restore_policy == core::RestorePolicy::NoRestore &&
                logical.contains(patch.assignments[i].locator.provider))
                return i + 1;
        return 0;
    }
    std::vector<std::string_view> periodic_providers() const {
        std::vector<std::string_view> result;
        for (const auto& provider : providers)
            if (!logical.contains(provider))
                result.push_back(provider);
        return result;
    }
    static bool game_work(Work::Kind kind) {
        return kind == Work::ObjectSearch || kind == Work::Invoke || kind == Work::Capture ||
               kind == Work::Reflection;
    }
    static bool query_work(Work::Kind kind) {
        return game_work(kind) || kind == Work::Read || kind == Work::Resume;
    }

    void execute_game(Work& work, std::chrono::steady_clock::time_point deadline,
                      std::unique_lock<std::timed_mutex>* lock = nullptr) {
        auto& request = *work.request;
        request.summary.observed = 1;
        if (request.cancelled || !owners.contains(request.owner) || !owners.at(request.owner) ||
            disabling_owners.contains(request.owner)) {
            request.summary.state = IF_CANCELLED;
            request.summary.error = IF_CANCELLED_ERROR;
            request.summary.settled = 1;
            request.summary.pending_count = 0;
            text_copy(request.summary.message, "cancelled before game-service execution");
            return;
        }
        request.summary.pending_count = 1;

        const auto services = game_services;
#ifdef INFINIFUSION_DEVELOPMENT
        const auto capture = capture_service;
#endif
        auto* context = ExecutorContext::current;
        const bool release = lock && context && !faulted && ready;
        if (release) {
            context->locked = false;
            lock->unlock();
        }

        struct Relock {
            std::unique_lock<std::timed_mutex>* lock;
            ExecutorContext* context;
            void now() {
                if (lock) {
                    lock->lock();
                    context->locked = true;
                    lock = nullptr;
                }
            }
            ~Relock() { now(); }
        } relock{release ? lock : nullptr, context};
        core::Error error;
        std::string json;
        bool dispatched{}, uncertain{};
        uint64_t object_index{}, object_serial{};
        if (faulted)
            error = core::make_error(core::ErrorCode::Faulted, "host faulted before execution");
        else if (!ready)
            error = core::make_error(core::ErrorCode::NotReady, "runtime unavailable at execution");
#ifdef INFINIFUSION_DEVELOPMENT
        else if (work.kind == Work::Capture || work.kind == Work::Reflection) {
            try {
                if (!capture)
                    error =
                        core::make_error(core::ErrorCode::CapabilityUnavailable, "capture is not installed");
                else {
                    auto result = work.kind == Work::Capture ? capture->capture(work.capture_query, deadline)
                                                             : capture->reflect(work.reflection_query, deadline);
                    if (!result)
                        error = result.error();
                    else {
                        if (result.value().empty() || result.value().find('\0') != std::string::npos)
                            error = core::make_error(core::ErrorCode::Internal,
                                                     "capture returned invalid copied data");
                        else
                            request.capture_payload = std::move(result.value());
                    }
                }
            } catch (...) {
                error = core::make_error(core::ErrorCode::Internal, "capture service failed");
            }
        }
#endif
        else if (!services)
            error = core::make_error(core::ErrorCode::CapabilityUnavailable,
                                     "game services unavailable at execution");
        else {
            try {
                const auto operations = services->operations();
                if (work.kind == Work::ObjectSearch) {
                    if (!operations.search) {
                        error = core::make_error(core::ErrorCode::CapabilityUnavailable,
                                                 "object search is not installed on this backend");
                    } else {
                        auto result = services->search(work.query, deadline);
                        if (result)
                            json = std::move(result.value());
                        else
                            error = result.error();
                    }
                } else {
                    if (!operations.invoke) {
                        error = core::make_error(core::ErrorCode::CapabilityUnavailable,
                                                 "function invocation is not installed on this backend");
                    } else {
                        auto result = services->invoke(work.call, deadline);
                        json = std::move(result.json);
                        error = std::move(result.error);
                        dispatched = result.dispatched;
                        object_index = result.object_index;
                        object_serial = result.object_serial;
                    }
                }
            } catch (...) {
                error = core::make_error(core::ErrorCode::Internal,
                                         "game-service exception; invocation dispatch may be uncertain");
                uncertain = work.kind == Work::Invoke;
            }
        }
        relock.now();
        request.summary.settled = 1;
        request.summary.pending_count = 0;
        if (!json.empty()) {
            auto parsed = infinifusion::json::parse(json);
            const auto* dispatch = parsed.value ? parsed.value->find("dispatched") : nullptr;
            const bool valid = parsed.value && parsed.value->object() &&
                               (work.kind != Work::Invoke ||
                                (dispatch && dispatch->boolean() && *dispatch->boolean() == dispatched));
            if (!valid) {
                if (error.ok())
                    error = core::make_error(core::ErrorCode::Internal,
                                             "game-service outcome is not a valid copied JSON object");
                json.clear();
            }
        }
        if (work.kind == Work::Invoke && json.empty()) {
            if (error.ok())
                error = core::make_error(core::ErrorCode::Internal, "invocation returned no copied outcome");
            json = uncertain    ? "{\"dispatched\":null,\"dispatch_uncertain\":true}"
                   : dispatched ? "{\"dispatched\":true,\"outcome_available\":false}"
                                : "{\"dispatched\":false,\"outcome_available\":false}";
        } else if (work.kind == Work::ObjectSearch && json.empty() && error.ok())
            error = core::make_error(core::ErrorCode::Internal, "search returned no copied outcome");
        request.summary.state =
            error.ok() ? IF_COMPLETED : (dispatched || uncertain ? IF_OUTCOME_UNKNOWN : IF_REJECTED);
        request.summary.error = static_cast<uint32_t>(error.code);
        request.summary.rejected_count = error.ok() ? 0u : 1u;
        request.summary.object_index = object_index;
        request.summary.object_serial = object_serial;
        text_copy(request.summary.message, error.message);
        if (!json.empty()) {
            IF_ReadResult copied{};
            copied.size = sizeof(copied);
            copied.kind = IF_STRING;
            copied.object_index = object_index;
            copied.object_serial = object_serial;
            copied.identity_tracking = IF_OBSERVED_ONLY;
            copied.payload_size = json.size();
            request.read = copied;
            request.read_value = core::Value::string(std::move(json));
        }
    }
    uint32_t enqueue(Work work, IF_Request* output) {
        if (!output)
            return IF_INVALID_ARGUMENT;
        if (!owners.contains(work.request->owner) || !owners.at(work.request->owner))
            return static_cast<uint32_t>(core::ErrorCode::StaleToken);
        if (faulted)
            return static_cast<uint32_t>(core::ErrorCode::Faulted);
        if (disabling_owners.contains(work.request->owner))
            return IF_STALE_TOKEN;
        const bool disabling = work.kind == Work::Disable;
        if (next_request == std::numeric_limits<IF_Request>::max())
            return IF_LIMIT_EXCEEDED;
        const auto id = next_request;
        const auto owner = work.request->owner;
        work.request->id = id;
        work.request->summary.size = sizeof(IF_Status);
        work.request->summary.state = IF_ACCEPTED;
        work.request->removal = work.kind == Work::Remove || work.kind == Work::Disable;
        work.request->disabling = disabling;
        requests.emplace(id, work.request);
        try {
            if (disabling) {
                disabling_owners.insert(owner);
                try {
                    queue.push_front(std::move(work));
                } catch (...) {
                    disabling_owners.erase(owner);
                    throw;
                }
                retire_owner_callbacks(owner);
            } else
                queue.push_back(std::move(work));
        } catch (...) {
            requests.erase(id);
            throw;
        }
        ++next_request;
        *output = id;
        return IF_OK;
    }
    std::shared_ptr<Request> lookup(IF_Owner owner, IF_Request id) {
        auto found = requests.find(id);
        return found != requests.end() && found->second->owner == owner && !found->second->service_owned
                   ? found->second
                   : nullptr;
    }
    Property* property(IF_Owner owner, IF_Property id) {
        auto found = properties.find(id);
        return found != properties.end() && found->second.owner == owner ? &found->second : nullptr;
    }
    void release_internal(IF_Request& id, bool cancel_unobserved) {
        const auto found = requests.find(id);
        if (found != requests.end()) {
            auto& request = *found->second;
            if (cancel_unobserved && !request.summary.observed)
                request.cancelled = true;
            request.released = true;
            if (request.core_id)
                released_core_results.push_back(request.core_id);
            requests.erase(found);
        }
        id = 0;
    }
    uint32_t refresh(Property& property) {
        if (property.read_request)
            return IF_OK;
        Work work;
        work.kind = Work::Read;
        work.request = std::make_shared<Request>();
        work.request->owner = property.owner;
        work.request->service_owned = true;
        work.target = property.target;
        work.path = property.path;
        const auto error = enqueue(std::move(work), &property.read_request);
        if (error == IF_OK) {
            property.state.read_state = IF_ACCEPTED;
            property.state.read_error = IF_OK;
        }
        return error;
    }
    void cancel_ack(Property& property) {
        if (const auto found = requests.find(property.ack_request); found != requests.end()) {
            property.state.acknowledgement = found->second->summary;
            if (!found->second->summary.observed) {
                property.state.acknowledgement.state = IF_CANCELLED;
                property.state.acknowledgement.error = IF_CANCELLED_ERROR;
                property.state.acknowledgement.settled = 1;
                property.state.acknowledgement.pending_count = 0;
            }
        }
        release_internal(property.ack_request, true);
    }
    uint32_t queue_edit(Property& property, core::Value value, uint32_t flags, uint64_t revision) {
        if (logical.contains(property.target.provider) && (flags & IF_NO_RESTORE))
            return IF_INVALID_ARGUMENT;
        Work work;
        work.kind = Work::Submit;
        work.request = std::make_shared<Request>();
        work.request->owner = property.owner;
        work.request->service_owned = true;
        work.set.id = property.set_id;
        work.set.revision = revision;
        core::Assignment assignment;
        assignment.locator = property.target;
        assignment.path = property.path;
        assignment.value = value;
        assignment.drift_policy = flags & IF_PERSISTENT_OVERLAY ? core::DriftPolicy::PersistentOverlay
                                                                : core::DriftPolicy::PreserveExternalChange;
        assignment.restore_policy =
            flags & IF_NO_RESTORE ? core::RestorePolicy::NoRestore : core::RestorePolicy::Required;
        work.set.assignments.push_back(std::move(assignment));
        IF_Request request{};
        const auto error = enqueue(std::move(work), &request);
        if (error != IF_OK)
            return error;
        release_internal(property.edit_request, true);
        cancel_ack(property);
        property.edit_request = request;
        property.state.has_intent = 1;
        property.state.revision = revision;
        property.desired = std::move(value);
        property.flags = flags;
        property.deferred = false;
        property.state.edit = requests.at(request)->summary;
        return IF_OK;
    }

    void publish_callbacks() {
        auto next = std::make_shared<CallbackTable>();
        for (const auto& callback : callbacks)
            (*next)[callback->point][callback->target].push_back(callback);
        table = std::move(next);
        callback_count = callbacks.size();
        callback_generation.fetch_add(1, std::memory_order_release);
    }
    void retire_owner_callbacks(IF_Owner owner) {
        std::scoped_lock lock(callback_mutex);
        const auto removed = std::erase_if(callbacks, [&](const auto& callback) {
            if (callback->owner != owner)
                return false;
            callback->active = false;
            return true;
        });
        if (!removed)
            return;
        publish_callbacks();
        log("API callbacks withdrawn owner=" + std::to_string(owner) + " count=" + std::to_string(removed));
    }

    bool complete_read(Request& request, const core::Result<core::ReadResult>& result) {
        if (!result) {
            request.summary.error = static_cast<uint32_t>(result.error().code);
            request.summary.state = result.error().code == core::ErrorCode::NotReady ? IF_WAITING_RUNTIME
                                    : result.error().code == core::ErrorCode::NotFound ? IF_WAITING_TARGET
                                                                                       : IF_REJECTED;
            text_copy(request.summary.message, result.error().message);
            const bool retry =
                request.summary.state == IF_WAITING_RUNTIME || request.summary.state == IF_WAITING_TARGET;
            request.summary.settled = !retry;
            request.summary.pending_count = retry ? 1u : 0u;
            return retry;
        }
        auto copied = copied_metadata(result->value);
        copied.object_index = result->region.identity.object_index;
        copied.object_serial = result->region.identity.object_serial;
        copied.identity_tracking = static_cast<uint32_t>(result->region.identity_tracking);
        copied.restorable = result->region.restorable;
        path_copy(copied.canonical_path, result->region.canonical_path);
        request.read = copied;
        request.read_value = result->value;
        request.summary.state = IF_COMPLETED;
        request.summary.settled = 1;
        request.summary.error = IF_OK;
        request.summary.pending_count = 0;
        request.summary.message[0] = 0;
        return false;
    }

    uint32_t run_now(Host* host, Work work, IF_Request* output, std::unique_lock<std::timed_mutex>& lock) {
        if (!output)
            return IF_INVALID_ARGUMENT;
        const auto owner = work.request->owner;
        if (!owners.contains(owner) || !owners.at(owner) || disabling_owners.contains(owner))
            return IF_STALE_TOKEN;
        if (faulted)
            return IF_FAULT_ERROR;
        if (!ready)
            return IF_NOT_READY;
        if (next_request == std::numeric_limits<IF_Request>::max())
            return IF_LIMIT_EXCEEDED;
        auto& request = *work.request;
        request.id = next_request++;
        request.summary.size = sizeof(IF_Status);
        request.summary.state = IF_ACCEPTED;
        requests.emplace(request.id, work.request);
        *output = request.id;
        ExecutorContext context(host);

        context.logical_ready =
            !definitions_dirty &&
            std::none_of(queue.begin(), queue.end(), [](const auto& item) { return !query_work(item.kind); });
        request.summary.observed = 1;
        if (work.kind == Work::Read) {
            if (complete_read(request, engine.read(owner, work.target, work.path))) {
                request.summary.state = IF_REJECTED;
                request.summary.settled = 1;
                request.summary.pending_count = 0;
            }
        } else
            execute_game(work, std::chrono::steady_clock::time_point::max(), &lock);
        return IF_OK;
    }
    void retire_owner_properties(IF_Owner owner) {
        for (auto it = properties.begin(); it != properties.end();) {
            if (it->second.owner != owner) {
                ++it;
                continue;
            }
            release_internal(it->second.read_request, true);
            release_internal(it->second.edit_request, true);
            release_internal(it->second.ack_request, true);
            it = properties.erase(it);
        }
    }
    void update_properties(
        std::chrono::steady_clock::time_point deadline = std::chrono::steady_clock::time_point::max()) {
        std::size_t admitted{};
        for (auto& [id, property] : properties) {
            (void)id;
            if (const auto found = requests.find(property.read_request); found != requests.end()) {
                const auto request = found->second;
                property.state.read_state = request->summary.state;
                property.state.read_error = request->summary.error;
                if (request->read) {
                    if (request->read->kind != property.kind) {
                        property.state.read_state = IF_REJECTED;
                        property.state.read_error = IF_TYPE_MISMATCH;
                    } else {

                        auto next_value =
                            std::make_shared<const core::Value>(std::move(*request->read_value));
                        property.current_value = next_value;
                        property.state.current = *request->read;
                        property.state.has_current = 1;
                        ++property.state.read_generation;
                        if (!property.state.has_initial) {
                            property.state.initial = *request->read;
                            property.initial_value = std::move(next_value);
                            property.state.has_initial = 1;
                        }
                    }
                }
                if (request->summary.settled)
                    release_internal(property.read_request, false);
            }
            if (const auto found = requests.find(property.edit_request); found != requests.end()) {
                const auto& request = *found->second;
                property.state.edit =
                    request.operations.empty() ? request.summary : request.operations.front();
                if (property.state.removing && request.summary.settled &&
                    request.summary.state == IF_REMOVED) {
                    property.state.has_intent = 0;
                    property.state.removing = 0;
                    release_internal(property.edit_request, false);

                    release_internal(property.read_request, true);
                    (void)refresh(property);
                } else if (property.state.removing && request.summary.settled &&
                           request.summary.state == IF_REJECTED) {
                    property.state.removing = 0;
                    release_internal(property.edit_request, false);
                }
            }
            if (property.deferred) {
                if (property.state.has_initial) {
                    if (admitted >= 8 || std::chrono::steady_clock::now() >= deadline)
                        continue;
                    ++admitted;
                    const auto error =
                        queue_edit(property, *property.desired, property.flags, property.state.revision);
                    if (error != IF_OK)
                        property.state.edit.error = error;
                } else if (property.state.read_state == IF_REJECTED ||
                           property.state.read_state == IF_FAULTED) {
                    property.deferred = false;
                    property.state.has_intent = 0;
                    property.state.edit.state = property.state.read_state;
                    property.state.edit.error = property.state.read_error;
                    property.state.edit.settled = 1;
                    property.state.edit.pending_count = 0;
                } else {
                    property.state.edit.state = property.state.read_state;
                    property.state.edit.error = property.state.read_error;
                }
            }
            if (const auto found = requests.find(property.ack_request); found != requests.end()) {
                const auto request = found->second;
                property.state.acknowledgement = request->summary;
                if (request->summary.settled)
                    release_internal(property.ack_request, false);
            }
        }
    }
};

namespace {
Host::Impl* get() {
    auto* host = active_host.load();
    return host ? &host->impl() : nullptr;
}
uint32_t IF_CALL register_owner(const IF_OwnerInfo* info, IF_Owner* output) {
    return guarded([&]() -> uint32_t {
        if (!info || !output || info->size != sizeof(*info))
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        core::OwnerInfo owner{copy_string(info->id), copy_string(info->name), info->priority,
                              copy_string(info->ordering_key)};
        std::scoped_lock lock(host->mutex);
        if (host->faulted)
            return IF_FAULT_ERROR;
        auto result = host->engine.register_owner(std::move(owner));
        if (!result)
            return static_cast<uint32_t>(result.error().code);
        *output = result.value();
        host->owners[*output] = true;
        host->owner_ids[*output] = copy_string(info->id);
        host->owner_order[*output] = {info->priority, copy_string(info->ordering_key)};
        host->log("API owner registered token=" + std::to_string(*output) + " id=" + host->owner_ids[*output]);
        return IF_OK;
    });
}

core::PatchSet copy_patch(const IF_PatchSet* input, std::size_t* at = nullptr) {
    if (!input || input->size != sizeof(*input) || (input->assignment_count && !input->assignments))
        throw std::invalid_argument("invalid patch");
    core::PatchSet patch;
    patch.id = copy_string(input->id);
    patch.revision = input->revision;
    patch.order = input->order;
    if (patch.id.starts_with(property_set_prefix))
        throw std::invalid_argument("invalid assignment/patch flags");
    for (uint32_t i = 0; i < input->assignment_count; ++i) {
        if (at)
            *at = i + 1;
        const auto& source = input->assignments[i];
        if (source.size != sizeof(source) || source.flags & ~3u || source.has_expect > 1 || source.reserved)
            throw std::invalid_argument("invalid assignment/patch flags");
        core::Assignment assignment;
        assignment.locator = copy_target(source.target);
        auto path = core::PropertyPath::parse(copy_string(source.property));
        if (!path)
            throw std::invalid_argument(path.error().message);
        assignment.path = std::move(path.value());
        assignment.value = copy_value(source.value);
        if (source.has_expect)
            assignment.expected_original = copy_value(source.expect);
        assignment.drift_policy = source.flags & IF_PERSISTENT_OVERLAY
                                      ? core::DriftPolicy::PersistentOverlay
                                      : core::DriftPolicy::PreserveExternalChange;
        assignment.restore_policy =
            source.flags & IF_NO_RESTORE ? core::RestorePolicy::NoRestore : core::RestorePolicy::Required;
        patch.assignments.push_back(std::move(assignment));
    }
    return patch;
}
uint32_t IF_CALL submit(IF_Owner owner, const IF_PatchSet* input, IF_Request* output) {
    return guarded([&]() -> uint32_t {
        if (!input || input->size != sizeof(*input) || (input->assignment_count && !input->assignments))
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Work work;
        work.kind = Host::Impl::Work::Submit;
        work.request = std::make_shared<Host::Impl::Request>();
        work.request->owner = owner;
        work.set = copy_patch(input);
        std::scoped_lock lock(host->mutex);
        if (host->unrestored_definition(work.set))
            return IF_INVALID_ARGUMENT;
        return host->enqueue(std::move(work), output);
    });
}
uint32_t IF_CALL catalog_publish(IF_Owner controller, const IF_Catalog* input, IF_Request* output) {
    return guarded([&]() -> uint32_t {
        if (!input || input->size != sizeof(*input) || !input->revision ||
            (input->entry_count && !input->entries))
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Work work;
        work.kind = Host::Impl::Work::Catalog;
        work.request = std::make_shared<Host::Impl::Request>();
        work.request->owner = controller;
        work.revision = input->revision;
        uint32_t assignments{};
        for (uint32_t i = 0; i < input->entry_count; ++i) {
            const auto& source = input->entries[i];
            if (source.size != sizeof(source) || source.reserved || source.owner.size != sizeof(IF_OwnerInfo))
                return IF_INVALID_ARGUMENT;
            core::CatalogEntry entry;
            std::size_t at = 0;
            try {
                entry.owner = {copy_string(source.owner.id), copy_string(source.owner.name),
                               source.owner.priority, copy_string(source.owner.ordering_key)};
                entry.patch = copy_patch(&source.patch, &at);
            } catch (const std::invalid_argument& error) {

                work.fault = {i + 1, at};
                work.fault_error = core::make_error(core::ErrorCode::InvalidArgument,
                                                    "catalog member " + entry.owner.id + ": " + error.what());
                work.catalog.clear();
                break;
            }
            entry.patch.revision = input->revision;
            if (entry.patch.assignments.size() > UINT32_MAX - assignments)
                return IF_OUT_OF_RANGE;
            assignments += static_cast<uint32_t>(entry.patch.assignments.size());
            work.catalog.push_back(std::move(entry));
        }
        std::scoped_lock lock(host->mutex);
        for (std::size_t i = 0; i < work.catalog.size(); ++i)
            if (const auto at = host->unrestored_definition(work.catalog[i].patch)) {
                work.fault = {static_cast<uint32_t>(i + 1), at};
                work.fault_error = core::make_error(core::ErrorCode::InvalidArgument,
                                                    "catalog member " + work.catalog[i].owner.id +
                                                        ": logical definitions require restoration");
                work.catalog.clear();
                break;
            }
        return host->enqueue(std::move(work), output);
    });
}

uint32_t read_work(IF_Owner owner, const IF_Target* target, IF_String property, Host::Impl::Work& work) {
    if (!target)
        return IF_INVALID_ARGUMENT;
    work.kind = Host::Impl::Work::Read;
    work.request = std::make_shared<Host::Impl::Request>();
    work.request->owner = owner;
    work.target = copy_target(*target);
    auto path = core::PropertyPath::parse(copy_string(property));
    if (!path)
        return static_cast<uint32_t>(path.error().code);
    work.path = std::move(path.value());
    return IF_OK;
}
uint32_t IF_CALL read(IF_Owner owner, const IF_Target* target, IF_String property, IF_Request* output) {
    return guarded([&]() -> uint32_t {
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Work work;
        if (const auto error = read_work(owner, target, property, work))
            return error;
        std::scoped_lock lock(host->mutex);
        return host->enqueue(std::move(work), output);
    });
}
uint32_t IF_CALL object_search(IF_Owner owner, const IF_ObjectQuery* input, IF_Request* output) {
    return guarded([&]() -> uint32_t {
        if (!input || input->size != sizeof(*input) || (input->flags & ~IF_OBJECT_QUERY_INCLUDE_DEFAULTS) ||
            !input->scan_limit || !input->result_limit)
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Work work;
        work.kind = Host::Impl::Work::ObjectSearch;
        work.request = std::make_shared<Host::Impl::Request>();
        work.request->owner = owner;
        work.query = {input->flags,
                      input->start_index,
                      input->scan_limit,
                      input->result_limit,
                      copy_string(input->path_contains),
                      copy_string(input->class_path)};
        std::scoped_lock lock(host->mutex);
        return host->enqueue(std::move(work), output);
    });
}
bool valid_import_object(std::string_view text, bool property_paths) {
    if (text.empty())
        return property_paths;

    bool quoted{}, escaped{};
    unsigned depth{};
    for (const char ch : text) {
        if (quoted) {
            if (escaped)
                escaped = false;
            else if (ch == '\\')
                escaped = true;
            else if (ch == '"')
                quoted = false;
        } else if (ch == '"')
            quoted = true;
        else if (ch == '[' || (ch == '{' && ++depth > 1))
            return false;
        else if (ch == '}' && depth)
            --depth;
    }
    auto parsed = infinifusion::json::parse(text);
    if (!parsed.value || !parsed.value->object())
        return false;
    for (const auto& [name, value] : *parsed.value->object()) {
        if (name.empty() || name.find('\0') != std::string::npos || !value.string() ||
            value.string()->find('\0') != std::string::npos)
            return false;
        if (property_paths && !core::PropertyPath::parse(name))
            return false;
    }
    return true;
}

uint32_t invoke_work(IF_Owner owner, const IF_InvokeSpec* input, Host::Impl::Work& work) {
    if (!input || input->size != sizeof(*input) || (input->flags & ~IF_INVOKE_EXPECT_IDENTITY))
        return IF_INVALID_ARGUMENT;
    work.kind = Host::Impl::Work::Invoke;
    work.request = std::make_shared<Host::Impl::Request>();
    work.request->owner = owner;
    work.call = {input->flags,
                 copy_target(input->target),
                 copy_string(input->function),
                 copy_string(input->arguments),
                 input->expected_object_index,
                 input->expected_object_serial,
                 copy_string(input->expected_properties)};
    const auto& call = work.call;
    if (call.target.provider != "unreal.object" || call.target.target.empty() || call.function.empty())
        return IF_INVALID_ARGUMENT;
    if (!valid_import_object(call.arguments, false) ||
        !valid_import_object(call.expected_properties, true))
        return IF_INVALID_ARGUMENT;
    return IF_OK;
}
uint32_t IF_CALL invoke(IF_Owner owner, const IF_InvokeSpec* input, IF_Request* output) {
    return guarded([&]() -> uint32_t {
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Work work;
        if (const auto error = invoke_work(owner, input, work))
            return error;
        std::scoped_lock lock(host->mutex);
        return host->enqueue(std::move(work), output);
    });
}
#ifdef INFINIFUSION_DEVELOPMENT
uint32_t IF_CALL capture(IF_Owner owner, const IF_CaptureQuery* input, IF_Request* output) {
    return guarded([&]() -> uint32_t {
        if (!input || input->size != sizeof(*input) || input->raw_fallback > 1 ||
            input->flags != IF_CAPTURE_EXPECT_IDENTITY || !input->item_limit || !input->max_depth ||
            !input->max_array_elements)
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Work work;
        work.kind = Host::Impl::Work::Capture;
        work.request = std::make_shared<Host::Impl::Request>();
        work.request->owner = owner;
        work.capture_query = {copy_string(input->object_path),
                              input->expected_object_index,
                              input->expected_object_serial,
                              input->start_index,
                              input->item_limit,
                              input->max_array_elements,
                              input->max_depth,
                              input->raw_fallback != 0,
                              true};
        if (work.capture_query.object.empty())
            return IF_INVALID_ARGUMENT;
        std::scoped_lock lock(host->mutex);
        return host->enqueue(std::move(work), output);
    });
}
uint32_t IF_CALL reflection_dump(IF_Owner owner, const IF_ReflectionQuery* input, IF_Request* output) {
    return guarded([&]() -> uint32_t {
        if (!input || input->size != sizeof(*input) || input->flags || !input->scan_limit || !input->result_limit)
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Work work;
        work.kind = Host::Impl::Work::Reflection;
        work.request = std::make_shared<Host::Impl::Request>();
        work.request->owner = owner;
        work.reflection_query = {input->start_index, input->scan_limit, input->result_limit};
        std::scoped_lock lock(host->mutex);
        return host->enqueue(std::move(work), output);
    });
}
uint32_t IF_CALL copy_capture(IF_Owner owner, IF_Request id, uint64_t offset, char* buffer, uint32_t capacity,
                              uint32_t* copied, uint64_t* total) {
    return guarded([&]() -> uint32_t {
        if (!copied || !total || (capacity && !buffer))
            return IF_INVALID_ARGUMENT;
        *copied = 0;
        *total = 0;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        auto request = host->lookup(owner, id);
        if (!request)
            return IF_INVALID_HANDLE;
        if (!request->summary.settled)
            return IF_NOT_READY;
        if (request->summary.error)
            return request->summary.error;
        const auto& payload = request->capture_payload;
        if (payload.empty())
            return IF_NOT_FOUND;
        *total = payload.size();
        if (offset > payload.size())
            return IF_INVALID_ARGUMENT;
        *copied = static_cast<uint32_t>(std::min<uint64_t>(capacity, payload.size() - offset));
        if (*copied)
            std::memcpy(buffer, payload.data() + static_cast<std::size_t>(offset), *copied);
        return IF_OK;
    });
}
#endif
uint32_t remove_or_disable(IF_Owner owner, IF_String id, IF_Request* output, bool disable) {
    return guarded([&]() -> uint32_t {
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Work work;
        work.kind = disable ? Host::Impl::Work::Disable : Host::Impl::Work::Remove;
        work.request = std::make_shared<Host::Impl::Request>();
        work.request->owner = owner;
        work.set_id = copy_string(id);
        if (!disable && work.set_id.starts_with(property_set_prefix))
            return IF_INVALID_ARGUMENT;
        std::scoped_lock lock(host->mutex);
        return host->enqueue(std::move(work), output);
    });
}
uint32_t IF_CALL remove_set(IF_Owner owner, IF_String id, IF_Request* out) {
    return remove_or_disable(owner, id, out, false);
}
uint32_t IF_CALL disable_owner(IF_Owner owner, IF_Request* out) {
    return remove_or_disable(owner, {}, out, true);
}
uint32_t IF_CALL status(IF_Owner owner, IF_Request id, uint32_t index, IF_Status* output) {
    return guarded([&]() -> uint32_t {
        if (!output || output->size != sizeof(*output))
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        auto request = host->lookup(owner, id);
        if (!request)
            return IF_INVALID_HANDLE;
        if (index == UINT32_MAX)
            *output = request->summary;
        else {
            if (index >= request->operations.size())
                return IF_NOT_READY;
            *output = request->operations[index];
        }
        return IF_OK;
    });
}
uint32_t IF_CALL copy_read(IF_Owner owner, IF_Request id, IF_ReadResult* output,
                           const IF_CopyBuffer* buffer) {
    return guarded([&]() -> uint32_t {
        if (!output || output->size != sizeof(*output))
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::shared_ptr<Host::Impl::Request> request;
        {
            std::scoped_lock lock(host->mutex);
            request = host->lookup(owner, id);
            if (!request)
                return IF_INVALID_HANDLE;
            if (!request->read)
                return request->summary.error ? request->summary.error : IF_NOT_READY;
            if (!request->read_value)
                return IF_INTERNAL;
            *output = *request->read;
        }

        const auto payload = copied_payload(*request->read_value);
        output->payload_size = payload.size();
        if (const auto error = copy_buffer_status(buffer, payload.size()))
            return error;
        copy_payload(buffer, payload);
        return IF_OK;
    });
}
uint32_t IF_CALL release(IF_Owner owner, IF_Request id) {
    return guarded([&]() -> uint32_t {
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        auto request = host->lookup(owner, id);
        if (!request)
            return IF_INVALID_HANDLE;
        request->released = true;
        if (request->core_id)
            host->released_core_results.push_back(request->core_id);
        host->requests.erase(id);
        return IF_OK;
    });
}
uint32_t IF_CALL property_open(IF_Owner owner, const IF_PropertySpec* spec, IF_Property* output) {
    return guarded([&]() -> uint32_t {
        if (!spec || !output || spec->size != sizeof(*spec) ||
            (spec->kind > IF_ENUM && spec->kind != IF_BYTES))
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Property property;
        property.owner = owner;
        property.kind = spec->kind;
        property.target = copy_target(spec->target);
        if (property.target.target.empty() || property.target.provider.empty())
            return IF_INVALID_ARGUMENT;
        auto path = core::PropertyPath::parse(copy_string(spec->property));
        if (!path)
            return static_cast<uint32_t>(path.error().code);
        property.path = std::move(path.value());
        property.state.initial.size = property.state.current.size = sizeof(IF_ReadResult);
        property.state.edit.size = sizeof(IF_Status);
        property.state.edit.state = IF_REMOVED;
        property.state.edit.settled = 1;
        property.state.acknowledgement.size = sizeof(IF_Status);
        property.state.acknowledgement.state = IF_COMPLETED;
        property.state.acknowledgement.settled = 1;
        std::scoped_lock lock(host->mutex);
        if (host->faulted)
            return IF_FAULT_ERROR;
        if (!host->owners.contains(owner) || !host->owners.at(owner))
            return IF_STALE_TOKEN;
        if (host->next_property == std::numeric_limits<IF_Property>::max())
            return IF_OUT_OF_RANGE;
        const auto id = host->next_property++;
        property.set_id = std::string(property_set_prefix) + std::to_string(id);
        const auto error = host->refresh(property);
        if (error != IF_OK)
            return error;
        host->properties.emplace(id, std::move(property));
        *output = id;
        return IF_OK;
    });
}
uint32_t IF_CALL property_get(IF_Owner owner, IF_Property id, IF_PropertyState* output,
                              const IF_CopyBuffer* initial, const IF_CopyBuffer* current) {
    return guarded([&]() -> uint32_t {
        if (!output || output->size != sizeof(*output))
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::shared_ptr<const core::Value> first_value, last_value;
        {
            std::scoped_lock lock(host->mutex);
            const auto* property = host->property(owner, id);
            if (!property)
                return IF_INVALID_HANDLE;
            *output = property->state;
            first_value = property->initial_value;
            last_value = property->current_value;
        }

        const auto first = first_value ? copied_payload(*first_value) : std::span<const uint8_t>{};
        const auto last = last_value ? copied_payload(*last_value) : std::span<const uint8_t>{};
        output->initial.payload_size = first.size();
        output->current.payload_size = last.size();
        const auto first_error = copy_buffer_status(initial, first.size());
        const auto last_error = copy_buffer_status(current, last.size());
        if (first_error == IF_INVALID_ARGUMENT || last_error == IF_INVALID_ARGUMENT)
            return IF_INVALID_ARGUMENT;
        if (first_error || last_error)
            return IF_LIMIT_EXCEEDED;
        copy_payload(initial, first);
        copy_payload(current, last);
        return IF_OK;
    });
}
uint32_t IF_CALL property_refresh(IF_Owner owner, IF_Property id) {
    return guarded([&]() -> uint32_t {
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        auto* property = host->property(owner, id);
        if (!property)
            return IF_INVALID_HANDLE;
        return host->refresh(*property);
    });
}
uint32_t set_property_locked(Host::Impl& host, Host::Impl::Property& property, core::Value value,
                             uint32_t flags, uint64_t revision) {
    if (host.disabling_owners.contains(property.owner))
        return IF_STALE_TOKEN;
    if (host.faulted)
        return IF_FAULT_ERROR;
    if (flags & ~3u)
        return IF_INVALID_ARGUMENT;
    if (static_cast<uint32_t>(value.kind()) != property.kind)
        return IF_TYPE_MISMATCH;
    if (value.kind() == core::ValueKind::Float && !std::isfinite(value.as_float()))
        return IF_NOT_FINITE;
    if (property.state.removing)
        return IF_NOT_READY;
    const bool definition = host.logical.contains(property.target.provider);

    if (!definition && !property.state.has_initial && property.state.read_state == IF_REJECTED)
        return property.state.read_error;
    if (!revision) {
        if (property.state.revision == std::numeric_limits<uint64_t>::max())
            return IF_OUT_OF_RANGE;
        revision = property.state.revision + 1;
    }
    if (revision < property.state.revision)
        return IF_STALE_REVISION;
    if (revision == property.state.revision) {
        return property.state.has_intent && property.desired && *property.desired == value &&
                       property.flags == flags
                   ? IF_OK
                   : IF_REVISION_CONFLICT;
    }
    if (definition || property.state.has_initial)
        return host.queue_edit(property, std::move(value), flags, revision);
    property.desired = std::move(value);
    property.flags = flags;
    property.deferred = true;
    property.state.has_intent = 1;
    property.state.revision = revision;
    property.state.edit = {};
    property.state.edit.size = sizeof(IF_Status);
    property.state.edit.state = property.state.read_state;
    property.state.edit.pending_count = 1;
    property.state.edit.revision = revision;
    return IF_OK;
}
uint32_t IF_CALL property_set(IF_Owner owner, IF_Property id, const IF_Value* input, uint32_t flags,
                              uint64_t revision) {
    return guarded([&]() -> uint32_t {
        if (!input)
            return IF_INVALID_ARGUMENT;
        auto value = copy_value(*input);
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        auto* property = host->property(owner, id);
        if (!property)
            return IF_INVALID_HANDLE;
        return set_property_locked(*host, *property, std::move(value), flags, revision);
    });
}
uint32_t IF_CALL property_reset(IF_Owner owner, IF_Property id, uint32_t flags, uint64_t revision) {
    return guarded([&]() -> uint32_t {
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        auto* property = host->property(owner, id);
        if (!property)
            return IF_INVALID_HANDLE;
        if (!property->state.has_initial || !property->initial_value)
            return IF_NOT_READY;
        return set_property_locked(*host, *property, *property->initial_value, flags, revision);
    });
}
uint32_t IF_CALL property_remove(IF_Owner owner, IF_Property id) {
    return guarded([&]() -> uint32_t {
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        auto* property = host->property(owner, id);
        if (!property)
            return IF_INVALID_HANDLE;
        if (host->faulted)
            return IF_FAULT_ERROR;
        if (!property->state.has_intent || property->state.removing)
            return IF_OK;
        if (property->deferred) {
            property->deferred = false;
            property->state.has_intent = 0;
            property->state.edit = {};
            property->state.edit.size = sizeof(IF_Status);
            property->state.edit.state = IF_REMOVED;
            property->state.edit.settled = 1;
            return IF_OK;
        }
        Host::Impl::Work work;
        work.kind = Host::Impl::Work::Remove;
        work.request = std::make_shared<Host::Impl::Request>();
        work.request->owner = owner;
        work.request->service_owned = true;
        work.set_id = property->set_id;
        IF_Request request{};
        const auto error = host->enqueue(std::move(work), &request);
        if (error != IF_OK)
            return error;

        host->release_internal(property->edit_request, true);
        host->cancel_ack(*property);
        property->edit_request = request;
        property->state.removing = 1;
        property->state.edit = host->requests.at(request)->summary;
        return IF_OK;
    });
}
uint32_t IF_CALL property_close(IF_Owner owner, IF_Property id) {
    return guarded([&]() -> uint32_t {
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        auto* property = host->property(owner, id);
        if (!property)
            return IF_INVALID_HANDLE;
        if (property->state.has_intent || property->state.removing)
            return IF_REVISION_CONFLICT;
        host->release_internal(property->read_request, true);
        host->release_internal(property->edit_request, true);
        host->release_internal(property->ack_request, true);
        host->properties.erase(id);
        return IF_OK;
    });
}
uint32_t IF_CALL property_resume(IF_Owner owner, IF_Property id, const IF_Value* observed) {
    return guarded([&]() -> uint32_t {
        if (!observed)
            return IF_INVALID_ARGUMENT;
        auto value = copy_value(*observed);
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        auto* property = host->property(owner, id);
        if (!property)
            return IF_INVALID_HANDLE;
        if (!property->state.has_intent || property->state.removing || property->deferred)
            return IF_NOT_READY;
        if (observed->kind != property->kind)
            return IF_TYPE_MISMATCH;
        Host::Impl::Work work;
        work.kind = Host::Impl::Work::Resume;
        work.request = std::make_shared<Host::Impl::Request>();
        work.request->owner = owner;
        work.request->service_owned = true;
        work.set_id = property->set_id;
        work.revision = property->state.revision;
        work.observed = std::move(value);
        IF_Request request{};
        const auto error = host->enqueue(std::move(work), &request);
        if (error != IF_OK)
            return error;
        host->release_internal(property->ack_request, true);
        property->ack_request = request;
        property->state.acknowledgement = host->requests.at(request)->summary;
        return IF_OK;
    });
}
uint32_t IF_CALL resume(IF_Owner owner, IF_String id, uint64_t revision, uint32_t index,
                        const IF_Value* observed, IF_Request* output) {
    return guarded([&]() -> uint32_t {
        if (!observed || !revision)
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Work work;
        work.kind = Host::Impl::Work::Resume;
        work.request = std::make_shared<Host::Impl::Request>();
        work.request->owner = owner;
        work.set_id = copy_string(id);
        work.revision = revision;
        work.operation_index = index;
        if (work.set_id.starts_with(property_set_prefix))
            return IF_INVALID_ARGUMENT;
        work.observed = copy_value(*observed);
        std::scoped_lock lock(host->mutex);
        return host->enqueue(std::move(work), output);
    });
}
uint32_t IF_CALL metrics(IF_Metrics* output) {
    return guarded([&]() -> uint32_t {
        if (!output || output->size != sizeof(*output))
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        *output = host->telemetry;
        output->queue_depth = host->queue.size();
        output->retained_results = host->requests.size();
        output->property_bindings = host->properties.size();
        output->faulted = host->faulted;
        return IF_OK;
    });
}
uint32_t IF_CALL cancel(IF_Owner owner, IF_Request id) {
    return guarded([&]() -> uint32_t {
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        auto request = host->lookup(owner, id);
        if (!request)
            return IF_INVALID_HANDLE;
        if (request->disabling)
            return IF_INVALID_ARGUMENT;
        if (request->summary.observed)
            return static_cast<uint32_t>(core::ErrorCode::RevisionConflict);
        request->cancelled = true;
        return IF_OK;
    });
}
uint32_t IF_CALL backend_info(IF_BackendInfo* output) {
    return guarded([&]() -> uint32_t {
        if (!output || output->size != sizeof(*output))
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        *output = host->backend;
        return output->certification ? IF_OK : IF_NOT_READY;
    });
}
uint32_t IF_CALL capabilities(IF_Capability* out, uint32_t capacity, uint32_t* count) {
    return guarded([&]() -> uint32_t {
        if (!count || (capacity && !out))
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        const bool operational = host->ready && !host->faulted;
        const auto game = host->game_services ? host->game_services->operations() : GameServiceOperations{};
        const auto& publication = host->publication_support;
        const auto provider = [&](const char* id) {
            return operational && host->providers.contains(id);
        };

        struct Entry {
            const char* id;
            uint32_t minor;
            bool available;
        };
        const Entry entries[] = {
            {"infinifusion.core.patch_sets", 0, !host->faulted},
            {"unreal.reflected.read", 0, provider("unreal.object")},
            {"unreal.scalar.assign", 0, provider("unreal.object")},
            {"infinifusion.properties", 0, !host->faulted},
            {"infinifusion.catalogs", 0, !host->faulted},
            {"smtvv.tbcr", 0, operational && publication.tbcr_update},
            {"smtvv.tbcr.append", 0, operational && publication.tbcr_append},
            {"unreal.table_definition", 0, operational && publication.table},
            {"unreal.message_definition", 0, operational && publication.message},
            {"unreal.reflection.inspect", 0, provider("unreal.inspection")},
            {"unreal.object.search", 0, operational && game.search},
            {"unreal.function.invoke", 1,
             operational && game.invoke},
#ifdef INFINIFUSION_DEVELOPMENT
            {"unreal.capture", 0, operational && static_cast<bool>(host->capture_service)},
            {"unreal.reflection.dump", 0, operational && static_cast<bool>(host->capture_service)},
#endif
            {"infinifusion.events", 0, !host->faulted},
            {"infinifusion.callbacks", 0, !host->faulted},
            {"infinifusion.tick", 0, operational},

            {"unreal.function_hooks", 0, operational && host->available_services.contains("unreal.function_hooks")},

            {"smtvv.unit_cap", 0, provider("smtvv.unit_cap")},

            {"smtvv.stat_item_limit", 0,
             operational && host->available_services.contains("smtvv.stat_item_limit")},
        };
        *count = static_cast<uint32_t>(std::size(entries));
        if (capacity < *count)
            return static_cast<uint32_t>(core::ErrorCode::LimitExceeded);
        for (uint32_t i = 0; i < *count; ++i) {
            out[i] = {};
            text_copy(out[i].id, entries[i].id);
            out[i].major = 1;
            out[i].minor = entries[i].minor;
            out[i].available = entries[i].available;
        }
        return IF_OK;
    });
}
uint32_t IF_CALL tbcr_state(IF_String asset, IF_TbcrState* output) {
    return guarded([&]() -> uint32_t {
        if (!output || output->size != sizeof(*output))
            return IF_INVALID_ARGUMENT;
        const auto copied_asset = copy_string(asset);
        if (copied_asset.empty())
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        const auto observed = host->tbcr_observations.find(copied_asset);
        if (observed == host->tbcr_observations.end())
            return IF_NOT_FOUND;
        *output = observed->second;
        return IF_OK;
    });
}
uint32_t IF_CALL table_state(IF_String asset, IF_TableState* output) {
    return guarded([&]() -> uint32_t {
        if (!output || output->size != sizeof(*output))
            return IF_INVALID_ARGUMENT;
        const auto copied_asset = copy_string(asset);
        if (copied_asset.empty())
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        const auto found = host->table_observations.find(copied_asset);
        if (found == host->table_observations.end())
            return IF_NOT_FOUND;
        *output = found->second;
        return IF_OK;
    });
}
uint32_t IF_CALL event_subscribe(IF_Owner owner, uint32_t kinds) {
    return guarded([&]() -> uint32_t {
        if (kinds & ~(IF_EVENT_TABLE_PUBLICATION | IF_EVENT_TBCR_PUBLICATION))
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        if (!host->owners.contains(owner) || !host->owners.at(owner) ||
            host->disabling_owners.contains(owner))
            return IF_STALE_TOKEN;
        if (kinds)
            host->subscriptions[owner].kinds = kinds;
        else
            host->subscriptions.erase(owner);
        return IF_OK;
    });
}
uint32_t IF_CALL event_read(IF_Owner owner, IF_Event* output, const IF_CopyBuffer* asset) {
    return guarded([&]() -> uint32_t {
        if (!output || output->size != sizeof(*output))
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->mutex);
        const auto found = host->subscriptions.find(owner);
        if (found == host->subscriptions.end() || found->second.queue.empty())
            return IF_NOT_FOUND;
        const auto& event = found->second.queue.front();
        *output = event.header;
        if (const auto error = copy_buffer_status(asset, event.asset.size()))
            return error;
        std::memcpy(asset->data, event.asset.data(), event.asset.size());
        found->second.queue.pop_front();
        return IF_OK;
    });
}
void IF_CALL log(IF_Owner owner, uint32_t level, IF_String message) {
    (void)guarded([&]() -> uint32_t {
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        auto copied = copy_string(message);
        std::scoped_lock lock(host->mutex);
        const auto found = host->owner_ids.find(owner);
        host->log(source_line(found == host->owner_ids.end() ? "unregistered owner " + std::to_string(owner)
                                                              : found->second,
                              level, copied));
        return IF_OK;
    });
}
uint32_t IF_CALL callback_register(IF_Owner owner, const IF_CallbackSpec* input, IF_Callback* output) {
    return guarded([&]() -> uint32_t {
        if (!input || !output || input->size != sizeof(*input) || input->flags || !input->function)
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        auto callback = std::make_shared<Host::Impl::Callback>();
        callback->owner = owner;
        callback->point = copy_string(input->point);
        callback->target = copy_string(input->target);
        callback->function = input->function;
        callback->user_data = input->user_data;
        std::scoped_lock lock(host->mutex);
        if (host->faulted)
            return IF_FAULT_ERROR;
        const auto order = host->owner_order.find(owner);
        if (!host->owners.contains(owner) || !host->owners.at(owner) || host->disabling_owners.contains(owner) ||
            order == host->owner_order.end())
            return IF_STALE_TOKEN;
        const auto point = host->callback_points.find(callback->point);
        if (point == host->callback_points.end())
            return IF_NOT_FOUND;
        if (point->second == callback->target.empty())
            return IF_INVALID_ARGUMENT;
        if (host->next_callback == std::numeric_limits<IF_Callback>::max())
            return IF_LIMIT_EXCEEDED;
        callback->id = host->next_callback++;
        callback->priority = order->second.first;
        callback->ordering_key = order->second.second;
        callback->owner_id = host->owner_ids.at(owner);
        const auto key = [](const auto& item) {
            return std::tie(item->priority, item->ordering_key, item->owner_id, item->id);
        };
        std::scoped_lock registry(host->callback_mutex);
        host->callbacks.insert(std::upper_bound(host->callbacks.begin(), host->callbacks.end(), callback,
                                                [&](const auto& a, const auto& b) { return key(a) < key(b); }),
                               callback);
        host->publish_callbacks();
        *output = callback->id;
        return IF_OK;
    });
}
uint32_t IF_CALL callback_unregister(IF_Owner owner, IF_Callback id) {
    return guarded([&]() -> uint32_t {
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        std::scoped_lock lock(host->callback_mutex);
        const auto found = std::find_if(host->callbacks.begin(), host->callbacks.end(), [&](const auto& item) {
            return item->id == id && item->owner == owner;
        });
        if (found == host->callbacks.end())
            return IF_INVALID_HANDLE;
        (*found)->active = false;
        host->callbacks.erase(found);
        host->publish_callbacks();
        return IF_OK;
    });
}
uint32_t IF_CALL context_get(IF_Context id, IF_String name, IF_ReadResult* output, const IF_CopyBuffer* payload) {
    return guarded([&]() -> uint32_t {
        if (!output || output->size != sizeof(*output))
            return IF_INVALID_ARGUMENT;
        auto* context = CallbackContext::find(id);
        if (!context)
            return IF_INVALID_HANDLE;
        const auto key = copy_string(name);
        std::optional<core::Value> value;
        if (const auto written = context->writes.find(key); written != context->writes.end())
            value = written->second;
        else if (!context->frame)
            return IF_NOT_FOUND;
        else {
            auto result = context->frame->get(key);
            if (!result)
                return static_cast<uint32_t>(result.error().code);
            value = std::move(result.value());
        }
        *output = copied_metadata(*value);
        const auto bytes = copied_payload(*value);
        if (const auto error = copy_buffer_status(payload, bytes.size()))
            return error;
        copy_payload(payload, bytes);
        return IF_OK;
    });
}
uint32_t IF_CALL context_set(IF_Context id, IF_String name, const IF_Value* input) {
    return guarded([&]() -> uint32_t {
        if (!input)
            return IF_INVALID_ARGUMENT;
        auto* context = CallbackContext::find(id);
        if (!context)
            return IF_INVALID_HANDLE;
        auto key = copy_string(name);
        auto value = copy_value(*input);
        if (!context->frame)
            return IF_NOT_FOUND;
        if (const auto error = context->frame->check(key, value); !error.ok())
            return static_cast<uint32_t>(error.code);
        context->writes.insert_or_assign(std::move(key), std::move(value));
        return IF_OK;
    });
}
uint32_t IF_CALL context_read(IF_Context id, const IF_Target* target, IF_String property, IF_Request* output) {
    return guarded([&]() -> uint32_t {
        auto* context = CallbackContext::find(id);
        if (!context)
            return IF_INVALID_HANDLE;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Work work;
        if (const auto error = read_work(context->owner, target, property, work))
            return error;
        std::unique_lock lock(host->mutex);
        return host->run_now(active_host.load(), std::move(work), output, lock);
    });
}
uint32_t IF_CALL context_invoke(IF_Context id, const IF_InvokeSpec* input, IF_Request* output) {
    return guarded([&]() -> uint32_t {
        auto* context = CallbackContext::find(id);
        if (!context)
            return IF_INVALID_HANDLE;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Work work;
        if (const auto error = invoke_work(context->owner, input, work))
            return error;
        std::unique_lock lock(host->mutex);
        return host->run_now(active_host.load(), std::move(work), output, lock);
    });
}
}

Host::Host() : impl_(std::make_unique<Impl>()) {
    const auto tbcr_error = impl_->engine.add_provider(impl_->tbcr);
    if (!tbcr_error.ok())
        throw std::logic_error(tbcr_error.message);
    impl_->providers.insert(std::string(impl_->tbcr->id()));
    impl_->logical.insert(std::string(impl_->tbcr->id()));
    const auto table_error = impl_->engine.add_provider(impl_->tables);
    if (!table_error.ok())
        throw std::logic_error(table_error.message);
    impl_->providers.insert(std::string(impl_->tables->id()));
    impl_->logical.insert(std::string(impl_->tables->id()));
    const auto message_error = impl_->engine.add_provider(impl_->messages);
    if (!message_error.ok())
        throw std::logic_error(message_error.message);
    impl_->providers.insert(std::string(impl_->messages->id()));
    impl_->logical.insert(std::string(impl_->messages->id()));
    Host* expected = nullptr;
    if (!active_host.compare_exchange_strong(expected, this))
        throw std::logic_error("one API host per process");
}
Host::~Host() {
    active_host.store(nullptr);
}
Host::Impl& Host::impl() {
    return *impl_;
}
IF_Api Host::api() const {
    return {sizeof(IF_Api),
            IF_API_VERSION,
            register_owner,
            submit,
            read,
            remove_set,
            disable_owner,
            status,
            copy_read,
            release,
            cancel,
            capabilities,
            infinifusion::host::log,
            resume,
            metrics,
            property_open,
            property_get,
            property_refresh,
            property_set,
            property_reset,
            property_remove,
            property_close,
            property_resume,
            catalog_publish,
            tbcr_state,
            tbcr_compile_append,
            tbcr_compile_update,
            table_state,
            object_search,
            invoke,
#ifdef INFINIFUSION_DEVELOPMENT
            capture,
            backend_info,
            copy_capture
#else
            nullptr,
            backend_info,
            nullptr
#endif
            ,
            event_subscribe,
            event_read,
#ifdef INFINIFUSION_DEVELOPMENT
            reflection_dump,
#else
            nullptr,
#endif
            callback_register,
            callback_unregister,
            context_get,
            context_set,
            context_read,
            context_invoke};
}
#ifdef INFINIFUSION_DEVELOPMENT
void Host::set_capture_service(std::shared_ptr<CaptureService> service) {
    std::scoped_lock lock(impl_->mutex);
    impl_->capture_service = std::move(service);
}
#endif
void Host::set_backend_info(const IF_BackendInfo& info) {
    std::scoped_lock lock(impl_->mutex);
    impl_->backend = info;
}
void Host::set_game_services(std::shared_ptr<GameServices> services) {
    std::scoped_lock lock(impl_->mutex);
    impl_->game_services = std::move(services);
}
void Host::set_publication_support(PublicationSupport support) {
    std::scoped_lock lock(impl_->mutex);
    impl_->publication_support = support;
}
core::Error Host::add_provider(std::shared_ptr<core::Provider> provider) {
    std::scoped_lock lock(impl_->mutex);
    const std::string id = provider ? std::string(provider->id()) : "";
    const bool logical = provider && provider->logical_definition();
    auto error = impl_->engine.add_provider(std::move(provider));
    if (error.ok()) {
        impl_->providers.insert(id);
        if (logical)
            impl_->logical.insert(id);
    }
    return error;
}
std::vector<core::TbcrPatchProvider::Definition> Host::tbcr_definitions() {
    const auto lock = host_lock(this, impl_->mutex);
    if (const auto* context = executor_context(this))
        return context->logical_ready ? impl_->tbcr->definitions()
                                      : std::vector<core::TbcrPatchProvider::Definition>{};
    if (impl_->faulted)
        return {};
    return impl_->tbcr->definitions();
}
std::vector<core::TablePatchProvider::Definition> Host::table_definitions() {
    const auto lock = host_lock(this, impl_->mutex);
    if (const auto* context = executor_context(this))
        return context->logical_ready ? impl_->tables->definitions()
                                      : std::vector<core::TablePatchProvider::Definition>{};
    if (impl_->faulted)
        return {};
    return impl_->tables->definitions();
}
std::vector<core::TablePatchProvider::Definition> Host::message_definitions() {
    const auto lock = host_lock(this, impl_->mutex);
    if (const auto* context = executor_context(this))
        return context->logical_ready ? impl_->messages->definitions()
                                      : std::vector<core::TablePatchProvider::Definition>{};
    if (impl_->faulted)
        return {};
    return impl_->messages->definitions();
}
void Host::table_observed(std::string_view asset, const IF_TableState& state) {
    if (asset.empty() || asset.find('\0') != asset.npos || state.size != sizeof(state))
        throw std::invalid_argument("invalid copied table observation");
    const auto lock = host_lock(this, impl_->mutex);
    if (const auto* context = executor_context(this); context && !context->logical_ready)
        return;
    auto copied = state;
    copied.message[sizeof(copied.message) - 1] = 0;
    auto& stored = impl_->table_observations[std::string(asset)];

    const bool changed = !stored.size || stored.state != copied.state || stored.error != copied.error ||
                         stored.application != copied.application ||
                         std::strcmp(stored.message, copied.message);
    stored = copied;
    if (changed)
        impl_->emit(IF_EVENT_TABLE_PUBLICATION, asset, copied.state, copied.error, copied.application,
                    copied.message);
}
void Host::tbcr_observed(std::string_view asset, const IF_TbcrState& state) {
    if (asset.empty() || asset.find('\0') != asset.npos || state.size != sizeof(state))
        throw std::invalid_argument("invalid copied TBCR observation");
    const auto lock = host_lock(this, impl_->mutex);
    if (const auto* context = executor_context(this); context && !context->logical_ready)
        return;
    auto& observations = impl_->tbcr_observations;
    const std::string key(asset);
    auto copied = state;
    copied.message[sizeof(copied.message) - 1] = 0;
    auto& stored = observations[key];
    const bool changed = !stored.size || stored.state != copied.state || stored.error != copied.error ||
                         stored.application != copied.application ||
                         std::strcmp(stored.message, copied.message);
    stored = copied;
    if (changed)
        impl_->emit(IF_EVENT_TBCR_PUBLICATION, asset, copied.state, copied.error, copied.application,
                    copied.message);
}
void Host::set_runtime_ready(bool ready) {
    std::scoped_lock lock(impl_->mutex);
    impl_->ready = ready;
    impl_->dispatch_open = ready && !impl_->faulted;
}
std::vector<std::string> Host::object_targets() {
    std::scoped_lock lock(impl_->mutex);
    return impl_->engine.targets("unreal.object");
}
std::optional<std::vector<std::string>> Host::changed_object_targets(uint64_t& generation) {
    std::unique_lock lock(impl_->mutex, std::try_to_lock);
    if (!lock.owns_lock() || generation == impl_->definitions_generation)
        return std::nullopt;
    auto targets = impl_->engine.targets("unreal.object");
    generation = impl_->definitions_generation;
    return targets;
}
std::optional<std::vector<std::string>> Host::changed_definition_packages(uint64_t& generation) {
    std::unique_lock lock(impl_->mutex, std::try_to_lock);
    if (!lock.owns_lock() || generation == impl_->definitions_generation || impl_->faulted)
        return std::nullopt;
    std::set<std::string> packages;
    const auto add = [&](std::string_view text) {
        for (auto at = text.find("/Game/"); at != std::string_view::npos; at = text.find("/Game/", at + 1)) {
            auto end = at;
            while (end < text.size() && text[end] != '.' && text[end] != '"' && text[end] != '\'' &&
                   text[end] != ')' && text[end] != ',' && text[end] != ' ')
                ++end;
            packages.emplace(text.substr(at, end - at));
        }
    };
    for (const auto* provider : {impl_->tables.get(), impl_->messages.get()})
        for (const auto& definition : provider->definitions()) {
            add(definition.asset);
            for (const auto& [field, text] : definition.fields)
                add(text);
        }
    generation = impl_->definitions_generation;
    return std::vector<std::string>(packages.begin(), packages.end());
}
bool Host::notify_target(std::string_view provider, std::string_view target) {
    std::unique_lock lock(impl_->mutex, std::try_to_lock);
    if (!lock.owns_lock())
        return false;
    impl_->engine.notify_target(provider, target);
    impl_->dirty = true;
    return true;
}
void Host::fault(std::string message) {
    std::scoped_lock lock(impl_->mutex);
    impl_->faulted = true;
    impl_->dispatch_open = false;
    impl_->log("API FAULT: " + message);
    for (auto& [id, request] : impl_->requests) {
        (void)id;
        if (request->read || request->cancelled)
            continue;
        request->summary.state = IF_FAULTED;
        request->summary.error = IF_FAULT_ERROR;
        request->summary.settled = 1;
        request->summary.pending_count = 0;
        text_copy(request->summary.message, message);
        for (auto& operation : request->operations) {
            operation.state = IF_FAULTED;
            operation.error = IF_FAULT_ERROR;
            operation.settled = 1;
            operation.pending_count = 0;
            text_copy(operation.message, message);
        }
    }
    impl_->queue.clear();
    impl_->update_properties();
    for (auto& [id, property] : impl_->properties) {
        (void)id;
        property.state.read_state = IF_FAULTED;
        property.state.read_error = IF_FAULT_ERROR;
        property.state.edit.state = IF_FAULTED;
        property.state.edit.error = IF_FAULT_ERROR;
        property.state.edit.settled = 1;
        text_copy(property.state.edit.message, message);
    }
}
void Host::log(std::string_view source, uint32_t level, std::string_view message) {
    auto line = source_line(source, level, message);
    const auto lock = host_lock(this, impl_->mutex);
    impl_->log(std::move(line));
}
void Host::drain_logs(const std::function<void(std::string_view)>& sink) {
    std::deque<std::string> logs;
    {
        std::scoped_lock lock(impl_->mutex, impl_->callback_mutex);
        logs.swap(impl_->logs);
        for (auto& line : impl_->callback_logs)
            logs.push_back(std::move(line));
        impl_->callback_logs.clear();
    }
    for (const auto& message : logs)
        sink(message);
}
TimingWindow Host::drain_timing() {
    std::vector<uint64_t> samples;
    TimingWindow result;
    {
        std::scoped_lock lock(impl_->mutex);
        samples.swap(impl_->timing_samples);
        result.dropped = impl_->timing_dropped;
        result.prefix_max_us = impl_->prefix_max_us;
        result.reconcile_max_us = impl_->reconcile_max_us;
        result.status_max_us = impl_->status_max_us;
        result.bind_max_us = impl_->bind_max_us;
        result.prepare_max_us = impl_->prepare_max_us;
        result.admission_max_us = impl_->admission_max_us;
        result.dispatch_max_us = impl_->dispatch_max_us;
        result.properties_max_us = impl_->properties_max_us;
        impl_->prefix_max_us = impl_->reconcile_max_us = impl_->status_max_us = 0;
        impl_->bind_max_us = impl_->prepare_max_us = 0;
        impl_->admission_max_us = impl_->dispatch_max_us = impl_->properties_max_us = 0;
        impl_->timing_dropped = 0;
    }
    if (samples.empty())
        return result;
    std::sort(samples.begin(), samples.end());
    result.count = samples.size();
    const auto percentile = [&](std::size_t percent) {
        return samples[(samples.size() * percent + 99) / 100 - 1];
    };
    result.p50_us = percentile(50);
    result.p95_us = percentile(95);
    result.p99_us = percentile(99);
    result.max_us = samples.back();
    return result;
}
void Host::executor_tick(std::chrono::steady_clock::time_point deadline,
                         std::chrono::steady_clock::time_point callback_start) {
    impl_->end_callback_frame();
    (void)executor_pass(deadline, callback_start, false);
    dispatch("infinifusion.tick", {}, nullptr);
}
void Host::set_service(std::string id, bool available) {
    std::scoped_lock lock(impl_->mutex);
    if (available)
        impl_->available_services.insert(std::move(id));
    else
        impl_->available_services.erase(id);
}
void Host::add_callback_point(std::string point, bool targeted) {
    std::scoped_lock lock(impl_->mutex);
    impl_->callback_points.insert_or_assign(std::move(point), targeted);
}
std::uint64_t Host::callback_generation() const noexcept {
    return impl_->callback_generation.load(std::memory_order_acquire);
}
std::vector<std::string> Host::callback_targets(std::string_view point) {
    std::shared_ptr<const Impl::CallbackTable> table;
    {
        std::scoped_lock lock(impl_->callback_mutex);
        table = impl_->table;
    }
    std::vector<std::string> targets;
    if (!table)
        return targets;
    if (const auto found = table->find(point); found != table->end())
        for (const auto& [target, callbacks] : found->second)
            targets.push_back(target);
    return targets;
}
void Host::dispatch(std::string_view point, std::string_view target, CallbackFrame* frame) {
    if (!impl_->callback_count.load(std::memory_order_relaxed) || !impl_->dispatch_open)
        return;
    std::shared_ptr<const Impl::CallbackTable> table;
    {
        std::scoped_lock lock(impl_->callback_mutex);
        table = impl_->table;
    }
    if (!table)
        return;
    const auto at_point = table->find(point);
    if (at_point == table->end())
        return;
    const auto found = at_point->second.find(target);
    if (found == at_point->second.end())
        return;
    if (const auto* context = executor_context(this); context && context->locked) {

        std::scoped_lock lock(impl_->callback_mutex);
        impl_->callback_logs.push_back("API callback point " + std::string(point) +
                                       " reached inside the executor; callbacks not run");
        return;
    }
    for (const auto& callback : found->second) {
        if (!callback->active)
            continue;
        const auto id = impl_->next_context.fetch_add(1);
        const auto started = std::chrono::steady_clock::now();
        uint32_t code{};
        std::string commit_error;
        {
            CallbackContext context(id, callback->owner, frame);
            try {
                code = callback->function(id, callback->id, callback->user_data);
            } catch (...) {
                code = IF_INTERNAL;
            }
            for (auto it = context.writes.begin(); code == IF_OK && it != context.writes.end(); ++it)
                if (auto error = frame->set(it->first, it->second); !error.ok()) {
                    code = static_cast<uint32_t>(error.code);
                    commit_error = " writing " + (it->first.empty() ? std::string("the result") : it->first) +
                                   ": " + error.message;
                }
        }
        callback->frame_us += std::chrono::duration_cast<std::chrono::microseconds>(
                                  std::chrono::steady_clock::now() - started)
                                  .count();
        ++callback->frame_runs;
        if (code == IF_OK) {
            callback->failures = 0;
            callback->frame_failed = false;
            continue;
        }

        if (std::exchange(callback->frame_failed, true))
            continue;
        std::scoped_lock lock(impl_->callback_mutex);
        const auto failures = ++callback->failures;
        impl_->callback_logs.push_back(source_line(callback->owner_id, 2,
                                                   "callback " + std::to_string(callback->id) + " at " +
                                                       std::string(point) + " failed with error " +
                                                       std::to_string(code) + commit_error +
                                                       "; the game kept its own values"));
        if (failures >= 3 && callback->active.exchange(false)) {
            std::erase(impl_->callbacks, callback);
            impl_->publish_callbacks();
            impl_->callback_logs.push_back(source_line(callback->owner_id, 2,
                                                       "callback " + std::to_string(callback->id) +
                                                           " unregistered after failing 3 frames in a row"));
        }
    }
}
bool Host::executor_definitions(std::chrono::steady_clock::time_point deadline) {
    return executor_pass(deadline, {}, true);
}
bool Host::executor_object_definitions(std::string_view target,
                                       std::chrono::steady_clock::time_point deadline, bool refresh) {
    if (target.empty())
        return false;
    return executor_pass(deadline, {}, true, target, refresh);
}
bool Host::executor_pass(std::chrono::steady_clock::time_point deadline,
                         std::chrono::steady_clock::time_point callback_start, bool definitions,
                         std::string_view object_target, bool refresh_object) {
    const auto started = callback_start == std::chrono::steady_clock::time_point{}
                             ? std::chrono::steady_clock::now()
                             : callback_start;

    if (deadline == std::chrono::steady_clock::time_point{})
        deadline = std::chrono::steady_clock::time_point::max();
    if (const auto* context = executor_context(this))
        return definitions && object_target.empty() && context->logical_ready &&
               std::chrono::steady_clock::now() < deadline;
    std::unique_lock lock(impl_->mutex, std::defer_lock);

    if (definitions) {
        if (std::chrono::steady_clock::now() >= deadline || !lock.try_lock_until(deadline))
            return false;
        if (std::chrono::steady_clock::now() >= deadline)
            return false;
    } else if (!lock.try_lock())
        return false;

    const bool logical_only = definitions && object_target.empty();
    if ((!impl_->ready && !logical_only) || impl_->faulted) {

        if (!definitions) {
            std::size_t processed{};
            for (auto it = impl_->queue.begin();
                 it != impl_->queue.end() && processed < 8 && std::chrono::steady_clock::now() < deadline;) {
                if (!Impl::game_work(it->kind)) {
                    ++it;
                    continue;
                }
                auto work = std::move(*it);
                it = impl_->queue.erase(it);
                impl_->execute_game(work, deadline);
                ++processed;
            }
        }
        return false;
    }
    if (!object_target.empty() && std::find(impl_->providers.begin(), impl_->providers.end(),
                                            "unreal.object") == impl_->providers.end())
        return false;
    ExecutorContext context(this);
    const auto structural_pending = [&] {
        return std::any_of(impl_->queue.begin(), impl_->queue.end(),
                           [](const auto& work) { return !Impl::query_work(work.kind); });
    };

    context.logical_ready = !impl_->definitions_dirty && !structural_pending();

    auto phase_mark = std::chrono::steady_clock::now();
    const auto phase_us = [&] {
        const auto now = std::chrono::steady_clock::now();
        const auto elapsed = static_cast<uint64_t>(
            std::max<int64_t>(0, std::chrono::duration_cast<std::chrono::microseconds>(now - phase_mark).count()));
        phase_mark = now;
        return elapsed;
    };
    const auto prefix_us = static_cast<uint64_t>(std::max<int64_t>(
        0, std::chrono::duration_cast<std::chrono::microseconds>(phase_mark - started).count()));
    uint64_t admission_us{}, reconcile_us{}, status_us{}, dispatch_us{}, properties_us{};
    if (!definitions)
        impl_->prefix_max_us = std::max(impl_->prefix_max_us, prefix_us);

    for (const auto core_id : impl_->released_core_results) {
        const bool retained = std::any_of(impl_->requests.begin(), impl_->requests.end(),
                                          [&](const auto& item) { return item.second->core_id == core_id; });
        if (!retained)
            (void)impl_->engine.release_request(core_id);
    }
    impl_->released_core_results.clear();
    std::size_t processed{};
    const auto queue_at_start = impl_->queue.size();

    bool periodic_due = false;
    if (!definitions && !impl_->polling_idle && started >= impl_->next_reconcile) {
        periodic_due = impl_->engine.polling_due(impl_->periodic_providers());
        impl_->polling_idle = !periodic_due;
    }
    const bool reconcile_first = impl_->dirty || periodic_due;
    std::size_t cursor{};
    const auto frontier = definitions ? queue_at_start : std::min<std::size_t>(8, queue_at_start);
    while ((definitions || !reconcile_first) && cursor < impl_->queue.size() && processed < frontier &&
           std::chrono::steady_clock::now() < deadline) {

        const auto kind = impl_->queue[cursor].kind;
        if (definitions && Impl::query_work(kind)) {
            ++cursor;
            ++processed;
            continue;
        }
        if (!definitions && Impl::game_work(kind) && !context.logical_ready) {

            ++cursor;
            continue;
        }
        ++processed;
        auto work = std::move(impl_->queue[cursor]);
        impl_->queue.erase(impl_->queue.begin() + cursor);
        const Impl::SlowWork timed(*impl_, work);
        auto& request = *work.request;
        if (Impl::game_work(work.kind)) {

            impl_->execute_game(work, deadline, &lock);
            continue;
        }
        if (request.cancelled) {
            request.summary.state = IF_CANCELLED;
            request.summary.error = IF_CANCELLED_ERROR;
            request.summary.observed = 1;
            request.summary.settled = 1;
            continue;
        }
        request.summary.observed = 1;
        if (work.kind == Impl::Work::Read) {
            if (impl_->complete_read(request, impl_->engine.read(request.owner, work.target, work.path)) &&
                !request.released)
                impl_->queue.push_back(std::move(work));
            continue;
        }
        if (work.kind == Impl::Work::Resume) {
            const auto error = impl_->engine.resume(request.owner, work.set_id, work.revision,
                                                    work.operation_index, work.observed);
            request.summary.state = error.ok() ? IF_COMPLETED : IF_REJECTED;
            request.summary.error = static_cast<uint32_t>(error.code);
            request.summary.settled = 1;
            request.summary.revision = work.revision;
            text_copy(request.summary.message, error.message);
            if (error.ok()) {
                impl_->dirty = true;
                impl_->definitions_dirty = true;
                ++impl_->definitions_generation;
                impl_->polling_idle = false;
                context.logical_ready = false;
            }
            continue;
        }
        auto fault = work.fault;
        auto receipt =
            work.kind == Impl::Work::Catalog && fault.member
                ? core::Result<core::RequestReceipt>(work.fault_error)
            : work.kind == Impl::Work::Catalog
                ? impl_->engine.publish_catalog(request.owner, work.revision, std::move(work.catalog), &fault)
            : work.kind == Impl::Work::Submit ? impl_->engine.replace_set(request.owner, std::move(work.set))
            : work.kind == Impl::Work::Remove ? impl_->engine.remove_set(request.owner, work.set_id)
                                              : impl_->engine.disable_owner(request.owner);
        if (!receipt) {
            request.summary.state = IF_REJECTED;
            request.summary.error = static_cast<uint32_t>(receipt.error().code);
            text_copy(request.summary.message, receipt.error().message);
            request.summary.settled = 1;

            request.summary.catalog_member = static_cast<uint32_t>(fault.member);
            request.summary.catalog_assignment = static_cast<uint32_t>(fault.assignment);
        } else {
            request.core_id = receipt->request_id;
            request.summary.revision = receipt->revision;
            if (request.released) {
                const bool retained =
                    std::any_of(impl_->requests.begin(), impl_->requests.end(),
                                [&](const auto& item) { return item.second->core_id == request.core_id; });
                if (!retained)
                    (void)impl_->engine.release_request(request.core_id);
            }
            impl_->dirty = true;
            impl_->definitions_dirty = true;
            ++impl_->definitions_generation;
            impl_->polling_idle = false;
            context.logical_ready = false;
            if (work.kind == Impl::Work::Disable) {
                impl_->owners[request.owner] = false;
                impl_->retire_owner_properties(request.owner);
                impl_->subscriptions.erase(request.owner);
            }
        }
    }
    bool definitions_complete = false;
    admission_us = phase_us();
    const auto now = std::chrono::steady_clock::now();

    if ((definitions || impl_->dirty || impl_->definitions_dirty || periodic_due) && now < deadline &&
        (!definitions || processed == frontier)) {
        impl_->polling_idle = false;
        const std::vector<std::string_view> definition_providers(impl_->logical.begin(), impl_->logical.end());
        core::ReconcileReport report;
        report.active_operations = impl_->telemetry.active_operations;
        report.journal_bytes = impl_->telemetry.journal_bytes;
        const auto merge = [&](const core::ReconcileReport& next) {
            report.active_operations = next.active_operations;
            report.journal_bytes = next.journal_bytes;
            report.processed_operations += next.processed_operations;
            report.provider_calls += next.provider_calls;
            report.expired_journal_bytes += next.expired_journal_bytes;
            report.elapsed_us += next.elapsed_us;
            report.bind_us += next.bind_us;
            report.prepare_us += next.prepare_us;
            report.read_us += next.read_us;
            report.validate_us += next.validate_us;
            report.write_us += next.write_us;
            if (report.error.ok())
                report.error = next.error;
        };

        if (impl_->definitions_dirty) {
            merge(impl_->engine.reconcile(definition_providers));
            if (report.error.ok())
                impl_->definitions_dirty = false;
        }
        context.logical_ready = !impl_->definitions_dirty && !structural_pending();
        bool physical_complete = definitions;
        if (!definitions && report.error.ok() && std::chrono::steady_clock::now() < deadline) {
            const auto periodic_providers = impl_->periodic_providers();

            if (!periodic_providers.empty())
                merge(impl_->engine.reconcile(periodic_providers));
            physical_complete = true;
        }
        if (!object_target.empty() && report.error.ok() && std::chrono::steady_clock::now() < deadline) {
            if (refresh_object)
                impl_->engine.notify_target("unreal.object", object_target);
            constexpr std::array<std::string_view, 1> object_providers{"unreal.object"};
            merge(impl_->engine.reconcile(object_providers));
        }
        if (!definitions && physical_complete && report.error.ok())
            impl_->dirty = false;
        definitions_complete =
            definitions && report.error.ok() && std::chrono::steady_clock::now() < deadline;

        if (!definitions)
            impl_->next_reconcile = std::chrono::steady_clock::now() + std::chrono::milliseconds(100);
        impl_->telemetry.active_operations = report.active_operations;
        impl_->telemetry.journal_bytes = report.journal_bytes;
        impl_->telemetry.provider_calls = report.provider_calls;
        if (!definitions)
            impl_->reconcile_max_us = std::max(impl_->reconcile_max_us, report.elapsed_us);
        if (!definitions) {
            impl_->bind_max_us = std::max(impl_->bind_max_us, report.bind_us);
            impl_->prepare_max_us = std::max(impl_->prepare_max_us, report.prepare_us);
        }
#ifdef INFINIFUSION_DEVELOPMENT
        constexpr std::uint64_t slow_reconcile_us = 1000;
#else
        constexpr std::uint64_t slow_reconcile_us = 8000;
#endif
        if (report.elapsed_us > slow_reconcile_us)
            impl_->log("API PERF-WARN reconcile_us=" + std::to_string(report.elapsed_us) +
                       " operations=" + std::to_string(report.processed_operations) +
                       " provider_calls=" + std::to_string(report.provider_calls) +
                       " bind_us=" + std::to_string(report.bind_us) + " prepare_us=" +
                       std::to_string(report.prepare_us) + " read_us=" + std::to_string(report.read_us) +
                       " validate_us=" + std::to_string(report.validate_us) +
                       " write_us=" + std::to_string(report.write_us) +
                       (object_target.empty() ? std::string{} : " target=" + std::string(object_target)));
        reconcile_us = phase_us();
        const auto status_started = std::chrono::steady_clock::now();
        for (const auto& [id, request] : impl_->requests) {
            if (!request->core_id)
                continue;

            const auto sequence = impl_->engine.status_sequence(request->core_id);
            if (!sequence || sequence == request->core_sequence)
                continue;
            auto result = impl_->engine.status(request->core_id);
            if (!result)
                continue;
            request->core_sequence = sequence;
            const auto previous = request->summary.state;
            request->summary.observed = result->observed;
            request->summary.settled = result->settled;
            request->summary.operation_count = static_cast<uint32_t>(result->operations.size());
            request->summary.pending_count = static_cast<uint32_t>(result->pending_count);
            request->summary.rejected_count = static_cast<uint32_t>(result->rejected_count);
            request->operations.clear();
            for (const auto& operation : result->operations) {
                IF_Status copied = request->summary;
                copied.state = static_cast<uint32_t>(operation.state);
                copied.error = static_cast<uint32_t>(operation.error.code);
                copied.effective_owner = operation.effective_owner;
                copied.object_index = operation.identity.object_index;
                copied.object_serial = operation.identity.object_serial;
                copied.baseline_restore_skipped = operation.baseline_restore_skipped;
                copied.drift_detected = operation.drift_detected;
                text_copy(copied.message, operation.error.message);
                path_copy(copied.canonical_path, operation.canonical_path);
                request->operations.push_back(copied);
            }
            request->summary.error = static_cast<uint32_t>(result->error.code);
            text_copy(request->summary.message, result->error.message);
            if (request->operations.empty())
                request->summary.state =
                    result->settled ? (request->removal ? IF_REMOVED : IF_COMPLETED) : IF_REMOVING;
            else {
                request->summary.state = request->operations.front().state;
                for (const auto& operation : request->operations)
                    if (operation.state == IF_REJECTED || operation.state == IF_FAULTED ||
                        operation.state == IF_RESTORE_FAILED || operation.state == IF_DRIFTED) {
                        request->summary.state = operation.state;
                        request->summary.error = operation.error;
                        text_copy(request->summary.message, operation.message);
                        break;
                    }
                if (request->summary.error == IF_OK && !result->settled) {
                    for (const auto& operation : request->operations)
                        if (operation.state == IF_WAITING_TARGET || operation.state == IF_WAITING_RUNTIME ||
                            operation.state == IF_REMOVING || operation.state == IF_PREPARED ||
                            operation.state == IF_ACCEPTED) {
                            request->summary.state = operation.state;
                            request->summary.error = operation.error;
                            text_copy(request->summary.message, operation.message);
                            break;
                        }
                }
            }
            if (previous != request->summary.state)
                impl_->log("API request=" + std::to_string(id) +
                           " state=" + std::string(sdk::state_name(request->summary.state)) +
                           " pending=" + std::to_string(result->pending_count));
        }
        if (!definitions)
            impl_->status_max_us =
                std::max(impl_->status_max_us,
                         static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(
                                                   std::chrono::steady_clock::now() - status_started)
                                                   .count()));
        status_us = phase_us();
    }
    if (definitions)
        return definitions_complete;

    while (context.logical_ready && processed < frontier && std::chrono::steady_clock::now() < deadline) {
        const auto found = std::find_if(impl_->queue.begin(), impl_->queue.end(),
                                        [](const auto& work) { return Impl::game_work(work.kind); });
        if (found == impl_->queue.end())
            break;
        auto work = std::move(*found);
        impl_->queue.erase(found);
        ++processed;
        const Impl::SlowWork timed(*impl_, work);
        impl_->execute_game(work, deadline, &lock);
    }
    dispatch_us = phase_us();
    impl_->update_properties(deadline);
    properties_us = phase_us();
    const auto elapsed =
        std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - started)
            .count();
    ++impl_->telemetry.callback_count;
    impl_->telemetry.last_callback_us = static_cast<uint64_t>(elapsed);
    impl_->telemetry.max_callback_us =
        std::max(impl_->telemetry.max_callback_us, static_cast<uint64_t>(elapsed));
    impl_->admission_max_us = std::max(impl_->admission_max_us, admission_us);
    impl_->dispatch_max_us = std::max(impl_->dispatch_max_us, dispatch_us);
    impl_->properties_max_us = std::max(impl_->properties_max_us, properties_us);
    try {
        impl_->timing_samples.push_back(static_cast<uint64_t>(elapsed));
    } catch (const std::bad_alloc&) {
        ++impl_->timing_dropped;
    }
    if (std::chrono::steady_clock::now() > deadline)
        ++impl_->telemetry.deadline_overruns;
    if (elapsed > 8000)
        impl_->log("API PERF-WARN callback_us=" + std::to_string(elapsed) + " prefix_us=" +
                   std::to_string(prefix_us) + " admission_us=" + std::to_string(admission_us) +
                   " reconcile_us=" + std::to_string(reconcile_us) + " status_us=" + std::to_string(status_us) +
                   " dispatch_us=" + std::to_string(dispatch_us) + " properties_us=" +
                   std::to_string(properties_us));
    return true;
}
}

extern "C" uint32_t IF_CALL Infinifusion_QueryApi(uint32_t version, uint32_t size, IF_Api* output) {

    if (!output || !IF_API_HOST_ACCEPTS(version) || size < 2 * sizeof(uint32_t) || size > sizeof(IF_Api))
        return IF_ABI_MISMATCH;
    auto* host = infinifusion::host::active_host.load();
    if (!host)
        return IF_NOT_READY;
    const auto api = host->api();
    std::memcpy(output, &api, size);
    output->size = size;
    return IF_OK;
}
