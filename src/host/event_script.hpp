#pragma once
#include "formats/json.hpp"
#include <string>
#include <string_view>
#include <vector>

namespace infinifusion::host::event_script {

struct Part {
    std::string command;
    bool row{};
    json::Value description;
    std::string needs;
};

std::vector<Part> parts(const json::Value& description, std::string_view mod);

}
