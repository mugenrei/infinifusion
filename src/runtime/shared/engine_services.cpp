#include "runtime/shared/engine_services.hpp"
#include "unreal/mmi_source_publisher.hpp"
#include "formats/json.hpp"
#include "platform/services.hpp"
#ifdef INFINIFUSION_DEVELOPMENT
#include "unreal/capture_service.hpp"
#endif
#include <algorithm>
#include <array>
#include <set>
#include <stdexcept>
#include <utility>

namespace infinifusion::runtime {
namespace {
constexpr const char* internationalization = "/Script/Engine.KismetInternationalizationLibrary";

constexpr const char* asset_registry = "/Script/AssetRegistry.AssetRegistryImpl";
constexpr const char* asset_registry_interface = "/Script/AssetRegistry.AssetRegistry";
struct BoundaryScope {
    bool& active;
    bool prior;
    explicit BoundaryScope(bool& value) : active(value), prior(value) { active = true; }
    ~BoundaryScope() { active = prior; }
};
}

EngineServices::EngineServices(host::Host& host, unreal::ReflectionBindings& bindings,
                               unreal::ValueOperations& values, unreal::EngineAllocator& allocator,
                               unreal::ObjectSerialOperation& serial, unreal::FunctionDispatcher& dispatch,
                               unreal::ManagedValueBridge::Log log)
    : host_(host), bindings_(bindings), values_(values), allocator_(allocator), publication_(host, log),
      discovery_(bindings), targets_(bindings, discovery_),
      objects_(std::make_shared<unreal::ObjectPropertyProvider>(bindings, targets_, serial, values, allocator,
                                                                log)),
      inspection_(std::make_shared<unreal::ObjectInspectionProvider>(bindings, discovery_)),
      dispatch_(dispatch, *objects_),
      game_(unreal::make_game_services(bindings, discovery_, targets_, values, allocator, dispatch_, log)),
      tables_(bindings, values, allocator, publication_),
      messages_(bindings, values, allocator, publication_, log),
      mmi_(std::make_unique<unreal::MmiSourcePublisher>(bindings, allocator, serial, publication_)) {
    auto error = host_.add_provider(objects_);
    if (!error.ok())
        throw std::runtime_error(error.message);
    error = host_.add_provider(inspection_);
    if (!error.ok())
        throw std::runtime_error(error.message);
    host_.set_game_services(game_);

    discovery_.watch_target(internationalization);
    publication_.set_language_source([this] { return current_language(); });
#ifdef INFINIFUSION_DEVELOPMENT
    host_.set_capture_service(
        std::make_shared<unreal::CaptureService>(bindings_, discovery_, values_, allocator_));
#endif
}
EngineServices::~EngineServices() = default;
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
                    " select_resolve_us=" + std::to_string(select.resolve_us - select_.resolve_us) +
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

    const auto deadline = now + std::chrono::milliseconds(20);
    discovery_.find_now(asset_registry, deadline);
    discovery_.find_now(asset_registry_interface, deadline);
    std::string paths, list;
    for (const auto& folder : localized_queue_) {
        paths += (paths.empty() ? "(" : ",") + json::quote(folder);
        list += (list.empty() ? "" : ", ") + folder;
    }
    host::FunctionCall call;
    call.target = {"unreal.object", asset_registry, "defaults", {}};
    call.function = std::string(asset_registry_interface) + ".ScanPathsSynchronous";
    call.arguments = "{\"InPaths\":" + json::quote(paths + ")") + ",\"bForceRescan\":\"False\"}";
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

    discovery_.find_now(internationalization, std::chrono::steady_clock::now() + std::chrono::milliseconds(20));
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

    auto text = *value->string();
    if (text.size() >= 2 && text.front() == '"' && text.back() == '"')
        text = text.substr(1, text.size() - 2);
    return text;
}
void EngineServices::admit_clients() {

    const bool frontier =
        host_.executor_definitions(std::chrono::steady_clock::now() + std::chrono::milliseconds(50));

    for (const auto& path : host_.object_targets())
        discovery_.watch_target(path);
    publication_.log(frontier ? "INFO" : "WARN",
                     frontier ? "Initial definition frontier completed before consumers"
                              : "Initial definition frontier pending; source callbacks recheck it");
    publication_.admit();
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
        host_.set_runtime_ready(true);
        ready_ = true;
    }
}
void EngineServices::drain_loaded_objects(std::chrono::steady_clock::time_point deadline) {
    if (boundary_active_ || loaded_targets_.empty() || !clients_admitted())
        return;
    BoundaryScope scope(boundary_active_);
    std::set<std::string> attempted;
    while (attempted.size() < 16 && std::chrono::steady_clock::now() < deadline) {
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
        const bool completed = ready && host_.executor_object_definitions(path, deadline, refresh);
        if (!completed && !(refresh && host_.notify_target("unreal.object", path)))
            loaded_targets_[path] |= refresh;
    }
}
void EngineServices::tick(std::chrono::steady_clock::time_point deadline,
                          std::chrono::steady_clock::time_point started) {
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
    objects_->frame(frame_);
    inspection_->frame(frame_);
    phase(Frame);

    if (const auto targets = host_.changed_object_targets(targets_generation_))
        for (const auto& path : *targets)
            discovery_.watch_target(path);
    refresh_package_folders();
    register_localized_packages();
    phase(Targets);
    {
        BoundaryScope scope(boundary_active_);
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
            host_.executor_tick(deadline, started);
        }
        phase(Executor);
    }
    drain_loaded_objects(std::chrono::steady_clock::now() + std::chrono::milliseconds(50));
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
    const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
    objects_->begin_pass();
    const auto path = discovery_.requested_path(object);
    if (path.empty())
        return;
    loaded_targets_[path] = true;
    discovery_.loaded(object);
    drain_loaded_objects(std::chrono::steady_clock::now() + std::chrono::milliseconds(50));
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
    drain_loaded_objects(std::chrono::steady_clock::now() + std::chrono::milliseconds(50));
}
unreal::TbcrPublication EngineServices::before_postload(void* object) {
    if (!clients_admitted() || !bindings_.on_game_thread())
        return unreal::TbcrPublication::Unchanged;
    const platform::ReadScope pass(platform::ReadScope::Kind::Pass);
    objects_->begin_pass();
    const auto record = bindings_.object(object);
    if (!record || !(record->flags & 0x1000u) || (record->flags & 0x10u))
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
