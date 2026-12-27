#pragma once
#include "core/provider.hpp"
#include "formats/json.hpp"
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace infinifusion::game {

struct Engine {
    using Numbers = std::vector<std::int64_t>;
    std::function<core::Result<void*>(const std::string& path)> find;
    std::function<core::Result<void*>()> world;
    std::function<std::string(void* object)> path;

    std::function<core::Result<Numbers>(void* object, std::string_view function,
                                        std::span<const std::int64_t> inputs,
                                        std::span<const std::string_view> fields)>
        ask;
    std::function<core::Result<std::string>(void* object, std::string_view function,
                                            std::span<const std::int64_t> inputs, std::string_view field)>
        ask_text;
    std::function<core::Result<Numbers>(void* object, std::span<const std::string_view> paths,
                                        std::span<const std::int32_t> at)>
        look;
    std::function<core::Result<std::string>(void* object, std::string_view path,
                                            std::span<const std::int32_t> at)>
        look_text;
    std::function<core::Error(void* object, std::string_view path, std::span<const std::int32_t> at,
                              std::span<const std::int64_t> values)>
        put;

    std::function<core::Result<std::vector<core::EnumEntry>>(const std::string& path)> enumeration;
};

std::string ailments_json(std::int64_t bits);

std::int64_t number_of(std::string_view name, bool ailment);

std::string_view element_name(std::int64_t number);

class Units {
public:
    explicit Units(Engine engine) : engine_(std::move(engine)) {}
    const Engine& engine() const noexcept { return engine_; }

    struct Who {
        std::optional<std::int32_t> player, stock, place;
        std::optional<std::int64_t> demon;
    };
    static Who who(const json::Value&);
    static Who who(const std::string& target);

    std::string describe(const Who&);
    std::string describe(void* party, std::int32_t place);

    void* battle();
    void* party(void* battle);
    std::int32_t place(void* party, const Who&);
    std::vector<std::int32_t> on_field(void* party);

    void battle_begins(void* battle);
    void battle_ends() { running_ = false; }
    std::uint64_t battle_number() const noexcept { return number_; }
    bool running() const noexcept { return running_; }
    void* fought(std::uint64_t number);

    struct Fighter {
        std::int64_t kind{}, demon{}, stock{};
        bool operator==(const Fighter&) const = default;
    };
    Fighter fighter(void* party, std::int32_t place);

    bool keeps(void* party, std::int32_t place);

    std::vector<std::int32_t> left(void* party);

    class Still {
    public:
        explicit Still(Units& units) : units_(units) { units_.seen_.emplace(); }
        ~Still() { units_.seen_.reset(); }
        Still(const Still&) = delete;
        Still& operator=(const Still&) = delete;

    private:
        Units& units_;
    };

    const std::vector<core::EnumEntry>& counters();

    void* object(const std::string& path);
    Engine::Numbers ask(void* object, std::string_view function, std::initializer_list<std::int64_t> inputs,
                        std::span<const std::string_view> fields = {});
    Engine::Numbers look(void* object, std::initializer_list<std::string_view> paths,
                         std::initializer_list<std::int32_t> at = {});

private:
    Engine engine_;
    std::map<std::pair<std::int64_t, std::int64_t>, std::string> names_;
    std::vector<core::EnumEntry> counters_;
    void* fought_{};
    bool running_{};
    std::uint64_t number_{};
    std::map<std::int32_t, Fighter> meant_;
    struct Seen {
        std::optional<void*> party;
        std::optional<std::vector<std::int32_t>> field;
        std::map<std::int32_t, Fighter> fighters;
        std::map<std::pair<bool, std::int32_t>, std::int32_t> places;
    };
    std::optional<Seen> seen_;
};

class UnitProvider final : public core::Provider {
public:
    explicit UnitProvider(std::shared_ptr<Units> units) : units_(std::move(units)) {}

    std::string_view id() const noexcept override { return "smtvv.unit"; }
    bool change_driven() const noexcept override { return true; }
    std::optional<core::Result<core::ReadResult>>
    read_value(const core::ResourceLocator&, const core::PropertyPath&, std::string_view mod) override;
    core::Result<core::Region> bind(const core::ResourceLocator&, const core::PropertyPath&) override;
    core::Error validate(const core::Region&) override;
    core::Result<core::EncodedValue> prepare(const core::Region&, const core::Value&) override;
    core::Result<core::Value> decode(const core::Region&, std::span<const std::uint8_t>) override;
    core::Result<std::vector<std::uint8_t>> read(const core::Region&) override;
    core::Error write(const core::Region&, std::span<const std::uint8_t>) override;

private:
    struct What {
        bool counter{};
        std::int32_t entry{};
    };
    struct Changed {
        What what;
        Units::Fighter who;
        std::int32_t place{};
    };
    struct Spot {
        void* party{};
        std::int32_t place{};
        What what;
    };
    What what(const std::string& path);
    Spot spot(const core::Region&);
    std::vector<std::uint8_t> value(const Spot&);

    std::shared_ptr<Units> units_;
    std::map<std::string, Changed> changed_;
    std::uint64_t of_{};
};
}
