#include "services.hpp"
#include <algorithm>
#include <array>
#ifdef INFINIFUSION_DEVELOPMENT
#include <atomic>
#include <chrono>
#endif

namespace infinifusion::platform {
namespace {
#ifdef INFINIFUSION_DEVELOPMENT
std::atomic<std::uint64_t> queries{}, query_ns{};
#endif

struct RegionCache {
    static constexpr std::size_t size = 64;
    std::array<MemoryRegion, size> regions{};
    std::array<std::uint64_t, size> generations{};
    std::uint64_t generation{};
    std::size_t next{};
    bool active{}, writes{};
    const MemoryRegion* find(std::uintptr_t address) const noexcept {
        if (!active)
            return nullptr;
        for (std::size_t n = 1; n <= size; ++n) {
            const auto i = (next + size - n) % size;
            if (generations[i] != generation)
                return nullptr;
            const auto& region = regions[i];
            if (address >= region.base && address - region.base < region.size)
                return &region;
        }
        return nullptr;
    }
    void add(std::uintptr_t, const MemoryRegion& region) noexcept {
        if (!active)
            return;
        regions[next] = region;
        generations[next] = generation;
        next = (next + 1) % size;
    }
};
thread_local RegionCache cache;
bool permits(const void* pointer, std::size_t size, bool write) noexcept {
    auto cursor = reinterpret_cast<std::uintptr_t>(pointer);
    if (!cursor || !size || size > std::numeric_limits<std::uintptr_t>::max() - cursor)
        return false;
    const auto end = cursor + size;
    while (cursor < end) {
        if (const auto* known = !write || cache.writes ? cache.find(cursor) : nullptr;
            known && (write ? known->writable : known->readable)) {
            cursor = std::min(known->base + known->size, end);
            continue;
        }
        MemoryRegion region;
        std::uint32_t error{};
#ifdef INFINIFUSION_DEVELOPMENT
        queries.fetch_add(1, std::memory_order_relaxed);
        const auto started = std::chrono::steady_clock::now();
#endif
        const bool queried = query_memory(reinterpret_cast<const void*>(cursor), region, error);
#ifdef INFINIFUSION_DEVELOPMENT
        query_ns.fetch_add(static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(
                                                          std::chrono::steady_clock::now() - started)
                                                          .count()),
                           std::memory_order_relaxed);
#endif
        if (!queried || !(write ? region.writable : region.readable) || region.base > cursor ||
            !region.size || region.size > std::numeric_limits<std::uintptr_t>::max() - region.base)
            return false;
        const auto next = region.base + region.size;
        if (next <= cursor)
            return false;
        cache.add(cursor, region);
        cursor = std::min(next, end);
    }
    return true;
}
}
ReadScope::ReadScope(Kind kind) noexcept
    : active_(!cache.active && (kind == Kind::PlainReads || read_faults_contained)) {
    if (!active_)
        return;
    ++cache.generation;
    cache.active = true;
    cache.writes = kind == Kind::Pass;
}
ReadScope::~ReadScope() {
    if (active_)
        cache.active = false;
}
bool query_region(const void* address, MemoryRegion& region) noexcept {
    if (const auto* known = cache.find(reinterpret_cast<std::uintptr_t>(address))) {
        region = *known;
        return true;
    }
    std::uint32_t error{};
#ifdef INFINIFUSION_DEVELOPMENT
    queries.fetch_add(1, std::memory_order_relaxed);
#endif
    if (!query_memory(address, region, error))
        return false;
    if (region.size && region.base <= reinterpret_cast<std::uintptr_t>(address))
        cache.add(reinterpret_cast<std::uintptr_t>(address), region);
    return true;
}
bool code_matches(std::uintptr_t address, std::span<const std::uint8_t> expected) noexcept {
    MemoryRegion region{};
    if (!query_region(reinterpret_cast<const void*>(address), region) || !region.executable ||
        address < region.base || address - region.base > region.size ||
        expected.size() > region.size - (address - region.base))
        return false;
    std::array<std::uint8_t, 64> actual{};
    for (std::size_t done = 0; done < expected.size(); done += actual.size()) {
        const auto part = expected.subspan(done, std::min(actual.size(), expected.size() - done));
        if (!safe_copy(reinterpret_cast<const void*>(address + done), actual.data(), part.size()) ||
            !std::equal(part.begin(), part.end(), actual.begin()))
            return false;
    }
    return true;
}
#ifdef INFINIFUSION_DEVELOPMENT
std::uint64_t memory_queries() noexcept {
    return queries.load(std::memory_order_relaxed);
}
std::uint64_t memory_query_ns() noexcept {
    return query_ns.load(std::memory_order_relaxed);
}
#endif
bool is_readable_range(const void* address, std::size_t size) noexcept {
    return permits(address, size, false);
}
bool is_writable_range(const void* address, std::size_t size) noexcept {
    return permits(address, size, true);
}
}
