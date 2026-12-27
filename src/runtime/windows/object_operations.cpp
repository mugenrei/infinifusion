#include "platform/services.hpp"
#include "runtime/windows/build_descriptor.hpp"
#include "runtime/windows/engine_bindings.hpp"

#include <Windows.h>

namespace infinifusion::runtime::windows {
namespace {

using Allocate = std::int32_t (*)(void* registry, std::int32_t index);
unreal::ObjectOperations::Outcome enter(Allocate allocate, void* registry, std::int32_t index) noexcept {
    unreal::ObjectOperations::Outcome result{.entered = true};
    __try {
        result.serial = allocate(registry, index);
        result.index = index;
        result.returned = true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
    }
    return result;
}

void* archetype_of(void* (*get)(void*), void* object) noexcept {
    __try {
        return get(object);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}
bool refresh_class(void (*refresh)(void*), CRITICAL_SECTION* lock, void* klass) noexcept {
    __try {
        EnterCriticalSection(lock);
        __try {
            refresh(klass);
        } __finally {
            LeaveCriticalSection(lock);
        }
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

class ObjectOperations final : public unreal::ObjectOperations {
    std::uintptr_t base_;
    std::uint64_t game_thread_;

public:
    ObjectOperations(std::uint8_t* image, std::uint64_t game_thread)
        : base_(reinterpret_cast<std::uintptr_t>(image)), game_thread_(game_thread) {}

    Outcome assign(void*, std::int32_t index) noexcept override {
        const auto allocate = base_ + build::Serial::operation_rva;
        if (GetCurrentThreadId() != game_thread_ || !platform::code_matches(allocate, build::Serial::code))
            return {};
        return enter(reinterpret_cast<Allocate>(allocate),
                     reinterpret_cast<void*>(base_ + build::Objects::registry_rva -
                                             build::Serial::registry_this_delta),
                     index);
    }
    void* archetype(void* object) noexcept override {
        const auto get = base_ + build::Archetypes::get_rva;
        if (!object || GetCurrentThreadId() != game_thread_ ||
            !platform::code_matches(get, build::Archetypes::get))
            return nullptr;
        return archetype_of(reinterpret_cast<void* (*)(void*)>(get), object);
    }
    bool refresh_defaults(void* klass) noexcept override {
        const auto refresh = base_ + build::Archetypes::refresh_rva;
        if (!klass || GetCurrentThreadId() != game_thread_ ||
            !platform::code_matches(refresh, build::Archetypes::refresh))
            return false;
        return refresh_class(reinterpret_cast<void (*)(void*)>(refresh),
                             reinterpret_cast<CRITICAL_SECTION*>(static_cast<std::uint8_t*>(klass) +
                                                                 build::Archetypes::class_lock),
                             klass);
    }
};

}

std::unique_ptr<unreal::ObjectOperations> make_object_operations(std::uint8_t* image,
                                                                 std::uint64_t game_thread) {
    return std::make_unique<ObjectOperations>(image, game_thread);
}

}
