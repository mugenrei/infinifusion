#pragma once

#include "unreal/engine_bindings.hpp"
#include "unreal/object_discovery.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace infinifusion::unreal {

class ObjectReflection {
protected:
    using Error = core::Error;
    using Code = core::ErrorCode;
    struct ReadFact {
        const void* address{};
        std::array<std::uint8_t, 80> bytes{};
        std::uint8_t size{};
    };
    struct Snapshot {
        std::string json;
        std::vector<std::uintptr_t> trace;
        std::vector<std::string> paths;
        std::vector<ReadFact> reads;
        std::vector<ObjectDiscovery::Resolved> references;
        std::vector<std::pair<void*, PropertyMetadata>> properties;
    };
    struct Observation : Snapshot {
        ObjectRegistryView registry;

        std::unordered_map<void*, ObjectDiscovery::Resolved> certified;
        std::unordered_map<void*, std::string> object_paths, object_names;
        std::unordered_map<void*, std::vector<void*>> hierarchies, property_lists;
        std::unordered_map<void*, std::string> field_names;
        std::unordered_set<void*> checked_fields;
        std::unordered_map<void*, PropertyMetadata> metadata;
        std::unordered_map<const void*, std::size_t> read_indices;
    };
    Observation* recording_{};

    struct RecordScope {
        ObjectReflection& owner;
        Observation* previous;
        RecordScope(ObjectReflection& owner, Observation& out) noexcept;
        ~RecordScope();
    };

    static Error error(Code code, std::string message);
    [[noreturn]] static void fail(Code code, std::string message);

    template <class T> T required(const void* base, std::ptrdiff_t offset) {
        static_assert(sizeof(T) <= 80);
        const auto value = bindings_.read<T>(base, offset);
        if (!value)
            fail(Code::ReadFailed, "inspection reflected layout unreadable");
        record_read(base, offset, std::as_bytes(std::span(&*value, 1)));
        return *value;
    }

    static const void* address(const void* base, std::ptrdiff_t offset) noexcept;
    void record_read(const void* base, std::ptrdiff_t offset, std::span<const std::byte> source);
    std::array<std::uint8_t, 80> required_bytes(const void* base, std::size_t size);

    void reference(Observation& out, void* object, const ObjectDiscovery::Resolved* known = nullptr);
    const std::string& object_path_cached(Observation& out, void* object);
    const std::string& object_name_cached(Observation& out, void* object);

    std::string path_inside(Observation& out, void* outer, std::string_view name);
    std::string path(Observation& out, void* object);
    const std::vector<void*>& hierarchy(Observation& out, void* klass);
    bool is_a(Observation& out, void* object, std::string_view qualified);
    std::vector<void*> functions(Observation& out, void* klass);

    void* function_named(Observation& out, void* klass, std::string_view name);

    std::string no_function(Observation& out, void* klass, std::string_view shown, std::string_view name);
    void* search_function(Observation& out, void* klass, std::string_view name);
    void* own_function(Observation& out, void* klass, std::string_view name);
    const PropertyMetadata& metadata(Observation& out, void* property);
    const std::vector<void*>& field_chain(Observation& out, void* structure);
    void certify_field(Observation& out, void* field);

    std::vector<void*> parameters(Observation& out, void* function);
    const std::vector<void*>& fields(Observation& out, void* structure);
    void* field(Observation& out, void* structure, std::string_view name, bool optional = false);
    void* object_field(Observation& out, void* object, std::string_view name, bool optional = false);

    struct Array {
        void* data{};
        std::int32_t count{};
        void* inner{};
        std::int32_t stride{};
    };
    Array array(Observation& out, void* object, std::string_view name);
    static void* element(const Array& values, std::int32_t index);
    std::string optional_scalar(Observation& out, void* object, std::string_view name);
    void* member(Observation& out, void* data, void* property, std::int32_t stride, std::string_view type);
    void* class_default(Observation& out, void* klass);
    std::array<std::uint32_t, 4> guid(Observation& out, void* base, void* property, std::int32_t stride);

    struct ComponentTarget {
        void* object{};
        void* defining_class{};
        void* node{};
        void* override_class{};
        void* cooked_data{};
        void* cooked_type{};
    };
    ComponentTarget component(Observation& out, void* actual_class, std::string_view variable);

    static constexpr std::uint64_t const_flag = 0x2, parameter_flag = 0x80, out_flag = 0x100,
                                   return_flag = 0x400, reference_flag = 0x8000000;

    static constexpr std::uint64_t plain_flags = 0x200 | 0x1000000000;

    static bool is_input(const PropertyMetadata& info) {
        return !(info.flags & return_flag) &&
               (!(info.flags & out_flag) || (info.flags & (reference_flag | const_flag)));
    }
    static bool is_output(const PropertyMetadata& info) {
        return (info.flags & return_flag) || ((info.flags & out_flag) && !(info.flags & const_flag));
    }

    struct KnownFunctions {
        ObjectDiscovery::Resolved klass;
        std::map<std::string, ObjectDiscovery::Resolved, std::less<>> functions;
    };
    std::unordered_map<void*, KnownFunctions> known_functions_;

    ReflectionBindings& bindings_;
    ObjectDiscovery& discovery_;
    ObjectReflection(ReflectionBindings& bindings, ObjectDiscovery& discovery) noexcept;
};

}
