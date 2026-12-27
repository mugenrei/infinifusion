#pragma once
#include "formats/json.hpp"
#include "host/callbacks.hpp"
#include "host/game_services.hpp"
#include <functional>
#include <optional>
#include <string>
#include <string_view>

namespace infinifusion::host::mod_functions {
inline constexpr std::string_view offer = "infinifusion.offer", before = "infinifusion.mod.pre",
                                  after = "infinifusion.mod.post", service = "infinifusion.mod";

class Call final : public CallbackFrame {
public:
    explicit Call(json::Value arguments) : arguments_(std::move(arguments)) {}
    enum class Phase { Before, Runs, After } phase{};
    const json::Value& results() const { return results_; }
    const std::string& error() const { return error_; }
    core::Result<core::Value> get(std::string_view name) const override;
    core::Result<core::Value> check(std::string_view name, const core::Value&,
                                    const core::Value*) const override;
    core::Error set(std::string_view name, const core::Value&) override;

private:
    json::Value arguments_, results_{json::Value::Array{}};
    std::string error_;
};

std::optional<json::Value> list(std::string_view text);

core::Error check(Callbacks&, const std::function<bool(std::string_view)>& runs, std::string_view owner,
                  std::string_view point, std::string& target);

InvokeOutcome run(Callbacks&, const FunctionCall& call, bool there);

}
