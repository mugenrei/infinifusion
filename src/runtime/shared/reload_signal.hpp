#pragma once
#include <optional>
#include <string>
#include <string_view>

namespace infinifusion::runtime {

class ReloadSignal {
public:
    bool observe(std::optional<std::string_view> token) {
        if (!initialized_) {
            initialized_ = true;
            if (token)
                accepted_ = *token;
            return false;
        }
        if (!token || token->empty() || *token == accepted_) {
            pending_.clear();
            return false;
        }
        if (*token != pending_) {
            pending_ = *token;
            return false;
        }
        accepted_ = *token;
        pending_.clear();
        return true;
    }

private:
    bool initialized_{};
    std::string accepted_, pending_;
};

}
