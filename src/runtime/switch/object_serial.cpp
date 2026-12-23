#include "platform/services.hpp"
#include "runtime/switch/build_descriptor.hpp"
#include "runtime/switch/engine_bindings.hpp"
#include "runtime/switch/object_access.hpp"

namespace infinifusion::runtime::switch_runtime {
namespace {

struct WeakReference {
    std::int32_t index{-1}, serial{};
};
using Set = void (*)(const void* property, WeakReference* value, void* object);

class ObjectSerialOperation final : public unreal::ObjectSerialOperation {
    std::uintptr_t base_;

public:
    explicit ObjectSerialOperation(std::uint64_t certified_main_base) : base_(certified_main_base) {}

    Outcome assign(void* object, std::int32_t) noexcept override {
        const auto set = base_ + build::Serial::setter_rva;
        if (!on_game_thread(base_) || !platform::code_matches(set, build::Serial::code))
            return {};
        WeakReference weak;
        reinterpret_cast<Set>(set)(nullptr, &weak, object);
        return {true, true, weak.index, weak.serial};
    }
};

}

std::unique_ptr<unreal::ObjectSerialOperation>
make_object_serial_operation(std::uint64_t certified_main_base) {
    return std::make_unique<ObjectSerialOperation>(certified_main_base);
}

}
