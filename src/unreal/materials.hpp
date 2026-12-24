#pragma once
#include "core/provider.hpp"
#include <array>
#include <chrono>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace infinifusion::unreal {

class MaterialProvider final : public core::Provider {
public:

    struct Engine {
        std::function<core::Result<void*>(const std::string& path)> find;

        std::function<core::Result<std::vector<std::int64_t>>(void* object, std::string_view function,
                                                              std::span<const std::int64_t> inputs,
                                                              std::span<const std::string_view> fields)>
            ask;

        std::function<core::Result<std::int64_t>(const std::string& name)> name;
        std::function<std::string(std::int64_t bits)> text;

        std::function<core::Result<std::vector<std::int64_t>>(void* object, std::string_view list,
                                                              std::string_view field)>
            names;

        std::function<core::Result<core::TargetIdentity>(void* object)> identity;

        std::function<bool(void* object, const core::TargetIdentity&)> alive;
        std::function<std::string(void* object)> path;
    };
    explicit MaterialProvider(Engine engine);

    std::string_view id() const noexcept override { return "unreal.material"; }

    core::Result<core::Region> bind(const core::ResourceLocator&, const core::PropertyPath&) override;
    std::optional<core::Result<core::ReadResult>> read_value(const core::ResourceLocator&,
                                                             const core::PropertyPath&) override;
    core::Error validate(const core::Region&) override;
    core::Result<core::EncodedValue> prepare(const core::Region&, const core::Value&) override;
    core::Result<core::Value> decode(const core::Region&, std::span<const std::uint8_t>) override;
    core::Result<std::vector<std::uint8_t>> read(const core::Region&) override;
    core::Error write(const core::Region&, std::span<const std::uint8_t>) override;

private:
    using Clock = std::chrono::steady_clock;

    using Colour = std::array<float, 4>;
    struct Object {
        void* object{};
        core::TargetIdentity identity;
    };
    struct Parameter {
        std::int64_t name{};
        bool colour{};
    };

    struct Slot {
        std::size_t mesh{}, index{};
        std::int64_t material{}, base{};
    };
    struct Base : Object {
        std::vector<Parameter> parameters;
    };
    struct Actor : Object {

        std::vector<std::pair<std::int64_t, std::vector<std::int64_t>>> meshes;
        std::vector<Slot> slots;
        std::uint64_t changes{};
        Clock::time_point looked{};
    };
    struct Material : Object {
        Colour own{};
        std::optional<Colour> ours;
    };

    struct Shown {
        core::TargetIdentity actor;
        Parameter parameter;
        std::vector<Material> materials;
        std::string refusal;
        std::uint64_t changes{};
        Clock::time_point looked{};
        std::vector<std::uint8_t> value;
    };
    using Key = std::pair<std::uint64_t, std::uint64_t>;

    bool alive(const Object& kept) const { return engine_.alive(kept.object, kept.identity); }
    std::vector<std::int64_t> ask(void* object, std::string_view function,
                                  std::initializer_list<std::int64_t> inputs = {},
                                  std::span<const std::string_view> fields = {});
    Actor& actor(const std::string& path);
    void* made_from(const Actor&, std::int64_t material);
    const std::vector<Parameter>& parameters(const Actor&, std::int64_t base);
    const Parameter* parameter(const Actor&, const Slot&, std::int64_t name);
    std::string refusal(const Actor&, std::int64_t name);
    void* answering(const Actor&, const Slot&, std::int64_t name);
    std::string listed(const Actor&);
    void look(Actor&, bool now = false);
    void look(Actor&, Shown&);
    Colour get(const Parameter&, void* material);
    std::string held(const Parameter&, void* material);
    void set(const Shown&, Material&, const Colour&);
    Shown& shown(const core::Region&);

    Engine engine_;
    std::map<Key, Actor> actors_;
    std::map<std::string, Shown> shown_;
    std::map<Key, Base> bases_;
    std::map<Key, Object> copies_;
};

}
