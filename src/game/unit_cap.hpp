#pragma once
#include "core/provider.hpp"
#include "core/result.hpp"
#include "game/constants.hpp"
#include <cstdint>
#include <map>
#include <memory>
#include <mutex>

namespace infinifusion::game {

class UnitCapProvider final : public core::Provider {
public:
    static constexpr std::int32_t party_cap = 999, maximum = 32767, minimum = 1;
    static constexpr GameConstant big_cap{"Unit stat larger cap", 9999, 9999, maximum};
    static constexpr std::string_view point = "smtvv.unit_cap";
    struct Contribution {
        std::string stat, name;
        std::int32_t amount{}, percent{};
    };

    static core::Result<Contribution> parse(std::string_view text);
    static std::string format(const Contribution&);

    struct Inputs {
        std::int64_t hp_amount{}, hp_percent{}, mp_amount{}, mp_percent{};
        bool empty() const noexcept { return !hp_amount && !hp_percent && !mp_amount && !mp_percent; }
    };
    struct Caps {
        std::int32_t hp = party_cap, mp = party_cap;
    };
    static Caps caps(const Inputs&);

    class Rules {
    public:
        const std::vector<Contribution>& contributions() const noexcept { return contributions_; }
        const Inputs& inputs() const noexcept { return inputs_; }

    private:
        friend class UnitCapProvider;
        std::vector<Contribution> contributions_;
        Inputs inputs_;
    };

    std::string_view id() const noexcept override { return "smtvv.unit_cap"; }
    bool logical_definition() const noexcept override { return true; }
    core::Result<core::Region> bind(const core::ResourceLocator&, const core::PropertyPath&) override;
    core::Error validate(const core::Region&) override;
    core::Result<core::EncodedValue> prepare(const core::Region&, const core::Value&) override;
    core::Result<core::Value> decode(const core::Region&, std::span<const std::uint8_t>) override;
    core::Result<std::vector<std::uint8_t>> read(const core::Region&) override;
    core::Error write(const core::Region&, std::span<const std::uint8_t>) override;

    std::shared_ptr<const Rules> rules() const;

    static void apply(std::int32_t* stats, Caps caps) noexcept {
        stats[0] = stats[0] < caps.hp ? stats[0] : caps.hp;
        stats[1] = stats[1] < caps.mp ? stats[1] : caps.mp;
    }

    std::uint64_t generation() const;

private:
    struct Slot {
        std::string stat, name;
        core::TargetIdentity identity;
        std::vector<std::uint8_t> storage;
    };
    std::map<std::string, Slot> slots_;
    mutable std::mutex rules_mutex_;
    std::shared_ptr<const Rules> rules_ = std::make_shared<Rules>();
    std::uint64_t generation_{};
    core::Result<const Slot*> slot(const core::Region&) const;
    void rebuild();
};
}
