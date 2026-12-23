#include "unreal/console_variables.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <limits>

namespace infinifusion::unreal {
namespace {
using core::ErrorCode;
using core::make_error;

template <class T> std::string shortest(T value) {
    char text[32];
    return {text, std::to_chars(text, text + sizeof(text), value).ptr};
}

core::Result<std::string> number_text(double value) {
    if (value == std::trunc(value) && value >= std::numeric_limits<std::int32_t>::min() &&
        value <= std::numeric_limits<std::int32_t>::max())
        return shortest(static_cast<std::int32_t>(value));
    const auto narrow = static_cast<float>(value);
    if (!std::isfinite(narrow))
        return make_error(ErrorCode::OutOfRange, "this number is too large for a console variable");
    return shortest(narrow);
}
std::string text_of(std::span<const std::uint8_t> bytes) {
    return {bytes.begin(), bytes.end()};
}
}

core::Result<core::Region> ConsoleVariableProvider::bind(const core::ResourceLocator& locator,
                                                         const core::PropertyPath& path) {
    if (locator.target.empty() || !locator.row.empty() || !locator.class_guard.empty() || path.string() != "Value")
        return make_error(ErrorCode::InvalidArgument, "a console variable has a name and its Value");
    core::Region region;
    region.identity.epoch = 1;
    region.storage_key = locator.target;
    std::transform(region.storage_key.begin(), region.storage_key.end(), region.storage_key.begin(),
                   [](char c) { return c >= 'A' && c <= 'Z' ? static_cast<char>(c + ('a' - 'A')) : c; });
    region.byte_mask = {0xFF};
    region.type.kind = core::ScalarKind::Float;
    region.type.size = 4;
    region.canonical_path = "Value";
    region.provider_certificate = locator.target;
    region.identity_tracking = core::IdentityTracking::VerifiedStructuralEpoch;
    region.restorable = true;
    region.whole_value = true;
    return region;
}

core::Error ConsoleVariableProvider::validate(const core::Region& region) {
    return region.whole_value && !region.storage_key.empty()
               ? core::Error{}
               : make_error(ErrorCode::InvalidArgument, "not a console variable");
}

core::Result<core::EncodedValue> ConsoleVariableProvider::prepare(const core::Region& region,
                                                                  const core::Value& value) {
    double number{};
    switch (value.kind()) {
    case core::ValueKind::Boolean:
        number = value.as_bool();
        break;
    case core::ValueKind::SignedInteger:
        number = static_cast<double>(value.as_signed());
        break;
    case core::ValueKind::UnsignedInteger:
        number = static_cast<double>(value.as_unsigned());
        break;
    case core::ValueKind::Float:
        number = value.as_float();
        break;
    default:
        return make_error(ErrorCode::TypeMismatch, "a console variable takes a number, true or false");
    }
    const auto text = number_text(number);
    if (!text)
        return text.error();
    if (const auto known = refused_.find({region.storage_key, text.value()}); known != refused_.end())
        return known->second;
    return core::EncodedValue{{text->begin(), text->end()}, region.byte_mask};
}

core::Result<core::Value> ConsoleVariableProvider::decode(const core::Region&, std::span<const std::uint8_t> bytes) {
    const auto text = text_of(bytes);
    const auto* end = text.data() + text.size();
    std::int64_t whole{};
    if (const auto read = std::from_chars(text.data(), end, whole); read.ec == std::errc{} && read.ptr == end)
        return core::Value::signed_integer(whole);
    double value{};
    if (std::from_chars(text.data(), end, value).ec != std::errc{})
        return make_error(ErrorCode::ReadFailed, "not a console variable's number");
    return core::Value::floating(value);
}

core::Result<std::string> ConsoleVariableProvider::current(const std::string& name) {
    const auto number = get_(name, false);
    if (!number)
        return number.error();
    if (std::abs(number.value()) < 16777216.0)
        return number_text(number.value());
    const auto whole = get_(name, true);
    if (!whole)
        return whole.error();
    return static_cast<float>(whole.value()) == number.value()
               ? shortest(static_cast<std::int32_t>(whole.value()))
               : shortest(static_cast<float>(number.value()));
}

core::Result<std::vector<std::uint8_t>> ConsoleVariableProvider::read(const core::Region& region) {
    const auto value = current(region.storage_key);
    if (!value)
        return value.error();
    return std::vector<std::uint8_t>(value->begin(), value->end());
}

core::Error ConsoleVariableProvider::write(const core::Region& region, std::span<const std::uint8_t> bytes) {
    const auto& name = region.storage_key;
    const auto wanted = text_of(bytes);
    const auto before = current(name);
    if (!before)
        return before.error();
    if (before.value() == wanted)
        return {};
    if (auto error = run_(name + " " + wanted); !error.ok())
        return error;
    const auto after = current(name);
    if (!after)
        return after.error();
    if (after.value() == wanted)
        return {};

    if (after.value() != before.value())
        if (auto error = run_(name + " " + before.value()); !error.ok())
            return error;
    return refused_[{name, wanted}] =
               make_error(ErrorCode::ExpectationFailed,
                      after.value() == before.value()
                          ? "the game has no console variable " + region.provider_certificate +
                                ", or does not let it be changed; it reads " + before.value()
                          : region.provider_certificate + " made " + after.value() + " of " + wanted +
                                ", so it was left at " + before.value());
}

}
