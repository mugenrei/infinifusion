#pragma once
#include "infinifusion/api.h"
#include <algorithm>
#include <filesystem>
#include <memory>
#include <string>
#include <string_view>

namespace infinifusion::platform {

enum class ModuleLoadStatus { Loaded, NotReady, Rejected, Failed, Uncertain };
enum class ModuleReadinessState { Ready, Waiting, Rejected };
struct ModuleReadiness {
    ModuleReadinessState state{ModuleReadinessState::Waiting};

    std::string_view message;
};
struct NativeModuleLoad {
    ModuleLoadStatus status{ModuleLoadStatus::Rejected};
    IF_PluginEntry entry{};
    std::string message;
};

class NativeModuleLoader {
public:
    virtual ~NativeModuleLoader() = default;
    virtual ModuleReadiness readiness() const noexcept = 0;
    virtual NativeModuleLoad load(const std::filesystem::path& absolute_file) = 0;

    virtual std::string_view module_extension() const noexcept = 0;
};

inline bool has_module_extension(const std::filesystem::path& file, std::string_view extension) {
    const auto own = file.extension().u8string();
    return std::equal(own.begin(), own.end(), extension.begin(), extension.end(), [](char8_t a, char b) {
        return (a >= u8'A' && a <= u8'Z' ? a + 32 : a) == static_cast<unsigned char>(b);
    });
}

}
