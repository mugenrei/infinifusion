#pragma once

#include "platform/native_module.hpp"
#include <cstdint>
#include <optional>

namespace infinifusion::platform::switch_runtime {

struct NativeLoaderInitialization {
    std::uint64_t owner_thread{};
};
NativeLoaderInitialization begin_native_loader_initialization(std::uint64_t sdk_base) noexcept;
void end_native_loader_initialization(NativeLoaderInitialization& token) noexcept;

void notify_native_loader_initialized(std::uint64_t sdk_base, std::uint32_t result) noexcept;

std::optional<std::uint32_t> native_loader_initialization_result(std::uint64_t sdk_base) noexcept;

std::unique_ptr<NativeModuleLoader> make_native_module_loader(std::uint64_t certified_sdk_base);

}
