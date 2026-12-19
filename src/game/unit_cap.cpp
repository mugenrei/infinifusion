#include "game/unit_cap.hpp"
#include <algorithm>
#include <charconv>
#include <limits>

namespace infinifusion::game {
using namespace core;
namespace {
bool stat(std::string_view text) {
    return text == "hp" || text == "mp";
}

bool contribution_name(std::string_view text) {
    return !text.empty() && std::none_of(text.begin(), text.end(), [](unsigned char c) {
        return c < 0x20 || c == 0x7F || c == '.' || c == '[' || c == ']' || c == '/' || c == '\\';
    });
}
std::string part(std::string_view value) {
    return std::to_string(value.size()) + ':' + std::string(value);
}
constexpr std::int64_t int32_low = std::numeric_limits<std::int32_t>::min();
constexpr std::int64_t int32_high = std::numeric_limits<std::int32_t>::max();
}

static Result<std::int64_t> whole_number(std::string_view key, std::string_view text) {
    std::int64_t value{};
    const auto end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, value);
    if (text.empty() || parsed.ec != std::errc{} || parsed.ptr != end)
        return make_error(ErrorCode::TypeMismatch, std::string(key) + " takes a whole number");
    if (value < int32_low || value > int32_high)
        return make_error(ErrorCode::OutOfRange, std::string(key) + " is an int32");
    return value;
}

Result<UnitCapProvider::Contribution> UnitCapProvider::parse(std::string_view text) {
    Contribution rule;
    bool amount{}, percent{};
    while (!text.empty()) {
        const auto comma = text.find(',');
        const auto item = text.substr(0, comma);
        text = comma == text.npos ? std::string_view{} : text.substr(comma + 1);
        const auto equals = item.find('=');
        if (equals == item.npos)
            return make_error(ErrorCode::InvalidArgument, "Contribution items are key=value");
        const auto key = item.substr(0, equals), value = item.substr(equals + 1);
        if (key != "amount" && key != "percent")
            return make_error(ErrorCode::InvalidArgument,
                              "Unknown contribution key " + std::string(key) +
                                  " (amount, percent; conditions are written as smtvv.unit_cap callbacks)");
        auto& seen = key == "amount" ? amount : percent;
        if (seen)
            return make_error(ErrorCode::InvalidArgument, "Contribution names " + std::string(key) + " twice");
        auto number = whole_number(key, value);
        if (!number)
            return number.error();
        (key == "amount" ? rule.amount : rule.percent) = static_cast<std::int32_t>(number.value());
        seen = true;
    }
    if (!amount && !percent)
        return make_error(ErrorCode::InvalidArgument, "Contribution requires amount or percent");
    return rule;
}
std::string UnitCapProvider::format(const Contribution& rule) {

    std::string text;
    if (rule.amount || !rule.percent)
        text = "amount=" + std::to_string(rule.amount);
    if (rule.percent)
        text += (text.empty() ? "percent=" : ",percent=") + std::to_string(rule.percent);
    return text;
}

UnitCapProvider::Caps UnitCapProvider::caps(const Inputs& in) {
    const auto cap = [](std::int64_t sum, std::int64_t percent) {
        const auto held = [](std::int64_t value) { return std::clamp<std::int64_t>(value, game_minimum, game_maximum); };

        const auto base = held(party_cap + std::clamp<std::int64_t>(sum, -2 * game_maximum, 2 * game_maximum));
        const auto factor = 100 + std::clamp<std::int64_t>(percent, -100, 100 * game_maximum);
        auto value = base * factor / 100;
        if (value == base && factor > 100)
            ++value;
        return static_cast<std::int32_t>(held(value));
    };
    return {cap(in.hp_amount, in.hp_percent), cap(in.mp_amount, in.mp_percent)};
}

Result<Region> UnitCapProvider::bind(const ResourceLocator& locator, const PropertyPath& path) {
    if (locator.provider != id() || !stat(locator.target) || !contribution_name(locator.row) ||
        !locator.class_guard.empty())
        return make_error(ErrorCode::InvalidArgument,
                          "Unit cap requires stat hp or mp, a contribution name and no class guard");
    if (path.segments.size() != 1 || path.segments[0].kind != PathSegment::Kind::Field ||
        path.segments[0].field != "Contribution")
        return make_error(ErrorCode::PathNotFound, "Unit cap property is Contribution");
    const auto key = part(locator.target) + part(locator.row);
    auto found = slots_.find(key);
    if (found == slots_.end())
        found = slots_.emplace(key, Slot{locator.target, locator.row, {1, slots_.size() + 1, 0, 1}, {}}).first;
    Region region;
    region.identity = found->second.identity;
    region.storage_key = key;
    region.byte_mask = {0xFF};
    region.type.kind = ScalarKind::UnsignedInt;
    region.type.size = 1;
    region.canonical_path = "Contribution";
    region.identity_tracking = IdentityTracking::VerifiedStructuralEpoch;
    region.restorable = true;
    region.whole_value = true;
    return region;
}
Result<const UnitCapProvider::Slot*> UnitCapProvider::slot(const Region& region) const {
    const auto found = slots_.find(region.storage_key);
    if (found == slots_.end())
        return make_error(ErrorCode::InvalidArgument, "Unknown unit cap storage certificate");
    if (region.identity != found->second.identity || region.offset || !region.whole_value ||
        region.byte_sequence || !region.restorable ||
        region.identity_tracking != IdentityTracking::VerifiedStructuralEpoch ||
        region.canonical_path != "Contribution" || region.byte_mask != std::vector<std::uint8_t>{0xFF} ||
        !region.provider_certificate.empty() || region.type.kind != ScalarKind::UnsignedInt || region.type.size != 1)
        return make_error(ErrorCode::InvalidArgument, "Invalid unit cap storage certificate");
    return &found->second;
}
Error UnitCapProvider::validate(const Region& region) {
    const auto checked = slot(region);
    return checked ? Error{} : checked.error();
}
Result<EncodedValue> UnitCapProvider::prepare(const Region& region, const Value& value) {
    if (auto error = validate(region); !error.ok())
        return error;
    if (value.kind() != ValueKind::String)
        return make_error(ErrorCode::TypeMismatch, "Contribution is rule text: amount=<n>[,percent=<n>]");
    auto rule = parse(value.as_string());
    if (!rule)
        return rule.error();
    const auto text = format(rule.value());
    EncodedValue result{{1}, region.byte_mask};
    result.bytes.insert(result.bytes.end(), text.begin(), text.end());
    return result;
}
Result<Value> UnitCapProvider::decode(const Region& region, std::span<const std::uint8_t> bytes) {
    if (auto error = validate(region); !error.ok())
        return error;
    if (bytes.empty())
        return make_error(ErrorCode::NotFound, "Unit cap contribution is not owned");
    const std::string text(bytes.begin() + 1, bytes.end());
    if (bytes[0] != 1 || !parse(text))
        return make_error(ErrorCode::InvalidArgument, "Malformed unit cap payload");
    return Value::string(text);
}
Result<std::vector<std::uint8_t>> UnitCapProvider::read(const Region& region) {
    const auto checked = slot(region);
    if (!checked)
        return checked.error();
    return checked.value()->storage;
}
Error UnitCapProvider::write(const Region& region, std::span<const std::uint8_t> bytes) {
    if (auto error = validate(region); !error.ok())
        return error;
    if (!bytes.empty() && (bytes[0] != 1 || !parse(std::string(bytes.begin() + 1, bytes.end()))))
        return make_error(ErrorCode::InvalidArgument, "Malformed unit cap payload");
    auto& storage = slots_.at(region.storage_key).storage;
    if (std::equal(storage.begin(), storage.end(), bytes.begin(), bytes.end()))
        return {};
    storage.assign(bytes.begin(), bytes.end());
    rebuild();
    return {};
}
void UnitCapProvider::rebuild() {
    auto next = std::make_shared<Rules>();
    for (const auto& [key, slot] : slots_) {
        if (slot.storage.empty())
            continue;

        auto rule = parse(std::string(slot.storage.begin() + 1, slot.storage.end())).value();
        rule.stat = slot.stat;
        rule.name = slot.name;
        auto& in = next->inputs_;
        (rule.stat == "hp" ? in.hp_amount : in.mp_amount) += rule.amount;
        (rule.stat == "hp" ? in.hp_percent : in.mp_percent) += rule.percent;
        next->contributions_.push_back(std::move(rule));
    }
    std::scoped_lock lock(rules_mutex_);
    rules_ = std::move(next);
    ++generation_;
}
std::shared_ptr<const UnitCapProvider::Rules> UnitCapProvider::rules() const {
    std::scoped_lock lock(rules_mutex_);
    return rules_;
}
std::uint64_t UnitCapProvider::generation() const {
    std::scoped_lock lock(rules_mutex_);
    return generation_;
}
}
