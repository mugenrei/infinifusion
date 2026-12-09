#include "process_memory.hpp"

namespace infinifusion::platform::switch_runtime {
namespace {
constexpr Result invalid_probe_state = 0xF001;
Result acquire_process(Handle& process) {

    constexpr auto current_process_info = static_cast<InfoType>(65001);
    u64 value{};
    Result result = svcGetInfo(&value, current_process_info, INVALID_HANDLE, 0);
    if (result)
        return result;
    if (!value || value > UINT32_MAX || value == CUR_PROCESS_HANDLE)
        return invalid_probe_state;
    process = static_cast<Handle>(value);
    u64 actual{}, expected{};
    result = svcGetProcessId(&actual, process);
    if (!result)
        result = svcGetProcessId(&expected, CUR_PROCESS_HANDLE);
    if (!result && actual != expected)
        result = invalid_probe_state;
    if (result) {
        svcCloseHandle(process);
        process = INVALID_HANDLE;
    }
    return result;
}

bool overlaps(u64 begin, u64 end, u64 excluded, u64 size) {
    return size && excluded <= ~u64{0} - size && begin < excluded + size && excluded < end;
}

Result find_alias(u64& address) {
    u64 base{}, size{}, heap{}, heap_size{}, alias{}, alias_size{};
    struct Info {
        u64* value;
        InfoType type;
    } infos[]{{&base, InfoType_AslrRegionAddress},   {&size, InfoType_AslrRegionSize},
              {&heap, InfoType_HeapRegionAddress},   {&heap_size, InfoType_HeapRegionSize},
              {&alias, InfoType_AliasRegionAddress}, {&alias_size, InfoType_AliasRegionSize}};
    for (const auto& info : infos) {
        const auto result = svcGetInfo(info.value, info.type, CUR_PROCESS_HANDLE, 0);
        if (result)
            return result;
    }
    if (size > ~u64{0} - base)
        return invalid_probe_state;
    const auto limit = base + size;
    u64 cursor = base;
    while (cursor < limit) {
        if (cursor > ~u64{0} - 4096)
            break;
        const auto end = cursor + 4096;
        if (overlaps(cursor, end, heap, heap_size)) {
            cursor = heap + heap_size;
            continue;
        }
        if (overlaps(cursor, end, alias, alias_size)) {
            cursor = alias + alias_size;
            continue;
        }
        MemoryInfo memory{};
        u32 page{};
        const auto result = svcQueryMemory(&memory, &page, cursor);
        if (result)
            return result;
        if (!memory.size || memory.addr > cursor || memory.size > ~u64{0} - memory.addr)
            break;
        const auto memory_end = memory.addr + memory.size;
        if (memory_end <= cursor)
            break;
        if ((memory.type & MemState_Type) == MemType_Unmapped && end <= memory_end && end <= limit) {
            address = cursor;
            return 0;
        }
        cursor = memory_end;
    }
    return invalid_probe_state;
}

void synchronize_code(u64 writable, u64 executable, unsigned size) {

    for (u64 line = writable & ~u64{63}; line < writable + size; line += 64)
        asm volatile("dc cvau, %0" ::"r"(line) : "memory");
    asm volatile("dsb ish" ::: "memory");
    for (u64 line = executable & ~u64{63}; line < executable + size; line += 64)
        asm volatile("ic ivau, %0" ::"r"(line) : "memory");
    asm volatile("dsb ish; isb" ::: "memory");
}
}

MemoryProbe probe_code_alias(u64 code_address) {
    MemoryProbe probe{"source_query", 0, code_address & ~u64{4095}, 0, false, false, false, false, false};
    MemoryInfo source{};
    u32 page{};
    probe.result = svcQueryMemory(&source, &page, probe.source);
    if (probe.result)
        return probe;
    if ((source.type & MemState_Type) != MemType_CodeStatic || source.perm != Perm_Rx ||
        source.addr > probe.source || source.size < 4096 || probe.source - source.addr > source.size - 4096) {
        probe.result = invalid_probe_state;
        return probe;
    }
    const auto hash_page = [](u64 address) {
        u64 hash = 14695981039346656037ULL;
        const auto* bytes = reinterpret_cast<const volatile u8*>(address);
        for (unsigned i = 0; i < 4096; ++i) {
            hash ^= bytes[i];
            hash *= 1099511628211ULL;
        }
        return hash;
    };
    const auto before_hash = hash_page(probe.source);
    Handle process = INVALID_HANDLE;
    probe.stage = "process_handle";
    probe.result = acquire_process(process);
    if (probe.result)
        return probe;
    probe.stage = "alias_region";
    probe.result = find_alias(probe.alias);
    if (!probe.result) {
        probe.stage = "map_alias";
        probe.result = svcMapProcessMemory(reinterpret_cast<void*>(probe.alias), process, probe.source, 4096);
        if (!probe.result) {
            probe.alias_retained = true;
            probe.stage = "read_alias";
            MemoryInfo mapped_info{};
            probe.result = svcQueryMemory(&mapped_info, &page, probe.alias);
            probe.alias_rw = !probe.result && mapped_info.perm == Perm_Rw &&
                             (mapped_info.type & MemState_Type) == MemType_ProcessMem &&
                             mapped_info.addr <= probe.alias && mapped_info.size >= 4096 &&
                             probe.alias - mapped_info.addr <= mapped_info.size - 4096;
            if (probe.alias_rw)
                probe.same_bytes = hash_page(probe.alias) == before_hash;
            probe.stage = "unmap_alias";
            probe.result =
                svcUnmapProcessMemory(reinterpret_cast<void*>(probe.alias), process, probe.source, 4096);
            probe.unmapped = !probe.result;
            probe.alias_retained = !probe.unmapped;
            if (probe.unmapped) {
                MemoryInfo after{};
                probe.unmapped = !svcQueryMemory(&after, &page, probe.alias) &&
                                 (after.type & MemState_Type) == MemType_Unmapped;
                probe.source_unchanged = !svcQueryMemory(&after, &page, probe.source) &&
                                         after.addr == source.addr && after.size == source.size &&
                                         after.type == source.type && after.perm == source.perm &&
                                         hash_page(probe.source) == before_hash;
            }
            if (!probe.result &&
                (!probe.alias_rw || !probe.same_bytes || !probe.unmapped || !probe.source_unchanged))
                probe.result = invalid_probe_state;
            if (!probe.result)
                probe.stage = "complete";
        }
    }
    svcCloseHandle(process);
    return probe;
}

CodePatch replace_startup_code(u64 address, const u8* expected, const u8* replacement, unsigned size) {
    CodePatch patch{invalid_probe_state, false, true, true};
    const auto offset = address & 4095;
    const auto page_address = address & ~u64{4095};
    if (!expected || !replacement || !size || size > 4096 - offset || (address & 3) || (size & 3))
        return patch;
    MemoryInfo info{};
    u32 page{};
    patch.result = svcQueryMemory(&info, &page, page_address);
    if (patch.result)
        return patch;
    if ((info.type & MemState_Type) != MemType_CodeStatic || info.perm != Perm_Rx ||
        info.addr > page_address || info.size < 4096 || page_address - info.addr > info.size - 4096) {
        patch.result = invalid_probe_state;
        return patch;
    }
    const auto* original = reinterpret_cast<const volatile u8*>(address);
    for (unsigned i = 0; i < size; ++i)
        if (original[i] != expected[i]) {
            patch.result = invalid_probe_state;
            return patch;
        }
    Handle process = INVALID_HANDLE;
    patch.result = acquire_process(process);
    if (patch.result)
        return patch;
    u64 alias{};
    patch.result = find_alias(alias);
    if (!patch.result)
        patch.result = svcMapProcessMemory(reinterpret_cast<void*>(alias), process, page_address, 4096);
    if (!patch.result) {
        patch.alias_unmapped = false;
        auto* destination = reinterpret_cast<volatile u8*>(alias + offset);

        bool matches = true;
        for (unsigned i = 0; i < size; ++i)
            if (destination[i] != expected[i]) {
                matches = false;
                break;
            }
        if (matches) {
            patch.restored_on_failure = false;
            for (unsigned i = 0; i < size; ++i)
                destination[i] = replacement[i];
            synchronize_code(alias + offset, address, size);
            patch.installed = true;
            for (unsigned i = 0; i < size; ++i)
                if (original[i] != replacement[i]) {
                    patch.installed = false;
                    break;
                }
        }
        if (!patch.installed) {
            patch.result = invalid_probe_state;
            if (matches) {
                for (unsigned i = 0; i < size; ++i)
                    destination[i] = expected[i];
                synchronize_code(alias + offset, address, size);
                patch.restored_on_failure = true;
                for (unsigned i = 0; i < size; ++i)
                    if (original[i] != expected[i])
                        patch.restored_on_failure = false;
            }
        }
        const auto unmap = svcUnmapProcessMemory(reinterpret_cast<void*>(alias), process, page_address, 4096);
        patch.alias_unmapped = !unmap;
        if (unmap) {
            patch.result = unmap;

            if (matches) {
                for (unsigned i = 0; i < size; ++i)
                    destination[i] = expected[i];
                synchronize_code(alias + offset, address, size);
                patch.installed = false;
                patch.restored_on_failure = true;
                for (unsigned i = 0; i < size; ++i)
                    if (original[i] != expected[i])
                        patch.restored_on_failure = false;
            }
            patch.alias_unmapped =
                !svcUnmapProcessMemory(reinterpret_cast<void*>(alias), process, page_address, 4096);
        }
    }
    svcCloseHandle(process);
    return patch;
}
}
