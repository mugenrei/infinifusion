#include "unreal/widgets.hpp"

#include "core/suggest.hpp"
#include "formats/json.hpp"
#include <algorithm>
#include <array>
#include <stdexcept>

namespace infinifusion::unreal {
namespace {
using core::ErrorCode;
using core::make_error;

constexpr std::chrono::milliseconds look_again{100};

constexpr std::chrono::seconds look_anyway{1};

constexpr std::chrono::milliseconds at_once{8};
constexpr std::string_view user_widget = "/Script/UMG.UserWidget", panel_widget = "/Script/UMG.PanelWidget";

enum class Held : std::uint8_t { None, Ours, Some };

template <class T> T taken(core::Result<T> result) {
    if (!result)
        throw result.error();
    return std::move(result).value();
}
void taken(const core::Error& error) {
    if (!error.ok())
        throw error;
}
std::int64_t number(const void* object) {
    return static_cast<std::int64_t>(reinterpret_cast<std::intptr_t>(object));
}
void* pointer(std::int64_t number) {
    return reinterpret_cast<void*>(static_cast<std::intptr_t>(number));
}
std::vector<std::uint8_t> only(Held held) {
    return {static_cast<std::uint8_t>(held)};
}
std::string name_of(const std::string& path) {
    return path.substr(path.find_last_of("./:") + 1);
}

[[noreturn]] void refuse(const std::string& why) {
    throw make_error(ErrorCode::ExpectationFailed, why);
}
template <class F> auto caught(F&& run) -> decltype(run()) {
    try {
        return run();
    } catch (const core::Error& failure) {
        return failure;
    } catch (const std::exception& failure) {
        return make_error(ErrorCode::ReadFailed, failure.what());
    }
}

void give(std::string_view field, const std::string& name, const core::Error& error) {
    if (error.ok())
        return;
    if (error.code == ErrorCode::PathNotFound || error.code == ErrorCode::TypeMismatch ||
        error.code == ErrorCode::InvalidArgument)
        refuse(std::string(field) + "." + name + ": " + error.message);
    throw error;
}
}

WidgetProvider::WidgetProvider(Engine engine) : engine_(std::move(engine)) {
    if (!engine_.find || !engine_.load || !engine_.world || !engine_.ask || !engine_.refers ||
        !engine_.identity || !engine_.alive || !engine_.path || !engine_.is || !engine_.derives ||
        !engine_.set || !engine_.set_shown)
        throw std::invalid_argument("the widget service needs every question about the engine");
}

WidgetProvider::Object WidgetProvider::known(void* object) const {
    return {object, taken(engine_.identity(object))};
}
void* WidgetProvider::library(std::string_view klass) const {
    auto* found = taken(engine_.find(std::string(klass)));
    if (!found)
        throw make_error(ErrorCode::NotReady, std::string(klass) + " is not there yet");
    return found;
}

WidgetProvider::Description WidgetProvider::described(const std::string& text) {
    const auto parsed = json::parse(text);
    Description out;
    const auto values = [&](std::string_view field, Values& into) {
        const auto* given = parsed.value->find(field);
        for (const auto& [name, value] : given && given->object() ? *given->object() : json::Value::Object{})
            into.emplace_back(name, *value.string());
    };
    out.klass = *parsed.value->find("class")->string();
    if (const auto* inside = parsed.value->find("inside"))
        out.inside = *inside->string();
    values("set", out.set);
    values("slot", out.slot);
    return out;
}

std::map<void*, WidgetProvider::Object>& WidgetProvider::widgets_of(const Object& klass) {
    if (!classes_.contains(klass.key()))
        std::erase_if(classes_, [&](const auto& seen) { return !alive(seen.second); });
    auto& seen = classes_.try_emplace(klass.key(), Class{klass, {}, {}, {}}).first->second;
    if (Clock::now() - seen.looked < (seen.more ? Clock::duration(look_again) : look_anyway) ||
        (searched_ && !seen.more && seen.looked != Clock::time_point{}))
        return seen.widgets;
    searched_ = true;
    if (!alive(klass))
        throw make_error(ErrorCode::TargetExpired, "the class is gone");
    std::map<void*, Object> found;
    for (const auto widget : taken(engine_.ask(library("/Script/UMG.Default__WidgetBlueprintLibrary"),
                                               "GetAllWidgetsOfClass",
                                               std::array{number(taken(engine_.world())), number(klass.object),
                                                          std::int64_t{0}})))
        if (auto* object = pointer(widget)) {

            const auto before = seen.widgets.find(object);
            const bool same = before != seen.widgets.end() && alive(before->second);
            found.emplace(object, same ? before->second : known(object));
        }
    seen.widgets = std::move(found);
    seen.looked = Clock::now();
    seen.more = false;
    return seen.widgets;
}
void WidgetProvider::window_made() {
    for (auto& [key, seen] : classes_)
        seen.more = true;
}
bool WidgetProvider::frame() {
    making_ = {};
    searched_ = false;
    return std::any_of(made_.begin(), made_.end(), [](const auto& made) {
        const auto& places = made.second.places;
        return !made.second.text.empty() && std::any_of(places.begin(), places.end(), [](const auto& place) {
            return !place.second.widget.object;
        });
    });
}

void WidgetProvider::check(Place& place) const {
    if (!alive(place.widget))
        place.widget = {};
    if (!place.widget.object ||
        (place.slot && taken(engine_.refers(place.widget.object, "Slot")) != place.slot))
        place.slot = nullptr;
}

void WidgetProvider::look(Made& made) {
    if (Clock::now() - made.looked < look_again)
        return;
    const auto parent = [&](const Object& widget) {
        if (made.places.try_emplace(widget.key(), Place{widget, {}, nullptr}).second)
            made.refused.clear();
    };
    if (made.each) {
        auto& widgets = widgets_of(made.target);
        std::erase_if(made.places, [&](const auto& place) {
            const auto there = widgets.find(place.second.parent.object);
            return there == widgets.end() || there->second.key() != place.first;
        });
        for (const auto& [object, widget] : widgets)
            parent(widget);
        if (!made.places.empty()) {
            const auto place =
                std::next(made.places.begin(), static_cast<std::ptrdiff_t>(made.turn++ % made.places.size()));
            if (alive(place->second.parent))
                check(place->second);
            else {
                widgets.erase(place->second.parent.object);
                made.places.erase(place);
            }
        }
    } else if (!alive(made.target))
        throw make_error(ErrorCode::TargetExpired, "the parent is gone");
    else {
        parent(made.target);
        check(made.places.begin()->second);
    }
    if (made.places.empty())
        throw make_error(ErrorCode::TargetExpired, "the parents are gone");
    made.looked = Clock::now();
}

WidgetProvider::Made& WidgetProvider::made(const core::Region& region) {
    const auto found = made_.find(region.storage_key);
    if (found == made_.end())
        throw make_error(ErrorCode::TargetExpired, "the parent is gone");
    look(found->second);
    return found->second;
}

core::Result<core::Region> WidgetProvider::bind(const core::ResourceLocator& locator,
                                                const core::PropertyPath& path) {
    return caught([&]() -> core::Result<core::Region> {
        const bool each = path.string() == "Each";
        if (locator.target.empty() || locator.row.empty() || (!each && path.string() != "Value"))
            return make_error(ErrorCode::InvalidArgument, "a widget has a parent and a name of its own");
        const auto name = std::string(path.string()) + " " + locator.target + " " + locator.row;
        if (const auto before = bound_.find(name); before != bound_.end())
            if (const auto made = made_.find(before->second); made != made_.end())
                try {
                    look(made->second);
                    return made->second.region;
                } catch (const core::Error& failure) {
                    if (failure.code != ErrorCode::TargetExpired)
                        throw;
                    made_.erase(made);
                }
        auto* found = taken(engine_.find(locator.target));
        if (!found)
            return make_error(ErrorCode::NotFound, locator.target + " is not in the game now");
        if (each ? !engine_.derives(found, user_widget)
                 : !engine_.is(found, user_widget) && !engine_.is(found, panel_widget))
            return make_error(ErrorCode::InvalidArgument,
                              locator.target + (each ? " is not the class of a UserWidget, which every screen and "
                                                       "window of the game is"
                                                     : " is neither a window nor a panel, which hold widgets"));
        Made made;
        made.target = known(found);
        made.each = each;
        auto& region = made.region;
        region.identity = made.target.identity;
        region.storage_key = std::to_string(region.identity.object_index) + ":" +
                             std::to_string(region.identity.object_serial) + ":" + locator.row;
        region.byte_mask = {0xFF};
        region.canonical_path = path.string();
        region.identity_tracking = core::IdentityTracking::ObjectSerial;
        region.restorable = true;
        region.whole_value = true;
        try {
            look(made);
        } catch (const core::Error& failure) {
            if (failure.code != ErrorCode::TargetExpired)
                throw;
            return make_error(ErrorCode::NotFound, "the game shows no " + name_of(locator.target) + " now");
        }
        std::erase_if(made_, [&](const auto& other) { return !alive(other.second.target); });
        std::erase_if(bound_, [&](const auto& other) { return !made_.contains(other.second); });
        bound_[name] = region.storage_key;
        return made_.insert_or_assign(region.storage_key, std::move(made)).first->second.region;
    });
}
core::Error WidgetProvider::validate(const core::Region& region) {
    return caught([&]() -> core::Error {
        made(region);
        return {};
    });
}
core::Result<core::EncodedValue> WidgetProvider::prepare(const core::Region& region, const core::Value& value) {
    return caught([&]() -> core::Result<core::EncodedValue> {
        const auto& made = this->made(region);
        if (value.kind() != core::ValueKind::Json)
            return make_error(ErrorCode::TypeMismatch, "a widget is made from its description");
        const auto& text = value.as_json();
        if (text == "null")
            return core::EncodedValue{only(Held::None), region.byte_mask};
        if (text == made.refused)
            return make_error(ErrorCode::ExpectationFailed, made.why);
        auto bytes = only(Held::Ours);
        bytes.insert(bytes.end(), text.begin(), text.end());
        return core::EncodedValue{std::move(bytes), region.byte_mask};
    });
}
core::Result<core::Value> WidgetProvider::decode(const core::Region&, std::span<const std::uint8_t> bytes) {
    return core::Value::json(bytes.size() > 1 ? std::string(bytes.begin() + 1, bytes.end()) : "null");
}
core::Result<std::vector<std::uint8_t>> WidgetProvider::read(const core::Region& region) {
    return caught([&]() -> core::Result<std::vector<std::uint8_t>> {
        const auto& made = this->made(region);
        const auto there = std::count_if(made.places.begin(), made.places.end(),
                                         [](const auto& place) { return place.second.slot != nullptr; });
        if (made.text.empty() || !there)
            return only(Held::None);
        if (there != std::ssize(made.places))
            return only(Held::Some);
        auto bytes = only(Held::Ours);
        bytes.insert(bytes.end(), made.text.begin(), made.text.end());
        return bytes;
    });
}

void WidgetProvider::names_in(void* widget, std::vector<std::string>& names) const {
    if (!widget)
        return;
    names.push_back(name_of(engine_.path(widget)));
    if (engine_.is(widget, panel_widget))
        for (const auto child : taken(engine_.ask(widget, "GetAllChildren", {})))
            names_in(pointer(child), names);
}

void* WidgetProvider::panel(void* parent, const std::string& inside) const {
    auto* at = parent;
    const auto tree = [&]() -> void* {
        auto* found = engine_.is(at, user_widget) ? taken(engine_.refers(at, "WidgetTree")) : nullptr;
        if (!found)
            refuse("inside: " + name_of(engine_.path(at)) + " is no window with widgets of its own");
        return found;
    };
    for (std::size_t from = 0; from < inside.size();) {
        const auto end = std::min(inside.find('.', from), inside.size());
        const auto name = inside.substr(from, end - from);
        auto* found = taken(engine_.find(engine_.path(tree()) + "." + name));
        if (!found) {
            std::vector<std::string> names;
            names_in(taken(engine_.refers(tree(), "RootWidget")), names);
            refuse("inside: " + name_of(engine_.path(at)) + " has no widget " + name +
                   core::known_names(name, names));
        }
        at = found;
        from = end + 1;
    }
    if (engine_.is(at, user_widget))
        if (auto* root = taken(engine_.refers(tree(), "RootWidget")))
            at = root;
    if (!engine_.is(at, panel_widget))
        refuse("inside: " + name_of(engine_.path(at)) + " is no panel, and only a panel holds widgets");
    return at;
}

void* WidgetProvider::class_of(const Description& description) const {
    auto* klass = taken(engine_.find(description.klass));
    if (!klass)
        klass = taken(engine_.load(description.klass));
    if (!klass)
        refuse("class: there is no " + description.klass);
    if (!engine_.derives(klass, "/Script/UMG.Widget"))
        refuse("class: " + description.klass + " is not the class of a widget");
    return klass;
}
void WidgetProvider::make(Place& place, const Description& description, void* klass) {
    auto* const into = panel(place.parent.object, description.inside);

    const auto path = engine_.path(into);
    auto* const owner = library(std::string_view(path).substr(0, path.find_last_of(".:")));
    const auto made =
        engine_.derives(klass, user_widget)
            ? taken(engine_.ask(library("/Script/UMG.Default__WidgetBlueprintLibrary"), "Create",
                                std::array{number(taken(engine_.world())), number(klass), std::int64_t{0}}))
            : taken(engine_.ask(library("/Script/Engine.Default__GameplayStatics"), "SpawnObject",
                                std::array{number(klass), number(owner)}));
    if (made.empty() || !made[0])
        refuse("class: the engine makes no " + description.klass);
    place.widget = known(pointer(made[0]));
    put(place, description, into);
}

void WidgetProvider::put(Place& place, const Description& description, void* into) {
    std::vector<core::Error> unknown;
    for (const auto& [name, text] : description.set) {
        unknown.push_back(engine_.set(place.widget.object, name, text));
        if (unknown.back().code != ErrorCode::PathNotFound)
            give("set", name, unknown.back());
    }
    const auto slot = taken(engine_.ask(into, "AddChild", std::array{number(place.widget.object)}));
    if (slot.empty() || !slot[0])
        refuse("inside: " + name_of(engine_.path(into)) + " holds one widget only, and has one");
    place.slot = pointer(slot[0]);
    for (const auto& [name, text] : description.slot)
        give("slot", name, engine_.set_shown(place.slot, name, text));
    for (std::size_t i = 0; i < unknown.size(); ++i)
        if (!unknown[i].ok()) {
            const auto& [name, text] = description.set[i];
            const auto error = engine_.set_shown(place.widget.object, name, text);
            give("set", name, error.code == ErrorCode::PathNotFound ? unknown[i] : error);
        }
}
void WidgetProvider::change(Place& place, const Description& was, const Description& now) {
    const auto same = [](const Values& values, const auto& value) {
        return std::find(values.begin(), values.end(), value) != values.end();
    };
    bool again = !place.slot;
    for (const auto& value : now.set)
        if (!same(was.set, value)) {
            const auto error = engine_.set_shown(place.widget.object, value.first, value.second);
            if (error.code == ErrorCode::PathNotFound)
                again = true;
            else
                give("set", value.first, error);
        }
    if (again)
        return put(place, now, panel(place.parent.object, now.inside));
    for (const auto& value : now.slot)
        if (!same(was.slot, value))
            give("slot", value.first, engine_.set_shown(place.slot, value.first, value.second));
}
void WidgetProvider::take_out(Made& made) {
    for (auto& [key, place] : made.places) {
        if (place.widget.object)
            taken(engine_.ask(place.widget.object, "RemoveFromParent", {}));
        place.widget = {};
        place.slot = nullptr;
    }
    made.text.clear();
}

core::Error WidgetProvider::write(const core::Region& region, std::span<const std::uint8_t> bytes) {
    return caught([&]() -> core::Error {
        auto& made = this->made(region);
        std::erase_if(made.places, [&](const auto& place) { return !alive(place.second.parent); });
        for (auto& [key, place] : made.places)
            check(place);
        if (bytes.size() < 2) {
            take_out(made);
            if (made.refused.empty())
                made_.erase(region.storage_key);
            return {};
        }
        const std::string text(bytes.begin() + 1, bytes.end());
        const auto wanted = described(text);
        const auto keeps = [](const Values& was, const Values& now) {
            return std::all_of(was.begin(), was.end(), [&](const auto& value) {
                return std::any_of(now.begin(), now.end(),
                                   [&](const auto& other) { return other.first == value.first; });
            });
        };
        if (made.text != text && (made.shows.klass != wanted.klass || made.shows.inside != wanted.inside ||
                                  !keeps(made.shows.set, wanted.set) || !keeps(made.shows.slot, wanted.slot)))
            take_out(made);
        try {
            void* klass{};
            for (auto& [key, place] : made.places) {
                if (!place.widget.object) {
                    if (making_ > at_once)
                        continue;
                    const auto started = Clock::now();
                    if (!klass)
                        klass = class_of(wanted);
                    make(place, wanted, klass);
                    making_ += Clock::now() - started;
                } else if (made.text != text)
                    change(place, made.shows, wanted);
                else if (!place.slot)
                    put(place, wanted, panel(place.parent.object, wanted.inside));
            }
        } catch (const core::Error& failure) {
            take_out(made);
            if (failure.code == ErrorCode::ExpectationFailed) {
                made.refused = text;
                made.why = failure.message;
            }
            return failure;
        }
        made.text = text;
        made.shows = wanted;
        made.refused.clear();
        return {};
    });
}

}
