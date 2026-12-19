#pragma once

#include "infinifusion/api.h"
#include <memory>
#include <string>
#include <string_view>

namespace infinifusion::adapters {

struct LuaMetadata {
    std::string id, name;
    int32_t priority{};
};

class LuaMod final {
public:
    LuaMod();
    ~LuaMod();
    LuaMod(const LuaMod&) = delete;
    LuaMod& operator=(const LuaMod&) = delete;
    bool load(std::string_view source, std::string_view chunk_name);
    const LuaMetadata& metadata() const;
    const std::string& error() const;
    bool initialize(const IF_Api&, IF_Owner);
    bool poll();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}
