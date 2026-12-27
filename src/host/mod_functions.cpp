#include "host/mod_functions.hpp"
#include "core/path_identity.hpp"
#include "core/suggest.hpp"
#include <algorithm>
#include <utility>
#include <vector>

namespace infinifusion::host::mod_functions {
using core::ErrorCode;
using core::make_error;
namespace {
std::string_view text_of(const core::Value& value) {
    return value.kind() == core::ValueKind::Json ? std::string_view(value.as_json()) : std::string_view{};
}
core::Error nobody(const std::string& mod) {
    return make_error(ErrorCode::NotFound, "there is no mod " + mod);
}
core::Result<IF_Callback> find(Callbacks& callbacks, const std::string& mod, const std::string& function) {
    std::vector<std::string> names;
    for (const auto& [name, callback] : callbacks.offered(offer, mod)) {
        if (name == function)
            return callback;
        names.push_back(name);
    }
    return make_error(ErrorCode::NotFound,
                      names.empty() ? mod + " offers no functions"
                                    : mod + " offers no " + function + core::known_names(function, names));
}
}

std::optional<json::Value> list(std::string_view text) {
    if (text.empty())
        return json::Value(json::Value::Array{});
    auto parsed = json::parse(text);
    if (!parsed.value)
        return {};
    if (const auto* fields = parsed.value->object(); fields && fields->empty())
        return json::Value(json::Value::Array{});
    return parsed.value->array() ? std::move(parsed.value) : std::nullopt;
}

core::Result<core::Value> Call::get(std::string_view name) const {
    if (name == "arguments")
        return core::Value::json(json::stringify(arguments_));
    if (name != "results")
        return make_error(ErrorCode::NotFound,
                          "a call of a mod's function has no " + std::string(name) + " (arguments or results)");
    if (phase != Phase::After)
        return make_error(ErrorCode::NotFound, "the function has not run yet");
    return core::Value::json(json::stringify(results_));
}
core::Result<core::Value> Call::check(std::string_view name, const core::Value& value,
                                      const core::Value*) const {
    if (name == "error" && phase == Phase::Runs && value.kind() == core::ValueKind::String)
        return value;
    if (name != (phase == Phase::Before ? "arguments" : "results"))
        return make_error(ErrorCode::InvalidArgument,
                          phase == Phase::Before ? "before the function runs, only arguments can be changed"
                          : phase == Phase::After ? "after the function ran, only results can be changed"
                                                  : "the function gives back results, or an error as a text");
    if (!list(text_of(value)) || value.kind() != core::ValueKind::Json)
        return make_error(ErrorCode::TypeMismatch, std::string(name) + " is a list");
    return value;
}
core::Error Call::set(std::string_view name, const core::Value& value) {
    if (name == "error")
        error_ = value.as_string();
    else
        (name == "arguments" ? arguments_ : results_) = std::move(*list(text_of(value)));
    return {};
}

core::Error check(Callbacks& callbacks, const std::function<bool(std::string_view)>& runs, std::string_view owner,
                  std::string_view point, std::string& target) {
    if (point == offer) {
        if (target.empty() || target.find_first_of(".: \t\r\n") != target.npos)
            return make_error(ErrorCode::InvalidArgument,
                              "a function that others call needs a name without dots and spaces");
        for (const auto& [name, callback] : callbacks.offered(offer, owner))
            if (name == target)
                return make_error(ErrorCode::InvalidArgument, "this mod offers " + name + " already");
        return {};
    }
    if (point != before && point != after)
        return {};
    const auto dot = target.rfind('.');
    if (dot == target.npos)
        return make_error(ErrorCode::InvalidArgument,
                          std::string(point) + " needs a mod and its function, such as author.mod.function");
    const auto mod = core::name_key(std::string_view(target).substr(0, dot)), function = target.substr(dot + 1);
    target = mod + "." + function;
    if (!runs(mod))
        return nobody(mod);
    const auto found = find(callbacks, mod, function);
    return found ? core::Error{} : found.error();
}

InvokeOutcome run(Callbacks& callbacks, const FunctionCall& call, bool there) {
    const auto& mod = call.target.target;
    const auto found = find(callbacks, mod, call.function);
    if (!found)
        return {{}, there ? found.error() : nobody(mod)};
    Call frame(*list(call.arguments));
    const std::string watched = core::name_key(mod) + "." + call.function;
    callbacks.run(before, std::span(&watched, 1), &frame, false);
    frame.phase = Call::Phase::Runs;
    auto reason = callbacks.run_one(found.value(), frame, false);
    if (!frame.error().empty())
        reason = frame.error();
    if (!reason.empty())
        return {"{\"error\":" + json::quote(reason) + ",\"dispatched\":true}",
                make_error(ErrorCode::Internal, reason), true};
    frame.phase = Call::Phase::After;
    callbacks.run(after, std::span(&watched, 1), &frame, false);
    return {"{\"dispatched\":true,\"outputs\":" + json::stringify(frame.results()) + "}", {}, true};
}

}
