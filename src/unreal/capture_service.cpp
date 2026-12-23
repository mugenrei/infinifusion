#include "unreal/capture_service.hpp"
#include "unreal/property_text.hpp"
#include "core/field_name.hpp"

#include "unreal/property_chain.hpp"
#include "unreal/property_path.hpp"
#include "unreal/sparse_containers.hpp"
#include "unreal/value_reader.hpp"
#include "formats/json.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <cmath>
#include <cstring>
#include <iomanip>
#include <limits>
#include <map>
#include <new>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>

namespace infinifusion::unreal {
namespace {
using core::ErrorCode;
using core::make_error;
using json::quote;

[[noreturn]] void fail(std::string message) {
    throw make_error(ErrorCode::ReadFailed, std::move(message));
}
std::string hex_number(std::uint64_t n) {
    std::ostringstream s;
    s << "0x" << std::hex << std::uppercase << n;
    return s.str();
}
std::string joined(const std::vector<std::string>& items) {
    std::string out;
    for (const auto& item : items)
        out += (out.empty() ? "" : ",") + item;
    return out;
}

class Descriptors {
public:
    Descriptors(ReflectionBindings& b, std::uint32_t max_depth) : b_(b), max_depth_(max_depth) {}

    const PropertyMetadata& metadata(void* field) {
        if (const auto it = metadata_.find(field); it != metadata_.end())
            return it->second;
        auto m = b_.property(field);
        if (m.name.empty() || m.type.empty() || m.array_dim <= 0 || m.element_size <= 0 || m.offset < 0)
            fail("reflected property metadata invalid");
        return metadata_.emplace(field, std::move(m)).first->second;
    }

    std::string property(void* field, std::uint32_t depth = 0) {
        const auto key = std::pair{field, depth};
        if (const auto it = known_.find(key); it != known_.end())
            return it->second;
        const auto& m = metadata(field);
        std::ostringstream out;
        out << "{\"name\":" << quote(m.name) << ",\"type\":" << quote(m.type) << ",\"offset\":" << m.offset
            << ",\"offset_hex\":" << quote(hex_number(m.offset)) << ",\"element_size\":" << m.element_size
            << ",\"array_dim\":" << m.array_dim << ",\"property_flags\":" << quote(hex_number(m.flags))
            << ",\"scalar_leaf\":" << (scalar_type(m.type) ? "true" : "false");
        const auto friendly = core::authored_field_name(m.name);
        if (friendly != m.name)
            out << ",\"friendly_name\":" << quote(friendly);
        if (const auto held = depth <= max_depth_ ? detail(field, m.type, depth + 1) : ""; !held.empty())
            out << ",\"type_detail\":{" << held << '}';
        return known_.emplace(key, out.str() + '}').first->second;
    }

private:
    std::string detail(void* field, std::string_view type, std::uint32_t depth) {
        const auto& layout = b_.reflection_layout();
        auto* first = b_.read<void*>(field, layout.property_inner).value_or(nullptr);
        auto* second = b_.read<void*>(field, layout.property_second).value_or(nullptr);
        if (type == "StructProperty" && first)
            return "\"struct_name\":" + quote(object_name(b_, first)) +
                   ",\"struct_path\":" + quote(object_path(b_, first));
        if (type == "ArrayProperty" && first)
            return "\"inner\":" + property(first, depth);
        if (type == "SetProperty" && first)
            return "\"element\":" + property(first, depth);
        if (type == "MapProperty" && first && second)
            return "\"key\":" + property(first, depth) + ",\"value\":" + property(second, depth);
        if (type == "EnumProperty")
            return "\"enum_name\":" + quote(object_name(b_, second)) +
                   (first ? ",\"underlying\":" + property(first, depth) : "");
        if (type == "ByteProperty" && first)
            return "\"enum_name\":" + quote(object_name(b_, first));
        if ((type == "ClassProperty" || type == "SoftClassProperty") && second)
            return "\"meta_class\":" + quote(object_path(b_, second));
        if ((type == "ObjectProperty" || type == "ObjectPtrProperty" || type == "SoftObjectProperty" ||
             type == "WeakObjectProperty") &&
            first)
            return "\"object_class\":" + quote(object_path(b_, first));
        return {};
    }
    static bool scalar_type(std::string_view t) {
        return t == "BoolProperty" || t == "ByteProperty" || t == "EnumProperty" || t == "Int8Property" ||
               t == "Int16Property" || t == "IntProperty" || t == "Int64Property" || t == "UInt8Property" ||
               t == "UInt16Property" || t == "UInt32Property" || t == "UInt64Property" ||
               t == "FloatProperty" || t == "DoubleProperty";
    }

    ReflectionBindings& b_;
    std::uint32_t max_depth_;
    std::unordered_map<void*, PropertyMetadata> metadata_;
    std::map<std::pair<void*, std::uint32_t>, std::string> known_;
};

class Page {
public:
    Page(ReflectionBindings& bindings, ValueOperations& operations, ManagedValueBridge& managed,
         EngineLibraries& libraries, const host::CaptureQuery& query, const ObjectDiscovery::Resolved& object,
         std::chrono::steady_clock::time_point deadline)
        : b_(bindings), q_(query), object_(object), deadline_(deadline), types_(bindings, query.max_depth),
          values_(bindings, operations, managed, libraries,
                  {query.max_array_elements, query.max_depth, [this] { check_time(); },
                   [this](auto... value) {
                       return unread(value...);
                   }}) {}

    std::string text() {

        if (base_class(b_, object_.klass, "/Script/Engine.DataTable") &&
            b_.read<void*>(object_.object, b_.reflection_layout().table_row_struct).value_or(nullptr))
            return rows();
        return is_script_message_asset(b_, object_.object) ? messages() : properties();
    }

private:
    void check_time() const {
        if (std::chrono::steady_clock::now() >= deadline_)
            throw make_error(ErrorCode::LimitExceeded, "the page's time was over before its first item");
    }

    template <class Add>
    std::uint32_t fill(std::uint32_t total, std::vector<std::string>& items, const Add& add) {
        auto next = std::min(q_.start_index, total);
        try {
            for (; next < total && items.size() < q_.item_limit; ++next) {
                check_time();
                if (auto item = add(next); !item.empty())
                    items.push_back(std::move(item));
            }
        } catch (const core::Error& error) {
            if (error.code != ErrorCode::LimitExceeded || items.empty())
                throw;
        }
        return next;
    }
    std::string head(std::string_view kind, std::uint32_t next, std::uint32_t total) const {
        std::ostringstream out;
        out << "{\"schema_version\":2,\"kind\":" << quote(kind)
            << ",\"path\":" << quote(object_path(b_, object_.object))
            << ",\"class\":" << quote(object_path(b_, object_.klass)) << ",\"object_index\":" << object_.index
            << ",\"object_serial\":" << object_.serial << ",\"start_index\":" << q_.start_index
            << ",\"next_index\":" << next << ",\"done\":" << (next >= total ? "true" : "false")
            << ",\"consistency\":\"live_pages\"";
        return out.str();
    }

    std::vector<void*> fields(void* type) {
        std::vector<void*> out;
        if (!visit_property_names(type, b_.reflection_layout().fields, [&](void* field, const Name&) {
                out.push_back(field);
                return true;
            }))
            fail("reflected property chain unreadable or cyclic");
        return out;
    }
    std::string described(const std::vector<void*>& fields) {
        std::vector<std::string> out;
        for (auto* field : fields)
            out.push_back(types_.property(field));
        return ",\"properties\":[" + joined(out) + ']';
    }

    std::string unread(std::string_view type, const void* at, std::size_t size, std::string_view why) const {
        const auto known =
            "{\"$type\":" + quote(type) + ",\"$reason\":" + quote(why) + ",\"$size\":" + std::to_string(size);
        if (!q_.raw_fallback)
            return known + '}';
        std::vector<std::uint8_t> bytes(size);
        if (size && !platform::safe_copy(at, bytes.data(), size))
            return known + ",\"$raw_error\":\"unreadable\"}";
        std::string hex;
        for (const auto byte : bytes) {
            constexpr char digits[] = "0123456789ABCDEF";
            hex += digits[byte >> 4];
            hex += digits[byte & 15];
        }
        return known + ",\"$raw_hex\":\"" + hex + "\"}";
    }

    std::string properties() {
        const auto all = fields(object_.klass);
        std::vector<void*> shown;
        std::vector<std::string> values;
        const auto total = static_cast<std::uint32_t>(all.size());
        const auto next = fill(total, values, [&](std::uint32_t i) {
            const auto& m = types_.metadata(all[i]);
            auto value = quote(m.name) + ':' +
                         values_.property(all[i], static_cast<const std::byte*>(object_.object) + m.offset);
            shown.push_back(all[i]);
            return value;
        });
        return head("object", next, total) + described(shown) + ",\"values\":{" + joined(values) + "}}";
    }

    std::string rows() {
        const auto& layout = b_.reflection_layout();
        auto* type = b_.read<void*>(object_.object, layout.table_row_struct).value_or(nullptr);
        const auto map = b_.read<SparseContainerHeader>(object_.object, layout.table_row_map);
        const auto size = b_.read<std::int32_t>(type, layout.structure_size);
        const auto alignment = b_.read<std::int32_t>(type, layout.structure_alignment);
        if (!map || !sparse_header_valid(*map) || !size || !alignment)
            fail("the table's rows are unreadable");
        std::vector<std::string> found;
        const auto slots = static_cast<std::uint32_t>(map->num_slots);
        const auto next = fill(slots, found, [&](std::uint32_t i) -> std::string {
            if (!slot_allocated(*map, static_cast<std::int32_t>(i)))
                return {};
            const auto* pair = static_cast<const std::byte*>(map->data) + i * layout.table_pair_stride;
            const auto name = b_.read<Name>(pair, layout.table_pair_name);
            auto* data = b_.read<void*>(pair, layout.table_pair_value).value_or(nullptr);
            if (!name || !data)
                fail("a row of the table is unreadable");
            return "{\"name\":" + quote(b_.name(*name)) + ",\"values\":" + values_.structure(type, data) +
                   '}';
        });
        std::ostringstream out;
        out << head("data_table", next, slots) << ",\"row_count\":" << map->num_slots - map->num_free_indices
            << ",\"row_struct\":{\"name\":" << quote(object_name(b_, type))
            << ",\"path\":" << quote(object_path(b_, type)) << ",\"size\":" << *size
            << ",\"alignment\":" << *alignment << '}' << described(fields(type)) << ",\"rows\":["
            << joined(found) << "]}";
        return out.str();
    }

    std::string messages() {
        const auto inner = b_.reflection_layout().property_inner;
        const auto member = [&](void* type, std::string_view name, std::string_view kind) {
            std::string error;
            auto* field = match_property(b_, type, name, error);
            if (!field || types_.metadata(field).type != kind)
                throw make_error(ErrorCode::TypeMismatch,
                                 "a ScriptMessage asset has no " + std::string(name) + " of its known type");
            return field;
        };
        auto* list = member(object_.klass, "Messages", "ArrayProperty");
        auto* entry = b_.read<void*>(list, inner).value_or(nullptr);
        auto* type = b_.read<void*>(entry, inner).value_or(nullptr);
        auto* label = member(type, "MessageLabel", "NameProperty");
        auto* pages = member(type, "MessageTextPages", "ArrayProperty");
        const auto array = b_.read<StringHeader>(object_.object, types_.metadata(list).offset);
        if (!array || array->num < 0 || array->max < array->num || (array->num && !array->data))
            fail("the asset's Messages are unreadable");
        std::vector<std::string> found;
        const auto total = static_cast<std::uint32_t>(array->num);
        const auto next = fill(total, found, [&](std::uint32_t i) {
            const auto* at = reinterpret_cast<const std::byte*>(array->data) +
                             std::size_t{i} * types_.metadata(entry).element_size;
            const auto name = b_.read<Name>(at, types_.metadata(label).offset);
            if (!name)
                fail("a message's label is unreadable");
            return "{\"label\":" + quote(b_.name(*name)) +
                   ",\"pages\":" + values_.element(pages, at + types_.metadata(pages).offset) + '}';
        });
        return head("script_message", next, total) + ",\"message_count\":" + std::to_string(total) +
               described(fields(object_.klass)) + ",\"messages\":[" + joined(found) + "]}";
    }

    ReflectionBindings& b_;
    const host::CaptureQuery& q_;
    const ObjectDiscovery::Resolved& object_;
    std::chrono::steady_clock::time_point deadline_;
    Descriptors types_;
    ValueReader values_;
};

}

CaptureService::CaptureService(ReflectionBindings& bindings, ObjectDiscovery& discovery,
                               ValueOperations& operations, EngineAllocator& allocator,
                               EngineLibraries& libraries)
    : bindings_(bindings), discovery_(discovery), operations_(operations), libraries_(libraries),
      managed_(bindings, operations, allocator) {}

core::Result<std::string> CaptureService::capture(const host::CaptureQuery& query,
                                                  std::chrono::steady_clock::time_point deadline) {
    if (!bindings_.on_game_thread())
        return make_error(ErrorCode::NotReady, "capture must run on the certified game thread");
    try {
        const auto registry = bindings_.registry();
        if (!registry)
            return make_error(ErrorCode::NotReady, "capture object registry unavailable");
        const auto index = query.expected_index < static_cast<std::uint64_t>(registry->header.num_elements)
                               ? static_cast<std::int32_t>(query.expected_index)
                               : -1;
        const auto slot = bindings_.slot(*registry, index);
        if (slot && slot->object)
            if (const auto object = discovery_.certify(slot->object, *registry, false);
                object && static_cast<std::uint64_t>(object->serial) == query.expected_serial &&
                has_path(bindings_, object->object, query.object))
                return Page(bindings_, operations_, managed_, libraries_, query, object.value(), deadline)
                    .text();
        return make_error(ErrorCode::TargetExpired,
                          query.object + " is no longer the object with this index and serial");
    } catch (const core::Error& e) {
        return e;
    } catch (const std::exception& e) {
        return make_error(ErrorCode::ReadFailed, std::string("capture failed: ") + e.what());
    }
}

core::Result<std::string> CaptureService::reflect(const host::ReflectionQuery& query,
                                                  std::chrono::steady_clock::time_point deadline) {
    if (!bindings_.on_game_thread())
        return make_error(ErrorCode::NotReady, "reflection dump must run on the certified game thread");
    if (!query.scan_limit || !query.result_limit)
        return make_error(ErrorCode::InvalidArgument, "reflection dump scan and result limits must be positive");
    const auto registry = bindings_.registry();
    if (!registry || registry->header.num_elements < 0)
        return make_error(ErrorCode::NotReady, "reflection dump object registry unavailable");
    const auto count = static_cast<std::uint32_t>(registry->header.num_elements);
    if (query.start_index > count)
        return make_error(ErrorCode::OutOfRange, "reflection dump cursor beyond the current registry");
    try {
        Descriptors types(bindings_, 8);
        const auto& layout = bindings_.reflection_layout();
        const auto image = bindings_.main_image();
        enum class Kind { Other, Class, Struct, Enum, Function };
        std::unordered_map<void*, Kind> kinds;
        auto kind_of = [&](void* klass) {
            if (const auto known = kinds.find(klass); known != kinds.end())
                return known->second;
            auto kind = base_class(bindings_, klass, "/Script/CoreUObject.Class")          ? Kind::Class
                        : base_class(bindings_, klass, "/Script/CoreUObject.ScriptStruct") ? Kind::Struct
                        : base_class(bindings_, klass, "/Script/CoreUObject.Enum")         ? Kind::Enum
                        : base_class(bindings_, klass, "/Script/CoreUObject.Function")     ? Kind::Function
                                                                                           : Kind::Other;
            kinds.emplace(klass, kind);
            return kind;
        };

        auto own_properties = [&](void* structure) {
            std::string out = "[";
            std::unordered_set<void*> seen;
            auto* field =
                bindings_.read<void*>(structure, static_cast<std::ptrdiff_t>(layout.fields.first_property))
                    .value_or(nullptr);
            bool first = true;
            while (field && seen.insert(field).second) {
                if (!first)
                    out += ',';
                first = false;
                out += types.property(field);
                field = bindings_.read<void*>(field, static_cast<std::ptrdiff_t>(layout.fields.next_property))
                            .value_or(nullptr);
            }
            return out + ']';
        };
        auto functions = [&](void* klass) {
            std::string out = "[";
            std::unordered_set<void*> seen;
            auto* child = bindings_.read<void*>(klass, layout.structure_children).value_or(nullptr);
            bool first = true;
            while (child && seen.insert(child).second) {
                auto* child_class = bindings_.read<void*>(child, layout.object_class).value_or(nullptr);
                if (child_class && kind_of(child_class) == Kind::Function) {
                    const auto flags = bindings_.read<std::uint32_t>(child, layout.function_flags);
                    const auto bytes = bindings_.read<std::uint16_t>(child, layout.function_parameter_bytes);
                    const auto ret = bindings_.read<std::uint16_t>(child, layout.function_return_offset);
                    const auto native = bindings_.read<std::uintptr_t>(child, layout.function_native);
                    if (!flags || !bytes || !ret || !native)
                        throw make_error(ErrorCode::ReadFailed, "reflected function header unreadable");
                    if (!first)
                        out += ',';
                    first = false;
                    out += "{\"name\":" + quote(object_name(bindings_, child)) +
                           ",\"flags\":" + quote(hex_number(*flags)) +
                           ",\"parameter_bytes\":" + std::to_string(*bytes) +
                           ",\"return_offset\":" + std::to_string(*ret);

                    if (image.base && *native >= image.base && *native - image.base < image.size)
                        out += ",\"native\":" + quote(hex_number(*native - image.base));
                    else
                        out += ",\"native\":null,\"native_address\":" + quote(hex_number(*native));
                    out += ",\"parameters\":" + own_properties(child) + '}';
                }
                child = bindings_.read<void*>(child, layout.ufield_next).value_or(nullptr);
            }
            return out + ']';
        };
        auto enum_values = [&](void* enum_object) {
            std::string out = "[";
            const auto names = bindings_.read<StringHeader>(enum_object, layout.enum_names);
            if (!names || names->num < 0 || names->num > names->max || (names->num && !names->data))
                throw make_error(ErrorCode::ReadFailed, "reflected enum names unreadable");
            for (std::int32_t i = 0; i < names->num; ++i) {
                const auto pair = bindings_.read<EnumNameValuePair>(
                    names->data,
                    static_cast<std::ptrdiff_t>(i) * static_cast<std::ptrdiff_t>(sizeof(EnumNameValuePair)));
                if (!pair)
                    throw make_error(ErrorCode::ReadFailed, "reflected enum entry unreadable");
                if (i)
                    out += ',';
                out += "{\"name\":" + quote(bindings_.name(pair->name)) + ",\"value\":" + std::to_string(pair->value) + '}';
            }
            return out + ']';
        };

        std::string items;
        std::uint32_t matched{}, cursor = query.start_index;
        const auto stop = static_cast<std::uint32_t>(
            std::min<std::uint64_t>(count, static_cast<std::uint64_t>(query.start_index) + query.scan_limit));
        while (cursor < stop && matched < query.result_limit &&
               (cursor == query.start_index || std::chrono::steady_clock::now() < deadline)) {
            const auto index = cursor++;
            const auto slot = bindings_.slot(*registry, static_cast<std::int32_t>(index));
            if (!slot || !slot->object)
                continue;
            const auto id = discovery_.certify(slot->object, *registry, false);
            if (!id || !id->klass)
                continue;
            const auto kind = kind_of(id->klass);
            if (kind != Kind::Class && kind != Kind::Struct && kind != Kind::Enum)
                continue;
            std::string item = "{\"path\":" + quote(object_path(bindings_, id->object)) + ",\"kind\":" +
                               (kind == Kind::Class ? "\"class\"" : kind == Kind::Struct ? "\"struct\"" : "\"enum\"");
            if (kind == Kind::Enum)
                item += ",\"values\":" + enum_values(id->object);
            else {
                auto* super =
                    bindings_.read<void*>(id->object, static_cast<std::ptrdiff_t>(layout.fields.super))
                        .value_or(nullptr);
                const auto size = bindings_.read<std::int32_t>(id->object, layout.structure_size);
                if (!size)
                    throw make_error(ErrorCode::ReadFailed, "reflected structure size unreadable");
                item += ",\"super\":" + (super ? quote(object_path(bindings_, super)) : std::string("null")) +
                        ",\"size\":" + std::to_string(*size) + ",\"properties\":" + own_properties(id->object);
                if (kind == Kind::Class)
                    item += ",\"functions\":" + functions(id->object);
            }
            if (matched++)
                items += ',';
            items += item + '}';
        }
        return "{\"items\":[" + items + "],\"next_index\":" + std::to_string(cursor) +
               ",\"registry_count\":" + std::to_string(count) +
               ",\"done\":" + (cursor >= count ? "true" : "false") + '}';
    } catch (const core::Error& e) {
        return e;
    } catch (const std::exception& e) {
        return make_error(ErrorCode::ReadFailed, std::string("reflection dump failed: ") + e.what());
    }
}

}
