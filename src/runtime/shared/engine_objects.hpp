#pragma once

#include "platform/services.hpp"
#include "runtime/shared/engine_layout.hpp"
#include "runtime/shared/script_calls.hpp"
#include "unreal/engine_bindings.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace infinifusion::runtime {

template <class Objects, class ScriptCalls> class EngineObjects : public unreal::ReflectionBindings {
public:

    EngineObjects(std::uintptr_t image, bool script_bodies) : image_(image), script_bodies_(script_bodies) {}

    std::optional<unreal::ObjectRegistryView> registry() override {
        const auto header = live_registry();
        if (!header || !header->chunks || header->num_elements < 0 ||
            header->num_elements > header->max_elements || header->num_chunks <= 0 ||
            header->num_chunks > header->max_chunks ||
            header->num_elements > std::int64_t{header->num_chunks} * items_per_chunk)
            return std::nullopt;
        unreal::ObjectRegistryView view;
        view.header = {header->chunks, header->max_elements, header->num_elements, header->max_chunks,
                       header->num_chunks};
        view.chunks.resize(static_cast<std::size_t>(header->num_chunks));
        if (!platform::safe_copy(header->chunks, view.chunks.data(), view.chunks.size() * sizeof(void*)))
            return std::nullopt;
        return view;
    }
    std::optional<unreal::ObjectRecord> object(void* address) override {
        const auto header = platform::safe_read<ObjectHeader>(address);
        if (!header)
            return std::nullopt;
        return unreal::ObjectRecord{header->flags, header->index, header->klass, header->name, header->outer};
    }
    std::optional<unreal::ObjectSlot> slot(const unreal::ObjectRegistryView& view,
                                           std::int32_t index) override {
        const auto item = platform::safe_read<RegistryItem>(live_items(view, index, 1));
        if (!item)
            return std::nullopt;
        return unreal::ObjectSlot{item->object, item->flags, item->serial};
    }
    std::size_t copy_slots(const unreal::ObjectRegistryView& view, std::int32_t first,
                           std::span<unreal::ObjectSlot> out) override {
        if (out.empty() || first < 0 || first >= view.header.num_elements)
            return 0;
        const auto count =
            std::min({out.size(), static_cast<std::size_t>(items_per_chunk - first % items_per_chunk),
                      static_cast<std::size_t>(view.header.num_elements - first)});
        std::vector<RegistryItem> items(count);

        if (!platform::safe_copy(live_items(view, first, count), items.data(), count * sizeof(RegistryItem)))
            return 0;
        for (std::size_t i = 0; i < count; ++i)
            out[i] = {items[i].object, items[i].flags, items[i].serial};
        return count;
    }
    const unreal::ReflectionLayout& reflection_layout() const noexcept override {
        return Objects::reflection;
    }
    unreal::PropertyMetadata property(void* field) override {
        unreal::PropertyMetadata result;
        result.address = field;
        constexpr auto layout = Objects::reflection.property;
        const auto bytes = platform::safe_read<std::array<std::uint8_t, layout.extent>>(field);
        const auto header = bytes ? unreal::decode_property_header(*bytes, layout) : std::nullopt;
        if (!header)
            return result;
        if (const auto type =
                platform::safe_read<unreal::Name>(reinterpret_cast<const void*>(header->field_class)))
            result.type = name(*type);
        result.name = name({header->name_index, header->name_number});
        result.array_dim = header->array_dim;
        result.element_size = header->element_size;
        result.flags = header->flags;
        result.offset = header->offset;
        return result;
    }

    bool class_default_layout_certified() const override {
        return platform::code_matches(image_ + Objects::cdo_schema_rva, Objects::cdo_schema_bytes);
    }
    bool mmi_postload_certified(const void* object) const noexcept override {
        const auto vtable = platform::safe_read<void*>(object);
        return vtable &&
               platform::safe_read_at<std::uintptr_t>(*vtable, Objects::postload_slot).value_or(0) ==
                   image_ + Objects::default_postload_rva;
    }
    ImageRange main_image() const noexcept override { return {image_, Objects::image_size}; }
    core::Result<const unreal::ScriptCallLayout*> script_calls() override {
        return script_calls_.get(image_, script_bodies_);
    }

protected:
    const std::uintptr_t image_;

private:
    std::optional<RegistryHeader> live_registry() const {
        return platform::safe_read<RegistryHeader>(
            reinterpret_cast<const void*>(image_ + Objects::registry_rva));
    }

    const RegistryItem* live_items(const unreal::ObjectRegistryView& view, std::int32_t index,
                                   std::size_t count) const {
        if (index < 0 || index >= view.header.num_elements)
            return nullptr;
        const auto chunk = static_cast<std::size_t>(index / items_per_chunk);
        if (chunk >= view.chunks.size() || !view.chunks[chunk])
            return nullptr;
        const auto live = live_registry();
        if (!live || live->chunks != view.header.objects || live->num_elements < 0 ||
            static_cast<std::uint64_t>(index) + count > static_cast<std::uint64_t>(live->num_elements) ||
            live->num_chunks <= 0 || chunk >= static_cast<std::size_t>(live->num_chunks) ||
            platform::safe_read<void*>(live->chunks + chunk).value_or(nullptr) != view.chunks[chunk])
            return nullptr;
        return static_cast<const RegistryItem*>(view.chunks[chunk]) + index % items_per_chunk;
    }

    bool script_bodies_;
    ScriptCallCertificate<ScriptCalls> script_calls_;
};

}
