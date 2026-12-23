#include "runtime/windows/engine_bindings.hpp"
#include "runtime/windows/build_descriptor.hpp"
#include "platform/services.hpp"

#include <Windows.h>

namespace infinifusion::runtime::windows {
namespace {

using Realloc = void*(__fastcall*)(void*, std::size_t, std::uint32_t);

bool invoke(Realloc entry, void* owned, std::size_t bytes, void** result, std::uint32_t alignment) noexcept {
    __try {
        *result = entry(owned, bytes, alignment);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

class EngineAllocator final : public unreal::EngineAllocator {
    std::uintptr_t base_;
    std::uint64_t game_thread_;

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
    EngineAllocator(std::uint8_t* image, std::uint64_t game_thread) noexcept
        : base_(reinterpret_cast<std::uintptr_t>(image)), game_thread_(game_thread) {}

    bool certify(Certificate& result) noexcept override {
        result = {};
        if (!base_ || GetCurrentThreadId() != game_thread_ ||
            !platform::code_matches(base_ + build::Allocator::wrapper_rva, build::Allocator::wrapper_bytes))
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

std::unique_ptr<unreal::EngineAllocator> make_engine_allocator(std::uint8_t* image,
                                                               std::uint64_t game_thread) {
    return std::make_unique<EngineAllocator>(image, game_thread);
}

}
