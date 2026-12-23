#include "runtime/switch/build_descriptor.hpp"
#include "native_loader_lifecycle.hpp"
#include "api_runtime.hpp"
#include "platform/services.hpp"
#include "platform/switch/native_module.hpp"

#include <atomic>
#include <limits>

namespace infinifusion::runtime::switch_runtime {
namespace {

std::atomic<u64> original_initialize{}, observed_sdk_base{};

std::uint32_t initialize() {
    const auto sdk_base = observed_sdk_base.load(std::memory_order_acquire);
    const auto original = original_initialize.load(std::memory_order_acquire);
    auto token = platform::switch_runtime::begin_native_loader_initialization(sdk_base);
    std::uint32_t result{};
    {
        struct Release {
            platform::switch_runtime::NativeLoaderInitialization& token;
            ~Release() { platform::switch_runtime::end_native_loader_initialization(token); }
        } release{token};
        using Initialize = std::uint32_t (*)();
        result = reinterpret_cast<Initialize>(original)();
        platform::switch_runtime::notify_native_loader_initialized(sdk_base, result);
    }

    native_loader_initialized(sdk_base, result);
    return result;
}

}

platform::switch_runtime::CodePatch install_native_loader_observer(u64 main_base, u64 sdk_base) {
    constexpr platform::switch_runtime::CodePatch rejected{0xf001, false, true, true};
    if (!main_base || !sdk_base || (main_base & 4095) || (sdk_base & 4095) ||
        main_base >
            std::numeric_limits<u64>::max() - build::NativeLoaderImport::initialize_slot_rva - sizeof(u64) ||
        sdk_base > std::numeric_limits<u64>::max() - build::NativeLoader::initialize_sdk_rva -
                       build::NativeLoader::initialize_sdk_prefix.size() ||
        !platform::code_matches(main_base + build::NativeLoaderImport::initialize_plt_rva,
                      build::NativeLoaderImport::initialize_plt_prefix) ||
        !platform::code_matches(sdk_base + build::NativeLoader::initialize_sdk_rva,
                      build::NativeLoader::initialize_sdk_prefix))
        return rejected;
    const auto slot = main_base + build::NativeLoaderImport::initialize_slot_rva;
    platform::MemoryRegion region{};
    std::uint32_t error{};
    if ((slot & 7) || !platform::query_memory(reinterpret_cast<const void*>(slot), region, error) ||
        !region.readable || !region.writable || slot < region.base || slot - region.base > region.size ||
        sizeof(u64) > region.size - (slot - region.base))
        return rejected;
    auto* destination = reinterpret_cast<u64*>(slot);
    const auto original = sdk_base + build::NativeLoader::initialize_sdk_rva;

    const auto held = __atomic_load_n(destination, __ATOMIC_ACQUIRE);
    const auto binder = main_base + build::NativeLoaderImport::binder_rva;
    if (held != original &&
        (held != binder || !platform::code_matches(binder, build::NativeLoaderImport::binder_prefix)))
        return rejected;

    original_initialize.store(original, std::memory_order_release);
    observed_sdk_base.store(sdk_base, std::memory_order_release);
    auto expected = held;
    const auto callback = reinterpret_cast<u64>(&initialize);
    if (!__atomic_compare_exchange_n(destination, &expected, callback, false, __ATOMIC_ACQ_REL,
                                     __ATOMIC_ACQUIRE))
        return rejected;
    if (__atomic_load_n(destination, __ATOMIC_ACQUIRE) != callback)
        return {0xf001, false, false, true};

    return {0, true, false, true};
}

}
