#pragma once

#include "core/provider.hpp"
#include <functional>
#include <map>
#include <string>
#include <string_view>
#include <vector>
#include <utility>

namespace infinifusion::unreal {

class ConsoleVariableProvider final : public core::Provider {
public:

    using Get = std::function<core::Result<double>(const std::string& name, bool whole)>;
    using Run = std::function<core::Error(const std::string& command)>;
    ConsoleVariableProvider(Get get, Run run) : get_(std::move(get)), run_(std::move(run)) {}

    std::string_view id() const noexcept override { return "unreal.console_variable"; }
    core::Result<core::Region> bind(const core::ResourceLocator&, const core::PropertyPath&) override;
    core::Error validate(const core::Region&) override;
    core::Result<core::EncodedValue> prepare(const core::Region&, const core::Value&) override;
    core::Result<core::Value> decode(const core::Region&, std::span<const std::uint8_t>) override;
    core::Result<std::vector<std::uint8_t>> read(const core::Region&) override;
    core::Error write(const core::Region&, std::span<const std::uint8_t>) override;

private:
    core::Result<std::string> current(const std::string& name);
    Get get_;
    Run run_;

    std::map<std::pair<std::string, std::string>, core::Error> refused_;
};

}
