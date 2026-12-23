#include "platform/services.hpp"

#include <cstring>

extern "C" {
#include <switch/kernel/svc.h>
}

namespace infinifusion::platform {

const bool read_faults_contained = false;
bool query_memory(const void* address, MemoryRegion& region, std::uint32_t& error) noexcept {
    region = {};
    MemoryInfo info{};
    u32 page{};
    error = svcQueryMemory(&info, &page, reinterpret_cast<std::uintptr_t>(address));
    if (error)
        return false;
    region = {info.addr, info.size, (info.perm & Perm_R) != 0, (info.perm & Perm_W) != 0,
              (info.perm & Perm_X) != 0,

              info.type == MemType_CodeStatic || info.type == MemType_CodeMutable};
    return true;
}
bool safe_copy(const void* source, void* destination, std::size_t size) noexcept {
    if (!destination || !is_readable_range(source, size))
        return false;
    std::memcpy(destination, source, size);
    return true;
}
bool write_bytes_safely(void* destination, const std::uint8_t* source, std::size_t size) noexcept {
    if (!source || !is_writable_range(destination, size))
        return false;
    std::memcpy(destination, source, size);
    return true;
}
}
