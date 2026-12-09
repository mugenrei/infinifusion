#include "runtime/switch/build_descriptor.hpp"
#include "runtime/switch/engine_bindings.hpp"
#include "runtime/switch/object_access.hpp"
#include "platform/services.hpp"
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <string_view>
#include <vector>

namespace infinifusion::runtime::switch_runtime {
namespace {
using namespace unreal;
using namespace platform;

using StructureLifecycle = void (*)(void*, void*, std::int32_t);
using StructureCopy = void (*)(void*, void*, const void*, std::int32_t);
using Compare = bool (*)(void*, const void*, const void*, std::uint32_t);
using PropertyLifecycle = void (*)(void*, void*);
using PropertyAlignment = std::int32_t (*)(void*);
using PropertyExport = void (*)(void*, StringHeader*, const void*, const void*, void*, std::uint32_t, void*);
using PropertyImport = const char16_t* (*)(void*, const char16_t*, void*, std::uint32_t, void*, void*);
using NameConstructor = void (*)(Name*, const char16_t*, std::uint32_t);
using AddRow = void (*)(void*, Name, const void*);
using RemoveRow = void (*)(void*, Name);

struct ErrorDevice {
    const void* const* vtable{};
    bool suppress_event_tag{}, auto_line_terminator{true};
    std::uint8_t padding[6]{};
    ImportDiagnostic diagnostic;
};
static_assert(offsetof(ErrorDevice, diagnostic) == 16);
void capture(ErrorDevice* device, const char16_t* text) noexcept {
    auto& out = device->diagnostic;
    if (out.messages != std::numeric_limits<std::uint32_t>::max())
        ++out.messages;
    if (out.messages != 1)
        return;
    if (!text) {
        out.unreadable = true;
        return;
    }
    for (std::size_t i = 0; i + 1 < out.first.size(); ++i) {
        const auto unit = safe_read<char16_t>(text + i);
        if (!unit) {
            out.unreadable = true;
            return;
        }
        out.first[i] = *unit;
        if (!*unit)
            return;
    }
    out.truncated = true;
}
void sink_destructor(ErrorDevice*) noexcept {}
void sink_serialize(ErrorDevice* device, const char16_t* text, std::uint8_t, const Name*) noexcept {
    capture(device, text);
}
void sink_timed(ErrorDevice* device, const char16_t* text, std::uint8_t, const Name*, double) noexcept {
    capture(device, text);
}
void sink_noop(ErrorDevice*) noexcept {}
void sink_dump(ErrorDevice*, void*) noexcept {}
bool sink_true(const ErrorDevice*) noexcept {
    return true;
}
bool sink_false(const ErrorDevice*) noexcept {
    return false;
}
const void* const* sink_vtable() noexcept {
    static const std::array<const void*, 10> table{
        reinterpret_cast<const void*>(&sink_destructor), reinterpret_cast<const void*>(&sink_destructor),
        reinterpret_cast<const void*>(&sink_serialize),  reinterpret_cast<const void*>(&sink_timed),
        reinterpret_cast<const void*>(&sink_noop),       reinterpret_cast<const void*>(&sink_noop),
        reinterpret_cast<const void*>(&sink_dump),       reinterpret_cast<const void*>(&sink_true),
        reinterpret_cast<const void*>(&sink_false),      reinterpret_cast<const void*>(&sink_false)};
    return table.data();
}

class NativeValues final : public ValueOperations {

    std::uintptr_t base_{};
    ObjectAccess access_;
    bool matching_{};

    bool admitted() noexcept { return matching_ && access_.game_thread(); }
    bool executable(const void* pointer) const noexcept {
        const auto address = reinterpret_cast<std::uintptr_t>(pointer);
        MemoryRegion region{};
        std::uint32_t error{};
        return address >= base_ && address - base_ < build::MainImage::text_end && !(address & 3) &&
               query_memory(pointer, region, error) && region.executable;
    }
    void* entry(std::uintptr_t rva, std::string_view expected) const noexcept {
        if (rva >= build::MainImage::text_end || expected.empty() || expected.size() % 2 ||
            expected.size() > 2048 || expected.size() / 2 > build::MainImage::text_end - rva)
            return nullptr;
        auto* address = reinterpret_cast<void*>(base_ + rva);
        std::array<std::uint8_t, 1024> actual{};
        if (!executable(address) || !safe_copy(address, actual.data(), expected.size() / 2))
            return nullptr;
        const auto digit = [](char c) -> unsigned {
            return c <= '9' ? unsigned(c - '0') : unsigned(c - 'a' + 10);
        };
        for (std::size_t i = 0; i < expected.size() / 2; ++i)
            if (actual[i] != digit(expected[i * 2]) * 16 + digit(expected[i * 2 + 1]))
                return nullptr;
        return address;
    }
    void* slot(void* object, std::ptrdiff_t offset) const noexcept {
        if (!object || (reinterpret_cast<std::uintptr_t>(object) & 7) || offset < 0)
            return nullptr;
        const auto table = safe_read<std::uintptr_t>(object);

        if (!table || (*table & 7) || *table < base_ + build::MainImage::data_begin ||
            *table > base_ + build::MainImage::data_end - sizeof(void*) ||
            std::uintptr_t(offset) > base_ + build::MainImage::data_end - *table - sizeof(void*))
            return nullptr;
        const auto function =
            safe_read_at<void*>(reinterpret_cast<const void*>(*table), offset).value_or(nullptr);
        return executable(function) ? function : nullptr;
    }
    bool structure_call(bool initialize, void* expected, void* type, void* value,
                        std::int32_t count) noexcept {
        const auto layout = structure_lifecycle(type);
        if (!layout || !value || count < 0 || !expected ||
            expected != (initialize ? layout->initialize : layout->destroy))
            return false;
        reinterpret_cast<StructureLifecycle>(expected)(type, value, count);
        return true;
    }
    bool property_call(bool initialize, void* expected, void* property, void* value) noexcept {
        const auto layout = property_lifecycle(property);
        if (!layout || !value || !expected || expected != (initialize ? layout->initialize : layout->destroy))
            return false;
        reinterpret_cast<PropertyLifecycle>(expected)(property, value);
        return true;
    }
    void* table_entry(void* table, bool add) noexcept {
        if (!admitted())
            return nullptr;
        const auto expected = add ? entry(build::Values::add_rva, build::Values::add_bytes)
                                  : entry(build::Values::remove_rva, build::Values::remove_bytes);
        return expected && slot(table, add ? build::Values::table_add_slot
                                           : build::Values::table_remove_slot) == expected
                   ? expected
                   : nullptr;
    }

public:
    ValuePublicationSupport publication_operations() noexcept override {
        const bool managed =
            admitted() && entry(build::Values::initialize_rva, build::Values::initialize_bytes) &&
            entry(build::Values::user_initialize_rva, build::Values::user_initialize_bytes) &&
            entry(build::Values::destroy_rva, build::Values::destroy_bytes) &&
            entry(build::Values::copy_rva, build::Values::copy_bytes) &&
            entry(build::Values::identical_rva, build::Values::identical_bytes) &&
            entry(build::Values::import_rva, build::Values::import_bytes) &&
            entry(build::Values::validator_rva, build::Values::validator_bytes) &&
            entry(build::Values::name_rva, build::Values::name_bytes) &&
            entry(build::Values::diagnostic_rva, build::Values::diagnostic_bytes);
        return {managed && entry(build::Values::add_rva, build::Values::add_bytes) &&
                    entry(build::Values::remove_rva, build::Values::remove_bytes),
                managed};
    }
    explicit NativeValues(std::uint64_t certified_main_base) noexcept
        : base_(static_cast<std::uintptr_t>(certified_main_base)), access_(certified_main_base),
          matching_(certified_main_base && !(certified_main_base & 3) &&
                    certified_main_base < build::MainImage::max_address - build::MainImage::data_end) {}

    std::optional<ValueLifecycle> structure_lifecycle(void* type) noexcept override {
        if (!admitted())
            return std::nullopt;
        const auto size =
            safe_read_at<std::int32_t>(type, build::Objects::reflection.structure_size).value_or(0);
        const auto alignment =
            safe_read_at<std::int32_t>(type, build::Values::structure_alignment).value_or(0);
        if (size <= 0 || alignment <= 0 || (alignment & (alignment - 1)) ||
            std::size_t(size) > std::numeric_limits<std::size_t>::max() - std::size_t(alignment - 1))
            return std::nullopt;
        const auto initialize = slot(type, build::Values::structure_initialize_slot),
                   destroy = slot(type, build::Values::structure_destroy_slot);
        const auto regular = entry(build::Values::initialize_rva, build::Values::initialize_bytes);
        const auto user = entry(build::Values::user_initialize_rva, build::Values::user_initialize_bytes);
        const auto destructor = entry(build::Values::destroy_rva, build::Values::destroy_bytes);
        if (!initialize || !destroy || !destructor || (initialize != regular && initialize != user) ||
            destroy != destructor)
            return std::nullopt;
        const auto stride = (std::size_t(size) + alignment - 1) & ~std::size_t(alignment - 1);
        return ValueLifecycle{initialize, destroy, stride, std::uint32_t(alignment)};
    }
    std::optional<ValueLifecycle> property_lifecycle(void* property) noexcept override {
        if (!admitted())
            return std::nullopt;
        const auto width =
            safe_read_at<std::int32_t>(property, build::Objects::property_header.element_size).value_or(0);
        const auto count =
            safe_read_at<std::int32_t>(property, build::Objects::property_header.array_dim).value_or(0);
        const auto initialize = slot(property, build::Values::property_initialize_slot),
                   destroy = slot(property, build::Values::property_destroy_slot);
        const auto align = slot(property, build::Values::property_alignment_slot);
        if (width <= 0 || count <= 0 ||
            std::size_t(width) > std::numeric_limits<std::size_t>::max() / std::size_t(count) ||
            !initialize || !destroy || !align)
            return std::nullopt;
        const auto alignment = reinterpret_cast<PropertyAlignment>(align)(property);
        if (alignment <= 0 || (alignment & (alignment - 1)))
            return std::nullopt;
        return ValueLifecycle{initialize, destroy, std::size_t(width) * count, std::uint32_t(alignment)};
    }
    bool initialize_structure(void* e, void* t, void* v, std::int32_t n) noexcept override {
        return structure_call(true, e, t, v, n);
    }
    bool destroy_structure(void* e, void* t, void* v, std::int32_t n) noexcept override {
        return structure_call(false, e, t, v, n);
    }
    bool initialize_property(void* e, void* p, void* v) noexcept override {
        return property_call(true, e, p, v);
    }
    bool destroy_property(void* e, void* p, void* v) noexcept override {
        return property_call(false, e, p, v);
    }
    bool copy_structure(void* type, void* destination, const void* source) noexcept override {
        if (!structure_lifecycle(type) || !destination || !source)
            return false;
        const auto function = entry(build::Values::copy_rva, build::Values::copy_bytes);
        if (!function)
            return false;
        reinterpret_cast<StructureCopy>(function)(type, destination, source, 1);
        return true;
    }
    bool identical_structure(void* type, const void* first, const void* second,
                             bool& result) noexcept override {
        if (!structure_lifecycle(type) || !first || !second)
            return false;
        const auto function = entry(build::Values::identical_rva, build::Values::identical_bytes);
        if (!function)
            return false;
        result = reinterpret_cast<Compare>(function)(type, first, second, 0);
        return true;
    }
    bool copy_property(void* property, void* destination, const void* source,
                       std::int32_t count) noexcept override {
        if (!admitted() || !destination || !source || count <= 0)
            return false;
        const auto function = slot(property, build::Values::property_copy_slot);
        if (!function)
            return false;
        reinterpret_cast<StructureCopy>(function)(property, destination, source, count);
        return true;
    }
    bool identical_property(void* property, const void* first, const void* second,
                            bool& result) noexcept override {
        if (!admitted() || !first || !second)
            return false;
        const auto function = slot(property, build::Values::property_identical_slot);
        if (!function)
            return false;
        result = reinterpret_cast<Compare>(function)(property, first, second, 0);
        return true;
    }
    bool export_property(void* property, StringHeader& output, const void* source,
                         void* owner) noexcept override {
        if (!admitted() || !source)
            return false;
        const auto function = slot(property, build::Values::property_export_slot);
        if (!function)
            return false;
        reinterpret_cast<PropertyExport>(function)(property, &output, source, nullptr, owner, 1, nullptr);
        return true;
    }
    bool import_property(void* property, const char16_t* input, void* destination, void* owner,
                         ImportDiagnostic& diagnostic, const char16_t*& cursor) noexcept override {
        if (!admitted() || !input || !destination || !slot(property, build::Values::property_import_slot))
            return false;
        const auto function = entry(build::Values::import_rva, build::Values::import_bytes);

        if (!function || !entry(build::Values::validator_rva, build::Values::validator_bytes) ||
            !entry(build::Values::diagnostic_rva, build::Values::diagnostic_bytes))
            return false;
        ErrorDevice errors;
        errors.vtable = sink_vtable();
        cursor = reinterpret_cast<PropertyImport>(function)(property, input, destination, 1, owner, &errors);
        diagnostic = errors.diagnostic;
        return true;
    }
    bool make_name(const char16_t* input, std::size_t length, Name& output) noexcept override {
        if (!admitted() || !input || !length ||
            length > std::numeric_limits<std::size_t>::max() / sizeof(char16_t) - 1)
            return false;
        const auto function = entry(build::Values::name_rva, build::Values::name_bytes);
        if (!function)
            return false;
        try {
            std::vector<char16_t> copied(length + 1);
            if (!safe_copy(input, copied.data(), copied.size() * sizeof(char16_t)) || copied.back() ||
                std::find(copied.begin(), copied.end() - 1, u'\0') != copied.end() - 1)
                return false;
            Name name{};

            reinterpret_cast<NameConstructor>(function)(&name, copied.data(), 1);
            if (name.comparison_index <= 0)
                return false;
            output = name;
            return true;
        } catch (...) {
            return false;
        }
    }
    bool validate_table(void* table) noexcept override {
        return table_entry(table, true) && table_entry(table, false);
    }
    bool add_row(void* table, Name key, const void* source) noexcept override {
        const auto function = table_entry(table, true);
        if (!function || !source)
            return false;
        reinterpret_cast<AddRow>(function)(table, key, source);
        return true;
    }
    bool remove_row(void* table, Name key) noexcept override {
        const auto function = table_entry(table, false);
        if (!function)
            return false;
        reinterpret_cast<RemoveRow>(function)(table, key);
        return true;
    }
};

}

std::unique_ptr<unreal::ValueOperations> make_value_operations(std::uint64_t certified_main_base) {
    return std::make_unique<NativeValues>(certified_main_base);
}

}
