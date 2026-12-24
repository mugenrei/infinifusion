#pragma once

#include "core/value.hpp"
#include "unreal/engine_libraries.hpp"
#include "unreal/managed_value_bridge.hpp"
#include <array>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace infinifusion::unreal {

class ValueReader {
public:

    struct Page {
        std::uint32_t elements{std::numeric_limits<std::uint32_t>::max()};
        std::uint32_t depth{std::numeric_limits<std::uint32_t>::max()};
        std::function<void()> step;

        std::function<std::string(std::string_view type, const void* address, std::size_t size,
                                  std::string_view why)>
            instead;
    };

    ValueReader(ReflectionBindings&, ValueOperations&, ManagedValueBridge&, EngineLibraries&);
    ValueReader(ReflectionBindings&, ValueOperations&, ManagedValueBridge&, EngineLibraries&, Page page);

    std::string property(void* field, const void* address, std::uint32_t depth = 0);
    std::string element(void* field, const void* address, std::uint32_t depth = 0);
    std::string structure(void* type, const void* address, std::uint32_t depth = 0);

    core::Value value(void* field, const void* address, bool single_element = false);

    core::Result<core::FieldType> scalar_type(void* field);

private:
    struct Member {
        void* field{};
        std::string name;
    };
    const PropertyMetadata& metadata(void* field);
    const std::vector<Member>& members(void* type);
    const core::FieldType* scalar(void* field);
    std::optional<std::array<std::uint8_t, 8>> scalar_bytes(void* field, const core::FieldType& type,
                                                            const void* address);
    void add_authored_names(core::FieldType& type, void* enumeration);
    std::size_t alignment(void* field);
    void step() const;
    std::string unreadable(const PropertyMetadata& info, const void* address, std::string_view why);
    std::string reference(void* object);
    std::string weak_reference(const void* address);
    std::string soft_reference(const void* address);
    std::string engine_text(void* field, const void* address);
    std::string list(void* field, const void* address, std::uint32_t depth);
    std::string sparse(void* field, const void* address, bool map, std::uint32_t depth);

    ReflectionBindings& bindings_;
    ValueOperations& operations_;
    ManagedValueBridge& bridge_;
    EngineLibraries& libraries_;
    Page page_;
    std::unordered_map<void*, PropertyMetadata> metadata_;
    std::unordered_map<void*, std::vector<Member>> members_;
    std::unordered_map<void*, std::optional<core::FieldType>> scalars_;
};

core::Result<core::Value> surface_scalar(std::span<const std::uint8_t> bytes, const core::FieldType& type);

std::string type_words(ReflectionBindings&, void* field);

std::string read_string(ReflectionBindings&, const void* address);

}
