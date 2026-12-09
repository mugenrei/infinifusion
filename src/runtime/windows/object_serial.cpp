#include "runtime/windows/engine_bindings.hpp"
#include "runtime/windows/build_descriptor.hpp"
#include "platform/services.hpp"
#include <array>
#include <cstddef>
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

using RegistryHeader = build::Objects::RegistryHeader;
using Slot = build::Objects::Slot;
using AllocateSerial = std::int32_t(__fastcall*)(void*, std::int32_t);

unreal::ObjectSerialOperation::Outcome enter(AllocateSerial entry, void* array, std::int32_t index) noexcept {
    unreal::ObjectSerialOperation::Outcome result{};
    __try {
        result.entered = true;
        const auto serial = entry(array, index);
        result.returned = true;
        result.index = index;
        result.serial = serial;
    } __except (EXCEPTION_EXECUTE_HANDLER) {

    }
    return result;
}

class ObjectSerialOperation final : public unreal::ObjectSerialOperation {
    std::uintptr_t base_{};
    std::uint64_t game_thread_{};
    bool matching_build_{};

    bool code() const noexcept {
        const auto address = base_ + build::Serial::operation_rva;
        platform::MemoryRegion region{};
        std::uint32_t error{};
        if (!platform::query_memory(reinterpret_cast<const void*>(address), region, error) ||
            !region.executable || address < region.base || address - region.base > region.size ||
            build::Serial::code.size() > region.size - (address - region.base))
            return false;
        std::array<std::uint8_t, build::Serial::code.size()> actual{};
        return platform::safe_copy(reinterpret_cast<const void*>(address), actual.data(), actual.size()) &&
               actual == build::Serial::code;
    }

    bool ready(void* object, std::int32_t index) const noexcept {
        if (!matching_build_ || !game_thread_ ||
            static_cast<std::uint64_t>(GetCurrentThreadId()) != game_thread_ || !object ||
            (reinterpret_cast<std::uintptr_t>(object) & 7) || index < 0 || !code())
            return false;
        const auto header_address = base_ + build::Objects::registry_rva;
        const auto header =
            platform::safe_read<RegistryHeader>(reinterpret_cast<const void*>(header_address));
        if (!header || !header->chunks || header->num_elements <= index ||
            header->max_elements < header->num_elements || header->num_chunks <= 0 ||
            header->num_chunks >= 4096 || header->max_chunks < header->num_chunks ||
            static_cast<std::uint64_t>(header->num_elements) >
                static_cast<std::uint64_t>(header->num_chunks) * build::Objects::elements_per_chunk)
            return false;
        const auto chunk_index = static_cast<std::uint32_t>(index) / build::Objects::elements_per_chunk;
        if (chunk_index >= static_cast<std::uint32_t>(header->num_chunks))
            return false;
        const auto chunk = platform::safe_read_at<std::uintptr_t>(
            reinterpret_cast<const void*>(header->chunks), chunk_index * sizeof(void*));
        if (!chunk || !*chunk || (*chunk & 7))
            return false;
        const auto delta =
            (static_cast<std::uint32_t>(index) % build::Objects::elements_per_chunk) * sizeof(Slot);
        if (*chunk > std::numeric_limits<std::uintptr_t>::max() - delta)
            return false;
        const auto slot_address = reinterpret_cast<const void*>(*chunk + delta);
        const auto before = platform::safe_read<Slot>(slot_address);
        const auto object_index = platform::safe_read_at<std::int32_t>(object, build::Objects::object_index);
        const auto klass = platform::safe_read_at<void*>(object, build::Objects::reflection.object_class);
        const auto confirmed_index =
            platform::safe_read_at<std::int32_t>(object, build::Objects::object_index);
        const auto confirmed_class =
            platform::safe_read_at<void*>(object, build::Objects::reflection.object_class);
        const auto after = platform::safe_read<Slot>(slot_address);
        const auto confirmed_header =
            platform::safe_read<RegistryHeader>(reinterpret_cast<const void*>(header_address));
        const auto confirmed_chunk = platform::safe_read_at<std::uintptr_t>(
            reinterpret_cast<const void*>(header->chunks), chunk_index * sizeof(void*));

        const auto master = platform::safe_read<std::int32_t>(reinterpret_cast<const void*>(
            header_address - build::Serial::registry_this_delta + build::Serial::master_offset));
        return before && after && before->object == object && after->object == object &&
               before->serial >= 0 && before->serial == after->serial && before->flags == after->flags &&
               object_index && confirmed_index && *object_index == index && *confirmed_index == index &&
               klass && confirmed_class && *klass == *confirmed_class && confirmed_header &&
               *header == *confirmed_header && confirmed_chunk && *chunk == *confirmed_chunk && master &&
               *master >= 1000 && *master != std::numeric_limits<std::int32_t>::max();
    }

public:
    ObjectSerialOperation(std::uint8_t* base, std::uint32_t timestamp, std::uint32_t image_size,
                          std::uint64_t game_thread) noexcept
        : base_(reinterpret_cast<std::uintptr_t>(base)), game_thread_(game_thread),
          matching_build_(base && timestamp == build::Image::timestamp &&
                          image_size == build::Image::image_size &&
                          base_ <= std::numeric_limits<std::uintptr_t>::max() - build::Image::image_size) {}

    Outcome assign(void* object, std::int32_t expected_index) noexcept override {
        if (!ready(object, expected_index))
            return {};
        return enter(reinterpret_cast<AllocateSerial>(base_ + build::Serial::operation_rva),
                     reinterpret_cast<void*>(base_ + build::Objects::registry_rva -
                                             build::Serial::registry_this_delta),
                     expected_index);
    }
};

}

std::unique_ptr<unreal::ObjectSerialOperation>
make_object_serial_operation(std::uint8_t* base, std::uint32_t timestamp, std::uint32_t image_size,
                             std::uint64_t expected_game_thread) {
    return std::make_unique<ObjectSerialOperation>(base, timestamp, image_size, expected_game_thread);
}

}
