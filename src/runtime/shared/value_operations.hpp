#pragma once

#include "platform/services.hpp"
#include "unreal/value_operations.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace infinifusion::runtime {

struct ErrorDevice {
    const void* const* vtable;
    bool suppress_event_tag{}, auto_line_terminator{true};
    std::uint8_t padding[6]{};
    unreal::ImportDiagnostic diagnostic;

    static void* destroy(ErrorDevice* device) noexcept { return device; }
    static void serialize(ErrorDevice* device, const char16_t* text, std::uint8_t,
                          const unreal::Name*) noexcept {
        device->capture(text);
    }
    static void serialize_timed(ErrorDevice* device, const char16_t* text, std::uint8_t, const unreal::Name*,
                                double) noexcept {
        device->capture(text);
    }
    static void nothing(ErrorDevice*) noexcept {}
    static bool yes(const ErrorDevice*) noexcept { return true; }
    static bool no(const ErrorDevice*) noexcept { return false; }

private:

    void capture(const char16_t* text) noexcept {
        if (diagnostic.messages++)
            return;
        for (std::size_t i = 0; i + 1 < diagnostic.first.size(); ++i) {
            const auto unit = text ? platform::safe_read<char16_t>(text + i) : std::nullopt;
            if (!unit) {
                diagnostic.unreadable = true;
                return;
            }
            diagnostic.first[i] = *unit;
            if (!*unit)
                return;
        }
        diagnostic.truncated = true;
    }
};
static_assert(offsetof(ErrorDevice, diagnostic) == 16);

template <class Backend> class NativeValues final : public unreal::ValueOperations {
    using Values = typename Backend::Values;
    using Name = unreal::Name;
    using StringHeader = unreal::StringHeader;
    using StructureLifecycle = void (*)(void*, void*, std::int32_t);
    using PropertyLifecycle = void (*)(void*, void*);
    using Alignment = std::int32_t (*)(void*);
    using Copy = void (*)(void*, void*, const void*, std::int32_t);
    using Compare = bool (*)(void*, const void*, const void*, std::uint32_t);
    using Export = void (*)(void*, StringHeader*, const void*, const void*, void*, std::int32_t, void*);
    using Import = const char16_t* (*)(void*, const char16_t*, void*, std::int32_t, void*, ErrorDevice*);
    using AddRow = void (*)(void*, Name, const void*);
    using RemoveRow = void (*)(void*, Name);

    Backend backend_;

    template <class Function, std::size_t N>
    Function entry(std::uintptr_t rva, const std::array<std::uint8_t, N>& bytes) {
        return backend_.admitted() ? reinterpret_cast<Function>(backend_.entry(rva, bytes)) : nullptr;
    }
    template <class Function> Function slot(void* object, std::ptrdiff_t offset) {
        return backend_.admitted() ? reinterpret_cast<Function>(backend_.slot(object, offset)) : nullptr;
    }
    template <class Function> Function table_entry(void* table, bool add) {
        const auto expected = add ? entry<Function>(Values::add_rva, Values::add_bytes)
                                  : entry<Function>(Values::remove_rva, Values::remove_bytes);
        return expected && slot<Function>(table, add ? Values::table_add_slot : Values::table_remove_slot) ==
                               expected
                   ? expected
                   : nullptr;
    }
    static bool power_of_two(std::int32_t value) { return value > 0 && !(value & (value - 1)); }
    bool structure_call(void* unreal::ValueLifecycle::* which, void* expected, void* type, void* value,
                        std::int32_t count) {
        const auto layout = structure_lifecycle(type);
        return layout && value && count >= 0 && expected && expected == (*layout).*which &&
               Backend::call(reinterpret_cast<StructureLifecycle>(expected), type, value, count);
    }
    bool property_call(void* unreal::ValueLifecycle::* which, void* expected, void* property, void* value) {
        const auto layout = property_lifecycle(property);
        return layout && value && expected && expected == (*layout).*which &&
               Backend::call(reinterpret_cast<PropertyLifecycle>(expected), property, value);
    }

public:
    template <class... Args> explicit NativeValues(Args&&... args) : backend_(std::forward<Args>(args)...) {}

    unreal::ValuePublicationSupport publication_operations() noexcept override {
        const bool managed = entry<void*>(Values::initialize_rva, Values::initialize_bytes) &&
                             entry<void*>(Values::user_initialize_rva, Values::user_initialize_bytes) &&
                             entry<void*>(Values::destroy_rva, Values::destroy_bytes) &&
                             entry<void*>(Values::copy_rva, Values::copy_bytes) &&
                             entry<void*>(Values::identical_rva, Values::identical_bytes) &&
                             entry<void*>(Values::import_rva, Values::import_bytes) &&
                             backend_.import_certified() &&
                             entry<void*>(Values::name_rva, Values::name_bytes);
        return {managed && entry<void*>(Values::add_rva, Values::add_bytes) &&
                    entry<void*>(Values::remove_rva, Values::remove_bytes),
                managed};
    }
    std::optional<unreal::ValueLifecycle> structure_lifecycle(void* type) noexcept override {
        using Layout = typename Backend::Objects;
        const auto size =
            platform::safe_read_at<std::int32_t>(type, Layout::reflection.structure_size).value_or(0);
        const auto alignment =
            platform::safe_read_at<std::int32_t>(type, Values::structure_alignment).value_or(0);
        if (size <= 0 || !power_of_two(alignment))
            return std::nullopt;
        const auto initialize = slot<void*>(type, Values::structure_initialize_slot);
        const auto destroy = slot<void*>(type, Values::structure_destroy_slot);
        if (!initialize || !destroy || destroy != entry<void*>(Values::destroy_rva, Values::destroy_bytes) ||
            (initialize != entry<void*>(Values::initialize_rva, Values::initialize_bytes) &&
             initialize != entry<void*>(Values::user_initialize_rva, Values::user_initialize_bytes)))
            return std::nullopt;
        const auto stride = (std::size_t(size) + alignment - 1) & ~std::size_t(alignment - 1);
        return unreal::ValueLifecycle{initialize, destroy, stride, std::uint32_t(alignment)};
    }
    std::optional<unreal::ValueLifecycle> property_lifecycle(void* property) noexcept override {
        using Layout = typename Backend::Objects;
        const auto width =
            platform::safe_read_at<std::int32_t>(property, Layout::reflection.property.element_size)
                .value_or(0);
        const auto count =
            platform::safe_read_at<std::int32_t>(property, Layout::reflection.property.array_dim).value_or(0);
        const auto initialize = slot<void*>(property, Values::property_initialize_slot);
        const auto destroy = slot<void*>(property, Values::property_destroy_slot);
        const auto align = slot<Alignment>(property, Values::property_alignment_slot);
        std::int32_t alignment{};
        if (width <= 0 || count <= 0 || !initialize || !destroy || !align ||
            !Backend::call(alignment, align, property) || !power_of_two(alignment))
            return std::nullopt;
        return unreal::ValueLifecycle{initialize, destroy, std::size_t(width) * std::size_t(count),
                                      std::uint32_t(alignment)};
    }
    bool initialize_structure(void* entry, void* type, void* value, std::int32_t count) noexcept override {
        return structure_call(&unreal::ValueLifecycle::initialize, entry, type, value, count);
    }
    bool destroy_structure(void* entry, void* type, void* value, std::int32_t count) noexcept override {
        return structure_call(&unreal::ValueLifecycle::destroy, entry, type, value, count);
    }
    bool initialize_property(void* entry, void* property, void* value) noexcept override {
        return property_call(&unreal::ValueLifecycle::initialize, entry, property, value);
    }
    bool destroy_property(void* entry, void* property, void* value) noexcept override {
        return property_call(&unreal::ValueLifecycle::destroy, entry, property, value);
    }
    bool copy_structure(void* type, void* destination, const void* source) noexcept override {
        const auto function = entry<Copy>(Values::copy_rva, Values::copy_bytes);
        return function && type && destination && source &&
               Backend::call(function, type, destination, source, 1);
    }
    bool identical_structure(void* type, const void* first, const void* second,
                             bool& result) noexcept override {
        const auto function = entry<Compare>(Values::identical_rva, Values::identical_bytes);
        return function && type && first && second &&
               Backend::call(result, function, type, first, second, 0u);
    }
    bool copy_property(void* property, void* destination, const void* source,
                       std::int32_t count) noexcept override {
        const auto function = slot<Copy>(property, Values::property_copy_slot);
        return function && destination && source && count > 0 &&
               Backend::call(function, property, destination, source, count);
    }
    bool identical_property(void* property, const void* first, const void* second,
                            bool& result) noexcept override {
        const auto function = slot<Compare>(property, Values::property_identical_slot);
        return function && first && second && Backend::call(result, function, property, first, second, 0u);
    }
    bool export_property(void* property, StringHeader& output, const void* source,
                         void* owner) noexcept override {
        const auto function = slot<Export>(property, Values::property_export_slot);

        return function && source &&
               Backend::call(function, property, &output, source, source, owner, 0x801, nullptr);
    }
    bool import_property(void* property, const char16_t* input, void* destination, void* owner,
                         unreal::ImportDiagnostic& diagnostic, const char16_t*& cursor) noexcept override {
        const auto function = entry<Import>(Values::import_rva, Values::import_bytes);
        if (!function || !input || !destination || !backend_.import_certified() ||
            !slot<void*>(property, Values::property_import_slot))
            return false;
        ErrorDevice errors{Backend::diagnostics()};
        const bool returned =
            Backend::call(cursor, function, property, input, destination, 1, owner, &errors);
        diagnostic = errors.diagnostic;
        return returned;
    }
    bool make_name(const char16_t* input, std::size_t length, Name& output) noexcept override {
        auto* function = entry<void*>(Values::name_rva, Values::name_bytes);

        if (!function || !input || !length || length >= std::size_t(std::numeric_limits<std::int32_t>::max()))
            return false;
        try {
            std::vector<char16_t> text(length + 1);
            if (!platform::safe_copy(input, text.data(), text.size() * sizeof(char16_t)) ||
                std::find(text.begin(), text.end(), u'\0') != text.end() - 1)
                return false;
            Name name{};
            if (!Backend::make_name(function, text, name) || name.comparison_index <= 0)
                return false;
            output = name;
            return true;
        } catch (...) {
            return false;
        }
    }
    bool validate_table(void* table) noexcept override {
        return table_entry<void*>(table, true) && table_entry<void*>(table, false);
    }
    bool add_row(void* table, Name key, const void* source) noexcept override {
        const auto function = table_entry<AddRow>(table, true);
        return function && source && Backend::call(function, table, key, source);
    }
    bool remove_row(void* table, Name key) noexcept override {
        const auto function = table_entry<RemoveRow>(table, false);
        return function && Backend::call(function, table, key);
    }
    bool put_entry(void* property, void* map, const void* key, const void* value) noexcept override {
        using Put = void (*)(void*, void*, const void*, const void*);
        const auto function = entry<Put>(Values::put_entry_rva, Values::put_entry_bytes);
        return function && property && map && key && value &&
               Backend::call(function, map, property, key, value);
    }
    bool remove_entry(void* property, void* map, const void* key, bool& removed) noexcept override {
        auto* function = entry<void*>(Values::remove_entry_rva, Values::remove_entry_bytes);
        return function && property && map && key &&
               Backend::remove_entry(removed, function, property, map, key);
    }
};

}
