#include "process_memory.hpp"

namespace infinifusion::platform::switch_runtime {
namespace {
constexpr Result refused = 0xF001;
Result acquire_process(Handle& process) {

    constexpr auto current_process_info = static_cast<InfoType>(65001);
    u64 value{};
    Result result = svcGetInfo(&value, current_process_info, INVALID_HANDLE, 0);
    if (result)
        return result;
    if (!value || value > UINT32_MAX || value == CUR_PROCESS_HANDLE)
        return refused;
    process = static_cast<Handle>(value);
    u64 actual{}, expected{};
    result = svcGetProcessId(&actual, process);
    if (!result)
        result = svcGetProcessId(&expected, CUR_PROCESS_HANDLE);
    if (!result && actual != expected)
        result = refused;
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
        return refused;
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
    return refused;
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

CodePatch replace_code(u64 address, const u8* expected, const u8* replacement, unsigned size) {
    CodePatch patch{refused, false, true, true};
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
        patch.result = refused;
        return patch;
    }
    const auto* original = reinterpret_cast<const volatile u8*>(address);
    for (unsigned i = 0; i < size; ++i)
        if (original[i] != expected[i]) {
            patch.result = refused;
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
            patch.result = refused;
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
CodePatch hook_entry(u64 entry, const u8* expected, u64 callback, u64& resume) {

    u8 jump[16]{0x50, 0x00, 0x00, 0x58, 0x00, 0x02, 0x1f, 0xd6};
    for (unsigned i = 0; i < 8; ++i)
        jump[8 + i] = static_cast<u8>(callback >> (i * 8));
    __atomic_store_n(&resume, entry + sizeof(jump), __ATOMIC_RELEASE);
    return replace_code(entry, expected, jump, sizeof(jump));
}
}
