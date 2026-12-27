#include "runtime/shared/engine_services.hpp"
#include "core/suggest.hpp"
#include "runtime/shared/code_bytes.hpp"
#include "unreal/mmi_source_publisher.hpp"
#include "formats/json.hpp"
#include "platform/services.hpp"
#include "unreal/capture_service.hpp"
#include "unreal/property_path.hpp"
#include <algorithm>
#include <array>
#include <set>
#include <stdexcept>
#include <utility>

namespace infinifusion::runtime {
namespace {
constexpr const char* internationalization = "/Script/Engine.KismetInternationalizationLibrary";

constexpr const char* asset_registry = "/Script/AssetRegistry.AssetRegistryImpl";
}

EngineServices::EngineServices(host::Host& host, unreal::ReflectionBindings& bindings,
                               unreal::ValueOperations& values, unreal::EngineAllocator& allocator,
                               unreal::ObjectOperations& serial, unreal::FunctionDispatcher& dispatch,
                               unreal::ManagedValueBridge::Log log)
    : host_(host), bindings_(bindings), values_(values), allocator_(allocator), serial_(serial),
      publication_(host, log), discovery_(bindings), targets_(bindings, discovery_),
      libraries_(bindings, discovery_, values, allocator, dispatch, log),
      objects_(std::make_shared<unreal::ObjectPropertyProvider>(bindings, targets_, serial, values, allocator,
                                                                libraries_, log)),
      inspection_(std::make_shared<unreal::ObjectInspectionProvider>(bindings, discovery_)),
      dispatch_(dispatch, *objects_),
      game_(unreal::make_game_services(bindings, discovery_, targets_, values, allocator, dispatch_,
                                       libraries_, log)),
      tables_(bindings, values, allocator, publication_),
      messages_(bindings, values, allocator, publication_),
      mmi_(std::make_unique<unreal::MmiSourcePublisher>(bindings, allocator, serial, publication_)),
      hooks_(host, bindings, discovery_, values, allocator, libraries_, log) {
    discovery_.set_lookup([this](const std::string& path) { return find_object(path); });
    discovery_.set_loader([this](const std::string& path) -> core::Result<void*> {
        const auto name = game::asset_class(path);
        return name.empty() ? nullptr : libraries_.load(name);
    });
    values_.before_reference = [this](void* property, std::string_view reference) {
        check_reference(property, reference);
    };
    discovery_.set_namer([this](const std::string& text) { return libraries_.name(text); });
    auto error = host_.add_provider(objects_);
    if (!error.ok())
        throw std::runtime_error(error.message);
    error = host_.add_provider(inspection_);
    if (!error.ok())
        throw std::runtime_error(error.message);
    host_.set_game_services(game_);
    error = host_.add_provider(std::make_shared<unreal::ConsoleVariableProvider>(
        [this](const std::string& name, bool whole) { return libraries_.console_variable(name, whole); },
        [this](const std::string& command) {
            host::FunctionCall call;
            call.target = {"unreal.object", "/Script/Engine.KismetSystemLibrary", "defaults", {}};
            call.function = "ExecuteConsoleCommand";

            call.arguments =
                "{\"WorldContextObject\":null,\"SpecificPlayer\":null,\"Command\":" + json::quote(command) +
                "}";
            const unreal::EngineLibraries::Asking asking;
            return game_->invoke(call, std::chrono::steady_clock::now() + std::chrono::seconds(1)).error;
        }));
    if (!error.ok())
        throw std::runtime_error(error.message);
    const auto find = [this](const std::string& path) {
        return libraries_.find(path);
    };
    const auto ask = [this](void* object, std::string_view function, std::span<const std::int64_t> inputs,
                            std::span<const std::string_view> fields) {
        return libraries_.ask(object, function, inputs, fields);
    };
    const auto path = [this](void* object) {
        return unreal::object_path(bindings_, object);
    };
    const auto identify = [this](void* object) {
        return identity(object);
    };
    const auto alive = [this](void* object, const core::TargetIdentity& kept) {
        const auto registry = bindings_.registry();
        const unreal::ObjectDiscovery::Resolved seen{object, static_cast<std::int32_t>(kept.object_index)};
        if (!registry)
            return false;
        const auto live = discovery_.recertify(seen, *registry);
        return live && static_cast<std::uint64_t>(live->serial) == kept.object_serial;
    };
    add_battle(
        {find, [this] { return libraries_.world(); }, path, ask,
         [this](void* object, std::string_view function, std::span<const std::int64_t> inputs,
                std::string_view field) { return libraries_.ask_text(object, function, inputs, field); },
         [this](void* object, std::span<const std::string_view> paths, std::span<const std::int32_t> at) {
             return libraries_.look(object, paths, at);
         },
         [this](void* object, std::string_view where, std::span<const std::int32_t> at) {
             return libraries_.look_text(object, where, at);
         },
         [this](void* object, std::string_view where, std::span<const std::int32_t> at,
                std::span<const std::int64_t> values) { return libraries_.put(object, where, at, values); },
         [this](const std::string& name) {
             return libraries_.enumeration(name);
         }});
    error = host_.add_provider(std::make_shared<unreal::MaterialProvider>(unreal::MaterialProvider::Engine{
        find, ask, [this](const std::string& name) { return libraries_.name(name); },
        [this](std::int64_t bits) { return libraries_.name(bits); },
        [this](void* object, std::string_view list, std::string_view field) {
            return libraries_.names(object, list, field);
        },
        identify, alive, path}));
    if (!error.ok())
        throw std::runtime_error(error.message);
    const auto derives = [this](void* klass, std::string_view base) {
        return unreal::is_asset_class(bindings_, klass, "/Script/CoreUObject.Class") &&
               unreal::base_class(bindings_, klass, base);
    };
    widgets_ = std::make_shared<unreal::WidgetProvider>(unreal::WidgetProvider::Engine{
        find, [this](const std::string& path) { return discovery_.load(path); },
        [this] { return libraries_.world(); },
        [this](void* object, std::string_view function, std::span<const std::int64_t> inputs) {
            return libraries_.ask(object, function, inputs);
        },
        [this](void* object, std::string_view property) -> core::Result<void*> {
            const auto held = libraries_.look(object, {&property, 1});
            if (!held)
                return held.error();
            return reinterpret_cast<void*>(static_cast<std::intptr_t>(held->at(0)));
        },
        identify, alive, path,
        [this](void* object, std::string_view klass) {
            return unreal::is_asset_class(bindings_, object, klass);
        },
        derives,
        [this](void* object, std::string_view path, std::string_view text) {
            return libraries_.set(object, path, text);
        },
        [this](void* object, std::string_view path, std::string_view text) {
            return libraries_.set_shown(object, path, text);
        }});
    error = host_.add_provider(widgets_);
    if (!error.ok())
        throw std::runtime_error(error.message);
    hooks_.watch({"/Script/UMG.WidgetBlueprintLibrary:Create", [this] { return widgets_defined_; }, nullptr,
                  [this](void*) {
                      widgets_->window_made();
                  }});
    mmi_->on_published(
        [this](std::string_view asset, std::span<const std::uint32_t> records) {
            published_records(asset, records);
        },
        [](std::string_view asset) {
            return std::ranges::any_of(game::capacities, [&](const auto* capacity) { return capacity->asset == asset; });
        });
    host_.set_asset_held([this](const std::string& asset) {

        return clients_admitted() && bindings_.on_game_thread() && bool(discovery_.find(asset));
    });
    publication_.set_language_source([this] { return current_language(); });
    host_.set_capture_service(
        std::make_shared<unreal::CaptureService>(bindings_, discovery_, values_, allocator_, libraries_));
}
EngineServices::~EngineServices() {
    values_.before_reference = nullptr;
}

namespace {

class FactFrame final : public host::CallbackFrame {
public:
    FactFrame(std::string_view point, std::vector<game::Fact> facts)
        : point_(point), facts_(std::move(facts)), known_(facts_.size()) {}
    core::Result<core::Value> get(std::string_view name) const override {
        return at(name, [&](std::size_t i) {
            if (!known_[i])
                known_[i] = facts_[i].read();
            return *known_[i];
        });
    }
    core::Result<core::Value> check(std::string_view name, const core::Value& value,
                                    const core::Value* = nullptr) const override {
        return at(name, [&](std::size_t i) {
            if (!facts_[i].check)
                throw core::make_error(core::ErrorCode::InvalidArgument,
                                       std::string(name) + " is only read at " + std::string(point_));
            return facts_[i].check(value);
        });
    }
    core::Error set(std::string_view name, const core::Value& value) override {
        const auto done = at(name, [&](std::size_t i) {
            facts_[i].write(value);
            known_.assign(facts_.size(), std::nullopt);
            return value;
        });
        return done ? core::Error{} : done.error();
    }

private:
    core::Result<core::Value> at(std::string_view name, const std::function<core::Value(std::size_t)>& run) const {
        std::vector<std::string> names;
        for (std::size_t i = 0; i < facts_.size(); ++i) {
            if (facts_[i].name == name)
                try {
                    return run(i);
                } catch (const core::Error& failure) {
                    return failure;
                } catch (const std::exception& failure) {
                    return core::make_error(core::ErrorCode::ReadFailed, failure.what());
                }
            names.push_back(facts_[i].name);
        }
        return core::make_error(core::ErrorCode::NotFound, std::string(point_) + " has no " + std::string(name) +
                                                               core::known_names(name, names));
    }
    std::string_view point_;
    std::vector<game::Fact> facts_;
    mutable std::vector<std::optional<core::Value>> known_;
};
}

void EngineServices::add_battle(game::Engine engine) {
    static constexpr std::string_view changed = "smtvv.unit";
    auto units = std::make_shared<game::Units>(std::move(engine));
    if (const auto error = host_.add_provider(std::make_shared<game::UnitProvider>(units)); !error.ok())
        throw std::runtime_error(error.message);
    battle_ = std::make_unique<game::Battle>(
        std::move(units), game::Battle::Mods{[this](std::string_view point) { return host_.listened(point); },
                                             [this](std::string_view point, std::vector<game::Fact> facts) {
                                                 FactFrame frame(point, std::move(facts));
                                                 host_.dispatch(point, {}, &frame);
                                             },
                                             [this](std::uint64_t mod) { return !host_.stopped(mod); },
                                             [this](const std::string& mod, const std::string& line) {
                                                 mod.empty() ? publication_.log("ERROR", line)
                                                             : host_.log(mod, 1, line);
                                             },
                                             [this] { return units_changed_; },
                                             [this](const auto& over) { host_.executor_end(changed, over); },
                                             [this](bool all) {
                                                 host_.executor_settle(changed, all);
                                             }});
    for (const auto point : game::Battle::points)
        host_.add_callback_point(std::string(point), false);
    host_.add_action(std::string(game::Battle::act_service),
                     [this](const host::Host::Mod& mod, const json::Value& description) {
                         battle_->act({mod.owner, mod.name}, description);
                         hooks_.refresh();
                     });
    const auto run = [this](auto step) {
        return step ? std::function<void(void*)>([this, step](void* self) { battle_->at(step, self); }) : nullptr;
    };
    for (const auto& step : game::Battle::steps())
        hooks_.watch({std::string(step.function),
                      [this, always = step.always] { return always || battle_->wanted(); }, run(step.pre),
                      run(step.post)});
}

core::Result<core::TargetIdentity> EngineServices::identity(void* object) {
    auto found = discovery_.certify(object);
    if (found && !found->serial) {
        const auto given = serial_faulted_.contains(object)
                               ? unreal::SerialAdmission{}
                               : unreal::certify_owned_object_serial(discovery_, serial_, object);
        if (given.uncertain)
            serial_faulted_.insert(object);
        if (!given.admitted)
            return core::make_error(core::ErrorCode::LifetimeUnverifiable,
                                    "the engine gave an object no serial");
        objects_->begin_pass();
        found = discovery_.certify(object, true);
    }
    if (!found)
        return found.error();
    return core::TargetIdentity{1, static_cast<std::uint64_t>(found->index),
                                static_cast<std::uint64_t>(found->serial), 0};
}

core::Result<void*> EngineServices::find_object(const std::string& path) {
    const auto member = path.find(':');
    const auto library = path.substr(0, member);
    const bool engine = library.starts_with("unreal.");
    const auto classes = engine ? std::vector<std::string>{std::string(unreal::library_class(library))}
                                : game::library_classes(library);
    if (classes.empty())
        return libraries_.find(path);
    if (classes[0].starts_with("/Game/"))
        return libraries_.find(classes[0] + (member == std::string::npos ? "" : path.substr(member)));
    for (const auto& name : classes) {
        if (name.empty())
            break;
        const auto found = libraries_.find(name);
        if (!found || (found.value() && member == std::string::npos))
            return found;
        if (!found.value())
            continue;
        const auto function = libraries_.find(name + path.substr(member));
        if (!function || function.value())
            return function;
        return core::make_error(core::ErrorCode::PathNotFound,
                                libraries_.no_function(found.value(), library, path.substr(member + 1)));
    }
    std::vector<std::string> names(game::libraries_by_rule.begin(), game::libraries_by_rule.end());
    if (engine)
        names.clear();
    const auto add = [&](const auto& named) {
        for (const auto& [name, klass] : named)
            names.emplace_back(name);
    };
    engine ? add(unreal::named_libraries) : add(game::named_libraries);
    return core::make_error(core::ErrorCode::PathNotFound,
                            library + " is not one of " + (engine ? "Unreal's" : "the game's") +
                                " function libraries" +
                                core::known_names(library.substr(library.find('.') + 1), names));
}
#ifdef INFINIFUSION_DEVELOPMENT

EngineServices::ObjectPassTiming::ObjectPassTiming(EngineServices& owner, std::string where)
    : owner_(owner), where_(std::move(where)), before_(owner.objects_->timings()),
      select_(owner.targets_.select_timings()), queries_(platform::memory_queries()),
      query_ns_(platform::memory_query_ns()), export_us_(owner.objects_->export_timings().native_us),
      import_us_(owner.objects_->export_timings().import_us), names_(owner.bindings_.name_misses()),
      names_us_(owner.bindings_.name_miss_us()), started_(std::chrono::steady_clock::now()) {}
EngineServices::ObjectPassTiming::~ObjectPassTiming() {
    const auto us =
        std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - started_).count();
    const auto after = owner_.objects_->timings();
    const auto exports = owner_.objects_->export_timings();

    if (us <= 1000 || after.validations == before_.validations)
        return;
    const auto select = owner_.targets_.select_timings();
    owner_.publication_.log(
        "WARN", "PERF-WARN object_pass_us=" + std::to_string(us) + " at=" + where_ +
                    " memory_queries=" + std::to_string(platform::memory_queries() - queries_) +
                    " memory_query_us=" + std::to_string((platform::memory_query_ns() - query_ns_) / 1000) +
                    " export_native_us=" + std::to_string(exports.native_us - export_us_) +
                    " import_native_us=" + std::to_string(exports.import_us - import_us_) +
                    " validations=" + std::to_string(after.validations - before_.validations) +
                    " roles_us=" + std::to_string(after.roles_us - before_.roles_us) +
                    " membership_us=" + std::to_string(after.membership_us - before_.membership_us) +
                    " schema_us=" + std::to_string(after.schema_us - before_.schema_us) +
                    " exports_us=" + std::to_string(after.exports_us - before_.exports_us) +
                    " preparations_us=" + std::to_string(after.preparations_us - before_.preparations_us) +
                    " selects_us=" + std::to_string(after.selects_us - before_.selects_us) +
                    " leaves_us=" + std::to_string(after.leaves_us - before_.leaves_us) +
                    " select_roles_us=" + std::to_string(select.roles_us - select_.roles_us) +
                    " select_certify_us=" + std::to_string(select.certify_us - select_.certify_us) +
                    " select_references=" + std::to_string(select.references - select_.references) +
                    " select_reads=" + std::to_string(select.reads - select_.reads) +
                    " names_resolved=" + std::to_string(owner_.bindings_.name_misses() - names_) +
                    " names_us=" + std::to_string(owner_.bindings_.name_miss_us() - names_us_));
}
#endif

void EngineServices::refresh_package_folders() {
    if (const auto packages = host_.changed_definition_packages(packages_generation_))
        for (const auto& package : *packages)
            if (const auto cut = package.rfind('/'); !package.starts_with("/Game/L10N/") && cut > 5 &&
                                                     package_folders_.insert(package.substr(0, cut)).second)
                localized_pending_ = true;
}
void EngineServices::register_localized_packages() {
    const auto now = std::chrono::steady_clock::now();
    if ((!localized_pending_ && localized_queue_.empty()) || now < next_localized_attempt_)
        return;
    if (localized_pending_) {
        localized_language_ = current_language();
        if (localized_language_.empty()) {
            next_localized_attempt_ = now + std::chrono::seconds(1);
            return;
        }
        localized_pending_ = false;
        for (auto culture = std::string_view(localized_language_); !culture.empty();) {
            for (const auto& folder : package_folders_) {
                auto localized = "/Game/L10N/" + std::string(culture) + folder.substr(5);
                if (scanned_folders_.insert(localized).second)
                    localized_queue_.push_back(std::move(localized));
            }
            const auto cut = culture.find_last_of("-_");
            culture = cut == std::string_view::npos ? std::string_view{} : culture.substr(0, cut);
        }
        if (localized_queue_.empty())
            return;
    }

    std::string paths, list;
    for (const auto& folder : localized_queue_) {
        paths += (paths.empty() ? "" : ",") + json::quote(folder);
        list += (list.empty() ? "" : ", ") + folder;
    }
    host::FunctionCall call;
    call.target = {"unreal.object", asset_registry, "defaults", {}};
    call.function = "ScanPathsSynchronous";
    call.arguments = "{\"InPaths\":[" + paths + "],\"bForceRescan\":false}";
    const auto outcome = game_->invoke(call, now + std::chrono::milliseconds(50));
    if (!outcome.error.ok() && !outcome.dispatched && ++localized_waits_ < 60) {

        next_localized_attempt_ = now + std::chrono::seconds(1);
        publication_.log("DEBUG", "L10N: waiting for the asset registry: " + outcome.error.message);
        return;
    }
    const auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - now);
    const auto count = localized_queue_.size();
    localized_queue_.clear();
    if (!outcome.error.ok())
        publication_.log("WARN", "L10N: the asset registry could not scan " + list +
                                     "; mod packages keep the language they were made in: " + outcome.error.message);
    else
        publication_.log("INFO", "L10N: language " + localized_language_ + "; the asset registry now lists the "
                                 "localized copies in " + std::to_string(count) + " folders of packages mods name (" +
                                 list + "; " + std::to_string(elapsed.count()) + " us" +
                                 (frame_ ? "" : ", during engine start-up, before the first frame") + ")");
}
std::string EngineServices::current_language() {

    host::FunctionCall call;
    call.target = {"unreal.object", internationalization, "defaults", {}};
    call.function = "GetCurrentLanguage";
    call.arguments = "{}";
    const auto outcome = game_->invoke(call, std::chrono::steady_clock::now() + std::chrono::milliseconds(20));
    const auto parsed = json::parse(outcome.json);
    const auto* outputs = parsed.value ? parsed.value->find("outputs") : nullptr;
    const auto* value = outputs ? outputs->find("ReturnValue") : nullptr;
    if (!outcome.error.ok() || !value || !value->string()) {
        publication_.log("DEBUG", "The game's language could not be read: " +
                                      (outcome.error.ok() ? outcome.json : outcome.error.message));
        return {};
    }
    return *value->string();
}
void EngineServices::admit_clients() {

    if (host_.executor_definitions())
        publication_.log("INFO", "Initial definitions admitted before anything can use them");

    for (const auto& path : host_.object_targets())
        discovery_.watch_target(path);
    publication_.admit();
}
void EngineServices::enable_unit_caps(std::span<const game::CodeSite> big_cap, game::code_sites::Replace replace) {
    if (unit_caps_)
        return;
    big_cap_sites_ = big_cap;
    big_cap_replace_ = std::move(replace);
    auto provider = std::make_shared<game::UnitCapProvider>();
    if (const auto error = host_.add_provider(provider); !error.ok())
        throw std::runtime_error(error.message);
    unit_caps_ = std::move(provider);
    unit_caps_ptr_.store(unit_caps_.get(), std::memory_order_release);
    host_.add_callback_point(std::string(game::UnitCapProvider::point), false);
    publication_.log("INFO", "Unit cap rules and callbacks available (smtvv.unit_cap)");
}
void EngineServices::enable_capacities(std::uintptr_t image, std::span<const game::CapacitySites> bindings,
                                       game::code_sites::Replace replace) {
    if (capacities_)
        return;
    auto state = std::make_unique<Capacities>();
    state->replace = std::move(replace);
    for (const auto& binding : bindings) {
        if (!certified(image, binding.sites)) {
            publication_.log("WARN", std::string(binding.capacity->constant.name) +
                                         " code does not match this build; it stays " +
                                         std::to_string(binding.capacity->constant.original));
            continue;
        }
        state->bound.push_back({binding, binding.capacity->constant.original});
        publication_.log("INFO", std::string(binding.capacity->constant.name) + " follows " +
                                     std::string(binding.capacity->asset) + " table " +
                                     std::to_string(binding.capacity->table) + " (" +
                                     std::to_string(binding.sites.size()) + " code sites)");
    }
    capacities_ = std::move(state);
    capacities_ptr_.store(capacities_.get(), std::memory_order_release);
}
void EngineServices::enable_passive_numbers() {
    passive_numbers_.store(true, std::memory_order_release);
    publication_.log("INFO", "Skills " + std::to_string(game::mod_passives.first) + " to " +
                                 std::to_string(game::mod_passives.last) + " are passive ones, for mods");
}
std::int32_t EngineServices::unite(std::int32_t demon, std::int32_t other, game::DemonPairs::Unite original) {
    return bindings_.on_game_thread() ? demon_pairs_.unite(demon, other, original) : original(demon, other);
}
void EngineServices::published_records(std::string_view asset,
                                       std::span<const std::uint32_t> records) noexcept {
    try {
        if (asset == game::DemonPairs::asset) {
            demon_pairs_.published(publication_.tbcr_definitions(asset), [](std::uint32_t demon) {
                return formats::ids::is_free(*formats::ids::space("demon_id"), demon);
            });
        }
        auto* state = capacities_ptr_.load(std::memory_order_acquire);
        for (const auto* capacity : game::capacities) {
            if (asset != capacity->asset || capacity->table >= records.size())
                continue;
            const auto& constant = capacity->constant;
            const auto records_of_table = records[capacity->table];
            const auto count = capacity->value(records, passive_numbers_.load(std::memory_order_acquire));
            Capacities::Bound* bound{};
            if (state)
                for (auto& candidate : state->bound)
                    if (candidate.binding.capacity == capacity)
                        bound = &candidate;
            if (!bound) {
                if (count != constant.original && capacity_missing_logged_.insert(capacity).second)
                    publication_.log("ERROR", std::string(asset) + " table " + std::to_string(capacity->table) +
                                                  " has " + std::to_string(records_of_table) + " records, but this build "
                                                  "cannot change the game's " + std::string(constant.name) +
                                                  "; it stays " + std::to_string(constant.original));
                continue;
            }
            auto reached = capacity->first + records_of_table;
            if (capacity->other_from && capacity->other_table < records.size())
                if (const auto other = capacity->other_first + records[capacity->other_table];
                    other >= capacity->other_from)
                    reached = std::max(reached, other);
            if (count < reached && capacity_missing_logged_.insert(capacity).second)
                publication_.log(
                    "ERROR", std::string(constant.name) + ": the tables reach " + std::to_string(reached) +
                                 ", but it is " + std::to_string(count) + ": a number from " +
                                 std::to_string(capacity->other_from) + " on needs a record in table " +
                                 std::to_string(capacity->table) + " and one in table " +
                                 std::to_string(capacity->other_table) + ", and this game's code to know it");
            if (bound->uncertain || count == bound->value)
                continue;
            const auto result =
                game::code_sites::change(constant, bound->binding.sites, bound->value, count, state->replace);
            if (result.changed) {
                publication_.log("INFO", std::string(constant.name) + " " + std::to_string(bound->value) + " -> " +
                                             std::to_string(count) + " (table " +
                                             std::to_string(capacity->table) + " has " +
                                             std::to_string(records_of_table) + " records)");
                bound->value = count;
                continue;
            }
            bound->uncertain = result.uncertain;
            publication_.log("ERROR", std::string(constant.name) + " stays " + std::to_string(bound->value) +
                                          " (table has " + std::to_string(records_of_table) + " records): " + result.message +
                                          (result.uncertain ? "; its changes stop" : ""));
        }
    } catch (...) {
        publication_.log("ERROR", "Game constant change failed");
    }
}
namespace {

class UnitCapFrame final : public host::CallbackFrame {
public:
    UnitCapFrame(game::UnitCapProvider::Inputs& inputs, std::span<const std::int32_t> skills, game::Facts& facts)
        : inputs_(inputs), skills_(skills), facts_(facts) {}
    core::Result<core::Value> get(std::string_view name) const override {
        if (auto* field = input(name))
            return core::Value::signed_integer(*field);
        if (name == "passive_hp_percent" || name == "passive_mp_percent") {
            if (!passive_)
                passive_ = game::passive_percent(facts_, skills_);
            return core::Value::signed_integer(name == "passive_hp_percent" ? passive_->hp : passive_->mp);
        }
        return core::make_error(core::ErrorCode::NotFound, unknown(name));
    }
    core::Result<core::Value> check(std::string_view name, const core::Value& value,
                                    const core::Value* = nullptr) const override {
        if (!input(name))
            return core::make_error(core::ErrorCode::NotFound, unknown(name));
        if (value.kind() == core::ValueKind::SignedInteger)
            return value;
        if (value.kind() != core::ValueKind::UnsignedInteger)
            return core::make_error(core::ErrorCode::TypeMismatch, std::string(name) + " takes a whole number");
        if (value.as_unsigned() > INT64_MAX)
            return core::make_error(core::ErrorCode::OutOfRange, std::string(name) + " is an int64");
        return value;
    }
    core::Error set(std::string_view name, const core::Value& value) override {
        if (const auto checked = check(name, value); !checked)
            return checked.error();
        *input(name) = value.kind() == core::ValueKind::SignedInteger ? value.as_signed()
                                                                       : static_cast<std::int64_t>(value.as_unsigned());
        return {};
    }

private:
    game::UnitCapProvider::Inputs& inputs_;
    std::span<const std::int32_t> skills_;
    game::Facts& facts_;
    mutable std::optional<game::PassivePercent> passive_;
    std::int64_t* input(std::string_view name) const {
        return name == "hp_amount"    ? &inputs_.hp_amount
               : name == "hp_percent" ? &inputs_.hp_percent
               : name == "mp_amount"  ? &inputs_.mp_amount
               : name == "mp_percent" ? &inputs_.mp_percent
                                      : nullptr;
    }
    static std::string unknown(std::string_view name) {
        return "smtvv.unit_cap has no " + std::string(name) +
               " (hp_amount, hp_percent, mp_amount, mp_percent, passive_hp_percent, passive_mp_percent)";
    }
};
}

std::optional<game::UnitCapProvider::Caps> EngineServices::party_caps(bool game_big_cap,
                                                                      std::span<const std::int32_t> skills,
                                                                      game::Facts& facts) {
    const auto* provider = unit_caps_ptr_.load(std::memory_order_acquire);
    if (game_big_cap && big_cap_raised_.load(std::memory_order_acquire)) {
        constexpr auto enemy = static_cast<std::int32_t>(game::UnitCapProvider::big_cap.original);
        return game::UnitCapProvider::Caps{enemy, enemy};
    }
    if (game_big_cap || !provider)
        return std::nullopt;
    auto inputs = provider->rules()->inputs();
    if (bindings_.on_game_thread()) {
        const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
        UnitCapFrame frame(inputs, skills, facts);
        host_.dispatch(game::UnitCapProvider::point, {}, &frame);
    }
    if (inputs.empty())
        return std::nullopt;
    return reachable(game::UnitCapProvider::caps(inputs));
}

game::UnitCapProvider::Caps EngineServices::reachable(game::UnitCapProvider::Caps caps) {
    constexpr auto& constant = game::UnitCapProvider::big_cap;
    constexpr auto original = static_cast<std::int32_t>(constant.original);
    if (std::max(caps.hp, caps.mp) <= original || big_cap_raised_.load(std::memory_order_acquire))
        return caps;

    if (!big_cap_failed_ && bindings_.on_game_thread()) {
        const auto result = big_cap_sites_.empty()
                                ? game::code_sites::Change{false, false, "its code does not match this build"}
                                : game::code_sites::change(constant, big_cap_sites_, constant.original,
                                                           constant.maximum, big_cap_replace_);
        if (result.changed) {
            big_cap_raised_.store(true, std::memory_order_release);
            publication_.log("INFO", std::string(constant.name) + " 9999 -> " + std::to_string(constant.maximum) +
                                         " (a party cap needs it; enemies keep 9999)");
            return caps;
        }
        big_cap_failed_ = true;
        publication_.log("ERROR", std::string(constant.name) + " stays 9999: " + result.message +
                                      "; party caps stop there");
    }
    return {std::min(caps.hp, original), std::min(caps.mp, original)};
}
namespace {

class StatItemFrame final : public host::CallbackFrame {
public:
    StatItemFrame(game::StatItemLimit::Unit unit, std::int32_t demon, game::StatItemLimit::Limits& limits)
        : unit_(unit), demon_(demon), limits_(limits) {}
    core::Result<core::Value> get(std::string_view name) const override {
        if (name == "unit")
            return unit_ == game::StatItemLimit::Unit::Nahobino ? core::Value::string("E_PLAYER_NAHOBINO")
                                                                : core::Value::signed_integer(demon_);
        if (const auto* limit = field(name))
            return core::Value::signed_integer(*limit);
        return core::make_error(core::ErrorCode::NotFound, unknown(name));
    }
    core::Result<core::Value> check(std::string_view name, const core::Value& value,
                                    const core::Value* = nullptr) const override {
        if (!field(name))
            return core::make_error(core::ErrorCode::NotFound, unknown(name));
        const auto& constant = name == "hp_limit" ? game::StatItemLimit::hp : game::StatItemLimit::mp;
        const auto kind = value.kind();
        if (kind != core::ValueKind::SignedInteger && kind != core::ValueKind::UnsignedInteger)
            return core::make_error(core::ErrorCode::TypeMismatch, std::string(name) + " takes a whole number");
        const bool in_range = kind == core::ValueKind::SignedInteger
                                  ? value.as_signed() >= constant.minimum && value.as_signed() <= constant.maximum
                                  : value.as_unsigned() <= constant.maximum;
        if (!in_range)
            return core::make_error(core::ErrorCode::OutOfRange,
                                    std::string(name) + " is " + std::to_string(constant.minimum) + " to " +
                                        std::to_string(constant.maximum) +
                                        " (the game's signed 32-bit compare)");
        return value;
    }
    core::Error set(std::string_view name, const core::Value& value) override {
        if (const auto checked = check(name, value); !checked)
            return checked.error();
        *field(name) = static_cast<std::uint32_t>(
            value.kind() == core::ValueKind::SignedInteger ? value.as_signed() : value.as_unsigned());
        return {};
    }

private:
    game::StatItemLimit::Unit unit_;
    std::int32_t demon_;
    game::StatItemLimit::Limits& limits_;
    std::uint32_t* field(std::string_view name) const {
        return name == "hp_limit" ? &limits_.hp : name == "mp_limit" ? &limits_.mp : nullptr;
    }
    static std::string unknown(std::string_view name) {
        return "smtvv.stat_item_limit has no " + std::string(name) + " (unit, hp_limit, mp_limit)";
    }
};
}

void EngineServices::enable_stat_item_limits() {
    host_.add_callback_point(std::string(game::StatItemLimit::point), false);
    host_.set_service(std::string(game::StatItemLimit::point), true);
    publication_.log("INFO", "Stat item limit callbacks available (smtvv.stat_item_limit)");
}
game::StatItemLimit::Limits EngineServices::stat_item_limits(game::StatItemLimit::Unit unit, std::int32_t demon) {
    game::StatItemLimit::Limits limits;
    if (bindings_.on_game_thread()) {
        const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
        StatItemFrame frame(unit, demon, limits);
        host_.dispatch(game::StatItemLimit::point, {}, &frame);
    }
    return limits;
}
void EngineServices::enable_hits() {
    for (const auto point : game::Battle::hit_points)
        host_.add_callback_point(std::string(point), false);
    host_.set_service(std::string(game::Battle::hit_service), true);
    publication_.log("INFO", "Hit callbacks available (smtvv.battle.hit)");
}
std::uint8_t EngineServices::hit_check(void* hit, bool forecast, game::Battle::HitCheck original) {
    if (!bindings_.on_game_thread())
        return original(hit, forecast);
    const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
    return battle_->hit_check(hit, forecast, original);
}
std::int32_t EngineServices::hit_hp(void* hit, bool damage, float critical, float scale, std::uint8_t kind,
                                    bool reflected, game::Battle::HitHp hp, game::Battle::HitMp mp) {
    if (!bindings_.on_game_thread())
        return hp(hit, damage, critical, scale, kind, reflected);
    const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
    return battle_->hit_hp(hit, damage, critical, scale, kind, reflected, hp, mp);
}
std::int32_t EngineServices::hit_mp(void* hit, bool damage, float critical, float scale, std::uint8_t kind,
                                    game::Battle::HitMp original) {
    return bindings_.on_game_thread() ? battle_->hit_mp(hit, damage, critical, scale, kind, original)
                                      : original(hit, damage, critical, scale, kind);
}
void EngineServices::enable_saves(const game::SaveLayout& layout) {
    save_part_ = std::make_unique<game::SavePart>(
        layout, game::SavePart::Uses{[this] { return host_.save_text(); },
                                     [this](const std::optional<std::string>& text) {
                                         host_.game_began(text ? "load" : "new",
                                                          text ? *text : std::string{});
                                     },
                                     [this](const std::string& message) {
                                         host_.log("save", 2, message);
                                     }});
    host_.add_saves(game::SavePart::text_room(layout.room));

    for (const auto& [function, start] :
         {std::pair{"InitReincarnationNewGame", "reborn"}, std::pair{"InitRenewalNewGame", "newborn"},
          std::pair{"InitCreationNewGame", "godborn"}})
        hooks_.watch({std::string("/Script/Project.BPL_GameData:") + function, [] { return true; }, nullptr,
                      [this, start](void*) {
                          host_.game_began(start, std::nullopt);
                      }});
    save_part_ptr_.store(save_part_.get(), std::memory_order_release);
    publication_.log("INFO", "What mods keep goes into the game's saves (infinifusion.save)");
}
void EngineServices::save_file(const void* body, void* archive) {
    if (auto* part = save_part_ptr_.load(std::memory_order_acquire))
        part->file(body, archive);
}
void EngineServices::save_state(const void* body, bool saving) {
    if (auto* part = save_part_ptr_.load(std::memory_order_acquire))
        part->state(body, saving);
}
void EngineServices::report_unit_caps() {
    if (!unit_caps_ || unit_caps_->generation() == unit_cap_generation_)
        return;
    unit_cap_generation_ = unit_caps_->generation();
    const auto rules = unit_caps_->rules();
    std::int64_t most[2]{}, percent[2]{};
    std::size_t count[2]{};
    for (const auto& contribution : rules->contributions()) {
        const auto i = contribution.stat == "hp" ? 0 : 1;
        ++count[i];
        most[i] += std::max<std::int64_t>(contribution.amount, 0);
        percent[i] += std::max<std::int64_t>(contribution.percent, 0);
    }
    std::string line = "Unit cap rules:";
    bool beyond{};
    for (int i = 0; i < 2; ++i) {
        const auto highest = (game::UnitCapProvider::party_cap + most[i]) * (100 + percent[i]) / 100;
        line += std::string(i ? "; mp " : " hp ") + std::to_string(count[i]) + " contributions, cap " +
                std::to_string(game::UnitCapProvider::party_cap) + " up to " +
                std::to_string(std::min<std::int64_t>(highest, game::UnitCapProvider::maximum));
        beyond = beyond || highest > game::UnitCapProvider::maximum;
        if (highest > game::UnitCapProvider::maximum)
            line += " (all together would reach " + std::to_string(highest) + "; a save holds at most " +
                    std::to_string(game::UnitCapProvider::maximum) + ")";
    }
    publication_.log(beyond ? "WARN" : "INFO", line);
}
bool EngineServices::clients_admitted() const noexcept {
    return publication_.ready();
}
void EngineServices::mark_ready() {
    if (!bindings_.on_game_thread())
        throw std::runtime_error("engine executor is not on the certified game thread");
    const auto now = std::chrono::steady_clock::now();
    if (!ready_ || now >= next_certification_) {
        next_certification_ = now + std::chrono::seconds(1);
        unreal::EngineAllocator::Certificate allocator;
        const bool allocation = allocator_.certify(allocator);
        const auto values = values_.publication_operations();
        const host::PublicationSupport support{allocation, allocation, allocation && values.table,
                                               allocation && values.message};
        const bool changed = support.tbcr_update != publication_support_.tbcr_update ||
                             support.tbcr_append != publication_support_.tbcr_append ||
                             support.table != publication_support_.table ||
                             support.message != publication_support_.message;
        host_.set_publication_support(support);
        if (!ready_ || changed)
            publication_.log(
                allocation && values.table && values.message ? "INFO" : "ERROR",
                allocation && values.table && values.message
                    ? "Backend publication operations certified"
                    : "Backend publication certification incomplete; affected operations unavailable");
        publication_support_ = support;
        if (!ready_)
            host_.set_service(std::string(game::Battle::service), hooks_.enable());
        host_.set_runtime_ready(true);
        ready_ = true;
    }
}
void EngineServices::drain_loaded_objects() {

    if (host_.executor_applying())
        return;
    std::set<std::string> attempted;
    while (clients_admitted()) {
        const auto found = std::find_if(loaded_targets_.begin(), loaded_targets_.end(),
                                        [&](const auto& event) { return !attempted.contains(event.first); });
        if (found == loaded_targets_.end())
            break;
        const auto path = found->first;
        const bool refresh = found->second;
        loaded_targets_.erase(found);
        attempted.insert(path);
        const auto ready = discovery_.resolve({"unreal.object", path, {}, {}});
#ifdef INFINIFUSION_DEVELOPMENT
        const ObjectPassTiming timing(*this, "drain " + path);
#endif
        const bool completed = ready && host_.executor_object_definitions(path, refresh);

        if (std::exchange(reference_waits_, false) ||
            (!completed && !(refresh && host_.notify_target("unreal.object", path))))
            loaded_targets_[path] |= refresh;
    }
    objects_->pass_on();
}

void EngineServices::arrive(void* object, const unreal::ObjectRecord& record) {
    using namespace unreal;
    if (!arrived_.insert(object).second)
        return;

    const auto& layout = bindings_.reflection_layout();
    const auto defaults_of = [&](void* klass) {
        return klass ? bindings_.read<void*>(klass, layout.class_default_object).value_or(nullptr) : nullptr;
    };
    const bool defaults = record.flags & object_flag::class_default;
    void* outer = record.outer;
    void* owner{};
    if (defaults)
        owner = record.klass;
    else if (const auto around = outer ? bindings_.object(outer) : std::nullopt;
             around && record.flags & object_flag::archetype && !(around->flags & object_flag::made_from)) {
        const auto of_class = bindings_.object(defaults_of(outer));
        if (of_class && of_class->klass == outer && of_class->flags & object_flag::class_default) {
            owner = outer;
            outer = defaults_of(outer);
        }
    }
    auto* const klass =
        defaults ? bindings_.read<void*>(record.klass, static_cast<std::ptrdiff_t>(layout.fields.super))
                       .value_or(nullptr)
                 : record.klass;
    for (auto* const before : {defaults_of(klass), outer})
        if (const auto found = before ? bindings_.object(before) : std::nullopt;
            found && found->flags & object_flag::need_postload &&
            !(found->flags & (object_flag::need_load | object_flag::need_initialization)))
            arrive(before, *found);
    objects_->arrive(object, record);
    bool defined{};
    for (auto* const target : {object, owner}) {
        const auto path = target ? discovery_.requested_path(target) : std::string{};
        if (path.empty() || !arrived_targets_.insert(path).second)
            continue;
        mark_ready();
        discovery_.loaded(target);
        loaded_targets_[path] = true;
        defined = true;
    }
    if (defined)
        drain_loaded_objects();
}

void EngineServices::check_reference(void* property, std::string_view reference) {
    const auto start = reference.find('/');
    if (postloading_.empty() || start == std::string_view::npos)
        return;
    const std::string path(reference.substr(start, reference.find_first_of("'\"", start) - start));
    const auto& layout = bindings_.reflection_layout();
    const auto of_class = bindings_.property(property).type == "ClassProperty";
    auto* const wanted =
        bindings_.read<void*>(property, of_class ? layout.property_second : layout.property_inner)
            .value_or(nullptr);
    const auto found = libraries_.find(path);
    const auto record = found && found.value() ? bindings_.object(found.value()) : std::nullopt;

    for (auto* klass = !record    ? nullptr
                       : of_class ? found.value()
                                  : record->klass;
         klass;
         klass =
             bindings_.read<void*>(klass, static_cast<std::ptrdiff_t>(layout.fields.super)).value_or(nullptr))
        if (klass == wanted)
            return;
    reference_waits_ = true;
    throw unreal::NotLoaded(path +
                            " is not loaded, and the engine cannot load it while it finishes another asset");
}
void EngineServices::tick(std::chrono::steady_clock::time_point deadline,
                          std::chrono::steady_clock::time_point started, float seconds) {
    const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
    std::array<std::uint64_t, PhaseCount> phase_us{};
    auto mark = started;
    const auto phase = [&](Phase which) {
        const auto now = std::chrono::steady_clock::now();
        phase_us[which] = static_cast<std::uint64_t>(
            std::max<std::int64_t>(0, std::chrono::duration_cast<std::chrono::microseconds>(now - mark).count()));
        mark = now;
    };
    phase(Platform);

    if (!ready_)
        mark_ready();
    else if (!bindings_.on_game_thread())
        throw std::runtime_error("engine executor is not on the certified game thread");
    phase(Certify);
    ++frame_;
    arrived_.clear();
    arrived_targets_.clear();
    postloading_.clear();
    objects_->frame();
    inspection_->frame(frame_);
    phase(Frame);

    if (const auto targets = host_.changed_targets("unreal.object", targets_generation_))
        for (const auto& path : *targets)
            discovery_.watch_target(path);
    refresh_package_folders();
    register_localized_packages();

    if (const auto units = host_.changed_targets("smtvv.unit", units_generation_);
        units && units->empty() == units_changed_) {
        units_changed_ = !units->empty();
        hooks_.refresh();
    }

    if (const auto parents = host_.changed_targets("unreal.widget", widgets_generation_);
        parents && parents->empty() == widgets_defined_) {
        widgets_defined_ = !parents->empty();
        hooks_.refresh();
    }
    hooks_.tick(std::chrono::steady_clock::now());
    if (frame_ % 1024 == 0)
        objects_->forget_gone();
    if (save_part_ && frame_ % 1024 == 0)
        save_part_->forget([this](const void* object, std::int32_t index) {
            const auto registry = bindings_.registry();
            if (!registry || index < 0 || index >= registry->header.num_elements)
                return !registry;
            const auto slot = bindings_.slot(*registry, index);
            return !slot || slot->object == object;
        });
    phase(Targets);
    {
        const auto budget = deadline > started ? deadline - started : std::chrono::steady_clock::duration{};
        discovery_.discover(started + budget / 4);
        for (auto& path : discovery_.take_found())
            loaded_targets_[std::move(path)] = true;
        phase(Discover);
        for (auto it = loaded_targets_.begin(); it != loaded_targets_.end();) {
            if (it->second && !host_.notify_target("unreal.object", it->first))
                break;
            it = loaded_targets_.erase(it);
        }
        {
#ifdef INFINIFUSION_DEVELOPMENT
            const ObjectPassTiming timing(*this, "tick");
#endif
            if (widgets_->frame())
                host_.executor_settle("unreal.widget", false);
            host_.executor_tick(deadline, started, seconds);
        }
        phase(Executor);
    }
    tables_.observe_waiting();
    drain_loaded_objects();
    report_unit_caps();
    phase(Drain);
    phase_us[Total] = static_cast<std::uint64_t>(std::max<std::int64_t>(
        0, std::chrono::duration_cast<std::chrono::microseconds>(mark - started).count()));
#ifdef INFINIFUSION_DEVELOPMENT

    for (std::size_t i = 0; i < PhaseCount; ++i)
        if (phase_us[i] > phase_max_us_[i].load(std::memory_order_relaxed))
            phase_max_us_[i].store(phase_us[i], std::memory_order_relaxed);
#endif

    if (phase_us[Total] > 8000) {
        std::string line = "PERF-WARN tick_us=" + std::to_string(phase_us[Total]);
        static constexpr std::array<const char*, PhaseCount - 1> names{
            "platform", "certify", "frame", "targets", "discover", "executor", "drain"};
        for (std::size_t i = 0; i < names.size(); ++i)
            line += std::string(" ") + names[i] + "_us=" + std::to_string(phase_us[i]);
        publication_.log("WARN", line);
    }
}
std::string EngineServices::take_tick_phases() {
#ifdef INFINIFUSION_DEVELOPMENT
    static constexpr std::array<const char*, PhaseCount> names{"platform", "certify", "frame", "targets",
                                                               "discover", "executor", "drain", "tick"};
    std::string text;
    for (std::size_t i = 0; i < PhaseCount; ++i)
        text += std::string(" ") + names[i] + "_max_us=" +
                std::to_string(phase_max_us_[i].exchange(0, std::memory_order_relaxed));
    return text;
#else
    return {};
#endif
}
void EngineServices::object_loaded(void* object) {
    if (!clients_admitted() || !bindings_.on_game_thread())
        return;

    struct Finished {
        std::vector<void*>& postloading;
        void* object;
        ~Finished() { postloading.erase(std::ranges::find(postloading, object), postloading.end()); }
    } finished{postloading_, object};
    const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
    objects_->begin_pass();
    const auto record = bindings_.object(object);
    if (!record)
        return;

    const bool defaults = record->flags & unreal::object_flag::class_default;
    auto* const target = defaults ? record->klass : object;
    const auto path = discovery_.requested_path(target);
    if (path.empty())
        return;
    const unreal::ObjectDiscovery::Arriving arriving(discovery_);
    loaded_targets_[path] = true;
    discovery_.loaded(target);
    if (!defaults)
        hooks_.object_loaded(object, path);
    drain_loaded_objects();
}
void EngineServices::before_component_copy(void* actor, void* source) {
    if (!actor || !source || !clients_admitted() || !bindings_.on_game_thread())
        return;
    const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
    objects_->begin_pass();
    const auto owner = discovery_.certify(actor), actual_source = discovery_.certify(source);
    if (!owner || !actual_source)
        return;
    const auto outer = discovery_.certify(actual_source->outer);
    const std::array<void*, 4> candidates{owner->klass, source, actual_source->outer,
                                          outer ? outer->klass : nullptr};
    for (auto* candidate : candidates)
        if (candidate) {
            const auto path = discovery_.requested_path(candidate);
            if (path.empty())
                continue;
            bool changed{};
            discovery_.loaded(candidate, &changed);
            loaded_targets_[path] |= changed;
        }
    drain_loaded_objects();
}
unreal::TbcrPublication EngineServices::before_postload(void* object) {
    if (!clients_admitted() || !bindings_.on_game_thread())
        return unreal::TbcrPublication::Unchanged;
    const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
    objects_->begin_pass();
    const auto record = bindings_.object(object);
    if (!record || !(record->flags & unreal::object_flag::need_postload))
        return unreal::TbcrPublication::Unchanged;
    postloading_.push_back(object);
    if (discovery_.watches()) {
        const unreal::ObjectDiscovery::Arriving arriving(discovery_);
        arrive(object, *record);
    }
    if (record->flags & unreal::object_flag::class_default)
        return unreal::TbcrPublication::Unchanged;
    mark_ready();

    if (!frame_) {
        refresh_package_folders();
        register_localized_packages();
    }
    tables_.observe(object);
    messages_.observe(object);
    return mmi_->observe(object, true);
}
unreal::TbcrPublication EngineServices::before_tbcr_parser(void* object) {
    if (!clients_admitted() || !bindings_.on_game_thread())
        return unreal::TbcrPublication::Unchanged;
    const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
    objects_->begin_pass();
    mark_ready();
    return mmi_->observe(object, false);
}

}
