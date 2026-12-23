#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <type_traits>

namespace infinifusion::platform {

struct MemoryRegion {
    std::uintptr_t base{};
    std::size_t size{};
    bool readable{}, writable{}, executable{};
    bool permanent{};
};
bool query_memory(const void* address, MemoryRegion& region, std::uint32_t& native_error) noexcept;
#ifdef INFINIFUSION_DEVELOPMENT

std::uint64_t memory_queries() noexcept;
std::uint64_t memory_query_ns() noexcept;
#endif
bool is_readable_range(const void* address, std::size_t size) noexcept;
bool is_writable_range(const void* address, std::size_t size) noexcept;
bool safe_copy(const void* source, void* destination, std::size_t size) noexcept;

extern const bool read_faults_contained;

class ReadScope {
public:
    enum class Kind { PlainReads, Pass };
    explicit ReadScope(Kind kind = Kind::PlainReads) noexcept;
    ~ReadScope();
    ReadScope(const ReadScope&) = delete;
    ReadScope& operator=(const ReadScope&) = delete;

private:
    bool active_{};
};

bool query_region(const void* address, MemoryRegion& region) noexcept;

bool code_matches(std::uintptr_t address, std::span<const std::uint8_t> expected) noexcept;
bool write_bytes_safely(void* destination, const std::uint8_t* source, std::size_t size) noexcept;

template <class T> std::optional<T> safe_read(const void* source) noexcept {
    static_assert(std::is_trivially_copyable_v<T>);
    T value{};
    if (!safe_copy(source, &value, sizeof(value)))
        return std::nullopt;
    return value;
}

template <class T> std::optional<T> safe_read_at(const void* base, std::ptrdiff_t offset) noexcept {
    if (!base)
        return std::nullopt;
    auto address = reinterpret_cast<std::uintptr_t>(base);
    if (offset >= 0) {
        const auto delta = static_cast<std::uintptr_t>(offset);
        if (delta > std::numeric_limits<std::uintptr_t>::max() - address)
            return std::nullopt;
        address += delta;
    } else {
        const auto delta = static_cast<std::uintptr_t>(-(offset + 1)) + 1;
        if (delta > address)
            return std::nullopt;
        address -= delta;
    }
    return safe_read<T>(reinterpret_cast<const void*>(address));
}
}
