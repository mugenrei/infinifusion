#include "runtime/runtime.hpp"
#include "runtime/log_queue.hpp"
#include "runtime/shared/runtime.hpp"
#include "runtime/shared/engine_services.hpp"
#include "runtime/shared/client_settings.hpp"
#include "runtime/shared/script_calls.hpp"
#include "runtime/windows/engine_bindings.hpp"
#include "runtime/windows/build_descriptor.hpp"
#ifdef INFINIFUSION_DEVELOPMENT
#include "platform/windows/native_module.hpp"
#endif
#include "platform/worker.hpp"
#include "runtime/build_profile.hpp"
#include "platform/services.hpp"
#include "unreal/engine_types.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/object_reflection.hpp"
#include "unreal/object_targets.hpp"
#include "unreal/object_inspection.hpp"
#include "unreal/engine_text.hpp"
#include "unreal/property_chain.hpp"
#include "unreal/property_path.hpp"
#include "unreal/managed_value_bridge.hpp"
#include "unreal/game_services.hpp"
#include "unreal/function_hooks.hpp"
#include "unreal/object_property_provider.hpp"
#include "unreal/sparse_containers.hpp"
#include "bootstrap/startup.hpp"
#ifdef INFINIFUSION_NATIVE_API
#include "host/api_host.hpp"
#include "host/game_services.hpp"
#include "host/object_search.hpp"
#include "formats/tbcr.hpp"
#include "formats/json.hpp"
#include "unreal/tbcr_publication.hpp"
#include "unreal/tbcr_source.hpp"
#include "unreal/tbcr_materializer.hpp"
#include "host/client_session.hpp"
#include "adapters/json/json_mods.hpp"
#include "unreal/property_import.hpp"
#include "unreal/property_text.hpp"
#include "unreal/property_numeric.hpp"
#endif

#include <Windows.h>
#include "unreal/reflected_name.hpp"
#include <intrin.h>
#include "unreal/blueprint_creation_trampoline.hpp"
#include "unreal/blueprint_template_trampoline.hpp"
#include <TlHelp32.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cerrno>
#include <charconv>
#include <chrono>
#include <cmath>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdint>
#include <cwctype>
#include <cstring>
#include <exception>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <limits>
#include <memory>
#include <mutex>
#include <optional>
#include <span>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace infinifusion {
namespace {
namespace build = infinifusion::runtime::windows::build;
using FName = infinifusion::unreal::Name;
using ObjectRegistryView = infinifusion::unreal::ObjectRegistryView;
using NativeObjectDiscovery = infinifusion::unreal::ObjectDiscovery;
using infinifusion::unreal::class_name;
using infinifusion::unreal::object_name;
using infinifusion::unreal::object_path;
using infinifusion::unreal::target_leaf_name;

using FStringHeader = infinifusion::unreal::StringHeader;

using UObjectArrayHeader = build::Objects::RegistryHeader;

struct Runtime : infinifusion::unreal::ReflectionBindings {
    std::uint64_t certified_game_thread{};
    bool on_game_thread() noexcept override {
        return certified_game_thread && infinifusion::platform::current_thread_id() == certified_game_thread;
    }
    std::optional<ObjectRegistryView> registry() override;
    std::optional<infinifusion::unreal::ObjectRecord> object(void* address) override;
    std::size_t copy_slots(const ObjectRegistryView&, std::int32_t first,
                           std::span<infinifusion::unreal::ObjectSlot> out) override;
    std::optional<infinifusion::unreal::ObjectSlot> slot(const ObjectRegistryView&,
                                                         std::int32_t index) override;
    std::string resolve_name(const FName&) override;
    const infinifusion::unreal::ReflectionLayout& reflection_layout() const noexcept override {
        return build::Objects::reflection;
    }
    infinifusion::unreal::PropertyMetadata property(void* field) override;
    bool read_memory(const void* source, std::span<std::byte> bytes) const noexcept override {
        return infinifusion::platform::safe_copy(source, bytes.data(), bytes.size());
    }
    bool class_default_layout_certified() const override;
    ImageRange main_image() const noexcept override {
        return {reinterpret_cast<std::uintptr_t>(image_base), image_size};
    }
    infinifusion::runtime::ScriptCallCertificate<build::ScriptCalls> script_call_certificate;
    bool script_bodies_routed{};
    infinifusion::core::Result<const infinifusion::unreal::ScriptCallLayout*> script_calls() override {
        if (exe_timestamp != build::Image::timestamp || image_size != build::Image::image_size)
            return infinifusion::core::make_error(infinifusion::core::ErrorCode::CapabilityUnavailable,
                                                  "the script VM is certified for another game build");
        return script_call_certificate.get(reinterpret_cast<std::uintptr_t>(image_base), script_bodies_routed);
    }
    bool mmi_postload_certified(const void* object) const noexcept override {
        const auto vtable = infinifusion::platform::safe_read<void*>(object);
        return exe_timestamp == build::Image::timestamp && image_size == build::Image::image_size && vtable &&
               infinifusion::platform::safe_read_at<void*>(*vtable, build::Objects::postload_slot)
                       .value_or(nullptr) == image_base + build::Objects::default_postload_rva;
    }
    std::shared_ptr<infinifusion::unreal::FunctionDispatcher> function_dispatcher;
    std::shared_ptr<infinifusion::unreal::EngineAllocator> engine_allocator;
    std::shared_ptr<infinifusion::unreal::ObjectSerialOperation> object_serial;
    std::shared_ptr<infinifusion::unreal::ValueOperations> value_operations;
    infinifusion::unreal::FieldChainLayout field_chain_layout{build::Objects::field_chain};
    std::filesystem::path module_directory;
    std::uint8_t* image_base{};
    std::uint32_t image_size{};
    std::uint32_t exe_timestamp{};
    UObjectArrayHeader* object_array{};
    using AppendStringFn = void (*)(const FName*, FStringHeader&);
    AppendStringFn append_string{};
    std::unordered_map<std::uint64_t, std::string> fname_cache;
};

using PropertyInfo = infinifusion::unreal::PropertyMetadata;
using infinifusion::unreal::find_row;
using infinifusion::unreal::friendly_property_name;
using infinifusion::unreal::is_asset_class;
using infinifusion::unreal::is_script_message_asset;
using infinifusion::unreal::match_property;
using infinifusion::unreal::resolve_leaf;
using infinifusion::unreal::ResolvedLeaf;
using infinifusion::unreal::slot_allocated;
using infinifusion::unreal::sparse_header_valid;
using infinifusion::unreal::SparseContainerHeader;

struct RuntimeLog {
    infinifusion::runtime::LogQueue queue;
    std::ofstream file;
    std::unique_ptr<infinifusion::platform::Worker> worker;
};

std::atomic<RuntimeLog*> g_runtime_log{};
bool g_debug_logging{};
using GameEngineTickFn = void(__fastcall*)(void*, float, std::uint8_t);

struct TickHookState {
    GameEngineTickFn original{};
    void* target{};
    std::array<std::uint8_t, build::Tick::prologue.size()> original_bytes{};
};
TickHookState g_tick_hook;

std::string utc_timestamp(bool filename_safe = false) {
    SYSTEMTIME st{};
    GetSystemTime(&st);
    char buffer[64]{};
    if (filename_safe) {
        std::snprintf(buffer, sizeof(buffer), "%04u%02u%02uT%02u%02u%02u.%03uZ", st.wYear, st.wMonth, st.wDay,
                      st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    } else {
        std::snprintf(buffer, sizeof(buffer), "%04u-%02u-%02uT%02u:%02u:%02u.%03uZ", st.wYear, st.wMonth,
                      st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    }
    return buffer;
}

void log_line(std::string_view level, std::string_view message) {
    if (!infinifusion::runtime::log_enabled(level, g_debug_logging, message))
        return;
    auto* sink = g_runtime_log.load(std::memory_order_acquire);
    if (!sink)
        return;
    try {
        std::string record = '[' + utc_timestamp() + "] [";
        record.append(level).append("] ").append(message).push_back('\n');
        sink->queue.push(std::move(record));
    } catch (...) {
        sink->queue.lost();
    }
}

std::string narrow(const std::wstring_view value) {
    if (value.empty()) {
        return {};
    }
    const int required = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, value.data(),
                                             static_cast<int>(value.size()), nullptr, 0, nullptr, nullptr);
    if (required <= 0) {
        return {};
    }
    std::string result(static_cast<std::size_t>(required), '\0');
    WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, value.data(), static_cast<int>(value.size()),
                        result.data(), required, nullptr, nullptr);
    return result;
}

std::wstring widen(const std::string_view value) {
    if (value.empty())
        return {};
    const int required = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value.data(),
                                             static_cast<int>(value.size()), nullptr, 0);
    if (required <= 0)
        return {};
    std::wstring result(static_cast<std::size_t>(required), L'\0');
    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value.data(), static_cast<int>(value.size()),
                            result.data(), required) != required)
        return {};
    return result;
}

std::wstring trim(std::wstring value) {
    const auto is_space = [](wchar_t c) {
        return c == L' ' || c == L'\t' || c == L'\r' || c == L'\n';
    };
    while (!value.empty() && is_space(value.front())) {
        value.erase(value.begin());
    }
    while (!value.empty() && is_space(value.back())) {
        value.pop_back();
    }
    return value;
}

std::wstring lower(std::wstring value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](wchar_t c) { return static_cast<wchar_t>(towlower(c)); });
    return value;
}

std::wstring read_ini_string(const std::filesystem::path& ini, const wchar_t* section, const wchar_t* key,
                             const wchar_t* fallback) {
    std::array<wchar_t, 32768> buffer{};
    GetPrivateProfileStringW(section, key, fallback, buffer.data(), static_cast<DWORD>(buffer.size()),
                             ini.c_str());
    return buffer.data();
}

int parse_reload_virtual_key(const std::wstring& raw, std::string& label) {
    const auto value = trim(raw);
    if (value.empty())
        return VK_F6;
    for (int key = VK_F1; key <= VK_F24; ++key) {
        const auto expected = L"F" + std::to_wstring(key - VK_F1 + 1);
        if (_wcsicmp(value.c_str(), expected.c_str()) == 0) {
            label = narrow(expected);
            return key;
        }
    }
    struct NamedKey {
        const wchar_t* name;
        int value;
    };
    constexpr NamedKey named_keys[] = {{L"Insert", VK_INSERT}, {L"Home", VK_HOME},     {L"End", VK_END},
                                       {L"PageUp", VK_PRIOR},  {L"PageDown", VK_NEXT}, {L"Pause", VK_PAUSE}};
    for (const auto& named : named_keys) {
        if (_wcsicmp(value.c_str(), named.name) == 0) {
            label = narrow(named.name);
            return named.value;
        }
    }
    wchar_t* end{};
    errno = 0;
    const auto numeric = std::wcstoul(value.c_str(), &end, 10);
    if (errno == 0 && end != value.c_str() && *end == L'\0' && numeric > 0 && numeric <= 255) {
        label = std::to_string(numeric);
        return static_cast<int>(numeric);
    }
    label = "F6";
    return VK_F6;
}

using infinifusion::platform::is_readable_range;
using infinifusion::platform::is_writable_range;
using infinifusion::platform::safe_copy;
using infinifusion::platform::safe_read;
using infinifusion::platform::safe_read_at;
using infinifusion::platform::write_bytes_safely;

std::string json_quote(std::string_view value) {
    std::string out;
    out.reserve(value.size() + 2);
    out.push_back('"');
    for (const unsigned char c : value) {
        switch (c) {
        case '"':
            out += "\\\"";
            break;
        case '\\':
            out += "\\\\";
            break;
        case '\b':
            out += "\\b";
            break;
        case '\f':
            out += "\\f";
            break;
        case '\n':
            out += "\\n";
            break;
        case '\r':
            out += "\\r";
            break;
        case '\t':
            out += "\\t";
            break;
        default:
            if (c < 0x20) {
                char buffer[8]{};
                std::snprintf(buffer, sizeof(buffer), "\\u%04x", c);
                out += buffer;
            } else {
                out.push_back(static_cast<char>(c));
            }
            break;
        }
    }
    out.push_back('"');
    return out;
}

std::string hex_value(std::uintptr_t value) {
    std::ostringstream stream;
    stream << "0x" << std::hex << std::uppercase << value;
    return stream.str();
}

std::string raw_hex(const void* address, std::size_t size) {
    constexpr std::size_t kRawLimit = 512;
    const auto to_read = std::min(size, kRawLimit);
    std::vector<std::uint8_t> bytes(to_read);
    if (to_read == 0 || !safe_copy(address, bytes.data(), to_read)) {
        return {};
    }
    static constexpr char kHex[] = "0123456789ABCDEF";
    std::string result;
    result.resize(to_read * 2);
    for (std::size_t i = 0; i < to_read; ++i) {
        result[i * 2] = kHex[bytes[i] >> 4];
        result[i * 2 + 1] = kHex[bytes[i] & 0x0F];
    }
    return result;
}

std::string read_fstring(const void* address) {
    const auto header = safe_read<FStringHeader>(address);
    if (!header || header->num <= 0 || header->max < header->num || !header->data) {
        return {};
    }
    const auto count = static_cast<std::size_t>(header->num);
    if (count > std::numeric_limits<std::size_t>::max() / sizeof(char16_t) ||
        !is_readable_range(header->data, count * sizeof(char16_t)))
        return {};
    std::vector<char16_t> contents(count);
    if (!safe_copy(header->data, contents.data(), contents.size() * sizeof(char16_t))) {
        return {};
    }
    std::size_t length = contents.size();
    if (length > 0 && contents.back() == u'\0') {
        --length;
    }
    return infinifusion::unreal::utf16_to_utf8(std::u16string_view(contents.data(), length));
}

bool call_append_string_safely(Runtime::AppendStringFn function, const FName* input,
                               FStringHeader* destination) noexcept {
    __try {
        function(input, *destination);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

std::string fname_to_string(Runtime& runtime, const FName& name) {
    const auto cache_key =
        (static_cast<std::uint64_t>(name.number) << 32) | static_cast<std::uint32_t>(name.comparison_index);
    if (const auto it = runtime.fname_cache.find(cache_key); it != runtime.fname_cache.end()) {
        return it->second;
    }
    if (!runtime.append_string || name.comparison_index < 0) {
        return {};
    }

    std::array<char16_t, 2048> buffer{};
    FStringHeader output{buffer.data(), 0, static_cast<std::int32_t>(buffer.size())};
    const bool succeeded = call_append_string_safely(runtime.append_string, &name, &output);
    if (!succeeded || output.num < 0 || output.num > output.max || !output.data) {
        return {};
    }

    std::string result;
    if (output.data == buffer.data()) {
        if (static_cast<std::size_t>(output.num) > buffer.size())
            return {};
        std::size_t length = static_cast<std::size_t>(output.num);
        if (length > 0 && buffer[length - 1] == u'\0') {
            --length;
        }
        result = infinifusion::unreal::utf16_to_utf8(std::u16string_view(buffer.data(), length));
    } else {
        result = read_fstring(&output);
    }
    if (!result.empty()) {
        runtime.fname_cache.emplace(cache_key, result);
    }
    return result;
}

std::string Runtime::resolve_name(const FName& value) {
    return fname_to_string(*this, value);
}

std::optional<infinifusion::unreal::ObjectRecord> Runtime::object(void* address) {
    struct Header {
        void* vptr;
        std::uint32_t flags;
        std::int32_t index;
        void* klass;
        FName name;
        void* outer;
    };
    static_assert(sizeof(Header) == 0x28 && offsetof(Header, name) == 0x18 &&
                  offsetof(Header, outer) == 0x20);
    const auto value = safe_read<Header>(address);
    if (!value)
        return std::nullopt;
    return infinifusion::unreal::ObjectRecord{value->flags, value->index, value->klass, value->name,
                                              value->outer};
}

std::string field_class_name(Runtime& runtime, const void* field) {
    const auto field_class = safe_read_at<void*>(field, 0x08);
    if (!field_class || !*field_class) {
        return {};
    }
    const auto name = safe_read<FName>(*field_class);
    return name ? fname_to_string(runtime, *name) : std::string{};
}

using infinifusion::unreal::visit_property_names;

PropertyInfo inspect_property(Runtime& runtime, void* property) {
    PropertyInfo info;
    info.address = property;
    constexpr auto layout = build::Objects::property_header;
    const auto header = safe_read<std::array<std::uint8_t, layout.extent>>(property);
    if (!header)
        return info;
    const auto decoded = infinifusion::unreal::decode_property_header(*header, layout);
    if (!decoded)
        return info;
    auto* field_class = reinterpret_cast<void*>(static_cast<std::uintptr_t>(decoded->field_class));
    if (field_class)
        if (const auto type_name = safe_read<FName>(field_class))
            info.type = fname_to_string(runtime, *type_name);
    const FName name{decoded->name_index, decoded->name_number};
    info.name = fname_to_string(runtime, name);
    info.array_dim = decoded->array_dim;
    info.element_size = decoded->element_size;
    info.flags = decoded->flags;
    info.offset = decoded->offset;
    return info;
}

infinifusion::unreal::PropertyMetadata Runtime::property(void* field) {
    return inspect_property(*this, field);
}

std::vector<std::int32_t> parse_pattern(std::string_view pattern) {
    std::vector<std::int32_t> bytes;
    for (std::size_t i = 0; i < pattern.size();) {
        while (i < pattern.size() && pattern[i] == ' ')
            ++i;
        if (i >= pattern.size())
            break;
        if (pattern[i] == '?') {
            bytes.push_back(-1);
            while (i < pattern.size() && pattern[i] == '?')
                ++i;
            continue;
        }
        if (i + 1 >= pattern.size())
            break;
        const auto hex_digit = [](char c) -> int {
            if (c >= '0' && c <= '9')
                return c - '0';
            if (c >= 'a' && c <= 'f')
                return c - 'a' + 10;
            if (c >= 'A' && c <= 'F')
                return c - 'A' + 10;
            return -1;
        };
        const int high = hex_digit(pattern[i]);
        const int low_digit = hex_digit(pattern[i + 1]);
        if (high < 0 || low_digit < 0)
            break;
        bytes.push_back((high << 4) | low_digit);
        i += 2;
    }
    return bytes;
}

std::vector<std::uint8_t*> scan_pattern(std::uint8_t* base, std::size_t image_size, std::string_view pattern,
                                        std::size_t max_matches) {
    const auto bytes = parse_pattern(pattern);
    std::vector<std::uint8_t*> matches;
    if (!base || bytes.empty() || image_size < bytes.size()) {
        return matches;
    }

    std::uintptr_t cursor = reinterpret_cast<std::uintptr_t>(base);
    const auto image_end = cursor + image_size;
    while (cursor < image_end && matches.size() < max_matches) {
        MEMORY_BASIC_INFORMATION mbi{};
        if (VirtualQuery(reinterpret_cast<void*>(cursor), &mbi, sizeof(mbi)) != sizeof(mbi))
            break;
        const auto region_begin = std::max(cursor, reinterpret_cast<std::uintptr_t>(mbi.BaseAddress));
        const auto region_end =
            std::min(image_end, reinterpret_cast<std::uintptr_t>(mbi.BaseAddress) + mbi.RegionSize);
        const DWORD readable = PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ |
                               PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
        if (mbi.State == MEM_COMMIT && (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) == 0 &&
            (mbi.Protect & readable) != 0 && region_end > region_begin &&
            region_end - region_begin >= bytes.size()) {
            auto* region = reinterpret_cast<std::uint8_t*>(region_begin);
            const auto length = static_cast<std::size_t>(region_end - region_begin);
            for (std::size_t i = 0; i + bytes.size() <= length && matches.size() < max_matches; ++i) {
                bool found = true;
                for (std::size_t j = 0; j < bytes.size(); ++j) {
                    if (bytes[j] >= 0 && region[i + j] != static_cast<std::uint8_t>(bytes[j])) {
                        found = false;
                        break;
                    }
                }
                if (found)
                    matches.push_back(region + i);
            }
        }
        if (region_end <= cursor)
            break;
        cursor = region_end;
    }
    return matches;
}

std::uint8_t* relative_target(std::uint8_t* displacement_address) {
    const auto displacement = safe_read<std::int32_t>(displacement_address);
    return displacement ? displacement_address + sizeof(std::int32_t) + *displacement : nullptr;
}

bool read_pe_metadata(Runtime& runtime) {
    const auto dos = safe_read<IMAGE_DOS_HEADER>(runtime.image_base);
    if (!dos || dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew <= 0)
        return false;
    const auto* nt_address = runtime.image_base + dos->e_lfanew;
    const auto signature = safe_read<DWORD>(nt_address);
    const auto file_header = safe_read<IMAGE_FILE_HEADER>(nt_address + sizeof(DWORD));
    const auto optional =
        safe_read<IMAGE_OPTIONAL_HEADER64>(nt_address + sizeof(DWORD) + sizeof(IMAGE_FILE_HEADER));
    if (!signature || *signature != IMAGE_NT_SIGNATURE || !file_header || !optional ||
        optional->Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC)
        return false;
    runtime.exe_timestamp = file_header->TimeDateStamp;
    runtime.image_size = optional->SizeOfImage;
    return runtime.image_size > 0;
}

bool resolve_runtime(Runtime& runtime) {
    const auto gobject_matches =
        scan_pattern(runtime.image_base, runtime.image_size, build::Objects::registry_pattern, 512);
    for (auto* match : gobject_matches) {
        auto* candidate = relative_target(match + 3);
        const auto rva = reinterpret_cast<std::uintptr_t>(candidate) -
                         reinterpret_cast<std::uintptr_t>(runtime.image_base);
        if (candidate && rva < runtime.image_size && (rva % alignof(void*)) == 0) {
            runtime.object_array = reinterpret_cast<UObjectArrayHeader*>(candidate);
            break;
        }
    }

    const auto append_matches =
        scan_pattern(runtime.image_base, runtime.image_size, build::Objects::append_string_pattern, 16);
    if (!append_matches.empty()) {
        auto* candidate = relative_target(append_matches.front() + 6);
        const auto rva = reinterpret_cast<std::uintptr_t>(candidate) -
                         reinterpret_cast<std::uintptr_t>(runtime.image_base);
        if (candidate && rva < runtime.image_size) {
            runtime.append_string = reinterpret_cast<Runtime::AppendStringFn>(candidate);
        }
    }

    if ((!runtime.object_array || !runtime.append_string) &&
        runtime.exe_timestamp == build::Image::timestamp && runtime.image_size == build::Image::image_size) {
        log_line("WARN", "One or more signatures failed; using fingerprint-gated SMTVV build 17140961 RVAs.");
        if (!runtime.object_array)
            runtime.object_array =
                reinterpret_cast<UObjectArrayHeader*>(runtime.image_base + build::Objects::registry_rva);
        if (!runtime.append_string)
            runtime.append_string = reinterpret_cast<Runtime::AppendStringFn>(
                runtime.image_base + build::Objects::append_string_rva);
    }

    if (!runtime.object_array || !runtime.append_string) {
        log_line("ERROR", "Could not resolve GUObjectArray and FName::AppendString.");
        return false;
    }
    std::ostringstream message;
    message << "Resolved GUObjectArray RVA "
            << hex_value(reinterpret_cast<std::uintptr_t>(runtime.object_array) -
                         reinterpret_cast<std::uintptr_t>(runtime.image_base))
            << ", FName::AppendString RVA "
            << hex_value(reinterpret_cast<std::uintptr_t>(runtime.append_string) -
                         reinterpret_cast<std::uintptr_t>(runtime.image_base))
            << ", pattern matches=" << gobject_matches.size() << '/' << append_matches.size();
    log_line("INFO", message.str());
    return true;
}

bool wait_for_objects(Runtime& runtime, std::uint32_t timeout_ms) {
    const auto deadline = GetTickCount64() + timeout_ms;
    while (GetTickCount64() < deadline) {
        const auto header = safe_read<UObjectArrayHeader>(runtime.object_array);
        if (header && reinterpret_cast<void**>(header->chunks) && header->num_elements > 0 &&
            header->num_elements <= header->max_elements && header->num_chunks > 0 &&
            header->num_chunks <= header->max_chunks) {
            const auto none = fname_to_string(runtime, FName{});
            if (!none.empty()) {
                std::ostringstream message;
                message << "UE runtime ready with " << header->num_elements
                        << " UObjects and FName[0]=" << none;
                log_line("INFO", message.str());
                return true;
            }
        }
        Sleep(250);
    }
    log_line("ERROR", "Timed out waiting for GUObjectArray/FName readiness.");
    return false;
}

void* object_at(Runtime& runtime, std::int32_t index) {
    const auto header = safe_read<UObjectArrayHeader>(runtime.object_array);
    if (!header || !reinterpret_cast<void**>(header->chunks) || index < 0 || index >= header->num_elements)
        return nullptr;
    const auto chunk_index = index / build::Objects::elements_per_chunk;
    const auto within_chunk = index % build::Objects::elements_per_chunk;
    if (chunk_index < 0 || chunk_index >= header->num_chunks)
        return nullptr;
    const auto chunk =
        safe_read<void*>(reinterpret_cast<void**>(header->chunks) + chunk_index).value_or(nullptr);
    if (!chunk)
        return nullptr;
    return safe_read<void*>(reinterpret_cast<const std::uint8_t*>(chunk) +
                            static_cast<std::size_t>(within_chunk) * build::Objects::item_size)
        .value_or(nullptr);
}

std::optional<ObjectRegistryView> Runtime::registry() {
    const auto header = safe_read<UObjectArrayHeader>(object_array);
    if (!header || !reinterpret_cast<void**>(header->chunks) || header->num_elements < 0 ||
        header->num_elements > header->max_elements || header->num_chunks <= 0 ||
        header->num_chunks > header->max_chunks ||
        static_cast<std::uint64_t>(header->num_elements) >
            static_cast<std::uint64_t>(header->num_chunks) * build::Objects::elements_per_chunk)
        return std::nullopt;
    ObjectRegistryView view;
    view.header = {reinterpret_cast<void**>(header->chunks), header->max_elements, header->num_elements,
                   header->max_chunks, header->num_chunks};
    const auto chunks = static_cast<std::size_t>(header->num_chunks);

    if (chunks > std::numeric_limits<std::size_t>::max() / sizeof(void*))
        return std::nullopt;
    view.chunks.resize(chunks);
    if (!safe_copy(reinterpret_cast<void**>(header->chunks), view.chunks.data(), chunks * sizeof(void*)))
        return std::nullopt;
    return view;
}
std::optional<infinifusion::unreal::ObjectSlot> Runtime::slot(const ObjectRegistryView& view,
                                                              std::int32_t index) {
    if (index < 0 || index >= view.header.num_elements)
        return std::nullopt;
    const auto chunk_index = static_cast<std::size_t>(index / build::Objects::elements_per_chunk);
    if (chunk_index >= view.chunks.size() || !view.chunks[chunk_index])
        return std::nullopt;
    const auto live = safe_read<UObjectArrayHeader>(object_array);
    if (!live || reinterpret_cast<void**>(live->chunks) != view.header.objects ||
        index >= live->num_elements || live->num_chunks <= 0 ||
        chunk_index >= static_cast<std::size_t>(live->num_chunks) ||
        safe_read<void*>(reinterpret_cast<void**>(live->chunks) + chunk_index).value_or(nullptr) !=
            view.chunks[chunk_index])
        return std::nullopt;
    using Slot = build::Objects::Slot;
    static_assert(sizeof(Slot) == 0x18 && offsetof(Slot, serial) == 0x10);
    const auto* address = static_cast<const std::uint8_t*>(view.chunks[chunk_index]) +
                          (index % build::Objects::elements_per_chunk) * build::Objects::item_size;
    const auto value = safe_read<Slot>(address);
    if (!value)
        return std::nullopt;
    return infinifusion::unreal::ObjectSlot{value->object, value->flags, value->serial};
}
std::size_t Runtime::copy_slots(const ObjectRegistryView& view, std::int32_t first,
                                std::span<infinifusion::unreal::ObjectSlot> out) {
    if (out.empty() || first < 0 || first >= view.header.num_elements)
        return 0;
    const auto chunk_index = static_cast<std::size_t>(first / build::Objects::elements_per_chunk);
    if (chunk_index >= view.chunks.size() || !view.chunks[chunk_index])
        return 0;
    const auto within = static_cast<std::size_t>(first % build::Objects::elements_per_chunk);
    const auto count =
        std::min({out.size(), static_cast<std::size_t>(build::Objects::elements_per_chunk) - within,
                  static_cast<std::size_t>(view.header.num_elements - first)});

    const auto live = safe_read<UObjectArrayHeader>(object_array);
    if (!live || reinterpret_cast<void**>(live->chunks) != view.header.objects || live->num_elements < 0 ||
        static_cast<std::uint64_t>(first) + count > static_cast<std::uint64_t>(live->num_elements) ||
        live->num_chunks <= 0 || chunk_index >= static_cast<std::size_t>(live->num_chunks) ||
        safe_read<void*>(reinterpret_cast<void**>(live->chunks) + chunk_index).value_or(nullptr) !=
            view.chunks[chunk_index])
        return 0;
    using Slot = build::Objects::Slot;
    std::vector<Slot> items(count);

    if (!safe_copy(static_cast<const std::uint8_t*>(view.chunks[chunk_index]) +
                       within * build::Objects::item_size,
                   items.data(), count * sizeof(Slot)))
        return 0;
    for (std::size_t i = 0; i < count; ++i)
        out[i] = {items[i].object, items[i].flags, items[i].serial};
    return count;
}

#ifdef INFINIFUSION_NATIVE_API

bool certified_class_default_layout(const Runtime& runtime) {
    constexpr auto& code = build::Objects::cdo_schema_bytes;
    std::array<std::uint8_t, code.size()> live{};
    return runtime.exe_timestamp == build::Image::timestamp &&
           runtime.image_size == build::Image::image_size &&
           safe_copy(runtime.image_base + build::Objects::cdo_schema_rva, live.data(), live.size()) &&
           live == code;
}
bool Runtime::class_default_layout_certified() const {
    return certified_class_default_layout(*this);
}
#include "runtime/windows/native_entry_hook.inc"
using EngineAllocator = infinifusion::unreal::EngineAllocator;
using ManagedValueBridge = infinifusion::unreal::ManagedValueBridge;
#include "runtime/windows/blueprint_template_boundary.inc"
#ifdef INFINIFUSION_DEVELOPMENT
#include "runtime/windows/blueprint_creation_probe.inc"
#endif
#ifdef INFINIFUSION_DEVELOPMENT
#include "runtime/windows/table_engine_probe.inc"
#endif
#include "runtime/windows/asset_load_hook.inc"
#ifdef INFINIFUSION_DEVELOPMENT
#include "runtime/windows/nkm_provider.inc"
#endif
#include "runtime/windows/api_runtime.inc"
#include "runtime/windows/unit_cap_hook.inc"
#include "runtime/windows/script_body_hook.inc"
#include "runtime/windows/unite_parser_hook.inc"
#include "runtime/windows/code_sites.inc"
#include "runtime/windows/stat_item_hook.inc"
#endif

void __fastcall game_engine_tick_hook(void* engine, float delta_seconds, std::uint8_t idle_mode) {
    static thread_local bool inside_hook{};
    if (!inside_hook) {
        inside_hook = true;
#ifdef INFINIFUSION_NATIVE_API
        native_api_tick_guarded();
#endif
        inside_hook = false;
    }
    g_tick_hook.original(engine, delta_seconds, idle_mode);
}

DWORD find_main_thread_id(DWORD fallback) {
    DWORD result = fallback;
    ULONGLONG earliest = std::numeric_limits<ULONGLONG>::max();
    const DWORD process_id = GetCurrentProcessId();
    const DWORD current_thread_id = GetCurrentThreadId();
    const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
        return result;
    THREADENTRY32 entry{.dwSize = sizeof(entry)};
    if (Thread32First(snapshot, &entry)) {
        do {
            if (entry.th32OwnerProcessID != process_id)
                continue;
            HANDLE thread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, entry.th32ThreadID);
            if (!thread)
                continue;
            FILETIME creation{}, exit{}, kernel{}, user{};
            if (GetThreadTimes(thread, &creation, &exit, &kernel, &user)) {
                ULARGE_INTEGER value{};
                value.LowPart = creation.dwLowDateTime;
                value.HighPart = creation.dwHighDateTime;
                if (value.QuadPart < earliest) {
                    earliest = value.QuadPart;
                    result = entry.th32ThreadID;
                }
            }
            CloseHandle(thread);
        } while (Thread32Next(snapshot, &entry));
    }
    CloseHandle(snapshot);
    return result == current_thread_id && fallback != 0 ? fallback : result;
}

bool install_game_engine_tick_hook(Runtime& runtime) {
    auto matches = scan_pattern(runtime.image_base, runtime.image_size, build::Tick::pattern, 8);
    std::uint8_t* target = matches.size() == 1 ? matches.front() : nullptr;
    if (!target && runtime.exe_timestamp == build::Image::timestamp &&
        runtime.image_size == build::Image::image_size) {
        target = runtime.image_base + build::Tick::rva;
        log_line("WARN", "UGameEngine::Tick signature was not unique; using the "
                         "fingerprint-gated build 17140961 RVA.");
    }
    if (!target || !safe_copy(target, g_tick_hook.original_bytes.data(), g_tick_hook.original_bytes.size()) ||
        !std::equal(build::Tick::prologue.begin(), build::Tick::prologue.end(),
                    g_tick_hook.original_bytes.begin())) {
        log_line("ERROR", "Refusing to hook UGameEngine::Tick because its verified "
                          "17-byte prologue does not match this build.");
        return false;
    }

    const auto rva = static_cast<std::uintptr_t>(target - runtime.image_base);
    auto* trampoline = prologue_trampoline(runtime, rva, build::Tick::prologue);
    if (!trampoline) {
        log_line("ERROR", "Could not build the game-tick trampoline.");
        return false;
    }

    auto retained_runtime = std::make_unique<Runtime>(runtime);
    auto hook = std::make_unique<CertifiedEntryHook>(
        *retained_runtime, "UGameEngine::Tick", rva, build::Tick::prologue, rva, build::Tick::prologue,
        trampoline, reinterpret_cast<void*>(&game_engine_tick_hook));
    g_tick_hook.target = target;
    g_tick_hook.original = reinterpret_cast<GameEngineTickFn>(trampoline);
    if (!hook->install()) {
        g_tick_hook.original = nullptr;
        g_tick_hook.target = nullptr;
        VirtualFree(trampoline, 0, MEM_RELEASE);
        return false;
    }
    retained_runtime.release();
    hook.release();

    std::ostringstream message;
    message << "Installed verified UGameEngine::Tick trampoline at RVA "
            << hex_value(reinterpret_cast<std::uintptr_t>(target) -
                         reinterpret_cast<std::uintptr_t>(runtime.image_base))
            << "; signature_matches=" << matches.size()
            << ". This once-per-frame callback runs the shared API executor.";
    log_line("INFO", message.str());
    return true;
}

std::filesystem::path module_path(HMODULE module) {
    std::wstring buffer(32768, L'\0');
    const DWORD length = GetModuleFileNameW(module, buffer.data(), static_cast<DWORD>(buffer.size()));
    if (length == 0 || length >= buffer.size())
        return {};
    buffer.resize(length);
    return std::filesystem::path(buffer);
}

std::filesystem::path executable_path() {
    return module_path(nullptr);
}

std::int32_t row_count(const SparseContainerHeader& map) {
    return sparse_header_valid(map) ? map.num_slots - map.num_free_indices : -1;
}

void run_impl(HMODULE self_module, DWORD bootstrap_thread_id, StartupAdmission* admission) {
    Runtime runtime;
    const auto self_path = module_path(self_module);
    runtime.module_directory = self_path.parent_path();
    const auto exe = executable_path();
    if (_wcsicmp(exe.filename().c_str(), L"SMT5V-Win64-Shipping.exe") != 0) {
        OutputDebugStringW(L"Infinifusion: host executable is not SMT5V-Win64-Shipping.exe; "
                           L"runtime disabled.\n");
        return;
    }

    infinifusion::runtime::ClientSettings client_defaults;
    client_defaults.api_enabled = true;
    client_defaults.overlay_enabled = true;
    client_defaults.mods_directory = L"../../Content/Paks/~mods/Infinifusion";
    client_defaults.hot_reload = true;
    client_defaults.poll_interval_ms = 1000;
    client_defaults.reload_key = "F6";
    client_defaults.plugins_directory = L"infinifusion_plugins";
    client_defaults.lua_mods = {"*"};
    client_defaults.callback_budget_us = 1500;
    client_defaults.debug_logging = false;
    const auto client_settings_result = infinifusion::runtime::read_client_settings(
        (runtime.module_directory / L"infinifusion.ini"), client_defaults);
    const auto client_settings = client_settings_result ? client_settings_result.value() : client_defaults;
    std::string reload_key_name = client_settings.reload_key;
    const int reload_virtual_key =
        parse_reload_virtual_key(widen(client_settings.reload_key), reload_key_name);
    const auto client_paths =
        infinifusion::runtime::resolve_client_paths(client_settings, runtime.module_directory);
    g_debug_logging = client_settings_result ? client_settings.debug_logging : client_defaults.debug_logging;
    auto logger = std::make_unique<RuntimeLog>();

    std::error_code rotation_error;
    const auto previous_log = runtime.module_directory / L"infinifusion.previous.log";
    std::filesystem::remove(previous_log, rotation_error);
    rotation_error.clear();
    std::filesystem::rename(runtime.module_directory / L"infinifusion.log", previous_log, rotation_error);
    logger->file.open(runtime.module_directory / L"infinifusion.log", std::ios::binary | std::ios::trunc);
    if (logger->file) {
        infinifusion::platform::PlatformError worker_error;
        logger->worker = infinifusion::platform::Worker::start(
            [](void* context, const std::atomic<bool>& stop) noexcept {
                auto* sink = static_cast<RuntimeLog*>(context);
                try {
                    std::vector<std::string> records;

                    const auto write = [&] {
                        sink->queue.take(records);
                        for (const auto& record : records)
                            sink->file << record;
                        const auto lost = sink->queue.take_lost();
                        if (lost)
                            sink->file << '[' << utc_timestamp()
                                       << "] [ERROR] Runtime log out of memory; records lost=" << lost << '\n';
                        if (!records.empty() || lost)
                            sink->file.flush();
                    };
                    while (!stop.load(std::memory_order_acquire)) {
                        write();
                        infinifusion::platform::sleep_for(std::chrono::milliseconds(10));
                    }
                    write();
                } catch (...) {
                    OutputDebugStringW(L"Infinifusion log worker failed\n");
                }
            },
            logger.get(), {}, worker_error);
        if (logger->worker)
            g_runtime_log.store(logger.release(), std::memory_order_release);
        else
            OutputDebugStringW(L"Infinifusion log worker could not start\n");
    }
    {
        std::ostringstream message;
        message << "Infinifusion runtime loaded in PID " << GetCurrentProcessId() << ".";
        log_line("INFO", message.str());
    }

    {
        std::ostringstream identity;
        identity << "Profile=" << infinifusion::runtime::profile_name << " version=1.2.0 API=0x" << std::hex
                 << std::uppercase << std::setfill('0') << std::setw(8) << IF_API_VERSION
                 << " debug=" << (g_debug_logging ? "true" : "false");
        log_line("INFO", identity.str());
    }
    if (!client_settings_result)
        log_line("ERROR", "Client settings rejected; JSON/native/Lua startup stopped: " +
                              client_settings_result.error().message);
    runtime.image_base = reinterpret_cast<std::uint8_t*>(GetModuleHandleW(nullptr));
    if (!runtime.image_base || !read_pe_metadata(runtime)) {
        log_line("ERROR", "Could not read host PE metadata.");
        return;
    }
    {
        std::ostringstream message;
        message << "Host=" << narrow(exe.wstring())
                << ", base=" << hex_value(reinterpret_cast<std::uintptr_t>(runtime.image_base))
                << ", timestamp=" << hex_value(runtime.exe_timestamp)
                << ", image_size=" << hex_value(runtime.image_size);
        log_line("DEBUG", message.str());
    }

#ifdef INFINIFUSION_DEVELOPMENT
    const bool capture_enabled = client_settings.capture.enabled;
#else
    constexpr bool capture_enabled = false;
#endif
    log_line(
        admission ? "INFO" : "WARN",
        admission
            ? "Startup mode=process-import; main entry awaits hook/definition admission outside loader lock."
            : "Startup mode=uncoordinated-load; early asset publication is not guaranteed.");
#ifdef INFINIFUSION_NATIVE_API
#ifdef INFINIFUSION_DEVELOPMENT
    const bool native_api_enabled = client_settings_result.ok() && client_settings.api_enabled;
#else
    const bool native_api_enabled = client_settings_result.ok();
#endif
#else
    const bool native_api_enabled = false;
#endif
    if (!capture_enabled && !native_api_enabled) {
        log_line("INFO", "API host and read-only capture are disabled by configuration.");
        return;
    }

    if (!resolve_runtime(runtime))
        return;
    runtime.certified_game_thread = find_main_thread_id(bootstrap_thread_id);
    runtime.function_dispatcher = infinifusion::runtime::windows::make_function_dispatcher(
        runtime.image_base, runtime.exe_timestamp, runtime.image_size);
    runtime.engine_allocator = infinifusion::runtime::windows::make_engine_allocator(
        runtime.image_base, runtime.exe_timestamp, runtime.image_size,
        find_main_thread_id(bootstrap_thread_id));
    runtime.object_serial = infinifusion::runtime::windows::make_object_serial_operation(
        runtime.image_base, runtime.exe_timestamp, runtime.image_size,
        find_main_thread_id(bootstrap_thread_id));
    runtime.value_operations = infinifusion::runtime::windows::make_value_operations(
        runtime.image_base, runtime.exe_timestamp, runtime.image_size,
        find_main_thread_id(bootstrap_thread_id));
    if (admission && admission->cancelled()) {
        log_line("ERROR", "Startup admission cancelled before hook installation; runtime stopped.");
        return;
    }
#ifdef INFINIFUSION_NATIVE_API
    if (native_api_enabled || capture_enabled) {
        auto assets = std::make_unique<AssetLoadBoundary>(runtime, find_main_thread_id(bootstrap_thread_id));
        if (!assets->install()) {
            log_line("ERROR", "Shared asset boundary installation failed; API startup stopped.");
            return;
        }
        assets.release();
#ifdef INFINIFUSION_DEVELOPMENT
        const bool diagnostics =
            GetPrivateProfileIntW(L"Diagnostics", L"NkmStartupProbe", 0,
                                  (runtime.module_directory / L"infinifusion.ini").c_str()) != 0;
        if (diagnostics) {
            auto probe = std::make_unique<NkmBoundary>(runtime, true);
            if (probe->install())
                probe.release();
        }
#endif
    }
#endif
#ifdef INFINIFUSION_NATIVE_API
    if (native_api_enabled || capture_enabled) {

        auto state = std::make_unique<NativeApiRuntime>();
        state->game_thread = find_main_thread_id(bootstrap_thread_id);
        state->runtime = std::make_shared<Runtime>(runtime);
        state->callback_budget_us = client_settings.callback_budget_us;
        state->attach_engine(state->runtime, state->runtime->value_operations,
                             state->runtime->engine_allocator, state->runtime->object_serial,
                             state->runtime->function_dispatcher, log_line);
        IF_BackendInfo backend{sizeof(IF_BackendInfo), 1};
        std::memcpy(backend.platform, "windows", 8);
        const auto identity =
            "PE timestamp=" + hex_value(runtime.exe_timestamp) + " size=" + hex_value(runtime.image_size);
        std::memcpy(backend.main_image, identity.data(),
                    std::min(identity.size(), sizeof(backend.main_image) - 1));
        backend.timestamp = runtime.exe_timestamp;
        backend.image_size = runtime.image_size;
        backend.object_registry_rva = reinterpret_cast<std::uintptr_t>(runtime.object_array) -
                                      reinterpret_cast<std::uintptr_t>(runtime.image_base);
        backend.name_operation_rva = reinterpret_cast<std::uintptr_t>(runtime.append_string) -
                                     reinterpret_cast<std::uintptr_t>(runtime.image_base);
        state->host.set_backend_info(backend);
        state->object_property_timing =
            infinifusion::runtime::development_profile &&
            GetPrivateProfileIntW(L"Diagnostics", L"ObjectPropertyTiming", 0,
                                  (state->runtime->module_directory / L"infinifusion.ini").c_str()) != 0;

        state->runtime->script_bodies_routed = script_body_hook::install(*state->runtime);
        if (!state->runtime->script_bodies_routed)
            log_line("WARN", "Blueprint function body hook unavailable; unreal.function_hooks is not offered");
        if (!install_game_engine_tick_hook(*state->runtime))
            return;
        auto* installed_api = state.release();
        g_native_api.store(installed_api, std::memory_order_release);
        {
            auto boundary = std::make_unique<BlueprintTemplateBoundary>(*installed_api->runtime);
            if (boundary->install())
                boundary.release();
            else
                log_line("WARN",
                         "Blueprint template-copy boundary unavailable; early propagation is not covered");
        }
#ifdef INFINIFUSION_DEVELOPMENT
        if (GetPrivateProfileIntW(L"Diagnostics", L"BlueprintCreationProbe", 0,
                                  (runtime.module_directory / L"infinifusion.ini").c_str())) {
            auto probe = std::make_unique<BlueprintCreationProbe>(*installed_api->runtime,
                                                                  find_main_thread_id(bootstrap_thread_id));
            if (probe->install())
                probe.release();
            else
                log_line("WARN", "Blueprint creation observation unavailable; no coverage claimed");
        }
#endif
        if (!unite_parser_hook::install(*installed_api->runtime))
            log_line("WARN", "Unite table parser hook unavailable; a fresh fusion table is parsed without "
                             "republishing mod sources first");
        constexpr std::span<const infinifusion::game::CodeSite> big_cap{unit_cap_hook::UnitCap::big_cap};
        if (unit_cap_hook::install(*installed_api->runtime))
            installed_api->engine().enable_unit_caps(code_sites::certified(*installed_api->runtime, big_cap)
                                                         ? big_cap
                                                         : std::span<const infinifusion::game::CodeSite>{},
                                                     code_sites::writer(*installed_api->runtime));
        else
            log_line("WARN", "Unit stat finalization hook unavailable; smtvv.unit_cap is not offered");
        if (stat_item_hook::install(*installed_api->runtime))
            installed_api->engine().enable_stat_item_limits();
        else
            log_line("WARN", "Stat item functions unavailable; smtvv.stat_item_limit is not offered");
        installed_api->engine().enable_capacities(code_sites::certified_bindings(*installed_api->runtime),
                                                  code_sites::writer(*installed_api->runtime));
        log_line("INFO", "Infinifusion API attached; clients are being admitted before engine readiness.");
#ifdef INFINIFUSION_DEVELOPMENT
        if (native_api_enabled && installed_api->module_loader) {
            if (!installed_api->start_executable_clients(*installed_api->module_loader, client_settings,
                                                         client_paths))
                log_line("WARN", "Executable client loading is pending native loader readiness.");
        } else if (native_api_enabled) {
            log_line("ERROR", "Executable clients could not start: native module loader is unavailable.");
        }
#else
        if (native_api_enabled)
            installed_api->start_lua_mods(client_settings, client_paths);
#endif
        const bool json_admitted = installed_api->start_json(
            {native_api_enabled && client_settings.overlay_enabled, client_paths.mods_directory,
             IF_PERSISTENT_OVERLAY, client_settings.hot_reload,
             std::chrono::milliseconds(client_settings.poll_interval_ms), client_paths.ids_file});
        if (admission && admission->cancelled()) {
            installed_api->host.fault("Startup admission timed out; early asset publication unavailable");
            log_line("ERROR",
                     "Startup admission cancelled; API stopped before definitions became effective.");
            return;
        }
        installed_api->engine().admit_clients();
        installed_api->discovery_ready.store(true, std::memory_order_release);
        log_line(json_admitted ? "INFO" : "WARN",
                 json_admitted
                     ? "Initial JSON catalog admitted; consumer reconciliation available."
                     : "Initial JSON catalog admission failed; later JSON recovery remains enabled.");

        const auto early_registry = safe_read<UObjectArrayHeader>(runtime.object_array);
        log_line("INFO", "Startup preparation complete; object_count=" +
                             std::to_string(early_registry ? early_registry->num_elements : -1));
        if (admission)
            admission->complete();
        if (!wait_for_objects(runtime, 60'000)) {
            installed_api->host.fault("UE object readiness timed out");
            return;
        }
#ifdef INFINIFUSION_DEVELOPMENT
        installed_api->start_capture(client_settings.capture, client_paths.capture_directory, "windows");
#endif

        bool json_key_down{}, reload_pressed{};
        const auto sample_reload_key = [&] {
            DWORD foreground_process{};
            GetWindowThreadProcessId(GetForegroundWindow(), &foreground_process);
            const bool key_down = reload_virtual_key && installed_api->has_json() &&
                                  foreground_process == GetCurrentProcessId() &&
                                  (GetAsyncKeyState(reload_virtual_key) & 0x8000);
            reload_pressed |= key_down && !json_key_down;
            json_key_down = key_down;
        };
        auto next_metrics = std::chrono::steady_clock::now();
        while (true) {
            const auto api = installed_api->host.api();
            const bool manual_reload = std::exchange(reload_pressed, false);
            installed_api->poll_clients(manual_reload);
            installed_api->host.drain_logs([](std::string_view message) { log_line("API", message); });
            const auto now = std::chrono::steady_clock::now();
            if (g_debug_logging && now >= next_metrics) {
                IF_Metrics metrics{};
                metrics.size = sizeof(metrics);
                if (api.metrics(&metrics) == IF_OK) {
                    const auto times = installed_api->host.drain_timing();
                    std::ostringstream record;
                    record << "callbacks=" << metrics.callback_count << " samples=" << times.count
                           << " p50_us=" << times.p50_us << " p95_us=" << times.p95_us
                           << " p99_us=" << times.p99_us << " max_us=" << times.max_us
                           << " prefix_max_us=" << times.prefix_max_us
                           << " reconcile_max_us=" << times.reconcile_max_us
                           << " bind_max_us=" << times.bind_max_us
                           << " prepare_max_us=" << times.prepare_max_us
                           << " status_max_us=" << times.status_max_us
                           << " admission_max_us=" << times.admission_max_us
                           << " dispatch_max_us=" << times.dispatch_max_us
                           << " properties_max_us=" << times.properties_max_us
                           << installed_api->engine().take_tick_phases() << " overruns=" << metrics.deadline_overruns << " queue=" << metrics.queue_depth
                           << " active=" << metrics.active_operations << " journal=" << metrics.journal_bytes
                           << " provider_calls=" << metrics.provider_calls
                           << " sample_drops=" << times.dropped << " log_drops=" << metrics.dropped_logs
                           << " faulted=" << metrics.faulted;
                    log_line("API-PERF", record.str());
                }
                next_metrics = now + std::chrono::seconds(1);
            }

            for (int slice = 0; slice < 10; ++slice) {
                Sleep(10);
                sample_reload_key();
            }
        }
    }
#endif
    if (admission)
        admission->complete();
}
}

void run(HMODULE self_module, DWORD bootstrap_thread_id, StartupAdmission* admission) noexcept {
    struct Completion {
        StartupAdmission* admission;
        ~Completion() {
            if (admission)
                admission->complete();
        }
    } completion{admission};
    try {
        run_impl(self_module, bootstrap_thread_id, admission);
    } catch (const std::exception& exception) {
#ifdef INFINIFUSION_NATIVE_API
        native_api_fault();
#endif
        log_line("FATAL", "Unhandled C++ exception in runtime worker: " + std::string(exception.what()));
    } catch (...) {
#ifdef INFINIFUSION_NATIVE_API
        native_api_fault();
#endif
        log_line("FATAL", "Unhandled non-standard C++ exception in runtime worker.");
    }
}
}
