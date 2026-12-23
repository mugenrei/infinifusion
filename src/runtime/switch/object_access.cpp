#include "runtime/switch/object_access.hpp"

#include "platform/worker.hpp"
#include "unreal/engine_text.hpp"

#include <cstring>
#include <stdexcept>

namespace infinifusion::runtime::switch_runtime {
using platform::safe_read;
using platform::safe_read_at;

bool on_game_thread(std::uintptr_t main_base) noexcept {
    using Objects = build::Objects;
    return safe_read<std::uint8_t>(reinterpret_cast<const void*>(
               main_base + Objects::game_thread_known_rva)) == std::uint8_t{1} &&
           safe_read<std::uint32_t>(reinterpret_cast<const void*>(main_base + Objects::game_thread_id_rva)) ==
               platform::current_thread_id();
}

std::string ObjectAccess::resolve_name(const unreal::Name& name) {
    constexpr std::size_t block_size = 1u << 17;
    if (name.comparison_index < 0)
        return {};
    const auto* pool = reinterpret_cast<const std::uint8_t*>(image_ + build::Objects::name_pool_rva);
    const auto last_block = safe_read<std::uint32_t>(pool);
    const auto used = safe_read_at<std::uint32_t>(pool, 4);
    const auto index = static_cast<std::uint32_t>(name.comparison_index);
    const auto block = index >> 16;
    const std::size_t at = (index & 0xffff) * 2;
    if (!last_block || !used || block > *last_block)
        return {};
    const auto end = block == *last_block ? std::size_t{*used} : block_size;
    const auto* text =
        safe_read_at<const std::uint8_t*>(pool, 8 + std::ptrdiff_t{block} * 8).value_or(nullptr);
    const auto header =
        at + 2 <= end ? safe_read_at<std::uint16_t>(text, static_cast<std::ptrdiff_t>(at)) : std::nullopt;
    if (!header)
        return {};
    const std::size_t length = *header >> 6;
    const bool wide = *header & 1;
    const auto bytes = wide ? length * 2 : length;
    if (!length || at + 2 + bytes > end)
        return {};
    std::string output;
    try {
        if (wide) {
            std::u16string units(length, u'\0');
            if (!platform::safe_copy(text + at + 2, units.data(), bytes))
                return {};
            output = unreal::utf16_to_utf8(units);
        } else {
            output.resize(length);
            if (!platform::safe_copy(text + at + 2, output.data(), bytes))
                return {};
            (void)unreal::utf8_to_utf16(output);
        }
    } catch (const std::invalid_argument&) {
        return {};
    }
    if (name.number)
        output += '_' + std::to_string(name.number - 1);
    return output;
}

}
