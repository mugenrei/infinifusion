#include "platform/windows/native_module.hpp"

#include <windows.h>

#include <mutex>
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::platform {
namespace {

std::string utf8(std::wstring_view text) {
    if (text.empty())
        return {};
    const int size = ::WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0,
                                           nullptr, nullptr);
    if (size <= 0)
        return "<Windows diagnostic text conversion failed>";
    std::string result(static_cast<std::size_t>(size), '\0');
    if (::WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), result.data(), size,
                              nullptr, nullptr) != size)
        return "<Windows diagnostic text conversion failed>";
    return result;
}

std::string system_error(const char* operation, DWORD code) {
    wchar_t* buffer{};
    const DWORD length = ::FormatMessageW(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr,
        code, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), reinterpret_cast<wchar_t*>(&buffer), 0, nullptr);
    std::wstring detail;
    if (length && buffer)
        detail.assign(buffer, buffer + length);
    if (buffer)
        ::LocalFree(buffer);
    while (!detail.empty() && (detail.back() == L'\r' || detail.back() == L'\n' || detail.back() == L' '))
        detail.pop_back();
    std::string message = operation;
    message += " failed (Windows error ";
    message += std::to_string(code);
    message += ')';
    if (!detail.empty())
        message += ": " + utf8(detail);
    return message;
}

class WindowsNativeModuleLoader final : public NativeModuleLoader {
public:
    ModuleReadiness readiness() const noexcept override { return {ModuleReadinessState::Ready, {}}; }

    std::string_view module_extension() const noexcept override { return ".dll"; }

    NativeModuleLoad load(const std::filesystem::path& absolute_file) override {
        if (!absolute_file.is_absolute())
            return {ModuleLoadStatus::Rejected, {}, "native module path must be absolute"};
        if (!has_module_extension(absolute_file, module_extension()))
            return {ModuleLoadStatus::Rejected, {}, "Windows native modules require a .dll filename"};

        const HMODULE module = ::LoadLibraryExW(
            absolute_file.c_str(), nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!module) {
            const DWORD code = ::GetLastError();
            return {ModuleLoadStatus::Failed, {}, system_error("LoadLibraryExW", code)};
        }

        {
            std::lock_guard lock(mutex_);
            try {
                pinned_modules_.push_back(module);
            } catch (...) {
                return {ModuleLoadStatus::Failed,
                        {},
                        "native module loaded and remains pinned, but its handle record could not be stored"};
            }
        }

        const FARPROC address = ::GetProcAddress(module, "Infinifusion_PluginEntry");
        if (!address) {
            const DWORD code = ::GetLastError();
            return {ModuleLoadStatus::Rejected,
                    {},
                    system_error("GetProcAddress(Infinifusion_PluginEntry)", code)};
        }
        return {ModuleLoadStatus::Loaded, reinterpret_cast<IF_PluginEntry>(address), {}};
    }

private:
    std::mutex mutex_;
    std::vector<HMODULE> pinned_modules_;
};

}

std::unique_ptr<NativeModuleLoader> make_native_module_loader() {
    return std::make_unique<WindowsNativeModuleLoader>();
}

}
