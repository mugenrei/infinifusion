#include "runtime/windows/object_access.hpp"

#include "platform/worker.hpp"
#include "unreal/engine_text.hpp"

#include <Windows.h>

#include <array>
#include <stdexcept>

namespace infinifusion::runtime::windows {
namespace {
using AppendString = void (*)(const unreal::Name*, unreal::StringHeader&);
bool append_string(AppendString function, const unreal::Name& name, unreal::StringHeader& text) noexcept {
    __try {
        function(&name, text);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
}

bool ObjectAccess::on_game_thread() noexcept {
    return platform::current_thread_id() == game_thread_;
}

std::string ObjectAccess::resolve_name(const unreal::Name& name) {
    if (name.comparison_index < 0)
        return {};

    std::array<char16_t, 2048> buffer{};
    unreal::StringHeader text{buffer.data(), 0, static_cast<std::int32_t>(buffer.size())};
    if (!append_string(reinterpret_cast<AppendString>(image_ + build::Objects::append_string_rva), name,
                       text) ||
        text.data != buffer.data() || text.num < 0 || static_cast<std::size_t>(text.num) > buffer.size())
        return {};
    auto length = static_cast<std::size_t>(text.num);
    if (length && !buffer[length - 1])
        --length;
    try {
        return unreal::utf16_to_utf8({buffer.data(), length});
    } catch (const std::invalid_argument&) {
        return {};
    }
}

}
