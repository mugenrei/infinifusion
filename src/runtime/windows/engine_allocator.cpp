#include "runtime/windows/engine_bindings.hpp"
#include "runtime/windows/build_descriptor.hpp"
#include "platform/services.hpp"
#include <array>
#include <limits>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

namespace infinifusion::runtime::windows {
namespace {

static_assert(sizeof(std::uintptr_t) == sizeof(std::uint64_t));

using Realloc = void*(__fastcall*)(void*, std::size_t, std::uint32_t);

bool invoke_raw(Realloc entry, void* owned, std::size_t bytes, void** result, std::uint32_t alignment) {
    __try {
        *result = entry(owned, bytes, alignment);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

bool invoke(Realloc entry, void* owned, std::size_t bytes, void** result, std::uint32_t alignment) noexcept {
    try {
        return invoke_raw(entry, owned, bytes, result, alignment);
    } catch (...) {
        return false;
    }
}

class EngineAllocator final : public unreal::EngineAllocator {
    std::uintptr_t base_{};
    std::uint64_t game_thread_{};
    bool matching_build_{};

    bool executable(const void* pointer) const noexcept {
        const auto address = reinterpret_cast<std::uintptr_t>(pointer);
        platform::MemoryRegion region{};
        return address >= base_ && address - base_ < build::Image::image_size &&
               platform::query_region(pointer, region) && region.executable;
    }

    bool identity(Certificate& result) const noexcept {
        const auto allocator =
            platform::safe_read_at<void*>(reinterpret_cast<const void*>(base_), build::Allocator::global_rva);
        const auto vtable = allocator && *allocator ? platform::safe_read<void*>(*allocator) : std::nullopt;
        const auto function = vtable && *vtable
                                  ? platform::safe_read_at<void*>(*vtable, build::Allocator::realloc_slot)
                                  : std::nullopt;
        if (!allocator || !*allocator || !vtable || !*vtable || !function || !executable(*function))
            return false;
        result = {};
        result.allocator = *allocator;
        result.vtable = *vtable;
        result.function = *function;

        return true;
    }

public:
    EngineAllocator(std::uint8_t* base, std::uint32_t timestamp, std::uint32_t image_size,
                    std::uint64_t game_thread) noexcept
        : base_(reinterpret_cast<std::uintptr_t>(base)), game_thread_(game_thread),
          matching_build_(base && timestamp == build::Image::timestamp &&
                          image_size == build::Image::image_size &&
                          base_ <= std::numeric_limits<std::uintptr_t>::max() - build::Image::image_size) {}

    bool certify(Certificate& result) noexcept override {
        result = {};
        if (!matching_build_ || !game_thread_ ||
            static_cast<std::uint64_t>(GetCurrentThreadId()) != game_thread_)
            return false;
        const auto* wrapper = reinterpret_cast<const void*>(base_ + build::Allocator::wrapper_rva);
        std::array<std::uint8_t, build::Allocator::wrapper_bytes.size()> code{};
        if (!executable(wrapper) || !platform::safe_copy(wrapper, code.data(), code.size()) ||
            code != build::Allocator::wrapper_bytes)
            return false;
        Certificate current{}, confirmed{};
        if (!identity(current) || !identity(confirmed) || current != confirmed)
            return false;
        result = current;
        return true;
    }

    bool unchanged(const Certificate& expected) noexcept override {
        Certificate current{};
        return certify(current) && current == expected;
    }

    bool resize(const Certificate& expected, void* owned, std::size_t bytes, void** result,
                std::uint32_t alignment) noexcept override {
        if (!result || (alignment && (alignment & (alignment - 1))) || !unchanged(expected))
            return false;
        void* returned{};
        if (!invoke(reinterpret_cast<Realloc>(base_ + build::Allocator::wrapper_rva), owned, bytes, &returned,
                    alignment))
            return false;
        *result = returned;
        return bytes ? returned && (!alignment || reinterpret_cast<std::uintptr_t>(returned) % alignment == 0)
                     : !returned;
    }
};

}

std::unique_ptr<unreal::EngineAllocator> make_engine_allocator(std::uint8_t* base, std::uint32_t timestamp,
                                                               std::uint32_t image_size,
                                                               std::uint64_t expected_game_thread) {
    return std::make_unique<EngineAllocator>(base, timestamp, image_size, expected_game_thread);
}

}
