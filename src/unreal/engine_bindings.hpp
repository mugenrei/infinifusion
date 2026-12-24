#pragma once

#include "core/result.hpp"
#include "platform/services.hpp"
#include "unreal/engine_types.hpp"
#include "unreal/property_layout.hpp"
#include "unreal/property_chain.hpp"
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <optional>
#include <span>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <vector>

namespace infinifusion::unreal {

struct ObjectRegistryView {
    struct Header {
        void** objects{};
        std::int32_t max_elements{}, num_elements{}, max_chunks{}, num_chunks{};
    } header;
    std::vector<void*> chunks;
};

struct ObjectRecord {
    std::uint32_t flags{};
    std::int32_t index{};
    void* klass{};
    Name name{};
    void* outer{};
};

struct ObjectSlot {
    void* object{};
    std::uint32_t flags{};
    std::int32_t serial{};
};

constexpr bool same_serial(std::int32_t seen, std::int32_t now) noexcept {
    return !seen || seen == now;
}

class ObjectBindings {
public:
    virtual ~ObjectBindings() = default;
    virtual std::optional<ObjectRegistryView> registry() = 0;
    virtual std::optional<ObjectRecord> object(void* address) = 0;
    virtual std::optional<ObjectSlot> slot(const ObjectRegistryView&, std::int32_t index) = 0;

    virtual std::size_t copy_slots(const ObjectRegistryView& view, std::int32_t first,
                                   std::span<ObjectSlot> out) {
        const auto value = out.empty() ? std::nullopt : slot(view, first);
        if (!value)
            return 0;
        out.front() = *value;
        return 1;
    }

    const std::string& name(const Name& key) {
        const auto id =
            (static_cast<std::uint64_t>(static_cast<std::uint32_t>(key.comparison_index)) << 32) | key.number;
        {
            std::scoped_lock lock(names_.mutex);
            if (const auto known = names_.text.find(id); known != names_.text.end())
                return known->second;
        }
#ifdef INFINIFUSION_DEVELOPMENT
        const auto started = std::chrono::steady_clock::now();
        auto text = resolve_name(key);
        names_.misses.fetch_add(1, std::memory_order_relaxed);
        names_.miss_us.fetch_add(
            static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(
                                           std::chrono::steady_clock::now() - started)
                                           .count()),
            std::memory_order_relaxed);
#else
        auto text = resolve_name(key);
#endif

        if (text.empty()) {
            static const std::string unavailable;
            return unavailable;
        }
        std::scoped_lock lock(names_.mutex);
        return names_.text.try_emplace(id, std::move(text)).first->second;
    }

#ifdef INFINIFUSION_DEVELOPMENT

    std::uint64_t name_misses() const noexcept { return names_.misses.load(std::memory_order_relaxed); }
    std::uint64_t name_miss_us() const noexcept { return names_.miss_us.load(std::memory_order_relaxed); }
#endif

protected:

    virtual std::string resolve_name(const Name&) = 0;

private:

    struct Names {
        std::mutex mutex;
        std::unordered_map<std::uint64_t, std::string> text;
#ifdef INFINIFUSION_DEVELOPMENT
        std::atomic<std::uint64_t> misses{}, miss_us{};
#endif
    };
    Names names_;
};

struct PropertyMetadata {
    void* address{};
    std::string name, type;
    std::int32_t array_dim{1}, element_size{}, offset{};
    std::uint64_t flags{};
};

struct ReflectionLayout {
    PropertyHeaderLayout property;
    FieldChainLayout fields;
    std::ptrdiff_t object_flags{}, object_class{}, object_outer{};
    std::ptrdiff_t structure_children{}, ufield_next{}, structure_size{}, structure_alignment{};
    std::ptrdiff_t structure_script{};
    std::ptrdiff_t structure_flags{};
    std::ptrdiff_t field_class_name{}, property_inner{}, property_second{};
    std::ptrdiff_t bool_byte{}, bool_mask{}, class_default_object{};
    std::ptrdiff_t class_interfaces{};
    std::ptrdiff_t bool_byte_mask{}, enum_names{};
    std::ptrdiff_t array_data{}, array_num{}, array_max{};
    std::ptrdiff_t function_flags{}, function_parameter_bytes{};
    std::ptrdiff_t function_num_parameters{}, function_return_offset{};
    std::ptrdiff_t function_native{};
    std::ptrdiff_t table_row_struct{};
    std::ptrdiff_t table_row_map{};
    std::ptrdiff_t table_pair_name{}, table_pair_value{};
    std::size_t table_pair_stride{};
};

struct ScriptCallLayout {
    std::ptrdiff_t frame_node{}, frame_object{}, frame_code{}, frame_locals{};
    std::ptrdiff_t frame_most_recent_property{}, frame_most_recent_address{};
    std::ptrdiff_t frame_out_parms{}, frame_current_native{};
    std::ptrdiff_t out_property{}, out_address{}, out_next{};
    std::size_t out_record_size{};

    using Native = void (*)(void* context, void* stack, void* result);
    Native* natives{};
    std::uint8_t local_variable{}, local_out_variable{}, end_parameters{}, call_math{};

    Native script_function{};

    bool script_bodies{};
};

class ReflectionBindings : public ObjectBindings {
public:
    virtual bool on_game_thread() noexcept = 0;
    virtual const ReflectionLayout& reflection_layout() const noexcept = 0;
    virtual PropertyMetadata property(void* field) = 0;

    virtual bool read_memory(const void* source, std::span<std::byte> bytes) const noexcept {
        return platform::safe_copy(source, bytes.data(), bytes.size());
    }
    template <class T> std::optional<T> read(const void* base, std::ptrdiff_t offset = 0) const noexcept {
        static_assert(std::is_trivially_copyable_v<T>);
        T value{};
        if (!base || offset < 0 ||
            !read_memory(static_cast<const std::byte*>(base) + offset,
                         std::as_writable_bytes(std::span(&value, 1))))
            return std::nullopt;
        return value;
    }
    virtual bool class_default_layout_certified() const = 0;
    virtual bool mmi_postload_certified(const void* object) const noexcept = 0;

    struct ImageRange {
        std::uintptr_t base{}, size{};
    };
    virtual ImageRange main_image() const noexcept = 0;

    virtual core::Result<const ScriptCallLayout*> script_calls() {
        return core::make_error(core::ErrorCode::CapabilityUnavailable, "this backend has no script VM bindings");
    }
};

}
