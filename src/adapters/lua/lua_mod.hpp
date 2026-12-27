#pragma once

#include "infinifusion/api.h"
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::adapters {

class LuaMod final {
public:
    LuaMod();
    ~LuaMod();
    LuaMod(const LuaMod&) = delete;
    LuaMod& operator=(const LuaMod&) = delete;
    bool load(std::string_view source, std::string_view chunk_name);

    bool add(std::string_view name, std::string_view source, std::string_view chunk_name);
    const std::string& error() const;

    bool initialize(const IF_Api&, IF_Owner, std::vector<std::string> mods = {});
    bool poll();

    bool outdated();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}
