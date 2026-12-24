#include "host/api_host.hpp"
#include "host/definitions.hpp"
#include "host/tbcr_service.hpp"
#include "core/path_identity.hpp"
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
#include <unordered_map>
#include <utility>

namespace infinifusion::host {
namespace {
std::atomic<Host*> active_host{};

struct ExecutorContext {
    Host* host;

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

std::unique_lock<std::mutex> host_lock(Host* host, std::mutex& mutex) {
    const auto* context = executor_context(host);
    return context && context->locked ? std::unique_lock<std::mutex>(mutex, std::defer_lock)
                                      : std::unique_lock<std::mutex>(mutex);
}

std::string copy_string(IF_String input) {
    if (input.length && !input.data)
        throw std::invalid_argument("invalid UTF-8 span");
    std::string value(input.length ? input.data : "", input.length);
    if (value.find('\0') != std::string::npos)
        throw std::invalid_argument("embedded NUL");
    return value;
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
    case IF_JSON: {
        auto text = copy_string(value.text);
        if (const auto parsed = json::parse(text); !parsed.value)
            throw std::invalid_argument("the value is not JSON" +
                                        (parsed.error ? ": " + parsed.error->message : std::string()));
        return core::Value::json(std::move(text));
    }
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
    else if (value.kind() == core::ValueKind::Json)
        text = &value.as_json();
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
    case core::ValueKind::Json:
        break;
    }
    return copied;
}

thread_local std::string last_text;
uint32_t refused(const core::Error& error) {
    last_text = error.message;
    return static_cast<uint32_t>(error.code);
}
template <class Function> uint32_t guarded(Function&& function) noexcept {
    last_text.clear();
    try {
        return function();
    } catch (const std::invalid_argument& error) {
        try {
            last_text = error.what();
        } catch (...) {
        }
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
        bool cancelled{};
        bool released{};
        bool removal{};
        bool disabling{};
        IF_Status summary{};
        std::vector<IF_Status> operations;

        std::vector<uint32_t> definitions;
        std::optional<IF_ReadResult> read;
        std::string capture_payload;
        std::optional<core::Value> read_value;

        std::map<uint32_t, std::string> whole_messages;
        void say(IF_Status& status, uint32_t index, std::string_view message) {
            text_copy(status.message, message);
            if (message.size() < sizeof(status.message))
                whole_messages.erase(index);
            else
                whole_messages.insert_or_assign(index, std::string(message));
        }
        void say(std::string_view message) { say(summary, IF_STATUS_SUMMARY, message); }
        std::string message(uint32_t index) const {
            const auto whole = whole_messages.find(index);
            return whole != whole_messages.end() ? whole->second
                   : index == IF_STATUS_SUMMARY  ? summary.message
                                                 : operations.at(index).message;
        }
    };
    struct Work {
        enum Kind { Define, Read, Remove, Disable, Resume, ObjectSearch, Invoke, Capture, Reflection } kind{};
        std::shared_ptr<Request> request;
        core::PatchSet set;
        core::ResourceLocator target;
        core::PropertyPath path;
        std::string set_id;
        uint64_t revision{};
        uint32_t operation_index{};
        core::Value observed = core::Value::boolean(false);
        ObjectQuery query;
        FunctionCall call;
        CaptureQuery capture_query;
        ReflectionQuery reflection_query;
    };
    std::mutex mutex;
    core::Engine engine;
    std::shared_ptr<core::TbcrPatchProvider> tbcr = std::make_shared<core::TbcrPatchProvider>();
    std::shared_ptr<core::TablePatchProvider> tables = std::make_shared<core::TablePatchProvider>();
    std::shared_ptr<core::TablePatchProvider> messages =
        std::make_shared<core::TablePatchProvider>("smtvv.script_message");
    std::unordered_map<std::string, IF_TableState, core::PathHash, core::PathEqual> table_observations;
    std::unordered_map<std::string, IF_TbcrState, core::PathHash, core::PathEqual> tbcr_observations;
    std::function<bool(const std::string&)> asset_held;

    std::map<std::pair<std::string, std::string>, std::map<std::pair<uint64_t, uint64_t>, std::string>>
        left_out;
    std::set<std::string> undo_failures;
    const std::string* left_out_reason(uint64_t request, uint64_t operation) const {
        for (const auto& [asset, operations] : left_out)
            if (const auto found = operations.find({request, operation}); found != operations.end())
                return &found->second;
        return nullptr;
    }
    std::map<IF_Request, std::shared_ptr<Request>> requests;
    std::deque<Work> admissions;
    std::deque<Work> queries;
    std::deque<std::string> logs;
    std::unordered_multimap<uint64_t, std::shared_ptr<Request>> handles;
    std::set<uint64_t> stale;
    std::map<IF_Owner, bool> owners;
    std::map<IF_Owner, std::string> owner_ids;
    std::set<IF_Owner> disabling_owners;
    std::set<std::string> providers;

    struct DefinedIds {
        std::vector<formats::ids::Declaration> declarations;
        std::vector<formats::ids::Claim> claims;
    };
    formats::ids::Ledger id_ledger;
    bool id_ledger_changed{};
    std::map<std::pair<IF_Owner, std::string>, DefinedIds> defined_ids;
    std::map<std::pair<IF_Owner, std::string>, uint64_t> define_revisions;
    std::set<std::string, std::less<>> logical;
    std::set<std::string, std::less<>> available_services;
    Callbacks callbacks;
    std::map<IF_Owner, std::pair<int32_t, std::string>> owner_order;
    std::shared_ptr<GameServices> game_services;
    std::shared_ptr<CaptureService> capture_service;
    PublicationSupport publication_support;
    IF_BackendInfo backend{sizeof(IF_BackendInfo)};
    IF_Request next_request = 1;
    bool ready{};
    bool faulted{};
    bool dirty{};
    std::chrono::steady_clock::time_point next_retry{};
    IF_Metrics telemetry{sizeof(IF_Metrics)};
    std::vector<uint64_t> timing_samples;
    uint64_t timing_dropped{};
    uint64_t prefix_max_us{}, reconcile_max_us{}, status_max_us{};
    uint64_t bind_max_us{}, prepare_max_us{};
    uint64_t admission_max_us{}, dispatch_max_us{};

    uint64_t definitions_generation{1};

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
            static constexpr const char* kinds[] = {"define",  "read",    "remove",
                                                    "disable", "resume",  "object_search",
                                                    "invoke",  "capture", "reflection"};
            try {
                impl.log("API PERF-WARN work=" + std::string(kinds[kind]) + " owner=" + std::to_string(owner) +
                         " us=" + std::to_string(us));
            } catch (...) {
                ++impl.telemetry.dropped_logs;
            }
        }
    };

    std::size_t unrestored_definition(const core::PatchSet& patch) const {
        for (std::size_t i = 0; i < patch.assignments.size(); ++i)
            if (patch.assignments[i].restore_policy == core::RestorePolicy::NoRestore &&
                logical.contains(patch.assignments[i].locator.provider))
                return i + 1;
        return 0;
    }

    std::vector<std::string_view> providers_of(bool definitions) const {
        std::vector<std::string_view> result;
        for (const auto& provider : providers)
            if (logical.contains(provider) == definitions)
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
                      std::unique_lock<std::mutex>& lock) {
        auto& request = *work.request;
        request.summary.observed = 1;
        if (request.cancelled || !owners.contains(request.owner) || !owners.at(request.owner) ||
            disabling_owners.contains(request.owner)) {
            request.summary.state = IF_CANCELLED;
            request.summary.error = IF_CANCELLED_ERROR;
            request.summary.settled = 1;
            request.summary.pending_count = 0;
            request.say("cancelled before game-service execution");
            return;
        }
        request.summary.pending_count = 1;

        const auto services = game_services;
        const auto capture = capture_service;
        auto* context = ExecutorContext::current;
        const bool release = !faulted && ready;
        if (release) {
            context->locked = false;
            lock.unlock();
        }

        struct Relock {
            std::unique_lock<std::mutex>* lock;
            ExecutorContext* context;
            void now() {
                if (lock) {
                    lock->lock();
                    context->locked = true;
                    lock = nullptr;
                }
            }
            ~Relock() { now(); }
        } relock{release ? &lock : nullptr, context};
        core::Error error;
        std::string json;
        bool dispatched{}, uncertain{};
        uint64_t object_index{}, object_serial{};
        if (faulted)
            error = core::make_error(core::ErrorCode::Faulted, "host faulted before execution");
        else if (!ready)
            error = core::make_error(core::ErrorCode::NotReady, "runtime unavailable at execution");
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
        request.say(error.message);
        if (!json.empty()) {
            IF_ReadResult copied{};
            copied.size = sizeof(copied);
            copied.kind = IF_JSON;
            copied.object_index = object_index;
            copied.object_serial = object_serial;
            copied.identity_tracking = IF_OBSERVED_ONLY;
            copied.payload_size = json.size();
            request.read = copied;
            request.read_value = core::Value::json(std::move(json));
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
                    admissions.push_front(std::move(work));
                } catch (...) {
                    disabling_owners.erase(owner);
                    throw;
                }
                retire_owner_callbacks(owner);
            } else
                (query_work(work.kind) ? queries : admissions).push_back(std::move(work));
        } catch (...) {
            requests.erase(id);
            throw;
        }
        ++next_request;
        *output = id;
        return IF_OK;
    }

    uint32_t refuse(IF_Owner owner, const definitions::Failure& failure, IF_Request* output) {
        if (next_request == std::numeric_limits<IF_Request>::max())
            return IF_LIMIT_EXCEEDED;
        auto request = std::make_shared<Request>();
        request->owner = owner;
        request->id = next_request;
        request->summary.size = sizeof(IF_Status);
        request->summary.state = IF_REJECTED;
        request->summary.error = static_cast<uint32_t>(failure.code);
        request->summary.observed = 1;
        request->summary.settled = 1;
        request->summary.definition =
            failure.definition == definitions::whole_set ? 0 : static_cast<uint32_t>(failure.definition + 1);
        request->say(failure.message);
        requests.emplace(request->id, request);
        ++next_request;
        *output = request->id;
        return IF_OK;
    }
    uint32_t define(IF_Owner owner, const std::string& set_id, uint64_t revision, int64_t order,
                    const std::vector<std::string>& services, const std::vector<json::Value>& descriptions,
                    std::optional<definitions::Failure> refusal, IF_Request* output) {
        if (!output)
            return IF_INVALID_ARGUMENT;
        if (!owners.contains(owner) || !owners.at(owner))
            return static_cast<uint32_t>(core::ErrorCode::StaleToken);
        if (faulted)
            return static_cast<uint32_t>(core::ErrorCode::Faulted);
        if (disabling_owners.contains(owner))
            return IF_STALE_TOKEN;
        const auto& mod = owner_ids.at(owner);
        definitions::Set set;
        std::vector<definitions::Input> inputs;
        for (std::size_t i = 0; !refusal && i < descriptions.size(); ++i) {
            for (const auto& service : definitions::services())
                if (service.name == services[i] && !(providers.contains(std::string(service.provider)) &&
                                                     providers.contains(std::string(service.second))))
                    refusal = definitions::Failure{i, core::ErrorCode::CapabilityUnavailable,
                                                   "this build does not offer " + services[i]};
            inputs.push_back({services[i], &descriptions[i]});
        }

        const std::pair<IF_Owner, std::string> key{owner, set_id};
        std::vector<formats::ids::Declaration> declarations;
        std::vector<formats::ids::Claim> claims;
        for (const auto& [other, ids] : defined_ids)
            if (other != key) {
                declarations.insert(declarations.end(), ids.declarations.begin(), ids.declarations.end());
                claims.insert(claims.end(), ids.claims.begin(), ids.claims.end());
            }
        if (!refusal)
            refusal = set.parse(mod, inputs, declarations);
        auto ledger = id_ledger;
        bool ledger_changed{};
        std::vector<std::optional<uint64_t>> numbers;
        std::vector<std::string> notes;
        if (!refusal && (!set.declarations().empty() || !set.claims().empty())) {
            const auto first = declarations.size();
            declarations.insert(declarations.end(), set.declarations().begin(), set.declarations().end());
            claims.insert(claims.end(), set.claims().begin(), set.claims().end());
            auto allocation = formats::ids::allocate(declarations, claims, ledger);

            for (const auto& [failed, reason] : allocation.failures)
                if (failed == mod) {
                    refusal = definitions::Failure{definitions::whole_set, core::ErrorCode::InvalidArgument, reason};
                    for (std::size_t i = 0; i < set.declarations().size(); ++i)
                        if (reason.starts_with(set.declarations()[i].where + ": "))
                            refusal->definition = set.declaration_definition(i);
                    break;
                }
            numbers.assign(allocation.values.begin() + static_cast<std::ptrdiff_t>(first), allocation.values.end());
            ledger_changed = allocation.ledger_changed;

            for (auto& note : allocation.notes)
                if (note.starts_with(mod + ": ")) {
                    if (std::any_of(set.declarations().begin(),
                                    set.declarations().begin() + static_cast<std::ptrdiff_t>(set.created()),
                                    [&](const auto& own) {
                                        return note.find("$id \"" + own.name + "\" ") != std::string::npos;
                                    }))
                        notes.push_back("$id: " + note.substr(mod.size() + 2));
                } else if (note.starts_with("collision: ") && note.find(mod + " (") != std::string::npos)
                    notes.push_back(std::move(note));
        }
        std::vector<core::Assignment> assignments;
        std::vector<uint32_t> definition_of;
        if (!refusal)
            refusal = set.compile(numbers, assignments, definition_of);
        if (refusal)
            return refuse(owner, *refusal, output);
        if (assignments.size() > UINT32_MAX)
            return refuse(owner,
                          {definitions::whole_set, core::ErrorCode::OutOfRange,
                           "the set has more changes than a request can report"},
                          output);
        auto& last = define_revisions[key];
        Work work;
        work.kind = Work::Define;
        work.request = std::make_shared<Request>();
        work.request->owner = owner;
        work.request->definitions = std::move(definition_of);
        work.set = {set_id, revision ? revision : last + 1, order, std::move(assignments)};
        if (const auto at = unrestored_definition(work.set))
            return refuse(owner,
                          {work.request->definitions[at - 1], core::ErrorCode::InvalidArgument,
                           "this definition is always restored when its mod is disabled"},
                          output);
        const auto next = work.set.revision;
        const auto result = enqueue(std::move(work), output);
        if (result != IF_OK)
            return result;
        last = std::max(last, next);
        defined_ids[key] = {set.declarations(), set.claims()};
        if (owner_order[owner].first == INT32_MIN)
            defined_ids[key].claims.clear();
        if (ledger_changed) {
            id_ledger = std::move(ledger);
            id_ledger_changed = true;
        }
        for (const auto& note : notes)
            log(source_line(mod, 1, note));
        return IF_OK;
    }
    std::shared_ptr<Request> lookup(IF_Owner owner, IF_Request id) {
        auto found = requests.find(id);
        return found != requests.end() && found->second->owner == owner ? found->second : nullptr;
    }

    void let_go(uint64_t core_id) {
        if (!handles.contains(core_id))
            engine.release_request(core_id);
    }
    void forget(const std::shared_ptr<Request>& request) {
        request->released = true;
        requests.erase(request->id);
        const auto [first, last] = handles.equal_range(request->core_id);
        const auto handle =
            std::find_if(first, last, [&](const auto& item) { return item.second == request; });
        if (handle == last)
            return;
        handles.erase(handle);
        let_go(request->core_id);
    }
    void retire_owner_callbacks(IF_Owner owner) {
        if (const auto removed = callbacks.retire(owner))
            log("API callbacks withdrawn owner=" + std::to_string(owner) +
                " count=" + std::to_string(removed));
    }

    bool complete_read(Request& request, const core::Result<core::ReadResult>& result) {
        if (!result) {
            request.summary.error = static_cast<uint32_t>(result.error().code);
            request.summary.state = result.error().code == core::ErrorCode::NotReady ? IF_WAITING_RUNTIME
                                    : result.error().code == core::ErrorCode::NotFound ? IF_WAITING_TARGET
                                                                                       : IF_REJECTED;
            request.say(result.error().message);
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
        request.say("");
        return false;
    }

    uint32_t run_now(Host* host, Work work, IF_Request* output, std::unique_lock<std::mutex>& lock) {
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
        request.summary.observed = 1;
        if (work.kind == Work::Read) {
            if (complete_read(request, engine.read(owner, work.target, work.path))) {
                request.summary.state = IF_REJECTED;
                request.summary.settled = 1;
                request.summary.pending_count = 0;
            }
        } else
            execute_game(work, std::chrono::steady_clock::time_point::max(), lock);
        return IF_OK;
    }

    static bool settle_cancelled(Request& request) {
        if (!request.cancelled)
            return false;
        request.summary.state = IF_CANCELLED;
        request.summary.error = IF_CANCELLED_ERROR;
        request.summary.observed = 1;
        request.summary.settled = 1;
        return true;
    }

    std::string held_assets(const core::PatchSet& set) const {
        std::set<std::string> assets;
        std::string names;
        for (const auto& assignment : set.assignments) {
            const auto& [provider, asset, row, guard] = assignment.locator;
            if (asset_held && logical.contains(provider) && assets.insert(asset).second && asset_held(asset))
                names += (names.empty() ? "" : ", ") + asset;
        }
        return names;
    }

    void admit(Work& work) {
        const SlowWork timed(*this, work);
        auto& request = *work.request;
        if (settle_cancelled(request))
            return;
        request.summary.observed = 1;
        const auto held = work.kind == Work::Define ? held_assets(work.set) : std::string{};
        const auto receipt = work.kind == Work::Define
                                 ? engine.replace_set(request.owner, std::move(work.set))
                             : work.kind == Work::Remove ? engine.remove_set(request.owner, work.set_id)
                                                         : engine.disable_owner(request.owner);
        if (!receipt) {
            request.summary.state = IF_REJECTED;
            request.summary.error = static_cast<uint32_t>(receipt.error().code);
            request.say(receipt.error().message);
            request.summary.settled = 1;
            return;
        }
        if (!held.empty())
            log(source_line(owner_ids.at(request.owner), 1,
                            "the game loaded these before, so what is new for them shows when it loads them "
                            "again, at the latest at its next start: " +
                                held));
        request.core_id = receipt->request_id;
        request.summary.revision = receipt->revision;
        if (request.released)
            let_go(request.core_id);
        else
            handles.emplace(request.core_id, work.request);
        stale.insert(request.core_id);
        if (work.kind == Work::Disable)
            owners[request.owner] = false;
        dirty = true;
        ++definitions_generation;
    }

    bool admit_definitions(
        std::chrono::steady_clock::time_point deadline = (std::chrono::steady_clock::time_point::max)()) {
        const auto own = providers_of(true);
        bool unfinished;
        do {
            for (int left = 16; left && !admissions.empty(); --left) {
                auto work = std::move(admissions.front());
                admissions.pop_front();
                admit(work);
            }
            unfinished = false;
            if (engine.retry(own)) {
                const auto report = engine.reconcile(own, deadline);
                record(report);
                unfinished = report.unfinished;
            }
            unfinished |= !admissions.empty();
        } while (unfinished && std::chrono::steady_clock::now() < deadline);
        return !unfinished;
    }
    void record(const core::ReconcileReport& report, std::string_view target = {}) {
        telemetry.active_operations = report.active_operations;
        telemetry.journal_bytes = report.journal_bytes;
        telemetry.provider_calls = report.provider_calls;
#ifdef INFINIFUSION_DEVELOPMENT
        constexpr std::uint64_t slow_us = 1000;
#else
        constexpr std::uint64_t slow_us = 8000;
#endif
        if (report.elapsed_us > slow_us)
            log("API PERF-WARN reconcile_us=" + std::to_string(report.elapsed_us) +
                " operations=" + std::to_string(report.processed_operations) + " provider_calls=" +
                std::to_string(report.provider_calls) + " bind_us=" + std::to_string(report.bind_us) +
                " prepare_us=" + std::to_string(report.prepare_us) + " read_us=" +
                std::to_string(report.read_us) + " validate_us=" + std::to_string(report.validate_us) +
                " write_us=" + std::to_string(report.write_us) +
                (target.empty() ? std::string{} : " target=" + std::string(target)));
    }

    void copy_statuses() {
        for (const auto core_id : engine.take_changed())
            stale.insert(core_id);
        for (const auto core_id : std::exchange(stale, {})) {
            const auto status = engine.status(core_id);
            if (!status)
                continue;
            for (const auto& operation : status->operations)
                if (operation.state == core::OperationState::RestoreFailed)
                    if (auto line =
                            source_line(operation.owner_id, 2,
                                        operation.target + ": " + operation.label +
                                            (operation.label.empty() ? "" : ": ") +
                                            "could not be undone; the game still has the mod's value: " +
                                            operation.error.message);
                        undo_failures.insert(line).second)
                        log(std::move(line));
            const auto [first, last] = handles.equal_range(core_id);
            for (auto handle = first; handle != last; ++handle)
                copy_status(*handle->second, status.value());
        }
    }
    void copy_status(Request& request, const core::RequestStatus& status) {
        ++request.summary.change;
        request.summary.observed = status.observed;
        request.summary.settled = status.settled;
        request.summary.operation_count = static_cast<uint32_t>(status.operations.size());
        request.summary.pending_count = static_cast<uint32_t>(status.pending_count);
        request.summary.rejected_count = static_cast<uint32_t>(status.rejected_count);
        request.operations.clear();
        request.whole_messages.clear();
        for (const auto& operation : status.operations) {
            IF_Status copied = request.summary;
            const auto index = static_cast<uint32_t>(request.operations.size());
            copied.definition = request.operations.size() < request.definitions.size()
                                    ? request.definitions[request.operations.size()] + 1
                                    : 0;
            copied.state = static_cast<uint32_t>(operation.state);
            copied.error = static_cast<uint32_t>(operation.error.code);
            copied.effective_owner = operation.effective_owner;
            copied.object_index = operation.identity.object_index;
            copied.object_serial = operation.identity.object_serial;
            copied.baseline_restore_skipped = operation.baseline_restore_skipped;
            copied.drift_detected = operation.drift_detected;
            request.say(copied, index, operation.error.message);
            path_copy(copied.path, operation.label);
            if (const auto* reason = copied.state == IF_APPLIED || copied.state == IF_ALREADY_EFFECTIVE
                                         ? left_out_reason(request.core_id, request.operations.size())
                                         : nullptr) {
                copied.state = IF_REJECTED;
                copied.error = IF_EXPECTATION_FAILED;
                request.say(copied, index, *reason);
                ++request.summary.rejected_count;
            }
            request.operations.push_back(copied);
        }
        request.summary.error = IF_OK;
        request.say("");
        if (request.operations.empty())
            request.summary.state =
                status.settled ? (request.removal ? IF_REMOVED : IF_COMPLETED) : IF_REMOVING;
        else {

            const auto any = [&](uint32_t state) {
                return std::any_of(request.operations.begin(), request.operations.end(),
                                   [&](const IF_Status& operation) { return operation.state == state; });
            };
            request.summary.state = any(IF_APPLIED)             ? IF_APPLIED
                                    : any(IF_ALREADY_EFFECTIVE) ? IF_ALREADY_EFFECTIVE
                                                                : request.operations.front().state;
            request.summary.definition = 0;
            const auto message_of = [&](const IF_Status& operation) {
                return request.message(static_cast<uint32_t>(&operation - request.operations.data()));
            };
            for (const auto& operation : request.operations)
                if (operation.state == IF_REJECTED || operation.state == IF_FAULTED ||
                    operation.state == IF_RESTORE_FAILED || operation.state == IF_DRIFTED) {
                    request.summary.state = operation.state;
                    request.summary.error = operation.error;
                    request.summary.definition = operation.definition;
                    request.say(message_of(operation));
                    break;
                }
            if (request.summary.error == IF_OK && !status.settled) {
                for (const auto& operation : request.operations)
                    if (operation.state == IF_WAITING_TARGET || operation.state == IF_WAITING_RUNTIME ||
                        operation.state == IF_REMOVING || operation.state == IF_PREPARED ||
                        operation.state == IF_ACCEPTED) {
                        request.summary.state = operation.state;
                        request.summary.error = operation.error;
                        request.summary.definition = operation.definition;
                        request.say(message_of(operation));
                        break;
                    }
            }
        }
    }

    bool answer(Work& work, std::chrono::steady_clock::time_point deadline,
                std::unique_lock<std::mutex>& lock) {
        const SlowWork timed(*this, work);
        auto& request = *work.request;
        if (game_work(work.kind)) {
            execute_game(work, deadline, lock);
            return false;
        }
        if (settle_cancelled(request))
            return false;
        request.summary.observed = 1;
        if (work.kind == Work::Read)
            return complete_read(request, engine.read(request.owner, work.target, work.path)) &&
                   !request.released;
        const auto error =
            engine.resume(request.owner, work.set_id, work.revision, work.operation_index, work.observed);
        request.summary.state = error.ok() ? IF_COMPLETED : IF_REJECTED;
        request.summary.error = static_cast<uint32_t>(error.code);
        request.summary.settled = 1;
        request.summary.revision = work.revision;
        request.say(error.message);
        dirty |= error.ok();
        return false;
    }

    void tick(std::chrono::steady_clock::time_point deadline, std::chrono::steady_clock::time_point started,
              std::unique_lock<std::mutex>& lock) {
        using clock = std::chrono::steady_clock;
        if (!ready || faulted) {

            for (auto work = queries.begin(); work != queries.end();)
                if (game_work(work->kind)) {
                    execute_game(*work, deadline, lock);
                    work = queries.erase(work);
                } else
                    ++work;
            return;
        }
        auto mark = started;
        const auto phase = [&](uint64_t& longest) {
            const auto now = clock::now();
            const auto us = static_cast<uint64_t>(std::max<int64_t>(
                0, std::chrono::duration_cast<std::chrono::microseconds>(now - mark).count()));
            mark = now;
            longest = std::max(longest, us);
            return us;
        };
        const auto prefix_us = phase(prefix_max_us);

        const bool defined = admit_definitions(deadline);
        const auto admission_us = phase(admission_max_us);
        const auto objects = defined ? providers_of(false) : std::vector<std::string_view>{};
        const bool again = defined && started >= next_retry;
        if (again && !objects.empty())
            dirty |= engine.retry(objects);
        if (dirty && !objects.empty()) {
            const auto report = engine.reconcile(objects, deadline);
            dirty = report.unfinished;
            record(report);
            bind_max_us = std::max(bind_max_us, report.bind_us);
            prepare_max_us = std::max(prepare_max_us, report.prepare_us);
        }
        const auto reconcile_us = phase(reconcile_max_us);
        if (again)
            next_retry = mark + std::chrono::milliseconds(100);
        copy_statuses();
        const auto status_us = phase(status_max_us);

        const auto until = std::max(deadline, mark + std::chrono::microseconds(500));
        for (auto left = defined ? queries.size() : 0; left && !queries.empty() && clock::now() < until;
             --left) {
            auto work = std::move(queries.front());
            queries.pop_front();
            if (answer(work, until, lock))
                queries.push_back(std::move(work));
        }
        const auto dispatch_us = phase(dispatch_max_us);
        const auto elapsed = static_cast<uint64_t>(std::max<int64_t>(
            0, std::chrono::duration_cast<std::chrono::microseconds>(mark - started).count()));
        ++telemetry.callback_count;
        telemetry.last_callback_us = elapsed;
        telemetry.max_callback_us = std::max(telemetry.max_callback_us, elapsed);
        telemetry.deadline_overruns += mark > deadline;
        try {
            timing_samples.push_back(elapsed);
        } catch (const std::bad_alloc&) {
            ++timing_dropped;
        }
        if (elapsed > 8000)
            log("API PERF-WARN callback_us=" + std::to_string(elapsed) +
                " prefix_us=" + std::to_string(prefix_us) + " admission_us=" + std::to_string(admission_us) +
                " reconcile_us=" + std::to_string(reconcile_us) + " status_us=" + std::to_string(status_us) +
                " dispatch_us=" + std::to_string(dispatch_us));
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
uint32_t IF_CALL define(IF_Owner owner, const IF_DefinitionSet* input, IF_Request* output) {
    return guarded([&]() -> uint32_t {
        if (!input || !output || input->size != sizeof(*input) || (input->count && !input->definitions))
            return IF_INVALID_ARGUMENT;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        const auto set_id = copy_string(input->id);
        if (set_id.empty())
            return IF_INVALID_ARGUMENT;

        std::vector<std::string> services;
        std::vector<json::Value> descriptions;
        std::optional<definitions::Failure> refusal;
        for (uint32_t i = 0; i < input->count; ++i) {
            const auto& definition = input->definitions[i];
            if (definition.size != sizeof(definition) || definition.reserved)
                return IF_INVALID_ARGUMENT;
            services.push_back(copy_string(definition.service));
            auto parsed = json::parse(copy_string(definition.description));
            if (!parsed.value) {
                refusal = definitions::Failure{
                    i, core::ErrorCode::InvalidArgument,
                    "the description is not JSON: " +
                        (parsed.error ? parsed.error->message + " at line " + std::to_string(parsed.error->line)
                                      : std::string("unreadable"))};
                break;
            }
            descriptions.push_back(std::move(*parsed.value));
        }
        std::scoped_lock lock(host->mutex);
        return host->define(owner, set_id, input->revision, input->order, services, descriptions,
                            std::move(refusal), output);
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

uint32_t search_work(IF_Owner owner, const IF_ObjectQuery* input, Host::Impl::Work& work) {
    if (!input || input->size != sizeof(*input) || (input->flags & ~IF_OBJECT_QUERY_INCLUDE_DEFAULTS) ||
        !input->scan_limit || !input->result_limit)
        return IF_INVALID_ARGUMENT;
    work.kind = Host::Impl::Work::ObjectSearch;
    work.request = std::make_shared<Host::Impl::Request>();
    work.request->owner = owner;
    work.query = {input->flags,
                  input->start_index,
                  input->scan_limit,
                  input->result_limit,
                  copy_string(input->path_contains),
                  copy_string(input->class_path)};
    return IF_OK;
}
uint32_t IF_CALL object_search(IF_Owner owner, const IF_ObjectQuery* input, IF_Request* output) {
    return guarded([&]() -> uint32_t {
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Work work;
        if (const auto error = search_work(owner, input, work))
            return error;
        std::scoped_lock lock(host->mutex);
        return host->enqueue(std::move(work), output);
    });
}

core::Error call_values(std::string& text, std::string_view what, bool list) {
    const auto parsed = infinifusion::json::parse(text);
    if (!parsed.value)
        return core::make_error(core::ErrorCode::InvalidArgument,
                                std::string(what) + ": " + parsed.error->message);

    if (const auto* items = parsed.value->array(); items && items->empty())
        text = "{}";
    else if (!parsed.value->object() && !(list && items))
        return core::make_error(core::ErrorCode::InvalidArgument,
                                std::string(what) +
                                    (list ? " are an object by parameter name, or a list in order"
                                          : " are an object of property paths and values"));
    return {};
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
    auto& call = work.call;
    if (call.arguments.empty())
        call.arguments = "{}";
    if (call.target.provider != "unreal.object" || call.target.target.empty() || call.function.empty())
        return IF_INVALID_ARGUMENT;
    if (const auto error = call_values(call.arguments, "arguments", true); !error.ok())
        return refused(error);
    if (call.expected_properties.empty())
        return IF_OK;
    if (const auto error = call_values(call.expected_properties, "conditions", false); !error.ok())
        return refused(error);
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
                              input->raw_fallback != 0};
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
        std::scoped_lock lock(host->mutex);
        const auto set_id = work.set_id;
        const auto result = host->enqueue(std::move(work), output);

        if (result == IF_OK)
            std::erase_if(host->defined_ids, [&](const auto& item) {
                return item.first.first == owner && (disable || item.first.second == set_id);
            });
        if (result == IF_OK && disable)
            std::erase_if(host->define_revisions,
                          [&](const auto& item) { return item.first.first == owner; });
        return result;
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
        last_text = request->message(index);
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
        host->forget(request);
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
        output->queue_depth = host->admissions.size() + host->queries.size();
        output->retained_results = host->requests.size();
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
            bool offered = true;
        };
        const Entry entries[] = {
            {"infinifusion.define", 0, !host->faulted},
            {"unreal.object.get", 0, provider("unreal.object")},
            {"unreal.object", 0, provider("unreal.object")},
            {"smtvv.tbcr", 0, operational && publication.tbcr_update},
            {"smtvv.tbcr.append", 0, operational && publication.tbcr_append},
            {"unreal.data_table", 0, operational && publication.table},
            {"smtvv.script_message", 0, operational && publication.message},
            {"unreal.inspection", 0, provider("unreal.inspection")},
            {"unreal.object.find", 0, operational && game.search},
            {"unreal.object.call", 1,
             operational && game.invoke},
            {"unreal.capture", 0, operational && host->capture_service, host->capture_service != nullptr},
            {"unreal.reflection.dump", 0, operational && host->capture_service,
             host->capture_service != nullptr},
            {"infinifusion.callbacks", 0, !host->faulted},
            {"infinifusion.tick", 1, operational},

            {"unreal.function.on", 0, operational && host->available_services.contains("unreal.function.on")},
            {"smtvv.unit", 0, provider("smtvv.unit")},

            {"smtvv.unit_cap", 0, provider("smtvv.unit_cap"), host->providers.contains("smtvv.unit_cap")},

            {"smtvv.stat_item_limit", 0,
             operational && host->available_services.contains("smtvv.stat_item_limit"),
             host->available_services.contains("smtvv.stat_item_limit")},
            {"unreal.console_variable", 0, provider("unreal.console_variable")},
            {"unreal.material", 0, provider("unreal.material")},
            {"smtvv.event_flag", 0, operational && publication.tbcr_append},
            {"smtvv.event_script", 0, operational && publication.table && publication.message},
            {"smtvv.mission_data", 0, operational && publication.tbcr_append && publication.message},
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
            out[i].supported = entries[i].available || (!host->ready && !host->faulted && entries[i].offered);
        }
        return IF_OK;
    });
}

template <class State, class Observations>
uint32_t last_observed(IF_String asset, State* output, Observations Host::Impl::* observations) {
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
        const auto found = (host->*observations).find(copied_asset);
        if (found == (host->*observations).end())
            return IF_NOT_FOUND;
        *output = found->second;
        return IF_OK;
    });
}
uint32_t IF_CALL tbcr_state(IF_String asset, IF_TbcrState* output) {
    return last_observed(asset, output, &Host::Impl::tbcr_observations);
}
uint32_t IF_CALL table_state(IF_String asset, IF_TableState* output) {
    return last_observed(asset, output, &Host::Impl::table_observations);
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
        auto point = copy_string(input->point);
        auto target = copy_string(input->target);
        std::scoped_lock lock(host->mutex);
        if (host->faulted)
            return IF_FAULT_ERROR;
        const auto order = host->owner_order.find(owner);
        if (!host->owners.contains(owner) || !host->owners.at(owner) || host->disabling_owners.contains(owner) ||
            order == host->owner_order.end())
            return IF_STALE_TOKEN;
        const auto added =
            host->callbacks.add({owner, host->owner_ids.at(owner), order->second.first, order->second.second},
                                std::move(point), std::move(target), input->function, input->user_data);
        if (!added)
            return refused(added.error());
        *output = added.value();
        return IF_OK;
    });
}
uint32_t IF_CALL callback_unregister(IF_Owner owner, IF_Callback id) {
    return guarded([&]() -> uint32_t {
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        if (!host->callbacks.remove(owner, id))
            return IF_INVALID_HANDLE;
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
            return refused(core::make_error(core::ErrorCode::NotFound, "this callback point has no values"));
        else {
            auto result = context->frame->get(key);
            if (!result)
                return refused(result.error());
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
            return refused(core::make_error(core::ErrorCode::NotFound, "this callback point has no values"));
        const auto pending = context->writes.find(key);
        auto checked =
            context->frame->check(key, value, pending != context->writes.end() ? &pending->second : nullptr);
        if (!checked)
            return refused(checked.error());
        context->writes.insert_or_assign(std::move(key), std::move(checked.value()));
        return IF_OK;
    });
}

template <class Prepare> uint32_t run_in_context(IF_Context id, IF_Request* output, Prepare&& prepare) {
    return guarded([&]() -> uint32_t {
        auto* context = CallbackContext::find(id);
        if (!context)
            return IF_INVALID_HANDLE;
        auto* host = get();
        if (!host)
            return IF_NOT_READY;
        Host::Impl::Work work;
        if (const auto error = prepare(context->owner, work))
            return error;
        std::unique_lock lock(host->mutex);
        const auto code = host->run_now(active_host.load(), std::move(work), output, lock);
        last_text.clear();
        return code;
    });
}
uint32_t IF_CALL context_read(IF_Context id, const IF_Target* target, IF_String property,
                              IF_Request* output) {
    return run_in_context(id, output, [&](IF_Owner owner, Host::Impl::Work& work) {
        return read_work(owner, target, property, work);
    });
}
uint32_t IF_CALL context_search(IF_Context id, const IF_ObjectQuery* input, IF_Request* output) {
    return run_in_context(
        id, output, [&](IF_Owner owner, Host::Impl::Work& work) { return search_work(owner, input, work); });
}
uint32_t IF_CALL context_invoke(IF_Context id, const IF_InvokeSpec* input, IF_Request* output) {
    return run_in_context(
        id, output, [&](IF_Owner owner, Host::Impl::Work& work) { return invoke_work(owner, input, work); });
}

uint32_t IF_CALL last_message(const IF_CopyBuffer* output, uint64_t* size) {
    if (!size)
        return IF_INVALID_ARGUMENT;
    *size = last_text.size();
    if (const auto error = copy_buffer_status(output, last_text.size()))
        return error;
    copy_payload(output, {reinterpret_cast<const uint8_t*>(last_text.data()), last_text.size()});
    return IF_OK;
}
}

Host::Host() : impl_(std::make_unique<Impl>()) {
    for (const auto* point : {"infinifusion.tick", "unreal.data_table", "smtvv.script_message", "smtvv.tbcr"})
        impl_->callbacks.add_point(point, false);
    for (const auto& provider :
         std::initializer_list<std::shared_ptr<core::Provider>>{impl_->tbcr, impl_->tables, impl_->messages})
        if (const auto error = add_provider(provider); !error.ok())
            throw std::logic_error(error.message);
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
            tbcr_state,
            table_state,
            object_search,
            invoke,
            capture,
            backend_info,
            copy_capture,
            reflection_dump,
            callback_register,
            callback_unregister,
            context_get,
            context_set,
            context_read,
            context_search,
            context_invoke,
            define,
            last_message};
}
void Host::set_capture_service(std::shared_ptr<CaptureService> service) {
    std::scoped_lock lock(impl_->mutex);
    impl_->capture_service = std::move(service);
}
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
std::vector<core::TbcrPatchProvider::Definition> Host::tbcr_definitions(std::string_view asset) {
    const auto lock = host_lock(this, impl_->mutex);
    return impl_->faulted ? decltype(impl_->tbcr->definitions()){} : impl_->tbcr->definitions(asset);
}
std::vector<core::TablePatchProvider::Definition> Host::table_definitions(std::string_view asset) {
    const auto lock = host_lock(this, impl_->mutex);
    return impl_->faulted ? decltype(impl_->tables->definitions()){} : impl_->tables->definitions(asset);
}
std::vector<core::TablePatchProvider::Definition> Host::message_definitions(std::string_view asset) {
    const auto lock = host_lock(this, impl_->mutex);
    return impl_->faulted ? decltype(impl_->messages->definitions()){} : impl_->messages->definitions(asset);
}
void Host::set_id_ledger(formats::ids::Ledger ledger) {
    std::scoped_lock lock(impl_->mutex);
    impl_->id_ledger = std::move(ledger);
    impl_->id_ledger_changed = false;
}
std::optional<formats::ids::Ledger> Host::changed_id_ledger() {
    std::scoped_lock lock(impl_->mutex);
    if (!impl_->id_ledger_changed)
        return {};
    impl_->id_ledger_changed = false;
    return impl_->id_ledger;
}
std::vector<uint64_t> Host::absent_ids(std::string_view space) {
    std::scoped_lock lock(impl_->mutex);
    std::vector<uint64_t> result;
    for (const auto& entry : impl_->id_ledger.entries)
        if (entry.space == space &&
            std::none_of(impl_->defined_ids.begin(), impl_->defined_ids.end(), [&](const auto& defined) {
                const auto& declarations = defined.second.declarations;
                return std::any_of(declarations.begin(), declarations.end(), [&](const auto& declaration) {
                    return declaration.mod == entry.mod && declaration.space->name == space &&
                           declaration.name == entry.name;
                });
            }))
            result.push_back(entry.value);
    return result;
}
void Host::set_asset_held(std::function<bool(const std::string&)> held) {
    std::scoped_lock lock(impl_->mutex);
    impl_->asset_held = std::move(held);
}
void Host::table_observed(std::string_view asset, const IF_TableState& state) {
    if (asset.empty() || asset.find('\0') != asset.npos || state.size != sizeof(state))
        throw std::invalid_argument("invalid copied table observation");
    const auto lock = host_lock(this, impl_->mutex);
    auto& stored = impl_->table_observations[std::string(asset)];
    stored = state;
    stored.message[sizeof(stored.message) - 1] = 0;
}
void Host::tbcr_observed(std::string_view asset, const IF_TbcrState& state) {
    if (asset.empty() || asset.find('\0') != asset.npos || state.size != sizeof(state))
        throw std::invalid_argument("invalid copied TBCR observation");
    const auto lock = host_lock(this, impl_->mutex);
    auto& stored = impl_->tbcr_observations[std::string(asset)];
    stored = state;
    stored.message[sizeof(stored.message) - 1] = 0;
}
void Host::published(std::string_view service, std::string_view asset, std::span<const core::Refusal> refused,
                     std::string_view failure) {
    std::string error(failure);
    for (const auto& refusal : refused)
        error += (error.empty() ? "" : "; ") + refusal.text;
    impl_->callbacks.later(
        {std::string(service),
         "a publication",
         {{"asset", core::Value::string(std::string(asset))},
          {"error", error.empty() ? core::Value::json("null") : core::Value::string(std::move(error))}}});
    const auto lock = host_lock(this, impl_->mutex);
    std::unordered_multimap<std::string, const core::Refusal*> by_row;
    for (const auto& refusal : refused)
        by_row.emplace(core::name_key(refusal.row), &refusal);
    std::map<std::pair<uint64_t, uint64_t>, std::string> operations;
    if (!refused.empty() || !failure.empty())
        for (const auto& origin : impl_->engine.origins(service, asset)) {
            const std::pair operation{origin.request_id, origin.operation_index};
            if (!failure.empty()) {
                operations[operation] = "the asset was left as loaded: " + std::string(failure);
                continue;
            }
            const auto [first, last] = by_row.equal_range(core::name_key(origin.row));
            for (auto at = first; at != last; ++at)
                if (at->second->owner.empty() || at->second->owner == origin.owner_id)
                    operations.emplace(operation, at->second->text);
        }
    const std::pair key{std::string(service), core::path_key(asset)};
    const auto stored = impl_->left_out.find(key);
    if (stored == impl_->left_out.end() ? operations.empty() : stored->second == operations)
        return;
    for (const auto& [operation, reason] : operations)
        impl_->stale.insert(operation.first);
    if (stored != impl_->left_out.end())
        for (const auto& [operation, reason] : stored->second)
            impl_->stale.insert(operation.first);
    if (operations.empty())
        impl_->left_out.erase(stored);
    else
        impl_->left_out[key] = std::move(operations);
}
void Host::set_runtime_ready(bool ready) {
    std::scoped_lock lock(impl_->mutex);
    impl_->ready = ready;
    impl_->callbacks.open(ready && !impl_->faulted);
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
    if (const auto* context = executor_context(this); context && context->locked)
        return false;
    std::unique_lock lock(impl_->mutex, std::try_to_lock);
    if (!lock.owns_lock())
        return false;
    impl_->engine.notify_target(provider, target);
    impl_->dirty = true;
    return true;
}
void Host::fault(std::string message) {
    const auto lock = host_lock(this, impl_->mutex);
    impl_->faulted = true;
    impl_->callbacks.open(false);
    impl_->log("API FAULT: " + message);
    for (auto& [id, request] : impl_->requests) {
        (void)id;
        if (request->read || request->cancelled)
            continue;
        request->summary.state = IF_FAULTED;
        request->summary.error = IF_FAULT_ERROR;
        request->summary.settled = 1;
        request->summary.pending_count = 0;
        request->say(message);
        for (uint32_t i = 0; i < request->operations.size(); ++i) {
            auto& operation = request->operations[i];
            operation.state = IF_FAULTED;
            operation.error = IF_FAULT_ERROR;
            operation.settled = 1;
            operation.pending_count = 0;
            request->say(operation, i, message);
        }
    }
    impl_->admissions.clear();
    impl_->queries.clear();
}
void Host::log(std::string_view source, uint32_t level, std::string_view message) {
    auto line = source_line(source, level, message);
    const auto lock = host_lock(this, impl_->mutex);
    impl_->log(std::move(line));
}
void Host::drain_logs(const std::function<void(std::string_view)>& sink) {
    std::deque<std::string> logs;
    {
        std::scoped_lock lock(impl_->mutex);
        logs.swap(impl_->logs);
    }
    impl_->callbacks.take_logs(logs);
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
        impl_->prefix_max_us = impl_->reconcile_max_us = impl_->status_max_us = 0;
        impl_->bind_max_us = impl_->prepare_max_us = 0;
        impl_->admission_max_us = impl_->dispatch_max_us = 0;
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
                         std::chrono::steady_clock::time_point started, double seconds) {
    impl_->callbacks.end_frame();

    if (std::unique_lock lock(impl_->mutex, std::defer_lock); !executor_context(this) && lock.try_lock()) {
        const ExecutorContext context(this);
        impl_->tick(deadline, started, lock);
    }
    for (auto& event : impl_->callbacks.take_events())
        dispatch(event.point, {}, &event);
    Event frame{"infinifusion.tick", "a frame", {{"seconds", core::Value::floating(seconds)}}};
    dispatch(frame.point, {}, &frame);
}
void Host::set_service(std::string id, bool available) {
    std::scoped_lock lock(impl_->mutex);
    if (available)
        impl_->available_services.insert(std::move(id));
    else
        impl_->available_services.erase(id);
}
void Host::add_callback_point(std::string point, bool targeted) {
    impl_->callbacks.add_point(std::move(point), targeted);
}
std::uint64_t Host::callback_generation() const noexcept {
    return impl_->callbacks.generation();
}
std::vector<std::string> Host::callback_targets(std::string_view point) {
    return impl_->callbacks.targets(point);
}
void Host::tell_watchers(std::string_view target, uint32_t level, std::string_view message) {
    impl_->callbacks.tell_watchers(target, level, message);
}
void Host::dispatch(std::string_view point, std::string_view target, CallbackFrame* frame) {
    const std::string one(target);
    dispatch_named(point, std::span(&one, 1), frame);
}
void Host::dispatch_named(std::string_view point, std::span<const std::string> targets,
                          CallbackFrame* frame) {
    const auto* context = executor_context(this);
    impl_->callbacks.run(point, targets, frame, context && context->locked);
}
bool Host::executor_definitions() {
    const auto lock = host_lock(this, impl_->mutex);
    if (impl_->faulted)
        return false;
    if (const auto* context = executor_context(this); context && context->locked)
        return true;
    const ExecutorContext context(this);
    impl_->admit_definitions();
    impl_->copy_statuses();
    return true;
}
bool Host::executor_object_definitions(std::string_view target, bool refresh) {
    constexpr std::string_view objects = "unreal.object";
    if (target.empty() || executor_context(this))
        return false;
    std::scoped_lock lock(impl_->mutex);
    if (!impl_->ready || impl_->faulted || !impl_->providers.contains(std::string(objects)))
        return false;
    const ExecutorContext context(this);
    impl_->admit_definitions();
    if (refresh)
        impl_->engine.notify_target(objects, target);
    impl_->record(impl_->engine.reconcile_target(objects, target), target);
    impl_->copy_statuses();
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
