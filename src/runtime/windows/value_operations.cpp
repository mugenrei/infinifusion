#include "runtime/windows/build_descriptor.hpp"
#include "runtime/windows/engine_bindings.hpp"
#include "platform/services.hpp"
#include <algorithm>
#include <array>
#include <limits>
#include <string_view>
#include <vector>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

namespace infinifusion::runtime::windows {
namespace {
using namespace unreal;
using namespace platform;
using StructLifecycle = void(__fastcall*)(void*, void*, std::int32_t);
using StructCopy = void(__fastcall*)(void*, void*, const void*, std::int32_t);
using StructCompare = bool(__fastcall*)(void*, const void*, const void*, std::uint32_t);
using PropertyLifecycle = void(__fastcall*)(void*, void*);
using PropertyExport = void(__fastcall*)(void*, StringHeader*, const void*, const void*, void*, std::int32_t,
                                         void*);
using Import = const char16_t*(__fastcall*)(void*, const char16_t*, void*, std::int32_t, void*, void*);
using NameConversion = Name*(__fastcall*)(Name*, const StringHeader*);
using AddRow = void(__fastcall*)(void*, Name, const void*);
using RemoveRow = void(__fastcall*)(void*, Name);

struct ErrorDevice {
    const void* const* vtable{};
    bool suppress_event_tag{true}, auto_line_terminator{};
    std::uint8_t padding[6]{};
    ImportDiagnostic diagnostic;
};
static_assert(offsetof(ErrorDevice, diagnostic) == 16);
void capture(ErrorDevice* device, const char16_t* text) noexcept {
    auto& out = device->diagnostic;
    if (++out.messages != 1)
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
void* __fastcall sink_destructor(ErrorDevice* device, unsigned int) noexcept {
    return device;
}
void __fastcall sink_serialize(ErrorDevice* d, const char16_t* text, std::uint8_t, const Name*) noexcept {
    capture(d, text);
}
void __fastcall sink_timed(ErrorDevice* d, const char16_t* text, std::uint8_t, const Name*, double) noexcept {
    capture(d, text);
}
void __fastcall sink_noop(ErrorDevice*) noexcept {}
void __fastcall sink_dump(ErrorDevice*, void*) noexcept {}
bool __fastcall sink_true(const ErrorDevice*) noexcept {
    return true;
}
bool __fastcall sink_false(const ErrorDevice*) noexcept {
    return false;
}
const void* const* sink_vtable() noexcept {
    static const std::array<const void*, 9> table{
        reinterpret_cast<const void*>(&sink_destructor), reinterpret_cast<const void*>(&sink_timed),
        reinterpret_cast<const void*>(&sink_serialize),  reinterpret_cast<const void*>(&sink_noop),
        reinterpret_cast<const void*>(&sink_noop),       reinterpret_cast<const void*>(&sink_dump),
        reinterpret_cast<const void*>(&sink_true),       reinterpret_cast<const void*>(&sink_false),
        reinterpret_cast<const void*>(&sink_false)};
    return table.data();
}
bool invoke_alignment(void* function, void* property, std::int32_t& result) noexcept {
    __try {
        result = reinterpret_cast<std::int32_t(__fastcall*)(void*)>(function)(property);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
bool invoke_property(void* function, void* property, void* value) noexcept {
    __try {
        reinterpret_cast<PropertyLifecycle>(function)(property, value);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
bool invoke_structure(void* function, void* structure, void* value, std::int32_t count) noexcept {
    __try {
        reinterpret_cast<StructLifecycle>(function)(structure, value, count);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
bool invoke_copy(void* function, void* structure, void* dest, const void* source,
                 std::int32_t count) noexcept {
    __try {
        reinterpret_cast<StructCopy>(function)(structure, dest, source, count);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
bool invoke_identical(void* function, void* type, const void* first, const void* second,
                      bool& result) noexcept {
    __try {
        result = reinterpret_cast<StructCompare>(function)(type, first, second, 0);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
bool invoke_export(void* function, void* property, StringHeader& text, const void* source,
                   void* owner) noexcept {
    __try {
        reinterpret_cast<PropertyExport>(function)(property, &text, source, nullptr, owner, 1, nullptr);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
bool invoke_import(void* function, void* property, const char16_t* text, void* dest, void* owner,
                   ErrorDevice* errors, const char16_t*& cursor) noexcept {
    __try {
        cursor = reinterpret_cast<Import>(function)(property, text, dest, 1, owner, errors);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
bool invoke_name(void* function, Name& name, const StringHeader& text, Name*& returned) noexcept {
    __try {
        returned = reinterpret_cast<NameConversion>(function)(&name, &text);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
bool invoke_add(void* function, void* table, Name name, const void* source) noexcept {
    __try {
        reinterpret_cast<AddRow>(function)(table, name, source);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
bool invoke_remove(void* function, void* table, Name name) noexcept {
    __try {
        reinterpret_cast<RemoveRow>(function)(table, name);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

class NativeValues final : public ValueOperations {
    std::uintptr_t base_{};
    std::uint32_t size_{};
    std::uint64_t thread_{};
    bool matching_{};
    bool admitted() const noexcept { return matching_ && thread_ && GetCurrentThreadId() == thread_; }
    bool executable(const void* pointer) const noexcept {
        const auto at = reinterpret_cast<std::uintptr_t>(pointer);
        MemoryRegion region{};
        return admitted() && at >= base_ && at - base_ < size_ && platform::query_region(pointer, region) &&
               region.executable;
    }
    void* entry(std::uintptr_t rva, std::string_view expected) const noexcept {
        if (rva >= size_ || expected.empty() || expected.size() % 2 || expected.size() > 2048 ||
            expected.size() / 2 > size_ - rva)
            return nullptr;
        auto* address = reinterpret_cast<void*>(base_ + rva);
        std::array<std::uint8_t, 1024> bytes{};
        if (!executable(address) || !safe_copy(address, bytes.data(), expected.size() / 2))
            return nullptr;
        const auto digit = [](char c) -> unsigned {
            return c <= '9' ? unsigned(c - '0') : unsigned(c - 'a' + 10);
        };
        for (std::size_t i = 0; i < expected.size() / 2; ++i)
            if (bytes[i] != digit(expected[i * 2]) * 16 + digit(expected[i * 2 + 1]))
                return nullptr;
        return address;
    }
    void* slot(void* object, std::ptrdiff_t offset) const noexcept {
        if (!admitted())
            return nullptr;
        const auto table = safe_read<void*>(object).value_or(nullptr);
        const auto function = table ? safe_read_at<void*>(table, offset).value_or(nullptr) : nullptr;
        return executable(function) ? function : nullptr;
    }
    bool structure_call(bool initialize, void* expected, void* type, void* value,
                        std::int32_t count) noexcept {
        const auto layout = structure_lifecycle(type);
        return layout && value && count >= 0 && expected &&
               expected == (initialize ? layout->initialize : layout->destroy) &&
               invoke_structure(expected, type, value, count);
    }
    bool property_call(bool initialize, void* expected, void* property, void* value) noexcept {
        const auto layout = property_lifecycle(property);
        return layout && value && expected &&
               expected == (initialize ? layout->initialize : layout->destroy) &&
               invoke_property(expected, property, value);
    }
    void* table_entry(void* table, bool add) const noexcept {
        const auto expected = add ? entry(build::Values::add_rva, build::Values::add_bytes)
                                  : entry(build::Values::remove_rva, build::Values::remove_bytes);
        return expected && slot(table, (add ? build::Values::table_add_slot
                                            : build::Values::table_remove_slot)) == expected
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
            entry(build::Values::name_rva, build::Values::name_bytes);
        return {managed && entry(build::Values::add_rva, build::Values::add_bytes) &&
                    entry(build::Values::remove_rva, build::Values::remove_bytes),
                managed};
    }
    NativeValues(std::uint8_t* base, std::uint32_t timestamp, std::uint32_t size,
                 std::uint64_t thread) noexcept
        : base_(reinterpret_cast<std::uintptr_t>(base)), size_(size), thread_(thread),
          matching_(base && timestamp == build::Image::timestamp && size == build::Image::image_size &&
                    base_ <= std::numeric_limits<std::uintptr_t>::max() - size) {}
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
        const auto regular = entry(build::Values::initialize_rva, build::Values::initialize_bytes),
                   user = entry(build::Values::user_initialize_rva, build::Values::user_initialize_bytes);
        const auto destructor = entry(build::Values::destroy_rva, build::Values::destroy_bytes);
        if (!initialize || !destroy || !destructor || (initialize != regular && initialize != user) ||
            destroy != destructor)
            return std::nullopt;
        const auto aligned = (std::size_t(size) + alignment - 1) & ~std::size_t(alignment - 1);
        return ValueLifecycle{initialize, destroy, aligned, std::uint32_t(alignment)};
    }
    std::optional<ValueLifecycle> property_lifecycle(void* property) noexcept override {
        if (!admitted())
            return std::nullopt;
        const auto width =
            safe_read_at<std::int32_t>(property, build::Objects::property_header.element_size).value_or(0);
        const auto count =
            safe_read_at<std::int32_t>(property, build::Objects::property_header.array_dim).value_or(0);
        const auto initialize = slot(property, build::Values::property_initialize_slot),
                   destroy = slot(property, build::Values::property_destroy_slot),
                   align = slot(property, build::Values::property_alignment_slot);
        std::int32_t alignment{};
        if (width <= 0 || count <= 0 ||
            std::size_t(width) > std::numeric_limits<std::size_t>::max() / std::size_t(count) ||
            !initialize || !destroy || !align || !invoke_alignment(align, property, alignment) ||
            alignment <= 0 || (alignment & (alignment - 1)))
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
    bool copy_structure(void* type, void* dest, const void* source) noexcept override {
        const auto function = entry(build::Values::copy_rva, build::Values::copy_bytes);
        return function && invoke_copy(function, type, dest, source, 1);
    }
    bool identical_structure(void* type, const void* a, const void* b, bool& result) noexcept override {
        const auto function = entry(build::Values::identical_rva, build::Values::identical_bytes);
        return function && invoke_identical(function, type, a, b, result);
    }
    bool copy_property(void* property, void* dest, const void* source, std::int32_t count) noexcept override {
        const auto function = slot(property, build::Values::property_copy_slot);
        return function && count > 0 && invoke_copy(function, property, dest, source, count);
    }
    bool identical_property(void* property, const void* a, const void* b, bool& result) noexcept override {
        const auto function = slot(property, build::Values::property_identical_slot);
        return function && invoke_identical(function, property, a, b, result);
    }
    bool export_property(void* property, StringHeader& out, const void* source,
                         void* owner) noexcept override {
        const auto function = slot(property, build::Values::property_export_slot);
        return function && invoke_export(function, property, out, source, owner);
    }
    bool import_property(void* property, const char16_t* input, void* dest, void* owner,
                         ImportDiagnostic& diagnostic, const char16_t*& cursor) noexcept override {
        const auto function = entry(build::Values::import_rva, build::Values::import_bytes);
        if (!function || !slot(property, build::Values::property_import_slot))
            return false;
        ErrorDevice errors;
        errors.vtable = sink_vtable();
        const bool returned = invoke_import(function, property, input, dest, owner, &errors, cursor);
        diagnostic = errors.diagnostic;
        return returned;
    }
    bool make_name(const char16_t* input, std::size_t length, Name& output) noexcept override {
        const auto function = entry(build::Values::name_rva, build::Values::name_bytes);
        if (!function || !input || !length ||
            length >= std::size_t(std::numeric_limits<std::int32_t>::max()) ||
            length > std::numeric_limits<std::size_t>::max() / sizeof(char16_t) - 1)
            return false;
        try {
            std::vector<char16_t> copied(length + 1);
            if (!safe_copy(input, copied.data(), copied.size() * sizeof(char16_t)) ||
                copied.back() != u'\0' ||
                std::find(copied.begin(), copied.end() - 1, u'\0') != copied.end() - 1)
                return false;

            StringHeader borrowed{copied.data(), std::int32_t(copied.size()), std::int32_t(copied.size())};
            Name name{};
            Name* returned{};
            if (!invoke_name(function, name, borrowed, returned) || returned != &name ||
                name.comparison_index <= 0)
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
        return function && invoke_add(function, table, key, source);
    }
    bool remove_row(void* table, Name key) noexcept override {
        const auto function = table_entry(table, false);
        return function && invoke_remove(function, table, key);
    }
};
}
std::unique_ptr<unreal::ValueOperations> make_value_operations(std::uint8_t* base, std::uint32_t timestamp,
                                                               std::uint32_t image_size,
                                                               std::uint64_t game_thread) {
    return std::make_unique<NativeValues>(base, timestamp, image_size, game_thread);
}
}
