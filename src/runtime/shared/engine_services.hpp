#pragma once
#include "game/battle.hpp"
#include "game/constants.hpp"
#include "game/facts.hpp"
#include "game/libraries.hpp"
#include "game/save_part.hpp"
#include "game/stat_items.hpp"
#include "game/unit.hpp"
#include "game/demon_pairs.hpp"
#include "game/unit_cap.hpp"
#include "host/api_host.hpp"
#include "unreal/function_dispatch.hpp"
#include "unreal/console_variables.hpp"
#include "unreal/engine_libraries.hpp"
#include "unreal/function_hooks.hpp"
#include "unreal/game_services.hpp"
#include "unreal/library_names.hpp"
#include "unreal/materials.hpp"
#include "unreal/widgets.hpp"
#include "unreal/message_definition_provider.hpp"
#include "unreal/object_inspection.hpp"
#include "unreal/object_property_provider.hpp"
#include "unreal/publication_context.hpp"
#include "unreal/table_definition_provider.hpp"
#include "unreal/tbcr_publication.hpp"
#include <array>
#include <atomic>
#include <map>
#include <optional>
#include <span>
#include <set>
#include <string>
#include <vector>

namespace infinifusion::unreal {
class MmiSourcePublisher;
}

namespace infinifusion::runtime {

class EngineServices {
public:
    EngineServices(host::Host&, unreal::ReflectionBindings&, unreal::ValueOperations&,
                   unreal::EngineAllocator&, unreal::ObjectOperations&, unreal::FunctionDispatcher&,
                   unreal::ManagedValueBridge::Log log = {});
    ~EngineServices();
    EngineServices(const EngineServices&) = delete;
    EngineServices& operator=(const EngineServices&) = delete;

    void admit_clients();
    bool clients_admitted() const noexcept;

    void tick(std::chrono::steady_clock::time_point deadline, std::chrono::steady_clock::time_point started,
              float seconds);
    void object_loaded(void*);
    void before_component_copy(void* actor, void* source);
    unreal::TbcrPublication before_postload(void*);
    unreal::TbcrPublication before_tbcr_parser(void*);
    unreal::ObjectDiscovery& discovery() noexcept { return discovery_; }
    unreal::ObjectTargets& targets() noexcept { return targets_; }
    unreal::ObjectPropertyProvider& objects() noexcept { return *objects_; }
    unreal::ObjectInspectionProvider& inspection() noexcept { return *inspection_; }

    void enable_unit_caps(std::span<const game::CodeSite> big_cap, game::code_sites::Replace replace);

    std::optional<game::UnitCapProvider::Caps> party_caps(bool game_big_cap, std::span<const std::int32_t> skills,
                                                          game::Facts&);

    void enable_stat_item_limits();

    game::StatItemLimit::Limits stat_item_limits(game::StatItemLimit::Unit, std::int32_t demon);

    void enable_hits();

    std::uint8_t hit_check(void* hit, bool forecast, game::Battle::HitCheck);
    std::int32_t hit_hp(void* hit, bool damage, float critical, float scale, std::uint8_t kind,
                        bool reflected, game::Battle::HitHp, game::Battle::HitMp);
    std::int32_t hit_mp(void* hit, bool damage, float critical, float scale, std::uint8_t kind,
                        game::Battle::HitMp);

    std::int32_t unite(std::int32_t demon, std::int32_t other, game::DemonPairs::Unite);

    void enable_saves(const game::SaveLayout&);

    void save_file(const void* body, void* archive);
    void save_state(const void* body, bool saving);

    void enable_capacities(std::uintptr_t image, std::span<const game::CapacitySites>,
                           game::code_sites::Replace replace);

    void enable_passive_numbers();

    void published_records(std::string_view asset, std::span<const std::uint32_t> table_records) noexcept;

    std::string take_tick_phases();

private:

    enum Phase : std::size_t { Platform, Certify, Frame, Targets, Discover, Executor, Drain, Total, PhaseCount };
#ifdef INFINIFUSION_DEVELOPMENT
    class ObjectPassTiming {
    public:
        ObjectPassTiming(EngineServices&, std::string where);
        ~ObjectPassTiming();

    private:
        EngineServices& owner_;
        std::string where_;
        unreal::ObjectPropertyProvider::Timings before_;
        unreal::ObjectTargets::SelectTimings select_;
        std::uint64_t queries_, query_ns_, export_us_, import_us_, names_, names_us_;
        std::chrono::steady_clock::time_point started_;
    };
#endif
    void mark_ready();
    void add_battle(game::Engine);
    std::string current_language();
    core::Result<void*> find_object(const std::string& path);
    core::Result<core::TargetIdentity> identity(void* object);
    void refresh_package_folders();
    void register_localized_packages();
    void drain_loaded_objects();
    void arrive(void* object, const unreal::ObjectRecord&);
    void check_reference(void* property, std::string_view reference);
    void report_unit_caps();
    host::Host& host_;
    unreal::ReflectionBindings& bindings_;
    unreal::ValueOperations& values_;
    unreal::EngineAllocator& allocator_;
    unreal::ObjectOperations& serial_;
    std::set<void*> serial_faulted_;
    unreal::PublicationContext publication_;
    unreal::ObjectDiscovery discovery_;
    unreal::ObjectTargets targets_;
    unreal::EngineLibraries libraries_;
    std::shared_ptr<unreal::ObjectPropertyProvider> objects_;
    std::shared_ptr<unreal::ObjectInspectionProvider> inspection_;

    class PassDispatcher final : public unreal::FunctionDispatcher {
    public:
        PassDispatcher(unreal::FunctionDispatcher& inner, unreal::ObjectPropertyProvider& objects)
            : inner_(inner), objects_(objects) {}
        core::Result<unreal::DispatchEntry> certify(void* receiver, bool actor) const override {
            return inner_.certify(receiver, actor);
        }
        unreal::DispatchOutcome invoke(unreal::DispatchEntry entry, void* receiver, void* function,
                                       void* parameters) const noexcept override {
            const auto outcome = inner_.invoke(entry, receiver, function, parameters);
            objects_.begin_pass();
            return outcome;
        }

    private:
        unreal::FunctionDispatcher& inner_;
        unreal::ObjectPropertyProvider& objects_;
    } dispatch_;
    std::shared_ptr<host::GameServices> game_;
    unreal::TableDefinitions tables_;
    unreal::MessageDefinitions messages_;
    std::unique_ptr<unreal::MmiSourcePublisher> mmi_;
    unreal::FunctionHooks hooks_;
    std::unique_ptr<game::Battle> battle_;
    std::shared_ptr<unreal::WidgetProvider> widgets_;
    std::unique_ptr<game::SavePart> save_part_;
    std::atomic<game::SavePart*> save_part_ptr_{};
    std::uint64_t frame_{};
    bool ready_{};
    std::chrono::steady_clock::time_point next_certification_{};
    host::PublicationSupport publication_support_{};
    std::map<std::string, bool> loaded_targets_;

    std::set<void*> arrived_;
    std::set<std::string> arrived_targets_;
    std::vector<void*> postloading_;
    bool reference_waits_{};
    std::uint64_t targets_generation_{}, packages_generation_{}, units_generation_{}, widgets_generation_{};
    bool units_changed_{}, widgets_defined_{};
    std::set<std::string> package_folders_, scanned_folders_;
    bool localized_pending_{};
    std::vector<std::string> localized_queue_;
    std::string localized_language_;
    std::uint64_t localized_waits_{};
    std::chrono::steady_clock::time_point next_localized_attempt_{};
    std::array<std::atomic<std::uint64_t>, PhaseCount> phase_max_us_{};
    std::shared_ptr<game::UnitCapProvider> unit_caps_;
    std::atomic<const game::UnitCapProvider*> unit_caps_ptr_{};
    std::uint64_t unit_cap_generation_{};
    std::span<const game::CodeSite> big_cap_sites_;
    game::code_sites::Replace big_cap_replace_;
    std::atomic<bool> big_cap_raised_{};
    bool big_cap_failed_{};
    game::UnitCapProvider::Caps reachable(game::UnitCapProvider::Caps);
    struct Capacities {
        struct Bound {
            game::CapacitySites binding;
            std::uint32_t value;
            bool uncertain{};
        };
        std::vector<Bound> bound;
        game::code_sites::Replace replace;
    };
    std::unique_ptr<Capacities> capacities_;
    std::atomic<Capacities*> capacities_ptr_{};
    std::atomic<bool> passive_numbers_{};
    game::DemonPairs demon_pairs_;
    std::set<const game::Capacity*> capacity_missing_logged_;
};

}
