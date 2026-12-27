#pragma once
#include "core/provider.hpp"
#include "formats/id_spaces.hpp"
#include "formats/json.hpp"
#include <cstddef>
#include <cstdint>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace infinifusion::host {

class SaveData final : public core::Provider {
public:
    static constexpr std::string_view service = "infinifusion.save", set_action = "infinifusion.save.set",
                                      loaded_point = "infinifusion.save.loaded";

    explicit SaveData(std::size_t room) : room_(room) {}

    void set(const std::string& mod, const json::Value& description);

    void defined(const formats::ids::Entry& name);

    struct Text {
        std::string text, left_out;
    };
    Text text() const;
    struct Loaded {
        std::vector<formats::ids::Entry> names;
        std::set<std::string> mods;

        std::vector<std::pair<formats::ids::Entry, formats::ids::Entry>> moved;
    };

    Loaded load(std::string_view text);

    std::string_view id() const noexcept override { return service; }
    bool logical_definition() const noexcept override { return false; }
    std::optional<core::Result<core::ReadResult>>
    read_value(const core::ResourceLocator&, const core::PropertyPath&, std::string_view mod) override;

    core::Result<core::Region> bind(const core::ResourceLocator&, const core::PropertyPath&) override;
    core::Error validate(const core::Region&) override;
    core::Result<std::vector<std::uint8_t>> read(const core::Region&) override;
    core::Error write(const core::Region&, std::span<const std::uint8_t>) override;

private:
    using Values = std::map<std::string, std::map<std::string, std::string, std::less<>>, std::less<>>;
    using Names =
        std::map<std::tuple<std::string, std::string, std::string>, std::uint64_t>;
    std::string write_text(bool with_names) const;

    const std::size_t room_;
    mutable std::mutex mutex_;
    Values values_;
    Names carried_;
    Names defined_;
    bool playing_{};
};

}
