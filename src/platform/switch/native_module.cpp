#include "runtime/switch/build_descriptor.hpp"
#include "platform/switch/native_module.hpp"
#include "platform/services.hpp"

extern "C" {
#include <switch/kernel/svc.h>
}

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <limits>
#include <utility>

namespace infinifusion::platform::switch_runtime {
namespace {
namespace build = infinifusion::runtime::switch_runtime::build;
using Address = std::uint64_t;
constexpr std::size_t page_size = 0x1000;
bool sdk_code(Address base) noexcept {
    return base && !(base & (page_size - 1)) &&
           base <= std::numeric_limits<Address>::max() - build::NativeLoader::client_pointer_rva -
                       sizeof(Address) &&
           code_matches(base + build::NativeLoader::register_info_rva,
                        build::NativeLoader::register_info_prefix) &&
           code_matches(base + build::NativeLoader::buffer_size_rva,
                        build::NativeLoader::buffer_size_prefix) &&
           code_matches(base + build::NativeLoader::load_wrapper_rva,
                        build::NativeLoader::load_wrapper_prefix) &&
           code_matches(base + build::NativeLoader::load_body_rva, build::NativeLoader::load_body_prefix) &&
           code_matches(base + build::NativeLoader::lookup_rva, build::NativeLoader::lookup_prefix) &&
           code_matches(base + build::NativeLoader::sha256_rva, build::NativeLoader::sha256_prefix) &&
           code_matches(base + build::NativeLoader::service_load_rva,
                        build::NativeLoader::service_load_prefix) &&
           code_matches(base + build::NativeLoader::service_register_rva,
                        build::NativeLoader::service_register_prefix) &&
           code_matches(base + build::NativeLoader::service_initialize_rva,
                        build::NativeLoader::service_initialize_prefix);
}
std::string_view client_rejection(Address base, Address client) noexcept {
    if (!client)
        return "SDK Initialize succeeded without a captured ro service client";
    const auto current =
        safe_read<Address>(reinterpret_cast<const void*>(base + build::NativeLoader::client_pointer_rva));
    if (!current)
        return "SDK ro service-client global is unreadable";
    if (*current != client)
        return "SDK ro service client changed after observed initialization";
    const auto vptr = safe_read<Address>(reinterpret_cast<const void*>(client));
    if (!vptr)
        return "SDK ro service-client vptr is unreadable";
    if (*vptr != base + build::NativeLoader::client_vptr_rva)
        return "SDK ro service-client vptr certificate rejected";
    const auto load =
        safe_read_at<Address>(reinterpret_cast<const void*>(*vptr), build::NativeLoader::service_load_slot);
    const auto registration = safe_read_at<Address>(reinterpret_cast<const void*>(*vptr),
                                                    build::NativeLoader::service_register_slot);
    const auto initialization = safe_read_at<Address>(reinterpret_cast<const void*>(*vptr),
                                                      build::NativeLoader::service_initialize_slot);
    if (!load || *load != base + build::NativeLoader::service_load_rva)
        return "SDK ro native-load service route certificate rejected";
    if (!registration || *registration != base + build::NativeLoader::service_register_rva)
        return "SDK ro registration service route certificate rejected";
    if (!initialization || *initialization != base + build::NativeLoader::service_initialize_rva)
        return "SDK ro initialization service route certificate rejected";
    return {};
}

std::atomic<Address> observed_sequence{}, observed_base{}, observed_client{};
std::atomic<std::uint32_t> observed_result{std::numeric_limits<std::uint32_t>::max()};
std::atomic<Address> native_operation_owner{};
std::atomic<std::uint32_t> initializing{};

[[noreturn]] void gate_fault() noexcept {
    constexpr char message[] =
        "INFINIFUSION_SWITCH fatal: recursive/invalid native loader initialization gate\n";
    svcOutputDebugString(message, sizeof(message) - 1);
    for (;;)
        svcBreak(BreakReason_Assert, 0, 0);
}
Address actual_thread() noexcept {
    u64 thread{};
    return svcGetThreadId(&thread, CUR_THREAD_HANDLE) ? 0 : thread;
}

struct Buffer {
    void* data{};
    ~Buffer() { std::free(data); }
    bool allocate(std::size_t size) noexcept {
        data = std::aligned_alloc(page_size, size);
        if (data)
            std::memset(data, 0, size);
        return data != nullptr;
    }
};
struct PinnedModule {
    PinnedModule* next{};
    std::string path;
    std::array<std::uint8_t, 32> hash{};
    build::NativeLoader::NroHeader header{};
    Buffer image, bss, nrr;
    build::NativeLoader::RegistrationInfo registration{};
    build::NativeLoader::Module module{};
};

PinnedModule* pinned_modules{};

bool extent(std::uint64_t begin, std::uint64_t size, std::uint64_t limit) noexcept {
    return begin <= limit && size <= limit - begin;
}
bool valid_header(const build::NativeLoader::NroHeader& h, std::uint64_t file_size) noexcept {
    if (h.magic != build::NativeLoader::nro_magic || h.size < sizeof(h) || h.size > file_size ||
        (h.size & (page_size - 1)) || (h.bss_size & (page_size - 1)) ||
        std::uint64_t{h.size} + h.bss_size > std::numeric_limits<std::size_t>::max() || h.text.offset != 0 ||
        h.text.size < sizeof(h))
        return false;
    std::uint64_t previous_end{};
    for (const auto section : {h.text, h.ro, h.rw}) {
        if ((section.offset & (page_size - 1)) || (section.size & (page_size - 1)) ||
            section.offset < previous_end || !extent(section.offset, section.size, h.size))
            return false;
        previous_end = std::uint64_t{section.offset} + section.size;
    }
    return !(h.mod_offset & 3) && extent(h.mod_offset, build::NativeLoader::mod_header_size, h.size);
}
std::uint32_t word(const void* image, std::size_t offset) noexcept {
    std::uint32_t result{};
    std::memcpy(&result, static_cast<const std::uint8_t*>(image) + offset, sizeof(result));
    return result;
}
bool valid_mod0(const PinnedModule& record) noexcept {
    const auto& h = record.header;
    const auto mod = std::uint64_t{h.mod_offset};
    if (word(record.image.data, mod) != build::NativeLoader::mod_magic)
        return false;
    const auto dynamic = mod + word(record.image.data, mod + build::NativeLoader::mod_dynamic);
    const auto bss_begin = mod + word(record.image.data, mod + build::NativeLoader::mod_bss_begin);
    const auto bss_end = mod + word(record.image.data, mod + build::NativeLoader::mod_bss_end);
    const auto object = mod + word(record.image.data, mod + build::NativeLoader::mod_object);
    const auto mapped_size = std::uint64_t{h.size} + h.bss_size;

    if (bss_begin < h.size || bss_end < bss_begin || bss_end > mapped_size ||
        !extent(object, build::NativeLoader::module_object_size, mapped_size) || (object & 7) ||
        (dynamic & 7) || !extent(dynamic, 16, h.size))
        return false;
    const auto* bytes = static_cast<const std::uint8_t*>(record.image.data);
    Address hash{}, strings{}, strings_size{}, symbols{}, symbol_size{};
    Address rela{}, rela_size{}, rela_entry{}, rel{}, rel_size{}, rel_entry{};
    Address plt{}, plt_size{}, plt_kind{};
    bool terminated{};
    for (std::uint64_t at = dynamic; extent(at, 16, h.size); at += 16) {
        Address tag{}, value{};
        std::memcpy(&tag, bytes + at, 8);
        std::memcpy(&value, bytes + at + 8, 8);
        if (!tag) {
            terminated = true;
            break;
        }
        if (tag == 12 && value &&
            ((value & 3) || !extent(value, 4, std::uint64_t{h.text.offset} + h.text.size)))
            return false;
        switch (tag) {
        case 2:
            plt_size = value;
            break;
        case 4:
            hash = value;
            break;
        case 5:
            strings = value;
            break;
        case 6:
            symbols = value;
            break;
        case 7:
            rela = value;
            break;
        case 8:
            rela_size = value;
            break;
        case 9:
            rela_entry = value;
            break;
        case 10:
            strings_size = value;
            break;
        case 11:
            symbol_size = value;
            break;
        case 17:
            rel = value;
            break;
        case 18:
            rel_size = value;
            break;
        case 19:
            rel_entry = value;
            break;
        case 20:
            plt_kind = value;
            break;
        case 23:
            plt = value;
            break;
        default:
            break;
        }
    }

    if (!terminated || !hash || (hash & 3) || !extent(hash, 8, h.size) || !strings || !strings_size ||
        !extent(strings, strings_size, h.size) || !symbols || (symbols & 7) || symbol_size != 24)
        return false;
    const auto buckets = word(bytes, hash);
    const auto chains = word(bytes, hash + 4);
    if (!buckets || !chains || !extent(hash, 8 + (std::uint64_t{buckets} + chains) * 4, h.size) ||
        !extent(symbols, std::uint64_t{chains} * 24, h.size))
        return false;
    for (std::uint64_t i = 0; i < std::uint64_t{buckets} + chains; ++i)
        if (word(bytes, hash + 8 + i * 4) >= chains)
            return false;
    for (std::uint64_t i = 0; i < chains; ++i) {
        const auto name = word(bytes, symbols + i * 24);
        if (name >= strings_size || !std::memchr(bytes + strings + name, 0, strings_size - name))
            return false;
    }
    const auto relocations = [&](Address table, Address size, Address stride) {
        if (!size)
            return true;
        if (!table || (table & 7) || (stride != 16 && stride != 24) || size % stride ||
            !extent(table, size, h.size))
            return false;
        for (Address at = table; at < table + size; at += stride) {
            Address destination{}, info{};
            std::memcpy(&destination, bytes + at, 8);
            std::memcpy(&info, bytes + at + 8, 8);
            if ((info >> 32) >= chains ||
                (static_cast<std::uint32_t>(info) && !extent(destination, 8, mapped_size)))
                return false;
        }
        return true;
    };
    if ((rela_size && rela_entry != 24) || (rel_size && rel_entry != 16) ||
        !relocations(rela, rela_size, 24) || !relocations(rel, rel_size, 16) ||
        (plt_size && plt_kind != 7 && plt_kind != 17) || !relocations(plt, plt_size, plt_kind == 7 ? 24 : 16))
        return false;
    return true;
}
bool absolute_target_path(const std::string& path) noexcept {
    if (path.empty() || path.find('\0') != std::string::npos)
        return false;
    if (path.front() == '/')
        return true;

    const auto colon = path.find(':');
    if (colon == std::string::npos || !colon || colon + 1 >= path.size() || path[colon + 1] != '/')
        return false;
    for (std::size_t i = 0; i < colon; ++i) {
        const char c = path[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' ||
              c == '-'))
            return false;
    }
    return true;
}
NativeModuleLoad result(ModuleLoadStatus status, std::string message) {
    return {status, {}, std::move(message)};
}
NativeModuleLoad unavailable(ModuleReadiness readiness) {
    return result(readiness.state == ModuleReadinessState::Waiting ? ModuleLoadStatus::NotReady
                                                                   : ModuleLoadStatus::Rejected,
                  std::string(readiness.message));
}
std::string sdk_error(const char* operation, std::uint32_t code) {
    return std::string(operation) + " returned SDK Result " + std::to_string(code) +
           "; module/registration storage retained, no automatic retry";
}

class SwitchNativeModuleLoader final : public NativeModuleLoader {
    Address base_{};
    mutable std::atomic<Address> admitted_sequence_{};

public:
    explicit SwitchNativeModuleLoader(Address base) noexcept : base_(base) {}
    std::string_view module_extension() const noexcept override { return ".nro"; }
    ModuleReadiness readiness() const noexcept override {
        using State = ModuleReadinessState;
        if (!base_ || (base_ & (page_size - 1)) ||
            base_ > std::numeric_limits<Address>::max() - build::NativeLoader::client_pointer_rva -
                        sizeof(Address))
            return {State::Rejected, "admitted SDK base/alignment/extent is invalid"};
        if (initializing.load(std::memory_order_acquire))
            return {State::Waiting, "natural SDK ro initialization is in flight"};
        const auto thread = actual_thread();
        if (!thread)
            return {State::Rejected, "actual native-loader thread identity is unavailable"};
        bool acquired{};
        if (native_operation_owner.load(std::memory_order_relaxed) != thread) {
            Address unowned{};
            if (!native_operation_owner.compare_exchange_strong(unowned, thread, std::memory_order_acquire,
                                                                std::memory_order_relaxed))
                return {State::Waiting, "another native-loader operation owns the SDK client gate"};
            acquired = true;
        }
        struct Release {
            bool acquired;
            ~Release() {
                if (acquired)
                    native_operation_owner.store(0, std::memory_order_release);
            }
        } release{acquired};

        if (initializing.load(std::memory_order_acquire))
            return {State::Waiting, "natural SDK ro initialization began before client inspection"};
        const auto sequence = observed_sequence.load(std::memory_order_acquire);
        const auto stable = [&](ModuleReadiness outcome) noexcept -> ModuleReadiness {
            if (initializing.load(std::memory_order_acquire) ||
                observed_sequence.load(std::memory_order_acquire) != sequence)
                return {State::Waiting, "SDK initialization observation changed during readiness inspection"};
            return outcome;
        };
        if (!sequence || (sequence & 1))
            return stable({State::Waiting, "no completed natural SDK ro initialization was observed"});
        if (observed_base.load(std::memory_order_relaxed) != base_)
            return stable(
                {State::Rejected, "observed initialization belongs to a different admitted SDK base"});
        const auto observed = observed_result.load(std::memory_order_relaxed);
        if (observed == std::numeric_limits<std::uint32_t>::max())
            return stable({State::Waiting, "natural SDK ro initialization has no completed Result"});
        if (observed)
            return stable({State::Rejected, "natural SDK ro Initialize returned a failure Result"});
        if (!sdk_code(base_))
            return stable(
                {State::Rejected, "matching SDK native-loader executable code certificate rejected"});

        if (const auto state = stable({State::Ready, {}}); state.state != State::Ready)
            return state;
        const auto client = observed_client.load(std::memory_order_relaxed);
        if (const auto reason = client_rejection(base_, client); !reason.empty())
            return stable({State::Rejected, reason});
        if (const auto state = stable({State::Ready, {}}); state.state != State::Ready)
            return state;
        Address empty{};
        admitted_sequence_.compare_exchange_strong(empty, sequence, std::memory_order_relaxed);

        return stable(admitted_sequence_.load(std::memory_order_relaxed) == sequence
                          ? ModuleReadiness{State::Ready, {}}
                          : ModuleReadiness{State::Rejected,
                                            "SDK initialization sequence changed after loader admission"});
    }

    NativeModuleLoad load(const std::filesystem::path& absolute_file) override {
        if (const auto state = readiness(); state.state != ModuleReadinessState::Ready)
            return unavailable(state);
        const auto thread = actual_thread();
        if (!thread)
            return result(ModuleLoadStatus::Rejected, "actual native-loader thread identity unavailable");
        Address unowned{};
        if (!native_operation_owner.compare_exchange_strong(unowned, thread, std::memory_order_acquire,
                                                            std::memory_order_relaxed))
            return result(ModuleLoadStatus::NotReady,
                          "another native-loader operation owns the SDK client gate");
        struct Release {
            ~Release() { native_operation_owner.store(0, std::memory_order_release); }
        } release;
        if (const auto state = readiness(); state.state != ModuleReadinessState::Ready)
            return unavailable(state);
        const auto path = absolute_file.string();
        if (!has_module_extension(absolute_file, module_extension()))
            return result(ModuleLoadStatus::Rejected, "Switch native modules require a .nro filename");
        if (!absolute_target_path(path))
            return result(ModuleLoadStatus::Rejected,
                          "native module path must be absolute for the Switch filesystem device");
        for (auto* p = pinned_modules; p; p = p->next)
            if (p->path == path)
                return result(ModuleLoadStatus::Rejected,
                              "native module path already attempted and remains pinned; no reload contract");

        auto record = std::make_unique<PinnedModule>();
        record->path = path;
        std::ifstream input(absolute_file, std::ios::binary | std::ios::ate);
        if (!input)
            return result(ModuleLoadStatus::Failed, "cannot open native NRO");
        const auto end = input.tellg();
        if (end < std::streamoff{sizeof(build::NativeLoader::NroHeader)})
            return result(ModuleLoadStatus::Rejected, "NRO file is shorter than its header");
        input.seekg(0);
        input.read(reinterpret_cast<char*>(&record->header), sizeof(build::NativeLoader::NroHeader));
        if (!input || !valid_header(record->header, static_cast<std::uint64_t>(end)))
            return result(ModuleLoadStatus::Rejected, "invalid NRO header/sections/alignment/extents");
        if (record->header.size > static_cast<std::uint64_t>(std::numeric_limits<std::streamsize>::max()))
            return result(ModuleLoadStatus::Rejected, "NRO image exceeds file reader extent");
        if (!record->image.allocate(record->header.size) ||
            !record->bss.allocate(record->header.bss_size ? record->header.bss_size : page_size) ||
            !record->nrr.allocate(page_size))
            return result(ModuleLoadStatus::Failed, "page-aligned NRO/BSS/NRR allocation failed");
        input.seekg(0);
        input.read(static_cast<char*>(record->image.data), record->header.size);
        if (!input ||
            std::memcmp(record->image.data, &record->header, sizeof(build::NativeLoader::NroHeader)) ||
            !valid_mod0(*record))
            return result(ModuleLoadStatus::Rejected, "NRO image changed/truncated or MOD0 extent invalid");
        input.close();

        u64 program_id{};
        const auto program_result = svcGetInfo(&program_id, InfoType_ProgramId, CUR_PROCESS_HANDLE, 0);
        if (program_result || !program_id)
            return result(ModuleLoadStatus::Failed,
                          "svcGetInfo(ProgramId) failed: " + std::to_string(program_result));
        if (const auto state = readiness(); state.state != ModuleReadinessState::Ready)
            return unavailable(state);
        using GetBufferSize = std::uint32_t (*)(std::size_t*, const void*);
        std::size_t bss_size{};
        auto rc = reinterpret_cast<GetBufferSize>(base_ + build::NativeLoader::buffer_size_rva)(
            &bss_size, record->image.data);
        if (rc || bss_size != record->header.bss_size)
            return result(ModuleLoadStatus::Rejected, "SDK NRO BSS size validation failed");
        using Sha256 = void (*)(void*, std::size_t, const void*, std::size_t);
        reinterpret_cast<Sha256>(base_ + build::NativeLoader::sha256_rva)(
            record->hash.data(), record->hash.size(), record->image.data, record->header.size);
        for (auto* p = pinned_modules; p; p = p->next)
            if (p->hash == record->hash)
                return result(ModuleLoadStatus::Rejected,
                              "identical native NRO already attempted and remains pinned");

        auto* nrr = static_cast<build::NativeLoader::NrrHeader*>(record->nrr.data);
        nrr->magic = build::NativeLoader::nrr_magic;
        nrr->program_id = program_id;
        nrr->size = page_size;
        nrr->type = 0;
        nrr->hashes_offset = sizeof(build::NativeLoader::NrrHeader);
        nrr->hashes_count = 1;
        std::memcpy(static_cast<std::uint8_t*>(record->nrr.data) + sizeof(build::NativeLoader::NrrHeader),
                    record->hash.data(), record->hash.size());
        if (const auto state = readiness(); state.state != ModuleReadinessState::Ready)
            return unavailable(state);

        auto* retained = record.release();
        retained->next = pinned_modules;
        pinned_modules = retained;
        try {
            using Register = std::uint32_t (*)(build::NativeLoader::RegistrationInfo*, const void*);
            rc = reinterpret_cast<Register>(base_ + build::NativeLoader::register_info_rva)(
                &retained->registration, retained->nrr.data);
            if (rc)
                return result(ModuleLoadStatus::Uncertain, sdk_error("RegisterModuleInfo", rc));
            if (retained->registration.state != 1 || retained->registration.nrr != retained->nrr.data ||
                readiness().state != ModuleReadinessState::Ready)
                return result(
                    ModuleLoadStatus::Uncertain,
                    "registration succeeded but state/client certificate changed; storage retained");
            using Load =
                std::uint32_t (*)(build::NativeLoader::Module*, const void*, void*, std::size_t, int);
            rc = reinterpret_cast<Load>(base_ + build::NativeLoader::load_wrapper_rva)(
                &retained->module, retained->image.data, retained->bss.data, bss_size, 1);
            if (rc)
                return result(ModuleLoadStatus::Uncertain, sdk_error("LoadModule", rc));
            if (retained->module.state != 1 || !retained->module.object ||
                retained->module.image != retained->image.data ||
                retained->module.bss != retained->bss.data ||
                readiness().state != ModuleReadinessState::Ready)
                return result(
                    ModuleLoadStatus::Uncertain,
                    "module load returned success but state/client certificate changed; storage retained");

            using Lookup = std::uint32_t (*)(Address*, const build::NativeLoader::Module*, const char*);
            Address entry{};
            rc = reinterpret_cast<Lookup>(base_ + build::NativeLoader::lookup_rva)(
                &entry, &retained->module, "Infinifusion_PluginEntry");
            if (rc && rc != 0xa16)
                return result(ModuleLoadStatus::Uncertain, sdk_error("LookupModuleSymbol", rc));
            if (rc || !entry)
                return result(
                    ModuleLoadStatus::Rejected,
                    "loaded NRO lacks Infinifusion_PluginEntry; module remains pinned (SDK Result " +
                        std::to_string(rc) + ")");
            const auto mapped_base = safe_read_at<Address>(retained->module.object,
                                                           build::NativeLoader::module_object_mapped_base);
            MemoryRegion region{};
            std::uint32_t error{};
            if (!mapped_base || entry < *mapped_base ||
                !extent(entry - *mapped_base, 4, retained->header.text.size) ||
                !query_memory(reinterpret_cast<const void*>(entry), region, error) || !region.executable ||
                readiness().state != ModuleReadinessState::Ready)
                return result(
                    ModuleLoadStatus::Uncertain,
                    "loaded entry executable/module/client certificate rejected; module remains pinned");
            return {ModuleLoadStatus::Loaded, reinterpret_cast<IF_PluginEntry>(entry), {}};
        } catch (...) {

            return result(ModuleLoadStatus::Uncertain,
                          "native registration/load/lookup threw; all exposed storage remains pinned");
        }
    }
};
}

NativeLoaderInitialization begin_native_loader_initialization(std::uint64_t sdk_base) noexcept {
    const auto thread = actual_thread();
    if (!thread)
        gate_fault();

    initializing.fetch_add(1, std::memory_order_acq_rel);
    for (;;) {
        Address owner{};
        if (native_operation_owner.compare_exchange_weak(owner, thread, std::memory_order_acquire,
                                                         std::memory_order_relaxed))
            break;
        if (owner == thread)
            gate_fault();
        svcSleepThread(1'000'000);
    }

    notify_native_loader_initialized(sdk_base, std::numeric_limits<std::uint32_t>::max());
    return {thread};
}

void end_native_loader_initialization(NativeLoaderInitialization& token) noexcept {
    if (!token.owner_thread || actual_thread() != token.owner_thread ||
        native_operation_owner.load(std::memory_order_relaxed) != token.owner_thread)
        gate_fault();
    token.owner_thread = 0;
    native_operation_owner.store(0, std::memory_order_release);
    initializing.fetch_sub(1, std::memory_order_release);
}

void notify_native_loader_initialized(std::uint64_t sdk_base, std::uint32_t result_code) noexcept {
    const auto thread = actual_thread();
    if (!thread || !initializing.load(std::memory_order_relaxed) ||
        native_operation_owner.load(std::memory_order_relaxed) != thread)
        gate_fault();
    observed_sequence.fetch_add(1, std::memory_order_acq_rel);
    observed_base.store(sdk_base, std::memory_order_relaxed);
    observed_result.store(result_code, std::memory_order_relaxed);
    Address client{};
    if (!result_code && sdk_base &&
        sdk_base <=
            std::numeric_limits<Address>::max() - build::NativeLoader::client_pointer_rva - sizeof(Address)) {
        const auto value = safe_read<Address>(
            reinterpret_cast<const void*>(sdk_base + build::NativeLoader::client_pointer_rva));
        if (value)
            client = *value;
    }
    observed_client.store(client, std::memory_order_relaxed);
    observed_sequence.fetch_add(1, std::memory_order_release);
}

std::unique_ptr<NativeModuleLoader> make_native_module_loader(std::uint64_t certified_sdk_base) {
    return std::make_unique<SwitchNativeModuleLoader>(certified_sdk_base);
}

std::optional<std::uint32_t> native_loader_initialization_result(std::uint64_t sdk_base) noexcept {
    if (initializing.load(std::memory_order_acquire))
        return {};
    const auto sequence = observed_sequence.load(std::memory_order_acquire);
    if (!sequence || (sequence & 1) || observed_base.load(std::memory_order_relaxed) != sdk_base)
        return {};
    const auto result = observed_result.load(std::memory_order_relaxed);
    if (result == std::numeric_limits<std::uint32_t>::max() ||
        observed_sequence.load(std::memory_order_acquire) != sequence ||
        initializing.load(std::memory_order_acquire))
        return {};
    return result;
}

}
