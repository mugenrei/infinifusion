#include "runtime/switch/engine_bindings.hpp"
#include "runtime/switch/build_descriptor.hpp"
#include "runtime/switch/object_access.hpp"
#include "platform/services.hpp"
#include <array>
#include <cstddef>
#include <limits>

namespace infinifusion::runtime::switch_runtime {
namespace {

using WeakPair = build::Serial::WeakPair;
using Setter = void (*)(const void*, WeakPair*, void*);

class ObjectSerialOperation final : public unreal::ObjectSerialOperation {
    std::uintptr_t base_{};
    ObjectAccess access_;
    bool valid_base_{};

    bool code() const noexcept {
        const auto address = base_ + build::Serial::setter_rva;
        platform::MemoryRegion region{};
        std::uint32_t error{};
        if (!platform::query_memory(reinterpret_cast<const void*>(address), region, error) ||
            !region.executable || address < region.base || address - region.base > region.size ||
            build::Serial::code.size() > region.size - (address - region.base))
            return false;
        std::array<std::uint8_t, build::Serial::code.size()> actual{};
        const auto route = platform::safe_read_at<std::uintptr_t>(
            reinterpret_cast<const void*>(base_ + build::Serial::vtable_rva), build::Serial::setter_slot);
        return route && *route == address &&
               platform::safe_copy(reinterpret_cast<const void*>(address), actual.data(), actual.size()) &&
               actual == build::Serial::code;
    }

    bool ready(void* object, std::int32_t expected_index) noexcept {
        try {
            const auto address = reinterpret_cast<std::uintptr_t>(object);
            if (!valid_base_ || !address || address >= build::MainImage::max_address || (address & 7) ||
                expected_index < 0 || !access_.game_thread() || !code())
                return false;
            const auto registry = access_.registry();
            const auto before = access_.object(object);
            if (!registry || !before || before->index != expected_index)
                return false;
            const auto first = access_.slot(*registry, expected_index);
            const auto confirmed = access_.object(object);
            const auto second = access_.slot(*registry, expected_index);
            const auto master = platform::safe_read<std::int32_t>(
                reinterpret_cast<const void*>(base_ + build::Serial::master_rva));
            return first && second && confirmed && first->object == object && second->object == object &&
                   first->serial >= 0 && first->serial == second->serial && first->flags == second->flags &&
                   confirmed->index == expected_index && confirmed->klass == before->klass && master &&
                   *master >= 1000 && *master != std::numeric_limits<std::int32_t>::max();
        } catch (...) {

            return false;
        }
    }

public:
    explicit ObjectSerialOperation(std::uint64_t certified_main_base) noexcept
        : base_(static_cast<std::uintptr_t>(certified_main_base)), access_(certified_main_base),
          valid_base_(certified_main_base && !(certified_main_base & 3) &&
                      certified_main_base <
                          build::MainImage::max_address - build::Serial::master_rva - sizeof(void*)) {}

    Outcome assign(void* object, std::int32_t expected_index) noexcept override {
        if (!ready(object, expected_index))
            return {};
        WeakPair weak{};
        Outcome result{};

        result.entered = true;
        reinterpret_cast<Setter>(base_ + build::Serial::setter_rva)(nullptr, &weak, object);

        result.returned = true;
        result.index = weak.index;
        result.serial = weak.serial;
        return result;
    }
};

}

std::unique_ptr<unreal::ObjectSerialOperation>
make_object_serial_operation(std::uint64_t certified_main_base) {
    return std::make_unique<ObjectSerialOperation>(certified_main_base);
}

}
