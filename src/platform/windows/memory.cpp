#include "platform/services.hpp"
#include <Windows.h>
#include <cstring>

namespace infinifusion::platform {

const bool read_faults_contained = true;
namespace {

bool holds_code(const void* image, std::uintptr_t address) noexcept {
    const auto base = reinterpret_cast<std::uintptr_t>(image);
    const auto* headers = reinterpret_cast<const IMAGE_NT_HEADERS*>(
        base + static_cast<std::uintptr_t>(static_cast<const IMAGE_DOS_HEADER*>(image)->e_lfanew));
    const auto* section = IMAGE_FIRST_SECTION(headers);
    for (WORD i = 0; i < headers->FileHeader.NumberOfSections; ++i)
        if (address - base - section[i].VirtualAddress < section[i].Misc.VirtualSize)
            return (section[i].Characteristics & IMAGE_SCN_MEM_EXECUTE) != 0;
    return false;
}
}
bool query_memory(const void* address, MemoryRegion& region, std::uint32_t& error) noexcept {
    region = {};
    MEMORY_BASIC_INFORMATION info{};
    if (VirtualQuery(address, &info, sizeof(info)) != sizeof(info)) {
        error = GetLastError();
        return false;
    }
    error = 0;
    region.base = reinterpret_cast<std::uintptr_t>(info.BaseAddress);
    region.size = info.RegionSize;
    if (info.State == MEM_COMMIT && !(info.Protect & (PAGE_GUARD | PAGE_NOACCESS))) {
        region.readable =
            (info.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ |
                             PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) != 0;
        region.writable = (info.Protect & (PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READWRITE |
                                           PAGE_EXECUTE_WRITECOPY)) != 0;
        region.executable = (info.Protect & (PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE |
                                             PAGE_EXECUTE_WRITECOPY)) != 0;
    }

    region.permanent = info.Type == MEM_IMAGE && info.AllocationBase == GetModuleHandleW(nullptr) &&
                       (region.executable || !holds_code(info.AllocationBase, region.base));
    return true;
}
namespace {
bool copy_guarded(const void* source, void* destination, std::size_t size) noexcept {
    __try {
        std::memcpy(destination, source, size);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
}
bool safe_copy(const void* source, void* destination, std::size_t size) noexcept {
    return destination && is_readable_range(source, size) && copy_guarded(source, destination, size);
}
bool write_bytes_safely(void* destination, const std::uint8_t* source, std::size_t size) noexcept {
    return source && is_writable_range(destination, size) && copy_guarded(source, destination, size);
}
}
