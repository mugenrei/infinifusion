#include "platform/services.hpp"
#include "runtime/shared/value_operations.hpp"
#include "runtime/windows/build_descriptor.hpp"
#include "runtime/windows/engine_bindings.hpp"

#include <Windows.h>

namespace infinifusion::runtime::windows {
namespace {

struct Backend {
    using Values = build::Values;
    using Objects = build::Objects;
    std::uintptr_t base;
    std::uint64_t thread;

    Backend(std::uint8_t* image, std::uint64_t game_thread)
        : base(reinterpret_cast<std::uintptr_t>(image)), thread(game_thread) {}
    bool admitted() const { return base && GetCurrentThreadId() == thread; }
    void* entry(std::uintptr_t rva, std::span<const std::uint8_t> bytes) const {
        return platform::code_matches(base + rva, bytes) ? reinterpret_cast<void*>(base + rva) : nullptr;
    }
    void* slot(void* object, std::ptrdiff_t offset) const {
        const auto table = platform::safe_read<void*>(object).value_or(nullptr);
        auto* function = platform::safe_read_at<void*>(table, offset).value_or(nullptr);
        const auto at = reinterpret_cast<std::uintptr_t>(function);
        platform::MemoryRegion region{};
        return at >= base && at - base < build::Image::image_size &&
                       platform::query_region(function, region) && region.executable
                   ? function
                   : nullptr;
    }
    bool import_certified() const { return true; }

    template <class... P> static bool call(void (*function)(P...), std::type_identity_t<P>... args) noexcept {
        __try {
            function(args...);
            return true;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            return false;
        }
    }
    template <class R, class... P>
    static bool call(R& result, R (*function)(P...), std::type_identity_t<P>... args) noexcept {
        __try {
            result = function(args...);
            return true;
        } __except (EXCEPTION_EXECUTE_HANDLER) {
            return false;
        }
    }
    static bool remove_entry(bool& removed, void* function, void* property, void* map, const void* key) {
        using Remove = bool (*)(void*, void*, const void*);
        return call(removed, reinterpret_cast<Remove>(function), map, property, key);
    }
    static bool make_name(void* function, std::vector<char16_t>& text, unreal::Name& name) {
        using Convert = unreal::Name* (*)(unreal::Name*, const unreal::StringHeader*);
        const auto length = static_cast<std::int32_t>(text.size());
        const unreal::StringHeader borrowed{text.data(), length, length};
        unreal::Name* returned{};
        return call(returned, reinterpret_cast<Convert>(function), &name, &borrowed) && returned == &name;
    }

    static const void* const* diagnostics() {
        static const void* const table[]{
            reinterpret_cast<const void*>(&ErrorDevice::destroy),
            reinterpret_cast<const void*>(&ErrorDevice::serialize_timed),
            reinterpret_cast<const void*>(&ErrorDevice::serialize),
            reinterpret_cast<const void*>(&ErrorDevice::nothing),
            reinterpret_cast<const void*>(&ErrorDevice::nothing),
            reinterpret_cast<const void*>(&ErrorDevice::nothing),
            reinterpret_cast<const void*>(&ErrorDevice::yes),
            reinterpret_cast<const void*>(&ErrorDevice::no),
            reinterpret_cast<const void*>(&ErrorDevice::no)};
        return table;
    }
};

}

std::unique_ptr<unreal::ValueOperations> make_value_operations(std::uint8_t* image,
                                                               std::uint64_t game_thread) {
    return std::make_unique<NativeValues<Backend>>(image, game_thread);
}

}
