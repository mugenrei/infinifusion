#pragma once
#include "core/provider.hpp"
#include <chrono>
#include <cstdint>
#include <functional>
#include <map>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace infinifusion::unreal {

class WidgetProvider final : public core::Provider {
public:

    struct Engine {
        std::function<core::Result<void*>(const std::string& path)> find;

        std::function<core::Result<void*>(const std::string& path)> load;
        std::function<core::Result<void*>()> world;

        std::function<core::Result<std::vector<std::int64_t>>(void* object, std::string_view function,
                                                              std::span<const std::int64_t> inputs)>
            ask;

        std::function<core::Result<void*>(void* object, std::string_view property)> refers;

        std::function<core::Result<core::TargetIdentity>(void* object)> identity;

        std::function<bool(void* object, const core::TargetIdentity&)> alive;
        std::function<std::string(void* object)> path;

        std::function<bool(void* object, std::string_view klass)> is;
        std::function<bool(void* klass, std::string_view base)> derives;

        std::function<core::Error(void* object, std::string_view path, std::string_view text)> set, set_shown;
    };
    explicit WidgetProvider(Engine engine);

    void window_made();

    bool frame();

    std::string_view id() const noexcept override { return "unreal.widget"; }

    core::Result<core::Region> bind(const core::ResourceLocator&, const core::PropertyPath&) override;
    core::Error validate(const core::Region&) override;
    core::Result<core::EncodedValue> prepare(const core::Region&, const core::Value&) override;
    core::Result<core::Value> decode(const core::Region&, std::span<const std::uint8_t>) override;
    core::Result<std::vector<std::uint8_t>> read(const core::Region&) override;
    core::Error write(const core::Region&, std::span<const std::uint8_t>) override;

private:
    using Clock = std::chrono::steady_clock;
    using Values = std::vector<std::pair<std::string, std::string>>;
    using Key = std::pair<std::uint64_t, std::uint64_t>;
    struct Object {
        void* object{};
        core::TargetIdentity identity;
        Key key() const { return {identity.object_index, identity.object_serial}; }
    };
    struct Description {
        std::string klass, inside;
        Values set, slot;
    };
    struct Place {
        Object parent, widget;
        void* slot{};
    };
    struct Made {
        core::Region region;
        Object target;
        bool each{};
        std::map<Key, Place> places;
        std::string text;
        Description shows;
        std::string refused, why;
        std::size_t turn{};
        Clock::time_point looked{};
    };
    struct Class : Object {
        std::map<void*, Object> widgets;
        Clock::time_point looked{};
        bool more{};
    };

    bool alive(const Object& kept) const { return kept.object && engine_.alive(kept.object, kept.identity); }
    Object known(void* object) const;
    void* library(std::string_view klass) const;
    static Description described(const std::string& text);
    std::map<void*, Object>& widgets_of(const Object& klass);
    void check(Place&) const;
    void look(Made&);
    Made& made(const core::Region&);
    void names_in(void* widget, std::vector<std::string>& names) const;
    void* panel(void* parent, const std::string& inside) const;
    void* class_of(const Description&) const;
    void make(Place&, const Description&, void* klass);
    void put(Place&, const Description&, void* into);
    void change(Place&, const Description& was, const Description& now);
    void take_out(Made&);

    Engine engine_;
    std::map<std::string, Made> made_;
    std::map<std::string, std::string> bound_;
    std::map<Key, Class> classes_;
    Clock::duration making_{};
    bool searched_{};
};

}
