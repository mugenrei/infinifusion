#include "game/save_part.hpp"
#include <cstring>
#include <utility>
#include <vector>

namespace infinifusion::game {
namespace {
constexpr char magic[4]{'I', 'F', 'S', 'V'};

constexpr std::ptrdiff_t body_in_object = 40, index_in_object = 12;
const std::byte* object_of(const void* body) {
    return static_cast<const std::byte*>(body) - body_in_object;
}

bool saves(const void* archive) {
    return std::to_integer<int>(static_cast<const std::byte*>(archive)[40]) & 2;
}
bool loads(const void* archive) {
    return std::to_integer<int>(static_cast<const std::byte*>(archive)[40]) & 1;
}
void* function(void* archive, std::size_t place) {
    return (*static_cast<void***>(archive))[place];
}
}

void SavePart::keep(const void* body, std::string text) {
    Part part{std::move(text), 0};
    std::memcpy(&part.index, object_of(body) + index_in_object, sizeof(part.index));
    std::scoped_lock lock(mutex_);
    parts_.insert_or_assign(body, std::move(part));
}

void SavePart::file(const void* body, void* archive) {
    const auto serialize = [&](void* data, std::size_t size) {
        reinterpret_cast<void (*)(void*, void*, std::int64_t)>(function(archive, layout_.serialize))(
            archive, data, static_cast<std::int64_t>(size));
    };
    if (saves(archive)) {
        std::string text;
        {
            std::scoped_lock lock(mutex_);
            if (const auto found = parts_.find(body); found != parts_.end())
                text = found->second.text;
        }
        if (text.empty())
            return;
        const std::uint64_t length = text.size();
        std::vector<char> part((head_size + text.size() + step - 1) / step * step);
        if (layout_.room && part.size() > layout_.room) {
            uses_.error("what mods keep takes " + std::to_string(length) +
                        " bytes and this save has room for " + std::to_string(text_room(layout_.room)) +
                        "; the game saved without it");
            return;
        }
        std::memcpy(part.data(), magic, sizeof(magic));
        std::memcpy(part.data() + 8, &length, sizeof(length));
        std::memcpy(part.data() + head_size, text.data(), text.size());
        serialize(part.data(), part.size());
        return;
    }
    if (!loads(archive))
        return;
    const auto ask = [&](std::size_t place) {
        return reinterpret_cast<std::int64_t (*)(void*)>(function(archive, place))(archive);
    };
    const auto left = [&] {
        return static_cast<std::uint64_t>(ask(layout_.total_size) - ask(layout_.tell));
    };
    std::string text;
    if (ask(layout_.total_size) >= ask(layout_.tell) && left() >= head_size) {
        char head[head_size]{};
        serialize(head, sizeof(head));
        std::uint64_t length{};
        std::memcpy(&length, head + 8, sizeof(length));
        if (!std::memcmp(head, magic, sizeof(magic))) {
            if (length <= left()) {
                text.resize(static_cast<std::size_t>(length));
                serialize(text.data(), text.size());
            } else
                uses_.error("what mods keep in a save is cut short; the game loads without it");
        }
    }
    keep(body, std::move(text));
}

void SavePart::state(const void* body, bool saving) {
    if (saving) {
        keep(body, uses_.text());
        return;
    }

    std::optional<std::string> text;
    {
        std::scoped_lock lock(mutex_);
        if (const auto found = parts_.find(body); found != parts_.end())
            text = found->second.text;
    }
    uses_.taken(std::move(text));
}

void SavePart::forget(const std::function<bool(const void*, std::int32_t)>& alive) {
    std::scoped_lock lock(mutex_);
    std::erase_if(parts_, [&](const auto& item) { return !alive(object_of(item.first), item.second.index); });
}

}
