#include "unreal/game_services.hpp"
#include "unreal/object_reflection.hpp"
#include "unreal/property_path.hpp"
#include "unreal/reflected_name.hpp"
#include "unreal/value_reader.hpp"
#include "host/object_search.hpp"
#include "host/values.hpp"
#include "formats/json.hpp"
#include "platform/services.hpp"
#include "platform/worker.hpp"
#include <cstdio>
#include <map>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace infinifusion::unreal {
namespace {
using infinifusion::json::quote;

class GameServices final : public infinifusion::host::GameServices,
                           private infinifusion::unreal::ObjectReflection {
    ReflectionBindings& bindings_;
    infinifusion::unreal::ObjectTargets& targets_;
    FunctionDispatcher& dispatcher_;
    ValueOperations& operations_;
    EngineLibraries& libraries_;
    ManagedValueBridge bridge_;
    using Parameters = std::vector<std::pair<void*, PropertyMetadata>>;
    static constexpr std::uint64_t const_flag = 0x2, out_flag = 0x100, return_flag = 0x400,
                                   reference_flag = 0x8000000;

    static bool is_input(const PropertyMetadata& info) {
        return !(info.flags & return_flag) &&
               (!(info.flags & out_flag) || (info.flags & (reference_flag | const_flag)));
    }
    static bool is_output(const PropertyMetadata& info) {
        return (info.flags & return_flag) || ((info.flags & out_flag) && !(info.flags & const_flag));
    }

    static bool is_world_context(const PropertyMetadata& info) {
        return info.type == "ObjectProperty" && info.array_dim == 1 && is_input(info) &&
               info.name.find("WorldContext") != std::string::npos;
    }

    std::string signature(const std::string& function, const Parameters& parameters) {
        std::string inputs, result;
        for (const auto& [field, info] : parameters) {
            if (is_world_context(info))
                continue;
            const auto type = type_words(bindings_, field);
            if (info.flags & return_flag)
                result = " -> " + type;
            else
                inputs += (inputs.empty() ? "" : ", ") + std::string(is_input(info) ? "" : "out ") +
                          info.name + ": " + type;
        }
        return function.substr(function.find_last_of(".:") + 1) + "(" + inputs + ")" + result;
    }
    infinifusion::unreal::DispatchEntry certify_dispatch(void* object) {

        const auto route =
            dispatcher_.certify(object, is_asset_class(bindings_, object, "/Script/Engine.Actor"));
        if (!route)
            throw route.error();
        return route.value();
    }
    Observation observation() {
        if (!bindings_.on_game_thread())
            fail(Code::NotReady, "game services require the certified game thread");
        const auto registry = bindings_.registry();
        if (!registry)
            fail(Code::NotReady, "object registry unavailable");
        Observation out;
        out.registry = *registry;
        return out;
    }

    void* interface_function(Observation& out, void* receiver, const std::string& path,
                             std::chrono::steady_clock::time_point deadline) {
        const auto dot = path.rfind('.');
        if (dot == std::string::npos || dot + 1 == path.size())
            fail(Code::InvalidArgument, "interface function path needs /Script/Module.Interface.Function");
        const auto interface_path = path.substr(0, dot);
        const auto interface = discovery_.find(interface_path);
        if (!interface)
            throw interface.error();
        if (!base_class(bindings_, interface->object, "/Script/CoreUObject.Interface"))
            fail(Code::TypeMismatch, interface_path + " is not an interface class");
        infinifusion::host::FunctionCall check;
        check.target = {"unreal.object", "/Script/Engine.KismetSystemLibrary", "defaults", {}};
        check.function = "DoesImplementInterface";
        check.arguments = "{\"TestObject\":" + quote(object_path_cached(out, receiver)) +
                          ",\"Interface\":" + quote(interface_path) + "}";
        const auto answer = invoke(check, deadline);
        if (!answer.error.ok())
            throw answer.error;
        if (answer.json.find("\"ReturnValue\":true") == std::string::npos)
            fail(Code::TypeMismatch, "target does not implement " + interface_path);
        return function_named(out, interface->object, std::string_view(path).substr(dot + 1));
    }

public:
    infinifusion::host::GameServiceOperations operations() const noexcept override { return {true, true}; }
    GameServices(ReflectionBindings& bindings, ObjectDiscovery& discovery, ObjectTargets& targets,
                 ValueOperations& operations, EngineAllocator& allocator, FunctionDispatcher& dispatcher,
                 EngineLibraries& libraries, ManagedValueBridge::Log log)
        : ObjectReflection(bindings, discovery), bindings_(bindings), targets_(targets),
          dispatcher_(dispatcher), operations_(operations), libraries_(libraries),
          bridge_(bindings, operations, allocator, std::move(log)) {}
    infinifusion::core::Result<std::string> search(const infinifusion::host::ObjectQuery& query,
                                                   std::chrono::steady_clock::time_point deadline) override {
        try {
            auto out = observation();
            const auto count = static_cast<std::uint32_t>(out.registry.header.num_elements);
            auto asked = query;
            if (!query.class_path.empty()) {
                const auto klass = discovery_.find(query.class_path);
                if (klass)
                    asked.class_path = object_path_cached(out, klass->object);
                else if (klass.error().code != Code::NotFound || !query.class_path.starts_with('/') ||
                         query.class_path.starts_with("/Script/"))
                    return klass.error();
                else
                    asked.start_index = count;
            }

            SlotRun run(bindings_, out.registry);
            std::unordered_map<void*, bool> wanted;
            return infinifusion::host::search_objects(
                asked, count, deadline,
                [&](std::uint32_t index, const std::string& requested_class)
                    -> infinifusion::core::Result<infinifusion::host::ObjectSearchStep> {
                    try {
                        const auto position = static_cast<std::int32_t>(index);
                        const auto slot = run.at(position);
                        if (!slot || !slot->object)
                            return infinifusion::host::ObjectSearchStep{std::monostate{}};

                        const auto seen = discovery_.certify(*slot, position, out.registry);
                        if (!seen)
                            return infinifusion::host::ObjectSearchStep{std::monostate{}};

                        if (!requested_class.empty()) {
                            const auto [verdict, first] = wanted.try_emplace(seen->klass);
                            if (first)
                                verdict->second = base_class(bindings_, seen->klass, requested_class);
                            if (!verdict->second)
                                return infinifusion::host::ObjectSearchStep{std::monostate{}};
                        }

                        if (!query.path_contains.empty()) {
                            const auto& name = bindings_.name(seen->name);
                            const auto path = path_inside(out, seen->outer, name);
                            if (!name.empty() && path.find(query.path_contains) == std::string::npos)
                                return infinifusion::host::ObjectSearchStep{std::monostate{}};
                        }

                        const auto live = discovery_.confirm(seen.value(), out.registry);
                        if (!live)
                            return infinifusion::host::ObjectSearchStep{std::monostate{}};
                        auto* object = live->object;
                        reference(out, object, &live.value());
                        auto path = object_path_cached(out, object);
                        auto klass = object_path_cached(out, live->klass);
                        return infinifusion::host::ObjectSearchStep{
                            std::in_place_type<infinifusion::host::ObjectSummary>,
                            std::move(path),
                            std::move(klass),
                            live->index,
                            live->serial,
                            live->flags};
                    } catch (const Error& error) {
                        return error;
                    } catch (const std::exception& error) {
                        return infinifusion::core::make_error(Code::ReadFailed, error.what());
                    }
                });
        } catch (const Error& error) {
            return error;
        } catch (const std::exception& error) {
            return infinifusion::core::make_error(Code::ReadFailed, error.what());
        }
    }
    infinifusion::host::InvokeOutcome invoke(const infinifusion::host::FunctionCall& call,
                                             std::chrono::steady_clock::time_point deadline) override {
        infinifusion::host::InvokeOutcome outcome;
        ManagedValueBridge::ParameterFrame frame;
        struct Condition {
            std::string path;
            ResolvedLeaf selected;
            PropertyMetadata info;
            bool single_element{};
            ManagedValueBridge::Scratch expected;
        };
        std::vector<Condition> conditions;
        const auto quarantine = [&] {
            frame.quarantine();
            for (auto& condition : conditions)
                condition.expected.quarantine();
        };
        try {
            auto out = observation();
            if (std::chrono::steady_clock::now() >= deadline)
                fail(Code::NotReady, "invocation callback deadline elapsed before preparation");
            const auto selected = targets_.select_receiver(call.target);
            if (!selected)
                throw selected.error();
            const auto& identity = selected->identity;
            outcome.object_index = identity.index;
            outcome.object_serial = identity.serial;
            if ((call.flags & IF_INVOKE_EXPECT_IDENTITY) &&
                (call.expected_object_index != outcome.object_index ||
                 call.expected_object_serial != outcome.object_serial))
                fail(Code::TargetExpired, "invocation target identity differs from requested observation");
            auto* object = identity.object;
            if (base_class(bindings_, identity.klass, "/Script/CoreUObject.Class"))
                fail(Code::TypeMismatch,
                     "invoke an object or existing class defaults, not the UClass itself");
            auto* function = function_named(out, identity.klass, call.function);

            const bool from_interface = !function && call.function.starts_with('/');
            if (from_interface)
                function = interface_function(out, object, call.function, deadline);
            if (!function)
                fail(Code::PathNotFound,
                     object_path_cached(out, identity.klass) + " has no function " + call.function);
            const auto flags =
                required<std::uint32_t>(function, bindings_.reflection_layout().function_flags);
            if (flags & (0x40u | 0x10000u | 0x100000u))
                fail(Code::CapabilityUnavailable,
                     "network/delegate dispatch requires a distinct supported contract");

            if ((identity.flags & object_flag::class_default) && !(flags & 0x2000u) && !from_interface)
                fail(Code::InvalidArgument, "instance function cannot execute on class defaults");
            const auto parameter_bytes =
                required<std::uint16_t>(function, bindings_.reflection_layout().function_parameter_bytes);
            const auto num_parameters =
                required<std::uint8_t>(function, bindings_.reflection_layout().function_num_parameters);
            const auto return_offset =
                required<std::uint16_t>(function, bindings_.reflection_layout().function_return_offset);
            const auto parsed = infinifusion::json::parse(call.arguments);
            const auto* named = parsed.value ? parsed.value->object() : nullptr;
            const auto* listed = parsed.value ? parsed.value->array() : nullptr;
            if (!named && !listed)
                fail(Code::InvalidArgument, "arguments are an object by parameter name, or a list in order");

            std::optional<platform::ReadScope> reads(std::in_place);
            Parameters parameters;
            std::unordered_set<void*> seen;
            auto* property = required<void*>(function, bindings_.reflection_layout().fields.first_property);
            bool found_return{};
            while (property) {
                if (!seen.insert(property).second)
                    fail(Code::InvalidArgument, "function property chain cycle");
                certify_field(out, property);
                const auto info = metadata(out, property);
                if (info.flags & 0x80u) {
                    if (static_cast<std::uint64_t>(info.offset) +
                            static_cast<std::uint64_t>(info.element_size) * info.array_dim >
                        parameter_bytes)
                        fail(Code::TypeMismatch, "parameter exceeds certified frame bounds");
                    if (info.flags & 0x400u) {
                        found_return = true;
                        if (info.offset != return_offset)
                            fail(Code::TypeMismatch, "return parameter offset mismatch");
                    }
                    parameters.emplace_back(property, info);
                }
                property = required<void*>(property, bindings_.reflection_layout().fields.next_property);
            }
            if (parameters.size() != num_parameters || found_return != (return_offset != 0xFFFF))
                fail(Code::TypeMismatch, "function parameter metadata inconsistent");
            const auto function_identity = discovery_.certify(function, out.registry);
            if (!function_identity)
                throw function_identity.error();
            auto entry = certify_dispatch(object);
            reads.reset();
            if (parameter_bytes) {
                std::vector<void*> parameter_fields;
                for (const auto& parameter : parameters)
                    parameter_fields.push_back(parameter.first);
                frame = bridge_.parameter_frame(parameter_bytes, parameter_fields);
            }

            const auto refuse = [&](Code code, const std::string& why) {
                fail(code, why + ": " + signature(call.function, parameters));
            };
            std::vector<const json::Value*> given(parameters.size());
            if (listed) {
                std::size_t taken{};
                for (std::size_t i = 0; i < parameters.size(); ++i)
                    if (is_input(parameters[i].second) && !is_world_context(parameters[i].second)) {
                        if (taken < listed->size())
                            given[i] = &(*listed)[taken];
                        ++taken;
                    }
                if (listed->size() > taken)
                    refuse(Code::InvalidArgument, std::to_string(listed->size()) + " arguments given, " +
                                                      std::to_string(taken) + " taken");
            } else {
                for (const auto& [name, value] : *named) {
                    std::size_t i{};
                    while (i < parameters.size() && !reflected_name_equal(parameters[i].second.name, name))
                        ++i;
                    if (i == parameters.size())
                        refuse(Code::PathNotFound, "no parameter " + name);
                    if (!is_input(parameters[i].second))
                        refuse(Code::InvalidArgument, name + " is a result, not an argument");
                    if (given[i])
                        refuse(Code::InvalidArgument, name + " is given twice");
                    given[i] = &value;
                }
            }
            for (std::size_t i = 0; i < parameters.size(); ++i) {
                const auto& [field, info] = parameters[i];
                if (!is_input(info))
                    continue;
                if (!given[i] && is_world_context(info)) {
                    const auto world = libraries_.world();
                    if (!world)
                        fail(world.error().code, call.function + " needs a world: " + world.error().message);
                    *reinterpret_cast<void**>(static_cast<std::uint8_t*>(frame.data()) + info.offset) =
                        world.value();
                    continue;
                }
                if (!given[i])
                    refuse(Code::InvalidArgument, "missing " + info.name);
                try {

                    bridge_.import(field, host::values::runtime_text(*given[i]),
                                   static_cast<std::uint8_t*>(frame.data()) + info.offset, nullptr);
                } catch (const std::exception& error) {
                    refuse(Code::TypeMismatch, info.name + ": " + error.what());
                }
            }

            if (!call.expected_properties.empty()) {
                const auto expected = infinifusion::json::parse(call.expected_properties);
                if (!expected.value || !expected.value->object())
                    fail(Code::InvalidArgument, "conditions are an object of property paths and values");
                conditions.reserve(expected.value->object()->size());
                for (const auto& [path, value] : *expected.value->object()) {
                    std::string why;
                    auto leaf = resolve_leaf(bindings_, identity.klass, object, path, why, true, true);
                    if (!leaf)
                        fail(Code::PathNotFound, "invocation condition: " + why);
                    conditions.push_back(
                        {path, *leaf, bindings_.property(leaf->property), path.back() == ']', {}});
                    auto& condition = conditions.back();

                    const bool one_of_many = condition.single_element && condition.info.array_dim > 1;
                    condition.expected =
                        bridge_.scratch_property(leaf->property, one_of_many ? nullptr : leaf->address);
                    try {
                        bridge_.import(leaf->property, host::values::runtime_text(value),
                                       condition.expected.data(), nullptr, condition.single_element);
                    } catch (const std::exception& error) {
                        fail(Code::TypeMismatch, "invocation condition " + path + ": " + error.what());
                    }
                }
            }

            if (const auto current = targets_.validate(call.target, selected.value()); !current.ok())
                throw current;
            reads.emplace();
            const auto before_registry = bindings_.registry();
            if (!before_registry) {
                quarantine();
                fail(Code::LifetimeUnverifiable, "function registry unavailable before dispatch");
            }
            const auto live_function = discovery_.certify(function, *before_registry);
            if (!live_function || live_function->index != function_identity->index ||
                !same_serial(function_identity->serial, live_function->serial) ||
                required<std::uint32_t>(function, bindings_.reflection_layout().function_flags) != flags ||
                required<std::uint16_t>(function, bindings_.reflection_layout().function_parameter_bytes) !=
                    parameter_bytes ||
                required<std::uint8_t>(function, bindings_.reflection_layout().function_num_parameters) !=
                    num_parameters ||
                required<std::uint16_t>(function, bindings_.reflection_layout().function_return_offset) !=
                    return_offset) {
                quarantine();
                fail(Code::LifetimeUnverifiable, "function layout/identity changed before dispatch");
            }
            for (const auto& [field, info] : parameters) {
                const auto current = bindings_.property(field);
                if (current.name != info.name || current.type != info.type || current.offset != info.offset ||
                    current.flags != info.flags || current.element_size != info.element_size ||
                    current.array_dim != info.array_dim) {
                    quarantine();
                    fail(Code::LifetimeUnverifiable, "parameter schema changed before dispatch");
                }
            }
            reads.reset();

            for (auto& condition : conditions) {
                std::string why;
                auto current =
                    resolve_leaf(bindings_, identity.klass, object, condition.path, why, true, true);
                if (!current || current->property != condition.selected.property ||
                    current->layout_trace != condition.selected.layout_trace) {
                    quarantine();
                    fail(Code::LifetimeUnverifiable,
                         "invocation condition storage changed: " + condition.path);
                }
                const auto info = bindings_.property(current->property);
                const auto& before = condition.info;
                if (info.name != before.name || info.type != before.type || info.offset != before.offset ||
                    info.flags != before.flags || info.element_size != before.element_size ||
                    info.array_dim != before.array_dim) {
                    quarantine();
                    fail(Code::LifetimeUnverifiable,
                         "invocation condition schema changed: " + condition.path);
                }
                if (!bridge_.identical_property(current->property, current->address,
                                                condition.expected.data(), condition.single_element))
                    fail(Code::ExpectationFailed, "invocation condition failed: " + condition.path);
            }
            const auto dispatch = dispatcher_.invoke(entry, object, function, frame.data());
            outcome.dispatched = dispatch.entered;
            if (!dispatch.entered)
                fail(Code::GuardMismatch, "ProcessEvent route changed before dispatch");
            if (!dispatch.returned) {
                quarantine();
                char where[64]{};
                if (dispatch.fault_code)
                    std::snprintf(where, sizeof(where), " (exception 0x%08X at 0x%llX)", dispatch.fault_code,
                                  static_cast<unsigned long long>(dispatch.fault_address));
                fail(Code::Faulted, "ProcessEvent faulted" + std::string(where) +
                                        "; game effects/parameter ownership uncertain");
            }

            reads.emplace();
            const auto current_registry = bindings_.registry();
            if (!current_registry) {
                quarantine();
                fail(Code::LifetimeUnverifiable, "registry unavailable after dispatch");
            }
            const auto current_object = discovery_.certify(object, *current_registry);
            const auto current_function = discovery_.certify(function, *current_registry);
            if (!current_object || !current_function || current_object->index != identity.index ||
                !same_serial(identity.serial, current_object->serial) ||
                current_function->index != live_function->index ||
                !same_serial(live_function->serial, current_function->serial)) {
                quarantine();
                fail(Code::LifetimeUnverifiable,
                     "receiver/function expired after dispatch; outputs unavailable");
            }
            reads.reset();

            ValueReader reader(bindings_, operations_, bridge_, libraries_);
            std::string values;
            for (const bool result : {true, false})
                for (const auto& [field, info] : parameters) {
                    if (!is_output(info) || result != bool(info.flags & return_flag))
                        continue;
                    const auto current = bindings_.property(field);
                    if (current.name != info.name || current.type != info.type ||
                        current.offset != info.offset || current.flags != info.flags ||
                        current.element_size != info.element_size || current.array_dim != info.array_dim) {
                        quarantine();
                        fail(Code::LifetimeUnverifiable, "output parameter schema changed after dispatch");
                    }
                    const auto* address = static_cast<const std::uint8_t*>(frame.data()) + info.offset;
                    const auto unread = [&](Code code, const std::string& why) {
                        fail(code, "the function ran, but its " +
                                       (result ? std::string("result") : "output " + info.name) +
                                       " cannot be read: " + why);
                    };
                    values += values.empty() ? "" : ",";
                    try {
                        values += quote(info.name) + ":" + reader.property(field, address);
                    } catch (const Error& error) {
                        unread(error.code, error.message);
                    } catch (const std::exception& error) {
                        unread(Code::ReadFailed, error.what());
                    }
                }
            frame.cleanup();
            outcome.json = "{\"dispatched\":true,\"outputs\":{" + values + "}}";
        } catch (const Error& error) {
            outcome.error = error;
        } catch (const std::exception& error) {
            outcome.error = infinifusion::core::make_error(Code::ReadFailed, error.what());
        }

        const auto cleanup_failed = [&](const std::exception& error) {
            if (outcome.error.ok())
                outcome.error = infinifusion::core::make_error(Code::ReadFailed, error.what());
            else
                outcome.error.message += std::string("; then ") + error.what();
        };
        try {
            frame.cleanup();
        } catch (const std::exception& error) {
            cleanup_failed(error);
        }
        for (auto it = conditions.rbegin(); it != conditions.rend(); ++it) {
            try {
                it->expected.cleanup();
            } catch (const std::exception& error) {
                cleanup_failed(error);
            }
        }
        if (outcome.json.empty())
            outcome.json = "{\"dispatched\":" + std::string(outcome.dispatched ? "true" : "false") + "}";
        return outcome;
    }
};

}
std::shared_ptr<host::GameServices>
make_game_services(ReflectionBindings& bindings, ObjectDiscovery& discovery, ObjectTargets& targets,
                   ValueOperations& operations, EngineAllocator& allocator, FunctionDispatcher& dispatcher,
                   EngineLibraries& libraries, ManagedValueBridge::Log log) {
    return std::make_shared<GameServices>(bindings, discovery, targets, operations, allocator, dispatcher,
                                          libraries, std::move(log));
}
}
