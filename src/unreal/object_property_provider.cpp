#include "unreal/object_property_provider.hpp"

#include "platform/services.hpp"
#include "unreal/property_path.hpp"
#include "unreal/property_scalar.hpp"
#include "unreal/property_text.hpp"
#include "unreal/value_reader.hpp"

#include <algorithm>
#include <chrono>
#include <cstring>
#include <limits>
#include <map>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace infinifusion::unreal {
namespace {
using Code = core::ErrorCode;
using Value = core::Value;
core::Error error(Code code, std::string message) {
    return core::make_error(code, std::move(message));
}
std::uint32_t bool_layout(const ReflectionLayout& layout, const void* property) {
    if (layout.bool_byte <= 0)
        return 0;
    return platform::safe_read_at<std::uint32_t>(property, layout.bool_byte - 1).value_or(0);
}
bool same_layout(const PropertyMetadata& a, const PropertyMetadata& b) {
    return a.name == b.name && a.type == b.type && a.offset == b.offset && a.element_size == b.element_size &&
           a.array_dim == b.array_dim && a.flags == b.flags;
}
bool same_type(const core::FieldType& a, const core::FieldType& b) {
    if (a.kind != b.kind || a.size != b.size || a.bool_field_mask != b.bool_field_mask ||
        a.bool_true_bits != b.bool_true_bits || a.enum_signed != b.enum_signed ||
        a.enum_numeric_allowed != b.enum_numeric_allowed || a.enum_type != b.enum_type ||
        a.enum_entries.size() != b.enum_entries.size())
        return false;
    for (std::size_t i = 0; i < a.enum_entries.size(); ++i)
        if (a.enum_entries[i].name != b.enum_entries[i].name ||
            a.enum_entries[i].value != b.enum_entries[i].value)
            return false;
    return true;
}
core::Result<std::vector<std::uint8_t>> pack(std::string_view text) {
    if (text.find('\0') != std::string_view::npos)
        return error(Code::InvalidArgument, "root export contains NUL");
    if (text.size() > std::numeric_limits<std::uint32_t>::max() ||
        text.size() > std::numeric_limits<std::size_t>::max() - sizeof(std::uint32_t))
        return error(Code::LimitExceeded, "root export exceeds encoded uint32 length");
    std::vector<std::uint8_t> bytes(sizeof(std::uint32_t) + text.size());
    const auto size = static_cast<std::uint32_t>(text.size());
    std::memcpy(bytes.data(), &size, sizeof(size));
    std::memcpy(bytes.data() + sizeof(size), text.data(), text.size());
    return bytes;
}
core::Result<std::string> unpack(std::span<const std::uint8_t> bytes) {
    if (bytes.size() < sizeof(std::uint32_t))
        return error(Code::InvalidArgument, "root payload has no length");
    std::uint32_t size{};
    std::memcpy(&size, bytes.data(), sizeof(size));
    const auto begin = bytes.begin() + sizeof(size);
    if (size != bytes.size() - sizeof(std::uint32_t) || std::find(begin, bytes.end(), 0) != bytes.end())
        return error(Code::InvalidArgument, "invalid copied root payload");
    return std::string(reinterpret_cast<const char*>(bytes.data() + sizeof(size)), size);
}
}

struct ObjectPropertyProvider::Impl {
    Timings timings;
    struct Timer {
        std::uint64_t& total;
        std::chrono::steady_clock::time_point started{std::chrono::steady_clock::now()};
        ~Timer() {
            total += static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(
                                                    std::chrono::steady_clock::now() - started)
                                                    .count());
        }
    };
    struct Layout {
        void* property{};
        PropertyMetadata info;
        void* vtable{};
        void* inner{};
        void* second{};
    };
    struct Binding {

        std::shared_ptr<const ObjectTargets::Selection> selection;
        core::ResourceLocator locator;
        core::PropertyPath path;
        core::Region region;
        void* root{};
        void* leaf{};
        std::uint8_t* root_address{};
        std::uint8_t* address{};
        std::string root_name, leaf_type;
        PropertyMetadata root_info, leaf_info;
        std::uint32_t bool_layout{};
        std::vector<std::uintptr_t> trace;
        std::vector<Layout> metadata;
        bool semantic{};
        std::optional<std::pair<Value, core::EncodedValue>> prepared_root;
    };

    ReflectionBindings& bindings;
    ObjectTargets& targets;
    ObjectSerialOperation& serial_operation;
    ValueOperations& operations;
    EngineLibraries& libraries;
    ManagedValueBridge bridge;
    std::unordered_map<std::string, Binding> bindings_by_key;
    std::unordered_map<std::string, std::vector<std::string>> aliases;
    std::unordered_map<std::string, std::string> binding_lookup;

    std::unordered_map<std::string, std::shared_ptr<const ObjectTargets::Selection>> selected_in_pass;

    std::unordered_map<const ObjectTargets::Selection*, std::shared_ptr<const ObjectTargets::Selection>>
        certified_in_pass;
    std::unordered_set<const Binding*> certified_bindings;
    void next_pass() {
        selected_in_pass.clear();
        certified_in_pass.clear();
        certified_bindings.clear();
    }

    void after_live_write(const Binding& binding) {
        const auto begin = reinterpret_cast<std::uintptr_t>(binding.root_address);
        const auto end = begin + static_cast<std::uintptr_t>(binding.root_info.element_size) *
                                     static_cast<std::uintptr_t>(binding.root_info.array_dim);
        for (const auto& [selection, owner] : certified_in_pass)
            for (const auto& fact : selection->certificate.reads) {
                const auto at = reinterpret_cast<std::uintptr_t>(fact.address);
                if (at < end && at + fact.size > begin) {
                    next_pass();
                    return;
                }
            }
    }
    std::unordered_set<std::string> quarantined;
    std::unordered_set<void*> serial_quarantined;

    Impl(ReflectionBindings& reflection, ObjectTargets& object_targets, ObjectSerialOperation& serial,
         ValueOperations& values, EngineAllocator& allocator, EngineLibraries& engine_libraries,
         ManagedValueBridge::Log log)
        : bindings(reflection), targets(object_targets), serial_operation(serial), operations(values),
          libraries(engine_libraries), bridge(reflection, values, allocator, std::move(log)) {}

    static std::string key(const core::Region& region) {
        return region.storage_key + ":" + region.canonical_path;
    }
    static std::string lookup_key(const core::ResourceLocator& locator, const core::PropertyPath& path) {
        std::string result;
        for (const auto& part :
             {locator.provider, locator.target, locator.row, locator.class_guard, path.string()}) {
            result += std::to_string(part.size());
            result += ':';
            result += part;
        }
        return result;
    }
    void remember(const std::string& lookup, const std::string& certificate) {
        binding_lookup[lookup] = certificate;
    }
    static bool single_element(const Binding& binding) {
        return binding.leaf_info.array_dim > 1 && !binding.path.segments.empty() &&
               binding.path.segments.back().kind == core::PathSegment::Kind::Index;
    }
    core::Result<std::vector<Layout>> metadata(const ObjectTargets::Selection& selected,
                                               const core::PropertyPath& path, void* checked_root) {
        std::vector<Layout> result;
        void* structure = selected.identity.klass;
        void* property{};
        const auto capture = [&](void* field) {
            const auto info = bindings.property(field);
            const auto& layout = bindings.reflection_layout();
            const bool inner = info.type == "StructProperty" || info.type == "ArrayProperty" ||
                               info.type == "SetProperty" || info.type == "MapProperty" ||
                               info.type == "EnumProperty" || info.type == "ByteProperty";
            result.push_back(
                {field, info, platform::safe_read<void*>(field).value_or(nullptr),
                 inner ? platform::safe_read_at<void*>(field, layout.property_inner).value_or(nullptr)
                       : nullptr,
                 (info.type == "MapProperty" || info.type == "EnumProperty")
                     ? platform::safe_read_at<void*>(field, layout.property_second).value_or(nullptr)
                     : nullptr});
        };
        for (const auto& segment : path.segments) {
            if (segment.kind == core::PathSegment::Kind::Field) {
                if (property) {
                    if (bindings.property(property).type != "StructProperty")
                        return error(Code::LifetimeUnverifiable, "property hierarchy is not a struct");
                    structure =
                        platform::safe_read_at<void*>(property, bindings.reflection_layout().property_inner)
                            .value_or(nullptr);
                }
                property = result.empty() ? checked_root
                                          : (structure ? bridge.field(structure, segment.field) : nullptr);
                if (!property)
                    return error(Code::LifetimeUnverifiable, "property hierarchy field unavailable");
                capture(property);
            } else {
                const auto info = bindings.property(property);
                if (info.array_dim > 1) {
                    if (segment.index >= static_cast<std::uint32_t>(info.array_dim))
                        return error(Code::LifetimeUnverifiable, "static property dimension changed");
                } else if (info.type == "ArrayProperty") {
                    property =
                        platform::safe_read_at<void*>(property, bindings.reflection_layout().property_inner)
                            .value_or(nullptr);
                    if (!property)
                        return error(Code::LifetimeUnverifiable, "array element schema unavailable");
                    capture(property);
                } else
                    return error(Code::LifetimeUnverifiable, "indexed property schema changed");
            }
        }
        return result;
    }

    core::Result<core::FieldType> field_type(const ResolvedLeaf& leaf) {
        return scalar_field_type(bindings, leaf.property, leaf.type);
    }

    core::Result<std::string> input_text(const Binding& binding, const Value& value) {
        if (value.kind() == core::ValueKind::Bytes) {
            const auto& bytes = value.as_bytes();
            if (std::find(bytes.begin(), bytes.end(), 0) != bytes.end())
                return error(Code::InvalidArgument, "property text contains NUL");
            return std::string(bytes.begin(), bytes.end());
        }
        auto scalar = field_type(ResolvedLeaf{binding.leaf, nullptr, binding.leaf_type, {}, {}, false});
        if (binding.leaf_info.array_dim > 1 && !single_element(binding))
            scalar = error(Code::TypeMismatch, "complete static array requires import text");
        PropertyValue converted;
        if (scalar) {
            const auto encoded = core::encode_value(value, scalar.value());
            if (!encoded)
                return encoded.error();
            auto decoded = core::decode_value(encoded->bytes, scalar.value());
            if (!decoded)
                return decoded.error();
            if (scalar->kind == core::ScalarKind::Enum) {
                if (value.kind() == core::ValueKind::EnumSymbol)
                    converted.value = PropertyEnum{value.as_enum().symbol};
                else if (value.kind() == core::ValueKind::String)
                    converted.value = PropertyEnum{value.as_string()};
                else if (decoded->kind() == core::ValueKind::EnumSymbol)
                    converted.value = PropertyEnum{decoded->as_enum().symbol};
                else if (decoded->kind() == core::ValueKind::SignedInteger)
                    converted.value = decoded->as_signed();
                else
                    converted.value = decoded->as_unsigned();
            } else if (decoded->kind() == core::ValueKind::Boolean)
                converted.value = decoded->as_bool();
            else if (decoded->kind() == core::ValueKind::SignedInteger)
                converted.value = decoded->as_signed();
            else if (decoded->kind() == core::ValueKind::UnsignedInteger)
                converted.value = decoded->as_unsigned();
            else
                converted.value = decoded->as_float();
        } else if (value.kind() == core::ValueKind::String) {
            if (binding.leaf_type == "TextProperty")
                converted.value = PropertyInvariantText{value.as_string()};
            else
                converted.value = PropertyString{value.as_string()};
        } else
            return error(Code::TypeMismatch, "this value does not fit " + binding.leaf_type);
        auto text = to_property_text(converted);
        if (!text)
            return text.error();
        return text;
    }

    core::Result<ResolvedLeaf> projection(const Binding& binding, void* root_memory) {
        std::string why;
        auto leaf = resolve_leaf(bindings, binding.selection->identity.klass, root_memory,
                                 binding.path.string(), why, true, true, binding.root);
        if (!leaf)
            return error(Code::PathNotFound, why);
        return *leaf;
    }

    core::Result<core::Region> bind(const core::ResourceLocator& locator, const core::PropertyPath& path) {
        try {
            if (!bindings.on_game_thread())
                return error(Code::NotReady, "object properties require the certified game thread");
            const auto lookup = lookup_key(locator, path);
            const auto cached = binding_lookup.find(lookup);
            if (cached != binding_lookup.end()) {
                const auto prior = bindings_by_key.find(cached->second);
                if (prior != bindings_by_key.end()) {
                    const auto valid = validate(prior->second.region);
                    if (valid.ok())
                        return prior->second.region;
                }
                binding_lookup.erase(lookup);
            }
            const auto target = lookup_key(locator, {});
            if (const auto known = selected_in_pass.find(target); known != selected_in_pass.end())
                return bind_selected(locator, path, lookup, known->second);
            auto selected = [&] {
                Timer timer{timings.selects_us};
                return targets.select(locator);
            }();
            if (!selected)
                return selected.error();
            if (selected->identity.serial == 0) {
                auto* object = selected->identity.object;
                if (serial_quarantined.contains(object))
                    return error(Code::WriteFailed, "object serial admission quarantined; no native retry");
                const auto admission = certify_owned_object_serial(bindings, serial_operation, object);
                if (admission.uncertain)
                    serial_quarantined.insert(object);
                if (!admission.admitted)
                    return error(admission.uncertain ? Code::WriteFailed : Code::NotReady,
                                 admission.uncertain ? "object serial admission outcome unknown"
                                                     : "object serial admission unavailable");
                next_pass();

                const auto registry = bindings.registry();
                const auto slot =
                    registry ? bindings.slot(*registry, selected->identity.index) : std::nullopt;
                if (!slot || slot->object != object || slot->serial <= 0)
                    return error(Code::NotReady, "object serial admission unavailable");
                selected->identity.serial = slot->serial;
                for (auto& reference : selected->certificate.references)
                    if (reference.object == object && reference.index == selected->identity.index)
                        reference.serial = slot->serial;
            }
            auto shared = std::make_shared<const ObjectTargets::Selection>(std::move(selected).value());

            certified_in_pass.emplace(shared.get(), shared);
            selected_in_pass[target] = shared;
            return bind_selected(locator, path, lookup, std::move(shared));
        } catch (const std::exception& exception) {
            return error(Code::ReadFailed, exception.what());
        }
    }

    core::Result<core::Region> bind_selected(const core::ResourceLocator& locator,
                                             const core::PropertyPath& path, const std::string& lookup,
                                             std::shared_ptr<const ObjectTargets::Selection> selected) {
        try {
            if (path.segments.empty() || path.segments.front().kind != core::PathSegment::Kind::Field)
                return error(Code::InvalidArgument, "property path requires a root field");
            auto* root = bridge.field(selected->identity.klass, path.segments.front().field);
            if (!root)
                return error(Code::PathNotFound, "root property unavailable");
            const auto info = bindings.property(root);
            const auto class_size = platform::safe_read_at<std::int32_t>(
                                        selected->identity.klass, bindings.reflection_layout().structure_size)
                                        .value_or(0);
            const auto width = static_cast<std::uint64_t>(std::max(0, info.element_size)) *
                               static_cast<std::uint64_t>(std::max(0, info.array_dim));
            if (info.offset < 0 || info.element_size <= 0 || info.array_dim <= 0 ||
                info.offset > class_size || width > static_cast<std::uint64_t>(class_size - info.offset))
                return error(Code::ReadFailed, "root property exceeds class storage");
            std::string why;
            auto leaf = [&] {
                const platform::ReadScope reads;
                Timer timer{timings.leaves_us};
                return resolve_leaf(bindings, selected->identity.klass, selected->identity.object,
                                    path.string(), why, true, true);
            }();
            if (!leaf)
                return error(Code::PathNotFound, why);
            const auto descriptor = field_type(*leaf);
            if (!descriptor && descriptor.error().code != Code::TypeMismatch)
                return descriptor.error();
            const bool semantic = path.segments.size() != 1 || info.array_dim != 1 || !descriptor;
            core::Region region;
            region.identity = {1, static_cast<std::uint64_t>(selected->identity.index),
                               static_cast<std::uint64_t>(selected->identity.serial), 0};
            region.canonical_path = leaf->canonical_path;
            region.restorable = true;
            region.identity_tracking = core::IdentityTracking::ObjectSerial;
            region.whole_value = semantic;
            if (path.segments.size() != 1)
                region.part = leaf->canonical_path;
            region.type = descriptor ? descriptor.value() : core::FieldType{};
            auto* root_address = static_cast<std::uint8_t*>(selected->identity.object) + info.offset;
            auto* address = static_cast<std::uint8_t*>(leaf->address);
            if (leaf->type == "BoolProperty")
                address += platform::safe_read_at<std::uint8_t>(leaf->property,
                                                                bindings.reflection_layout().bool_byte)
                               .value_or(0);
            region.storage_key =
                std::to_string(selected->identity.index) + ":" + std::to_string(selected->identity.serial) +
                ":" + std::to_string(reinterpret_cast<std::uintptr_t>(semantic ? root_address : address));
            region.byte_mask.assign(semantic ? 1 : region.type.size, 0xFF);
            if (!semantic && region.type.kind == core::ScalarKind::Bool)
                region.byte_mask[0] = region.type.bool_field_mask;
            auto schema = [&] {
                const platform::ReadScope reads;
                Timer timer{timings.schema_us};
                return metadata(*selected, path, root);
            }();
            if (!schema)
                return schema.error();
            const auto leaf_info = bindings.property(leaf->property);
            Binding binding{
                selected,
                locator,
                path,
                region,
                root,
                leaf->property,
                root_address,
                address,
                path.segments.front().field,
                leaf->type,
                info,
                leaf_info,
                leaf->type == "BoolProperty" ? bool_layout(bindings.reflection_layout(), leaf->property) : 0,
                semantic ? std::vector<std::uintptr_t>{} : leaf->layout_trace,
                schema.value(),
                semantic};
            const auto certificate = key(region);
            if (bindings_by_key.contains(certificate)) {
                const auto valid = validate(region);
                if (!valid.ok())
                    return valid;
                remember(lookup, certificate);
                return bindings_by_key.at(certificate).region;
            }
            auto& alias = aliases[region.storage_key];

            certified_bindings.insert(
                &bindings_by_key.emplace(certificate, std::move(binding)).first->second);
            alias.push_back(certificate);
            remember(lookup, certificate);
            return region;
        } catch (const std::exception& exception) {
            return error(Code::ReadFailed, exception.what());
        }
    }

    core::Result<ManagedValueBridge::Scratch> written(const Binding& binding, const core::Value& value,
                                                      std::span<const std::uint8_t> base,
                                                      ResolvedLeaf& leaf) {
        auto text = input_text(binding, value);
        if (!text)
            return text.error();
        auto scratch = bridge.scratch_property(binding.root, binding.root_address);
        if (!base.empty()) {
            const auto root = unpack(base);
            if (!root)
                return root.error();
            bridge.import(binding.root, root.value(), scratch.data(), binding.selection->identity.object);
        }
        auto found = projection(binding, scratch.data());
        if (!found)
            return found.error();
        leaf = std::move(found).value();
        bridge.import(leaf.property, text.value(), leaf.address, binding.selection->identity.object,
                      single_element(binding));
        return scratch;
    }

    std::string exported(const Binding& binding, const void* data) {
        return one_text_form(bridge.export_property(binding.root, data, binding.selection->identity.object));
    }

    core::Result<core::EncodedValue> root_text(const Binding& binding, const core::Region& region,
                                               ManagedValueBridge::Scratch scratch) {
        auto bytes = pack(exported(binding, scratch.data()));
        scratch.cleanup();
        if (!bytes)
            return bytes.error();
        return core::EncodedValue{std::move(bytes).value(), region.byte_mask};
    }

    core::Error validate_one(const Binding& binding, const core::Region& region) {
        ++timings.validations;
        if (region.identity != binding.region.identity)
            return error(Code::LifetimeUnverifiable, "binding identity changed");
        if (region.offset > binding.region.byte_mask.size() ||
            region.byte_mask.size() > binding.region.byte_mask.size() - region.offset)
            return error(Code::InvalidArgument, "storage slice out of range");
        if (binding.semantic &&
            (region.offset || region.byte_mask != std::vector<std::uint8_t>{0xFF} || !region.whole_value))
            return error(Code::InvalidArgument, "root semantic slice unsupported");
        if (certified_bindings.contains(&binding))
            return {};
        auto certified = certify_binding(binding);
        if (certified.ok())
            certified_bindings.insert(&binding);
        return certified;
    }

    core::Error certify_binding(const Binding& binding) {
        ++timings.certificates;
        {
            Timer timer{timings.roles_us};
            if (!certified_in_pass.contains(binding.selection.get())) {
                auto target = targets.validate(binding.locator, *binding.selection);
                if (!target.ok())
                    return target;
                certified_in_pass.emplace(binding.selection.get(), binding.selection);
            }
        }
        const auto& layout = bindings.reflection_layout();
        if (platform::safe_read_at<void*>(binding.selection->identity.object, layout.object_class)
                .value_or(nullptr) != binding.selection->identity.klass)
            return error(Code::LifetimeUnverifiable, "selected object class changed");
        const auto class_size =
            platform::safe_read_at<std::int32_t>(binding.selection->identity.klass, layout.structure_size)
                .value_or(0);
        const auto root_width =
            static_cast<std::uint64_t>(binding.root_info.element_size) * binding.root_info.array_dim;
        if (binding.root_info.offset < 0 || binding.root_info.offset > class_size ||
            root_width > static_cast<std::uint64_t>(class_size - binding.root_info.offset))
            return error(Code::LifetimeUnverifiable, "class property storage changed");
        {
            Timer timer{timings.membership_us};
            if (!same_layout(bindings.property(binding.root), binding.root_info) ||
                bridge.field(binding.selection->identity.klass, binding.root_name) != binding.root)
                return error(Code::LifetimeUnverifiable, "root reflected layout changed");
        }
        Timer schema_timer{timings.schema_us};
        auto schema = metadata(*binding.selection, binding.path, binding.root);
        if (!schema)
            return schema.error();
        if (schema->size() != binding.metadata.size())
            return error(Code::LifetimeUnverifiable, "property hierarchy changed");
        for (std::size_t i = 0; i < schema->size(); ++i) {
            const auto& now = schema.value()[i];
            const auto& prior = binding.metadata[i];
            if (now.property != prior.property || !same_layout(now.info, prior.info) ||
                now.vtable != prior.vtable || now.inner != prior.inner || now.second != prior.second)
                return error(Code::LifetimeUnverifiable, "property hierarchy layout changed");
        }
        if (binding.semantic) {
            if (!same_layout(bindings.property(binding.leaf), binding.leaf_info) ||
                (binding.leaf_type == "BoolProperty" &&
                 bool_layout(layout, binding.leaf) != binding.bool_layout))
                return error(Code::LifetimeUnverifiable, "semantic leaf schema changed");
            auto type = field_type(ResolvedLeaf{binding.leaf, nullptr, binding.leaf_type, {}, {}, false});
            if (type && !same_type(type.value(), binding.region.type))
                return error(Code::LifetimeUnverifiable, "semantic scalar/enum schema changed");
            if (!type && type.error().code != Code::TypeMismatch)
                return type.error();
            return {};
        }
        std::string why;
        auto leaf = resolve_leaf(bindings, binding.selection->identity.klass,
                                 binding.selection->identity.object, binding.path.string(), why, true, true);
        if (!leaf)
            return error(Code::LifetimeUnverifiable, why);
        auto* address = static_cast<std::uint8_t*>(leaf->address);
        if (leaf->type == "BoolProperty")
            address += platform::safe_read_at<std::uint8_t>(leaf->property, layout.bool_byte).value_or(0);
        if (leaf->property != binding.leaf || leaf->type != binding.leaf_type ||
            leaf->canonical_path != binding.region.canonical_path ||
            !same_layout(bindings.property(binding.leaf), binding.leaf_info) ||
            (leaf->type == "BoolProperty" && bool_layout(layout, binding.leaf) != binding.bool_layout) ||
            (address != binding.address || leaf->layout_trace != binding.trace))
            return error(Code::LifetimeUnverifiable, "leaf reflected layout changed");
        auto type = field_type(*leaf);
        if (type && !same_type(type.value(), binding.region.type))
            return error(Code::LifetimeUnverifiable, "scalar/enum descriptor changed");
        if (!type && type.error().code != Code::TypeMismatch)
            return error(Code::LifetimeUnverifiable, "scalar descriptor unavailable");
        return {};
    }

    core::Error publish_scalar(const core::Region& region, std::span<const std::uint8_t> desired,
                               bool& mutation) {
        for (const auto& alias : aliases.at(region.storage_key)) {
            const auto& binding = bindings_by_key.at(alias);
            bool overlap{};
            for (std::size_t i = 0; i < region.byte_mask.size(); ++i)
                if (region.offset + i < binding.region.byte_mask.size() &&
                    (region.byte_mask[i] & binding.region.byte_mask[region.offset + i]))
                    overlap = true;
            if (!overlap)
                continue;
            std::vector<std::uint8_t> raw(binding.region.type.size);
            if (!platform::safe_copy(binding.address, raw.data(), raw.size()))
                return error(Code::ReadFailed, "complete scalar read unavailable");
            for (std::size_t i = 0; i < desired.size(); ++i)
                if (region.offset + i < raw.size()) {
                    const auto mask = static_cast<std::uint8_t>(region.byte_mask[i] &
                                                                binding.region.byte_mask[region.offset + i]);
                    raw[region.offset + i] =
                        static_cast<std::uint8_t>((raw[region.offset + i] & ~mask) | (desired[i] & mask));
                }
            auto value = core::decode_value(raw, binding.region.type);
            if (!value)
                return value.error();
            auto text = input_text(binding, value.value());
            if (!text)
                return text.error();
            auto scratch = bridge.scratch_property(binding.root, binding.root_address);
            bridge.import(binding.root, text.value(), scratch.data(), binding.selection->identity.object);
            auto valid = validate(region);
            if (!valid.ok())
                return valid;
            if (!bridge.identical_property(binding.root, binding.root_address, scratch.data())) {
                mutation = true;
                bridge.copy_property(binding.root, binding.root_address, scratch.data());
                after_live_write(binding);
                valid = validate(region);
                if (!valid.ok()) {
                    quarantined.insert(region.storage_key);
                    return valid;
                }
                if (!bridge.identical_property(binding.root, binding.root_address, scratch.data())) {
                    quarantined.insert(region.storage_key);
                    return error(Code::WriteFailed, "scalar publication readback mismatch");
                }
            }
            scratch.cleanup();
        }
        return {};
    }

    core::Error validate(const core::Region& region) {
        auto result = check(region);
        if (result.code == Code::TargetExpired)
            forget(std::string(region.storage_key));
        return result;
    }

    void forget(const std::string& storage_key) {
        const auto found = aliases.find(storage_key);
        if (found == aliases.end())
            return;
        for (const auto& certificate : found->second) {
            const auto binding = bindings_by_key.find(certificate);
            certified_bindings.erase(&binding->second);
            bindings_by_key.erase(binding);
        }
        aliases.erase(found);
    }

    core::Error check(const core::Region& region) {
        const platform::ReadScope reads;
        try {
            if (!bindings.on_game_thread())
                return error(Code::NotReady, "object properties require the certified game thread");
            const auto found = bindings_by_key.find(key(region));
            if (found == bindings_by_key.end())
                return error(Code::TargetExpired, "lease not found");
            if (quarantined.contains(region.storage_key))
                return error(Code::LifetimeUnverifiable, "native property outcome quarantined");
            const auto aliases_found = aliases.find(region.storage_key);
            if (aliases_found == aliases.end())
                return error(Code::LifetimeUnverifiable, "alias certificates unavailable");
            bool found_checked{};
            for (const auto& alias : aliases_found->second) {
                const auto& binding = bindings_by_key.at(alias);
                bool overlap = binding.semantic;
                if (!overlap)
                    for (std::size_t i = 0; i < region.byte_mask.size(); ++i)
                        if (region.offset + i < binding.region.byte_mask.size() &&
                            (region.byte_mask[i] & binding.region.byte_mask[region.offset + i]))
                            overlap = true;
                if (overlap) {
                    auto valid = validate_one(binding, region);
                    if (!valid.ok())
                        return valid;
                    found_checked |= &binding == &found->second;
                }
            }
            return found_checked ? core::Error{} : validate_one(found->second, region);
        } catch (const std::exception& exception) {
            return error(Code::LifetimeUnverifiable, exception.what());
        }
    }
};

ObjectPropertyProvider::ObjectPropertyProvider(ReflectionBindings& bindings, ObjectTargets& targets,
                                               ObjectSerialOperation& serial, ValueOperations& operations,
                                               EngineAllocator& allocator, EngineLibraries& libraries,
                                               ManagedValueBridge::Log log)
    : impl_(std::make_unique<Impl>(bindings, targets, serial, operations, allocator, libraries,
                                   std::move(log))) {}
ObjectPropertyProvider::~ObjectPropertyProvider() = default;
std::string_view ObjectPropertyProvider::id() const noexcept {
    return "unreal.object";
}
bool ObjectPropertyProvider::change_driven() const noexcept {
    return true;
}
ObjectPropertyProvider::Timings ObjectPropertyProvider::timings() const noexcept {
    return impl_->timings;
}
ManagedValueBridge::ExportTimings ObjectPropertyProvider::export_timings() const noexcept {
    return impl_->bridge.export_timings();
}
void ObjectPropertyProvider::begin_pass() {
    impl_->next_pass();
}
void ObjectPropertyProvider::frame() {
    impl_->next_pass();
    impl_->timings = {};
    impl_->bridge.reset_export_timings();
}

core::Result<core::Region> ObjectPropertyProvider::bind(const core::ResourceLocator& locator,
                                                        const core::PropertyPath& path) {
    return impl_->bind(locator, path);
}
std::optional<core::Result<core::ReadResult>>
ObjectPropertyProvider::read_value(const core::ResourceLocator& locator, const core::PropertyPath& path) {
    if (!impl_->bindings.on_game_thread())
        return error(Code::NotReady, "an object is read on the game thread only");
    try {
        const auto selected = impl_->targets.select_now(locator);
        if (!selected)
            return selected.error();
        const auto& identity = selected->identity;
        std::string why;
        const auto leaf =
            resolve_leaf(impl_->bindings, identity.klass, identity.object, path.string(), why, false, true);
        if (!leaf)
            return error(Code::PathNotFound, why);
        core::ReadResult result;
        result.region.identity = {1, static_cast<std::uint64_t>(identity.index),
                                  static_cast<std::uint64_t>(std::max(0, identity.serial)), 0};
        result.region.canonical_path = leaf->canonical_path;
        result.region.restorable = identity.serial > 0;
        result.region.identity_tracking = result.region.restorable ? core::IdentityTracking::ObjectSerial
                                                                   : core::IdentityTracking::ObservedOnly;
        ValueReader reader(impl_->bindings, impl_->operations, impl_->bridge, impl_->libraries);
        result.value = reader.value(leaf->property, leaf->address,
                                    path.segments.back().kind == core::PathSegment::Kind::Index);
        return result;
    } catch (const core::Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return error(Code::ReadFailed, failure.what());
    }
}
core::Error ObjectPropertyProvider::validate(const core::Region& region) {
    return impl_->validate(region);
}

core::Result<std::vector<std::uint8_t>> ObjectPropertyProvider::read(const core::Region& region) {
    const auto valid = validate(region);
    if (!valid.ok())
        return valid;
    try {
        const auto& binding = impl_->bindings_by_key.at(Impl::key(region));
        if (binding.semantic) {
            Impl::Timer timer{impl_->timings.exports_us};
            return pack(impl_->exported(binding, binding.root_address));
        }
        std::vector<std::uint8_t> bytes(region.byte_mask.size());
        if (!platform::safe_copy(binding.address + region.offset, bytes.data(), bytes.size()))
            return error(Code::ReadFailed, "scalar read unavailable");
        return bytes;
    } catch (const std::exception& exception) {
        return error(Code::ReadFailed, exception.what());
    }
}

core::Result<core::EncodedValue> ObjectPropertyProvider::prepare(const core::Region& region,
                                                                 const core::Value& value) {
    Impl::Timer timer{impl_->timings.preparations_us};
    const auto valid = validate(region);
    if (!valid.ok()) {
        const auto prior = impl_->bindings_by_key.find(Impl::key(region));
        if (prior != impl_->bindings_by_key.end())
            prior->second.prepared_root.reset();
        return valid;
    }
    try {
        auto& binding = impl_->bindings_by_key.at(Impl::key(region));
        const bool cacheable = binding.semantic && binding.path.segments.size() == 1;
        if (cacheable && binding.prepared_root && binding.prepared_root->first == value)
            return binding.prepared_root->second;
        if (cacheable)
            binding.prepared_root.reset();
        if (!binding.semantic && value.kind() != core::ValueKind::Bytes)
            return core::encode_value(value, region.type);
        ResolvedLeaf leaf;
        auto scratch = impl_->written(binding, value, {}, leaf);
        if (!scratch)
            return scratch.error();
        if (!binding.semantic) {
            auto* address = static_cast<std::uint8_t*>(leaf.address);
            if (leaf.type == "BoolProperty")
                address += platform::safe_read_at<std::uint8_t>(leaf.property,
                                                                impl_->bindings.reflection_layout().bool_byte)
                               .value_or(0);
            std::vector<std::uint8_t> raw(region.type.size);
            if (!platform::safe_copy(address, raw.data(), raw.size()))
                return error(Code::ReadFailed, "prepared scalar unavailable");
            scratch->cleanup();
            return core::EncodedValue{std::move(raw), region.byte_mask};
        }
        auto result = impl_->root_text(binding, region, std::move(scratch).value());
        if (cacheable && result)
            binding.prepared_root.emplace(value, result.value());
        return result;
    } catch (const std::exception& exception) {
        return error(Code::TypeMismatch, exception.what());
    }
}

core::Result<core::EncodedValue> ObjectPropertyProvider::prepare_on(const core::Region& region,
                                                                    const core::Value& value,
                                                                    std::span<const std::uint8_t> base) {
    Impl::Timer timer{impl_->timings.preparations_us};
    const auto valid = validate(region);
    if (!valid.ok())
        return valid;
    try {
        const auto& binding = impl_->bindings_by_key.at(Impl::key(region));
        if (!binding.semantic)
            return error(Code::InvalidArgument, "only a whole value is prepared on another");
        ResolvedLeaf leaf;
        auto scratch = impl_->written(binding, value, base, leaf);
        if (!scratch)
            return scratch.error();
        return impl_->root_text(binding, region, std::move(scratch).value());
    } catch (const std::exception& exception) {
        return error(Code::TypeMismatch, exception.what());
    }
}

core::Result<core::Value> ObjectPropertyProvider::decode(const core::Region& region,
                                                         std::span<const std::uint8_t> bytes) {
    const auto valid = validate(region);
    if (!valid.ok())
        return valid;
    try {
        const auto& binding = impl_->bindings_by_key.at(Impl::key(region));
        if (!binding.semantic)
            return core::decode_value(bytes, region.type);
        auto text = unpack(bytes);
        if (!text)
            return text.error();
        if (binding.path.segments.size() == 1)
            return core::Value::bytes({text->begin(), text->end()});
        auto scratch = impl_->bridge.scratch_property(binding.root);
        impl_->bridge.import(binding.root, text.value(), scratch.data(), binding.selection->identity.object);
        auto leaf = impl_->projection(binding, scratch.data());
        if (!leaf)
            return leaf.error();
        auto type = impl_->field_type(leaf.value());
        if (binding.leaf_info.array_dim > 1 && !Impl::single_element(binding))
            type = error(Code::TypeMismatch, "complete static array projection");
        core::Result<core::Value> result = error(Code::ReadFailed, "projection unavailable");
        if (type) {
            auto* address = static_cast<std::uint8_t*>(leaf->address);
            if (leaf->type == "BoolProperty")
                address += platform::safe_read_at<std::uint8_t>(leaf->property,
                                                                impl_->bindings.reflection_layout().bool_byte)
                               .value_or(0);
            std::vector<std::uint8_t> raw(type->size);
            if (!platform::safe_copy(address, raw.data(), raw.size()))
                return error(Code::ReadFailed, "scratch scalar projection unavailable");
            result = core::decode_value(raw, type.value());
        } else {
            const auto exported = impl_->bridge.export_property(leaf->property, leaf->address,
                                                                binding.selection->identity.object,
                                                                Impl::single_element(binding));
            result = core::Value::bytes({exported.begin(), exported.end()});
        }
        scratch.cleanup();
        return result;
    } catch (const std::exception& exception) {
        return error(Code::ReadFailed, exception.what());
    }
}

core::Error ObjectPropertyProvider::write(const core::Region& region, std::span<const std::uint8_t> desired) {
    const auto valid = validate(region);
    if (!valid.ok())
        return valid;
    if (!region.whole_value && desired.size() != region.byte_mask.size())
        return error(Code::InvalidArgument, "write width mismatch");
    bool mutation{};
    const auto unknown = impl_->bridge.unknown_events();
    try {
        const auto& binding = impl_->bindings_by_key.at(Impl::key(region));
        if (!binding.semantic)
            return impl_->publish_scalar(region, desired, mutation);
        auto scratch = impl_->bridge.scratch_property(binding.root, binding.root_address);
        auto text = unpack(desired);
        if (!text)
            return text.error();
        const auto current = impl_->exported(binding, scratch.data());
        impl_->bridge.import(binding.root, text.value(), scratch.data(), binding.selection->identity.object,
                             false, current);
        auto canonical = pack(impl_->exported(binding, scratch.data()));
        if (!canonical || !std::equal(canonical->begin(), canonical->end(), desired.begin(), desired.end()))
            return error(Code::InvalidArgument, "root payload is not canonical engine text");
        auto source = validate(region);
        if (!source.ok())
            return source;
        if (!impl_->bridge.identical_property(binding.root, binding.root_address, scratch.data())) {
            mutation = true;
            impl_->bridge.copy_property(binding.root, binding.root_address, scratch.data());
            impl_->after_live_write(binding);
            auto reread = validate(region);
            if (!reread.ok()) {
                impl_->quarantined.insert(region.storage_key);
                return reread;
            }
            if (!impl_->bridge.identical_property(binding.root, binding.root_address, scratch.data())) {
                impl_->quarantined.insert(region.storage_key);
                return error(Code::WriteFailed, "property publication readback mismatch");
            }
        }
        scratch.cleanup();
        return {};
    } catch (const std::exception& exception) {
        if (mutation || impl_->bridge.unknown_events() != unknown)
            impl_->quarantined.insert(region.storage_key);
        return error(Code::WriteFailed, exception.what());
    }
}

}
