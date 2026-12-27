#pragma once
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
#include <string>

namespace infinifusion::game {

struct SaveLayout {
    std::size_t tell, total_size, serialize;

    std::size_t room;
};

class SavePart {
public:
    struct Uses {
        std::function<std::string()> text;

        std::function<void(std::optional<std::string>)> taken;
        std::function<void(const std::string&)> error;
    };
    SavePart(const SaveLayout& layout, Uses uses) : layout_(layout), uses_(std::move(uses)) {}

    static constexpr std::size_t text_room(std::size_t room) { return room ? room - head_size : 0; }

    void file(const void* body, void* archive);

    void state(const void* body, bool saving);

    void forget(const std::function<bool(const void* object, std::int32_t index)>& alive);

private:
    static constexpr std::size_t
        head_size = 16,

        step = 16 * 1024;
    struct Part {
        std::string text;
        std::int32_t index{};
    };
    void keep(const void* body, std::string text);

    const SaveLayout layout_;
    const Uses uses_;
    std::mutex mutex_;
    std::map<const void*, Part> parts_;
};

}
