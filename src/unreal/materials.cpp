#include "unreal/materials.hpp"

#include "formats/json.hpp"
#include <algorithm>
#include <bit>
#include <charconv>
#include <cmath>
#include <cstring>
#include <limits>
#include <set>
#include <stdexcept>

namespace infinifusion::unreal {
namespace {
using core::ErrorCode;
using core::make_error;

constexpr std::chrono::milliseconds look_again{100};
constexpr std::array<std::string_view, 4> parts{"R", "G", "B", "A"};

enum class Held : std::uint8_t { Own, Ours, Mixed };

template <class T> T taken(core::Result<T> result) {
    if (!result)
        throw result.error();
    return std::move(result).value();
}
std::int64_t number(const void* object) {
    return static_cast<std::int64_t>(reinterpret_cast<std::intptr_t>(object));
}
void* pointer(std::int64_t number) {
    return reinterpret_cast<void*>(static_cast<std::intptr_t>(number));
}
std::int64_t bits(float value) {
    return std::bit_cast<std::int32_t>(value);
}
float fraction(std::int64_t bits) {
    return std::bit_cast<float>(static_cast<std::int32_t>(bits));
}
std::vector<std::uint8_t> only(Held held) {
    return {static_cast<std::uint8_t>(held)};
}

std::string written(std::span<const float> colour) {
    std::string text;
    for (std::size_t i = 0; i < colour.size(); ++i)
        if (!std::isnan(colour[i]))
            text += (text.empty() ? "" : ",") + json::quote(parts[i]) + ":" + json::real(colour[i]);
    return "{" + text + "}";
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
}

MaterialProvider::MaterialProvider(Engine engine) : engine_(std::move(engine)) {
    if (!engine_.find || !engine_.ask || !engine_.name || !engine_.text || !engine_.names ||
        !engine_.identity || !engine_.alive || !engine_.path)
        throw std::invalid_argument("the material service needs every question about the engine");
}

std::vector<std::int64_t> MaterialProvider::ask(void* object, std::string_view function,
                                                std::initializer_list<std::int64_t> inputs,
                                                std::span<const std::string_view> fields) {
    return taken(engine_.ask(object, function, {inputs.begin(), inputs.size()}, fields));
}

MaterialProvider::Actor& MaterialProvider::actor(const std::string& path) {
    auto* object = taken(engine_.find(path));
    if (!object)
        throw make_error(ErrorCode::NotFound, path + " is not in the game now");
    const auto identity = taken(engine_.identity(object));
    const Key key{identity.object_index, identity.object_serial};
    if (const auto known = actors_.find(key); known != actors_.end())
        return known->second;
    std::erase_if(shown_, [&](const auto& known) {
        const auto of = actors_.find({known.second.actor.object_index, known.second.actor.object_serial});
        return of == actors_.end() || !alive(of->second);
    });
    std::erase_if(actors_, [&](const auto& known) { return !alive(known.second); });
    std::erase_if(copies_, [&](const auto& known) { return !alive(known.second); });
    std::erase_if(bases_, [&](const auto& known) { return !alive(known.second); });
    return actors_[key] = {{object, identity}, {}, {}, 0, {}};
}

void* MaterialProvider::made_from(const Actor& actor, std::int64_t material) {
    auto* library = taken(engine_.find("/Script/Engine.Default__KismetMaterialLibrary"));
    auto* made =
        pointer(ask(library, "CreateDynamicMaterialInstance", {number(actor.object), material, 0, 0}).at(0));
    if (!made)
        throw make_error(ErrorCode::NotReady, "the engine made no material to ask about its parameters");
    return made;
}

const std::vector<MaterialProvider::Parameter>& MaterialProvider::parameters(const Actor& actor,
                                                                             std::int64_t base) {
    const auto identity = taken(engine_.identity(pointer(base)));
    const Key key{identity.object_index, identity.object_serial};
    if (const auto known = bases_.find(key); known != bases_.end())
        return known->second.parameters;
    auto* copy = made_from(actor, base);
    ask(copy, "K2_CopyMaterialInstanceParameters", {base, 0});
    std::vector<Parameter> found;
    for (const bool colour : {false, true})
        for (const auto name : taken(engine_.names(
                 copy, colour ? "VectorParameterValues" : "ScalarParameterValues", "ParameterInfo.Name")))
            found.push_back({name, colour});
    return bases_.emplace(key, Base{{pointer(base), identity}, std::move(found)}).first->second.parameters;
}

const MaterialProvider::Parameter* MaterialProvider::parameter(const Actor& actor, const Slot& slot,
                                                               std::int64_t name) {
    const auto& known = parameters(actor, slot.base);
    const auto found =
        std::find_if(known.begin(), known.end(), [&](const auto& each) { return each.name == name; });
    return found == known.end() ? nullptr : &*found;
}

std::string MaterialProvider::refusal(const Actor& actor, std::int64_t name) {
    std::array<std::set<std::string>, 2> others;
    for (const auto& slot : actor.slots)
        for (const auto& known : parameters(actor, slot.base))
            others[known.colour].insert(engine_.text(known.name));
    auto text = "no material of this actor has a parameter " + engine_.text(name);
    for (const bool colour : {false, true}) {
        auto before = colour ? "; colours: " : "; numbers: ";
        for (const auto& other : others[colour])
            text += std::exchange(before, ", ") + other;
    }
    return text;
}

void* MaterialProvider::answering(const Actor& actor, const Slot& slot, std::int64_t name) {
    auto* material = pointer(slot.material);
    const auto identity = taken(engine_.identity(material));
    const Key key{identity.object_index, identity.object_serial};
    if (const auto copy = copies_.find(key); copy != copies_.end() && alive(copy->second))
        return copy->second.object;
    const auto answer =
        engine_.ask(material, "K2_GetScalarParameterValue", std::array<std::int64_t, 1>{name}, {});
    if (answer)
        return material;
    if (answer.error().code != ErrorCode::PathNotFound)
        throw answer.error();
    auto* copy = made_from(actor, slot.material);
    copies_[key] = {copy, taken(engine_.identity(copy))};
    return copy;
}

std::string MaterialProvider::listed(const Actor& actor) {
    std::string text;
    for (const auto& slot : actor.slots) {
        text += (text.empty() ? "" : ",") + std::string("{\"mesh\":") +
                json::quote(engine_.path(pointer(actor.meshes[slot.mesh].first))) +
                ",\"slot\":" + std::to_string(slot.index) +
                ",\"material\":" + json::quote(engine_.path(pointer(slot.material))) + ",\"set\":{";
        const auto& known = parameters(actor, slot.base);
        auto* material = known.empty() ? nullptr : answering(actor, slot, known.front().name);
        for (std::size_t i = 0; i < known.size(); ++i)
            text +=
                (i ? "," : "") + json::quote(engine_.text(known[i].name)) + ":" + held(known[i], material);
        text += "}}";
    }
    return "[" + text + "]";
}

void MaterialProvider::look(Actor& actor, bool now) {
    if (!now && Clock::now() - actor.looked < look_again)
        return;
    auto* mesh_class = taken(engine_.find("/Script/Engine.MeshComponent"));
    const auto meshes = engine_.ask(actor.object, "K2_GetComponentsByClass",
                                    std::array<std::int64_t, 1>{number(mesh_class)}, {});
    if (!meshes)
        throw meshes.error().code == ErrorCode::PathNotFound
            ? make_error(ErrorCode::InvalidArgument, "object is an actor in the world, and this is not one")
            : meshes.error();
    decltype(actor.meshes) seen;
    for (const auto mesh : meshes.value())
        if (mesh)
            seen.emplace_back(mesh, ask(pointer(mesh), "GetMaterials"));
    if (seen != actor.meshes) {
        actor.slots.clear();
        for (std::size_t mesh = 0; mesh < seen.size(); ++mesh)
            for (std::size_t i = 0; i < seen[mesh].second.size(); ++i)
                if (const auto material = seen[mesh].second[i])
                    actor.slots.push_back(
                        {mesh, i, material, ask(pointer(material), "GetBaseMaterial").at(0)});
        actor.meshes = std::move(seen);
        ++actor.changes;
    }
    actor.looked = Clock::now();
}

void MaterialProvider::look(Actor& actor, Shown& shown) {
    if (Clock::now() - shown.looked < look_again)
        return;

    if (std::erase_if(shown.materials, [&](const auto& material) { return !alive(material); }))
        shown.changes = 0;
    if (shown.changes != actor.changes) {
        look(actor, true);
        for (auto& slot : actor.slots) {
            const auto* found = parameter(actor, slot, shown.parameter.name);
            if (!found)
                continue;
            shown.parameter = *found;
            auto& [mesh, materials] = actor.meshes[slot.mesh];

            const auto dynamic = ask(pointer(mesh), "CreateDynamicMaterialInstance",
                                     {static_cast<std::int64_t>(slot.index), 0, 0})
                                     .at(0);
            slot.material = materials[slot.index] = dynamic;
            if (std::none_of(shown.materials.begin(), shown.materials.end(),
                             [&](const auto& material) { return number(material.object) == dynamic; }))
                shown.materials.push_back(
                    {{pointer(dynamic), taken(engine_.identity(pointer(dynamic)))}, {}, {}});
        }
        shown.changes = actor.changes;
        shown.refusal = shown.materials.empty() ? refusal(actor, shown.parameter.name) : "";
    }
    for (auto& material : shown.materials)
        if (const auto value = get(shown.parameter, material.object); value != material.ours) {
            material.own = value;
            material.ours.reset();
        }
    shown.looked = Clock::now();
}

MaterialProvider::Colour MaterialProvider::get(const Parameter& parameter, void* material) {
    if (!parameter.colour)
        return {fraction(ask(material, "K2_GetScalarParameterValue", {parameter.name}).at(0))};
    const auto found = ask(material, "K2_GetVectorParameterValue", {parameter.name}, parts);
    return {fraction(found.at(0)), fraction(found.at(1)), fraction(found.at(2)), fraction(found.at(3))};
}
std::string MaterialProvider::held(const Parameter& parameter, void* material) {
    const auto value = get(parameter, material);
    return parameter.colour ? written(value) : json::real(value[0]);
}
void MaterialProvider::set(const Shown& shown, Material& material, const Colour& value) {
    if (shown.parameter.colour)
        ask(material.object, "SetVectorParameterValue",
            {shown.parameter.name, bits(value[0]), bits(value[1]), bits(value[2]), bits(value[3])});
    else
        ask(material.object, "SetScalarParameterValue", {shown.parameter.name, bits(value[0])});
}

core::Result<core::Region> MaterialProvider::bind(const core::ResourceLocator& locator,
                                                  const core::PropertyPath& path) {
    return caught([&]() -> core::Result<core::Region> {
        if (locator.target.empty() || locator.row.empty() || path.string() != "Value")
            return make_error(ErrorCode::InvalidArgument, "a material's parameter has an actor and a name");
        auto& actor = this->actor(locator.target);
        const auto name = taken(engine_.name(locator.row));
        core::Region region;
        region.identity = actor.identity;
        region.storage_key = std::to_string(region.identity.object_index) + ":" +
                             std::to_string(region.identity.object_serial) + ":" + std::to_string(name);
        region.byte_mask = {0xFF};
        region.type.kind = core::ScalarKind::Float;
        region.canonical_path = locator.row;
        region.identity_tracking = core::IdentityTracking::ObjectSerial;
        region.restorable = true;
        region.whole_value = true;
        look(actor);
        auto known = shown_.find(region.storage_key);
        if (known == shown_.end()) {
            Shown fresh;
            fresh.actor = region.identity;
            fresh.parameter.name = name;
            known = shown_.emplace(region.storage_key, std::move(fresh)).first;
        }
        look(actor, known->second);
        if (!known->second.materials.empty())
            return region;
        if (actor.slots.empty())
            return make_error(ErrorCode::NotFound, locator.target + " shows no material now");
        return make_error(ErrorCode::PathNotFound, known->second.refusal);
    });
}

std::optional<core::Result<core::ReadResult>>
MaterialProvider::read_value(const core::ResourceLocator& locator, const core::PropertyPath& path,
                             std::string_view) {
    return caught([&]() -> core::Result<core::ReadResult> {
        if (locator.target.empty() || !locator.class_guard.empty() || path.string() != "Value")
            return make_error(ErrorCode::InvalidArgument, "a material is read by its actor");
        auto& actor = this->actor(locator.target);
        look(actor, true);
        core::ReadResult result;
        result.region.canonical_path = locator.row.empty() ? "Value" : locator.row;
        if (locator.row.empty()) {
            result.value = core::Value::json(listed(actor));
            return result;
        }
        const auto name = taken(engine_.name(locator.row));
        for (const auto& slot : actor.slots)
            if (const auto* known = parameter(actor, slot, name)) {
                result.value = core::Value::json(held(*known, answering(actor, slot, name)));
                return result;
            }
        return make_error(ErrorCode::PathNotFound, actor.slots.empty()
                                                       ? locator.target + " shows no material now"
                                                       : refusal(actor, name));
    });
}

MaterialProvider::Shown& MaterialProvider::shown(const core::Region& region) {
    const auto found = shown_.find(region.storage_key);
    const auto actor = actors_.find({region.identity.object_index, region.identity.object_serial});
    if (found == shown_.end() || actor == actors_.end() || !alive(actor->second))
        throw make_error(ErrorCode::TargetExpired, "the actor is gone");
    look(actor->second);
    look(actor->second, found->second);
    return found->second;
}
core::Error MaterialProvider::validate(const core::Region& region) {
    return caught([&]() -> core::Error {
        shown(region);
        return {};
    });
}

core::Result<core::EncodedValue> MaterialProvider::prepare(const core::Region& region,
                                                           const core::Value& value) {
    return caught([&]() -> core::Result<core::EncodedValue> {
        const auto& parameter = shown(region).parameter;
        Colour given;
        given.fill(std::numeric_limits<float>::quiet_NaN());
        const auto take = [&](std::size_t part, double number) {
            given[part] = static_cast<float>(number);
            if (!std::isfinite(given[part]))
                throw make_error(ErrorCode::OutOfRange, "this number is too large for a material");
        };
        bool colour = false;
        switch (value.kind()) {
        case core::ValueKind::SignedInteger:
            take(0, static_cast<double>(value.as_signed()));
            break;
        case core::ValueKind::UnsignedInteger:
            take(0, static_cast<double>(value.as_unsigned()));
            break;
        case core::ValueKind::Float:
            take(0, value.as_float());
            break;
        case core::ValueKind::Json: {
            const auto text = json::parse(value.as_json());
            if (text.value && text.value->is_null())
                return core::EncodedValue{only(Held::Own), region.byte_mask};
            colour = true;
            for (std::size_t i = 0; i < parts.size(); ++i)
                if (const auto* part = text.value ? text.value->find(parts[i]) : nullptr;
                    part && part->number()) {
                    const auto& digits = part->number()->text;
                    double read{};
                    std::from_chars(digits.data(), digits.data() + digits.size(), read);
                    take(i, read);
                }
            break;
        }
        default:
            return make_error(ErrorCode::TypeMismatch, "a material's parameter takes a number or a colour");
        }
        if (colour != parameter.colour)
            return make_error(ErrorCode::TypeMismatch,
                              engine_.text(parameter.name) + (parameter.colour
                                                                  ? " is a colour: give it R, G, B and A"
                                                                  : " is a number, not a colour"));
        auto bytes = only(Held::Ours);
        bytes.resize(1 + sizeof(given));
        std::memcpy(bytes.data() + 1, given.data(), sizeof(given));
        return core::EncodedValue{std::move(bytes), region.byte_mask};
    });
}

core::Result<core::Value> MaterialProvider::decode(const core::Region& region,
                                                   std::span<const std::uint8_t> bytes) {
    return caught([&]() -> core::Result<core::Value> {
        Colour given;
        if (bytes.size() != 1 + sizeof(given))
            return core::Value::json("null");
        std::memcpy(given.data(), bytes.data() + 1, sizeof(given));
        if (!shown(region).parameter.colour)
            return core::Value::floating(given[0]);
        return core::Value::json(written(given));
    });
}

core::Result<std::vector<std::uint8_t>> MaterialProvider::read(const core::Region& region) {
    return caught([&]() -> core::Result<std::vector<std::uint8_t>> {
        const auto& held = shown(region);
        const auto ours = std::count_if(held.materials.begin(), held.materials.end(),
                                        [](const auto& material) { return material.ours.has_value(); });
        if (!ours)
            return only(Held::Own);
        return ours == std::ssize(held.materials) ? held.value : only(Held::Mixed);
    });
}

core::Error MaterialProvider::write(const core::Region& region, std::span<const std::uint8_t> bytes) {
    return caught([&]() -> core::Error {
        auto& held = shown(region);
        std::erase_if(held.materials, [&](const auto& material) { return !alive(material); });
        const bool ours = bytes.size() == 1 + sizeof(Colour);
        Colour given;
        if (ours)
            std::memcpy(given.data(), bytes.data() + 1, sizeof(given));
        for (auto& material : held.materials) {
            if (!ours) {
                if (material.ours)
                    set(held, material, material.own);
                material.ours.reset();
                continue;
            }
            auto wanted = material.own;
            for (std::size_t i = 0; i < given.size(); ++i)
                if (!std::isnan(given[i]))
                    wanted[i] = given[i];
            if (material.ours == wanted)
                continue;
            set(held, material, wanted);
            material.ours = wanted;
        }
        held.value.assign(bytes.begin(), bytes.end());
        return {};
    });
}

}
