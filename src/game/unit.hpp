#pragma once
#include "core/provider.hpp"
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace infinifusion::game {

class UnitProvider final : public core::Provider {
public:

    struct Game {
        std::function<core::Result<void*>(const std::string& path)> find;
        std::function<core::Result<void*>()> world;

        std::function<core::Result<std::vector<std::int64_t>>(void* object, std::string_view function,
                                                              std::span<const std::int64_t> inputs,
                                                              std::span<const std::string_view> fields)>
            ask;
        std::function<std::string(void* object)> path;
    };
    explicit UnitProvider(Game game) : game_(std::move(game)) {}

    std::string_view id() const noexcept override { return "smtvv.unit"; }
    std::optional<core::Result<core::ReadResult>> read_value(const core::ResourceLocator&,
                                                             const core::PropertyPath&) override;
    core::Result<core::Region> bind(const core::ResourceLocator&, const core::PropertyPath&) override;
    core::Error validate(const core::Region&) override;
    core::Result<std::vector<std::uint8_t>> read(const core::Region&) override;
    core::Error write(const core::Region&, std::span<const std::uint8_t>) override;

private:
    std::string describe(std::string_view who);
    void* object(const std::string& path);
    std::int64_t one(void* object, std::string_view function,
                     std::initializer_list<std::int64_t> inputs = {});
    Game game_;
};
}
