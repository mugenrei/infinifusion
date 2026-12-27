#include "unreal/object_property_provider.hpp"

#include "formats/json.hpp"
#include "host/values.hpp"
#include "platform/services.hpp"
#include "unreal/inherited_values.hpp"
#include "unreal/property_path.hpp"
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
        a.enum_numeric_allowed != b.enum_numeric_allowed || a.names().type != b.names().type ||
        a.names().entries.size() != b.names().entries.size())
        return false;
    for (std::size_t i = 0; i < a.names().entries.size(); ++i)
        if (a.names().entries[i].name != b.names().entries[i].name ||
            a.names().entries[i].value != b.names().entries[i].value)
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

const std::vector<std::uint8_t> no_entry(4, 0xFF);
bool absent(std::span<const std::uint8_t> bytes) {
    return std::ranges::equal(bytes, no_entry);
}
const Value removed = Value::json(R"({"remove":true})");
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

    struct Entry {
        core::PropertyPath map, rest;
        core::PathSegment key;
        void* property{};
        std::string map_name;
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
        std::optional<Entry> entry{};
        void* whole{};
        std::optional<std::pair<Value, core::EncodedValue>> prepared_root{};
    };

    ReflectionBindings& bindings;
    ObjectTargets& targets;
    ObjectOperations& serial_operation;
    ValueOperations& operations;
    EngineLibraries& libraries;
    ManagedValueBridge bridge;
    InheritedValues inherited;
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

    std::unordered_map<std::string, std::vector<std::uint8_t>> originals;

    Impl(ReflectionBindings& reflection, ObjectTargets& object_targets, ObjectOperations& serial,
         ValueOperations& values, EngineAllocator& allocator, EngineLibraries& engine_libraries,
         ManagedValueBridge::Log log)
        : bindings(reflection), targets(object_targets), serial_operation(serial), operations(values),
          libraries(engine_libraries), bridge(reflection, values, allocator, std::move(log)),
          inherited(reflection, bridge, serial) {}

    void put(const Binding& binding, ManagedValueBridge::Scratch value) {
        bridge.exchange_property(binding.root, binding.root_address, value);
        after_live_write(binding);
        if (binding.selection->identity.flags & object_flag::made_from)
            inherited.changed(binding.selection->identity, binding.root, std::move(value));
        else
            value.cleanup();
    }

    static std::string key(const core::Region& region) {
        return region.storage_key + ":" + region.canonical_path;
    }
    static std::string lookup_key(const core::ResourceLocator& locator, const core::PropertyPath& path) {
        std::string result;
        for (const std::string& part : {locator.provider.str(), locator.target.str(), locator.row.str(),
                                        locator.class_guard.str(), path.string()}) {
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
                } else if (info.type == "MapProperty") {
                    property =
                        platform::safe_read_at<void*>(property, bindings.reflection_layout().property_second)
                            .value_or(nullptr);
                    if (!property)
                        return error(Code::LifetimeUnverifiable, "map value schema unavailable");
                    capture(property);
                } else
                    return error(Code::LifetimeUnverifiable, "indexed property schema changed");
            }
        }
        return result;
    }

    core::Result<core::FieldType> field_type(const ResolvedLeaf& leaf) {
        try {
            return ValueReader(bindings, operations, bridge, libraries).scalar_type(leaf.property);
        } catch (const core::Error& failure) {
            return failure;
        }
    }

    core::Result<std::string> input_text(const Binding& binding, const Value& value) {
        return input_text(binding.leaf, binding.leaf_info, single_element(binding), value);
    }
    core::Result<std::string> input_text(void* property, const PropertyMetadata& info, bool single,
                                         const Value& value) {
        if (value.kind() == core::ValueKind::Bytes) {
            const auto& bytes = value.as_bytes();
            if (std::find(bytes.begin(), bytes.end(), 0) != bytes.end())
                return error(Code::InvalidArgument, "property text contains NUL");
            return std::string(bytes.begin(), bytes.end());
        }
        auto scalar = field_type(ResolvedLeaf{property, nullptr, info.type, {}, {}, false});
        if (info.array_dim > 1 && !single)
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
                if (decoded->kind() == core::ValueKind::EnumSymbol)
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
            if (info.type == "TextProperty")
                converted.value = PropertyInvariantText{value.as_string()};
            else
                converted.value = PropertyString{value.as_string()};
        } else
            return error(Code::TypeMismatch, "this value does not fit " + info.type);
        auto text = to_property_text(converted);
        if (!text)
            return text.error();
        return text;
    }

    MapEntries entries(const ObjectTargets::Selection& selection, bool add = false) {
        return [this, owner = selection.identity.object, add](void* property, void* map,
                                                              core::PathSegment& key) {
            return bridge.entry(property, map, key, owner, add);
        };
    }
    core::Result<ResolvedLeaf> inside(void* property, void* memory, const core::PropertyPath& path,
                                      const MapEntries& lookup) {
        if (path.segments.empty())
            return ResolvedLeaf{property, memory, bindings.property(property).type, {}, {}, true};
        auto* const structure =
            bindings.property(property).type == "StructProperty"
                ? platform::safe_read_at<void*>(property, bindings.reflection_layout().property_inner)
                      .value_or(nullptr)
                : nullptr;
        if (!structure)
            return error(Code::PathNotFound,
                         bindings.property(property).name + " is no struct, so nothing in it has a name");
        std::string why;
        auto leaf =
            resolve_leaf(bindings, structure, memory, path.string(), why, false, true, nullptr, lookup);
        if (!leaf)
            return error(Code::PathNotFound, why);
        return *leaf;
    }

    core::Result<ResolvedLeaf> projection(const Binding& binding, void* memory, bool add = false) {
        if (binding.entry)
            return inside(binding.whole, memory, binding.entry->rest, entries(*binding.selection, add));
        std::string why;
        auto leaf = resolve_leaf(bindings, binding.selection->identity.klass, memory, binding.path.string(),
                                 why, true, true, binding.root);
        if (!leaf)
            return error(Code::PathNotFound, why);
        return *leaf;
    }

    struct Place {
        void* map{};
        void* value{};
    };
    Place place(const ObjectTargets::Selection& selection, const Entry& entry, core::PathSegment& key) {
        std::string why;
        const auto map = resolve_leaf(bindings, selection.identity.klass, selection.identity.object,
                                      entry.map.string(), why, false, true);
        if (!map || map->property != entry.property)
            throw std::runtime_error("the map is no longer where it was: " + why);
        return {map->address, bridge.entry(map->property, map->address, key, selection.identity.object)};
    }

    void* live(const Binding& binding) {
        if (!binding.entry)
            return binding.root_address;
        auto key = binding.entry->key;
        return place(*binding.selection, *binding.entry, key).value;
    }
    static std::string entry_storage(const std::string& root, const std::string& name) {
        return root + ":" + name;
    }

    core::Error copied_entry(const Binding& binding, const json::Value& orders, ResolvedLeaf& leaf,
                             const std::function<const void*(core::PathSegment&)>& source) {
        auto* const owner = binding.selection->identity.object;
        if (const auto* from = orders.find("from")) {
            auto named = core::PropertyPath::parse("K" + *from->string());
            if (!named)
                return named.error();
            auto key = named->segments[1];
            const auto* original = source(key);
            if (!original)
                return error(Code::NotFound,
                             "from: the map has no entry " + core::PropertyPath{{key}}.string());
            bridge.copy_property(leaf.property, leaf.address, original);
        }
        if (const auto* set = orders.find("set"))
            for (const auto& [name, given] : *set->object()) {
                const auto path = core::PropertyPath::parse(name);
                if (!path)
                    return path.error();
                const auto part =
                    inside(leaf.property, leaf.address, path.value(), entries(*binding.selection, true));
                if (!part)
                    return error(part.error().code, name + ": " + part.error().message);
                const bool single = path->segments.back().kind == core::PathSegment::Kind::Index;
                const auto text = input_text(part->property, bindings.property(part->property), single,
                                             host::values::value(given));
                if (!text)
                    return error(text.error().code, name + ": " + text.error().message);
                bridge.import(part->property, text.value(), part->address, owner, single);
            }
        return {};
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
                const auto admission =
                    certify_owned_object_serial(targets.discovery(), serial_operation, object);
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
            auto entry = first_entry(*selected, path);
            if (!entry)
                return entry.error();
            auto leaf = entry.value() ? entry_leaf(*selected, *entry.value(), why) : [&] {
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
            auto* const whole =
                entry.value() ? platform::safe_read_at<void*>(entry.value()->property,
                                                              bindings.reflection_layout().property_second)
                                    .value_or(nullptr)
                              : root;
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
            if (entry.value()) {
                region.inside = region.storage_key;
                region.storage_key =
                    entry_storage(region.inside, entry.value()->map_name +
                                                     core::PropertyPath{{entry.value()->key}}.string());
            }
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
                semantic,
                std::move(entry).value(),
                whole};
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

    core::Result<std::optional<Entry>> first_entry(const ObjectTargets::Selection& selected,
                                                   const core::PropertyPath& path) {
        void* structure = selected.identity.klass;
        void* property{};
        for (std::size_t i = 0; i < path.segments.size(); ++i) {
            const auto& segment = path.segments[i];
            const auto& layout = bindings.reflection_layout();
            if (segment.kind == core::PathSegment::Kind::Field) {
                if (property)
                    structure =
                        bindings.property(property).type == "StructProperty"
                            ? platform::safe_read_at<void*>(property, layout.property_inner).value_or(nullptr)
                            : nullptr;
                property = structure ? bridge.field(structure, segment.field) : nullptr;
                if (!property)
                    return std::optional<Entry>{};
                continue;
            }
            const auto info = bindings.property(property);
            if (info.type != "MapProperty") {
                if (info.type == "ArrayProperty")
                    property =
                        platform::safe_read_at<void*>(property, layout.property_inner).value_or(nullptr);
                if (!property)
                    return std::optional<Entry>{};
                continue;
            }
            Entry entry;
            entry.map.segments.assign(path.segments.begin(), path.segments.begin() + i);
            entry.rest.segments.assign(path.segments.begin() + i + 1, path.segments.end());
            entry.key = segment;
            entry.property = property;
            return std::optional(std::move(entry));
        }
        return std::optional<Entry>{};
    }

    std::optional<ResolvedLeaf> entry_leaf(const ObjectTargets::Selection& selected, Entry& entry,
                                           std::string& why) {
        const auto map = resolve_leaf(bindings, selected.identity.klass, selected.identity.object,
                                      entry.map.string(), why, false, true);
        if (!map)
            return std::nullopt;
        entry.map_name = map->canonical_path;
        auto* const live = place(selected, entry, entry.key).value;
        const auto name = entry.map_name + core::PropertyPath{{entry.key}}.string();
        auto* const property =
            platform::safe_read_at<void*>(entry.property, bindings.reflection_layout().property_second)
                .value_or(nullptr);
        if (!property || (!live && !entry.rest.segments.empty())) {
            why = "there is no " + name + "; give the whole entry, or from which other one it starts";
            return std::nullopt;
        }

        auto copy = bridge.scratch_property(property, live);
        auto leaf = inside(property, copy.data(), entry.rest, entries(selected, true));
        copy.cleanup();
        if (!leaf) {
            why = leaf.error().message;
            return std::nullopt;
        }
        leaf->canonical_path = name + (leaf->canonical_path.empty() ? "" : "." + leaf->canonical_path);
        leaf->address = nullptr;
        return leaf.value();
    }

    core::Result<ManagedValueBridge::Scratch> written_entry(const Binding& binding, const core::Value& value,
                                                            std::span<const std::uint8_t> base,
                                                            ResolvedLeaf& leaf) {
        auto* const owner = binding.selection->identity.object;
        const auto& entry = *binding.entry;
        const bool all = entry.rest.segments.empty();
        json::Result orders;
        if (value.kind() == core::ValueKind::Json) {
            orders = json::parse(value.as_json());
            if (!orders.value || !orders.value->object())
                return error(Code::TypeMismatch, "this value does not fit " + binding.leaf_type);
        }
        const bool remove = orders.value && orders.value->find("remove");
        ManagedValueBridge::Scratch scratch;
        if (remove && all)
            return scratch;
        if (base.empty()) {
            if (auto* now = live(binding))
                scratch = bridge.scratch_property(binding.whole, now);
        } else if (!absent(base)) {
            const auto text = unpack(base);
            if (!text)
                return text.error();
            scratch = bridge.scratch_property(binding.whole);
            bridge.import(binding.whole, text.value(), scratch.data(), owner);
        }
        if (!scratch.data()) {
            if (!all)
                return error(Code::PathNotFound,
                             "there is no " + entry.map_name + core::PropertyPath{{entry.key}}.string());
            scratch = bridge.scratch_property(binding.whole);
        }

        auto map_inside = [&]() -> core::Result<ResolvedLeaf> {
            auto way = entry.rest;
            way.segments.pop_back();
            auto found = inside(binding.whole, scratch.data(), way, entries(*binding.selection));
            if (found && found->type != "MapProperty")
                return error(Code::InvalidArgument, "only an entry of a map can be copied or removed");
            return found;
        };
        if (remove) {
            const auto map = map_inside();
            if (!map)
                return map.error();
            bridge.remove_entry(map->property, map->address, entry.rest.segments.back(), owner);
            return scratch;
        }
        auto found = projection(binding, scratch.data(), true);
        if (!found)
            return found.error();
        leaf = std::move(found).value();
        if (!orders.value) {
            auto text = input_text(binding, value);
            if (!text)
                return text.error();
            bridge.import(leaf.property, text.value(), leaf.address, owner, single_element(binding));
            return scratch;
        }
        ManagedValueBridge::Scratch original;
        const auto made =
            copied_entry(binding, *orders.value, leaf, [&](core::PathSegment& key) -> const void* {
                if (!all) {
                    const auto map = map_inside();
                    return map ? bridge.entry(map->property, map->address, key, owner) : nullptr;
                }
                const auto* now = place(*binding.selection, entry, key).value;
                const auto kept = originals.find(entry_storage(
                    binding.region.inside, entry.map_name + core::PropertyPath{{key}}.string()));
                if (kept == originals.end())
                    return now;
                if (absent(kept->second))
                    return nullptr;
                original = bridge.scratch_property(binding.whole);
                bridge.import(binding.whole, unpack(kept->second).value(), original.data(), owner);
                return original.data();
            });
        if (all && made.code == Code::NotFound && orders.value->find("optional"))
            return ManagedValueBridge::Scratch{};
        if (!made.ok())
            return made;
        return scratch;
    }

    core::Error write_entry(const Binding& binding, const core::Region& region,
                            std::span<const std::uint8_t> desired, bool& mutation) {
        auto* const owner = binding.selection->identity.object;
        auto key = binding.entry->key;
        const auto at = place(*binding.selection, *binding.entry, key);
        const auto before =
            at.value ? pack(exported(binding, at.value)) : core::Result<std::vector<std::uint8_t>>(no_entry);
        if (!before)
            return before.error();
        ManagedValueBridge::Scratch scratch;
        if (!absent(desired)) {
            const auto text = unpack(desired);
            if (!text)
                return text.error();
            scratch = bridge.scratch_property(binding.whole, at.value);
            bridge.import(binding.whole, text.value(), scratch.data(), owner, false,
                          exported(binding, scratch.data()));
            const auto canonical = pack(exported(binding, scratch.data()));
            if (!canonical || !std::ranges::equal(canonical.value(), desired))
                return error(Code::InvalidArgument, "entry payload is not canonical engine text");
            if (at.value && bridge.identical_property(binding.whole, at.value, scratch.data()))
                return {};
        } else if (!at.value)
            return {};
        const auto kept = originals.try_emplace(region.storage_key, before.value()).first;

        const bool source = binding.selection->identity.flags & object_flag::made_from;
        ManagedValueBridge::Scratch root;
        auto* map = at.map;
        if (source) {
            root = bridge.scratch_property(binding.root, binding.root_address);
            std::string why;
            const auto copied = resolve_leaf(bindings, binding.selection->identity.klass, root.data(),
                                             binding.entry->map.string(), why, true, true, binding.root);
            if (!copied)
                return error(Code::PathNotFound, why);
            map = copied->address;
        }
        mutation = true;
        if (scratch.data())
            bridge.put_entry(binding.entry->property, map, key, scratch, owner);
        else
            bridge.remove_entry(binding.entry->property, map, key, owner);
        if (source)
            put(binding, std::move(root));
        else
            after_live_write(binding);
        const auto reread = validate(region);
        const auto* now = reread.ok() ? live(binding) : nullptr;
        if (reread.ok() &&
            (scratch.data() ? now && bridge.identical_property(binding.whole, now, scratch.data()) : !now)) {
            if (std::ranges::equal(kept->second, desired))
                originals.erase(kept);
            return {};
        }
        quarantined.insert(region.storage_key);
        return reread.ok() ? error(Code::WriteFailed, "map entry publication readback mismatch") : reread;
    }

    core::Result<ManagedValueBridge::Scratch> written(const Binding& binding, const core::Value& value,
                                                      std::span<const std::uint8_t> base,
                                                      ResolvedLeaf& leaf) {
        if (binding.entry)
            return written_entry(binding, value, base, leaf);
        auto text = input_text(binding, value);
        if (!text)
            return text.error();
        auto scratch = bridge.scratch_property(binding.root, binding.root_address);
        if (!base.empty()) {
            const auto root = unpack(base);
            if (!root)
                return root.error();
            bridge.import(binding.root, root.value(), scratch.data(), binding.selection->identity.object,
                          false, exported(binding, scratch.data()));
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
        return one_text_form(bridge.export_property(binding.whole, data, binding.selection->identity.object));
    }

    core::Result<core::EncodedValue> root_text(const Binding& binding, const core::Region& region,
                                               ManagedValueBridge::Scratch scratch) {
        if (!scratch.data())
            return core::EncodedValue{no_entry, region.byte_mask};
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
                put(binding, std::move(scratch));
                valid = validate(region);
                if (!valid.ok()) {
                    quarantined.insert(region.storage_key);
                    return valid;
                }
            }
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
        originals.erase(storage_key);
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
                                               ObjectOperations& serial, ValueOperations& operations,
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
void ObjectPropertyProvider::arrive(void* object, const ObjectRecord& record) {
    if (impl_->inherited.arrive(object, record))
        impl_->next_pass();
}
void ObjectPropertyProvider::pass_on() {
    if (impl_->inherited.pass_on())
        impl_->next_pass();
}
void ObjectPropertyProvider::forget_gone() {
    impl_->inherited.forget_gone();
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
ObjectPropertyProvider::read_value(const core::ResourceLocator& locator, const core::PropertyPath& path,
                                   std::string_view) {
    if (!impl_->bindings.on_game_thread())
        return error(Code::NotReady, "an object is read on the game thread only");
    try {
        const auto selected = impl_->targets.select_now(locator);
        if (!selected)
            return selected.error();
        const auto& identity = selected->identity;
        std::string why;
        const auto leaf = resolve_leaf(impl_->bindings, identity.klass, identity.object, path.string(), why,
                                       false, true, nullptr, impl_->entries(selected.value()));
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
            const auto* now = impl_->live(binding);
            return now ? pack(impl_->exported(binding, now))
                       : core::Result<std::vector<std::uint8_t>>(no_entry);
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
    } catch (const NotLoaded& waits) {
        return error(Code::NotReady, waits.what());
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
    } catch (const NotLoaded& waits) {
        return error(Code::NotReady, waits.what());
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
        if (binding.entry && absent(bytes))
            return removed;
        auto text = unpack(bytes);
        if (!text)
            return text.error();
        if (binding.entry ? binding.entry->rest.segments.empty() : binding.path.segments.size() == 1)
            return core::Value::bytes({text->begin(), text->end()});
        auto scratch = impl_->bridge.scratch_property(binding.whole);
        impl_->bridge.import(binding.whole, text.value(), scratch.data(), binding.selection->identity.object);
        auto leaf = impl_->projection(binding, scratch.data());
        if (!leaf)
            return binding.entry && leaf.error().code == Code::PathNotFound
                       ? core::Result<core::Value>(removed)
                       : leaf.error();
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
    } catch (const NotLoaded& waits) {
        return error(Code::NotReady, waits.what());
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
        if (binding.entry)
            return impl_->write_entry(binding, region, desired, mutation);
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
            impl_->put(binding, std::move(scratch));
            auto reread = validate(region);
            if (!reread.ok()) {
                impl_->quarantined.insert(region.storage_key);
                return reread;
            }
        }
        return {};
    } catch (const NotLoaded& waits) {
        return error(Code::NotReady, waits.what());
    } catch (const std::exception& exception) {
        if (mutation || impl_->bridge.unknown_events() != unknown)
            impl_->quarantined.insert(region.storage_key);
        return error(Code::WriteFailed, exception.what());
    }
}

}
