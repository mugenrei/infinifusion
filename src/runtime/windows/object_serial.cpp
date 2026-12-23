#include "platform/services.hpp"
#include "runtime/windows/build_descriptor.hpp"
#include "runtime/windows/engine_bindings.hpp"

#include <Windows.h>

namespace infinifusion::runtime::windows {
namespace {

using Allocate = std::int32_t (*)(void* registry, std::int32_t index);
unreal::ObjectSerialOperation::Outcome enter(Allocate allocate, void* registry, std::int32_t index) noexcept {
    unreal::ObjectSerialOperation::Outcome result{.entered = true};
    __try {
        result.serial = allocate(registry, index);
        result.index = index;
        result.returned = true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
    }
    return result;
}

class ObjectSerialOperation final : public unreal::ObjectSerialOperation {
    std::uintptr_t base_;
    std::uint64_t game_thread_;

public:
    ObjectSerialOperation(std::uint8_t* image, std::uint64_t game_thread)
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
};

}

std::unique_ptr<unreal::ObjectSerialOperation> make_object_serial_operation(std::uint8_t* image,
                                                                            std::uint64_t game_thread) {
    return std::make_unique<ObjectSerialOperation>(image, game_thread);
}

}
