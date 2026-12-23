#include "unreal/table_definition_provider.hpp"

#include "platform/services.hpp"
#include "unreal/asset_publication.hpp"
#include "unreal/managed_value_bridge.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/property_path.hpp"
#include "unreal/publication_context.hpp"
#include "unreal/sparse_containers.hpp"

#include <algorithm>
#include <chrono>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace infinifusion::unreal {
namespace {
constexpr std::string_view service = "unreal.data_table";
using Scratch = ManagedValueBridge::Scratch;
}

struct TableDefinitions::Impl {
    ReflectionBindings& bindings;
    PublicationContext& publication;
    ManagedValueBridge values;
    std::set<void*> active;
    Quarantine quarantine;
    std::uint64_t applications{};

    Impl(ReflectionBindings& reflection, ValueOperations& operations, EngineAllocator& allocator,
         PublicationContext& context)
        : bindings(reflection), publication(context),
          values(reflection, operations, allocator,
                 [&context](std::string_view level, std::string_view message) {
                     context.log(level, message);
                 }) {}

    struct Source {
        ObjectIdentity table, structure;
        std::int32_t row_size{};
        bool operator==(const Source&) const = default;
    };
    Source read_source(void* table) {
        const auto& layout = bindings.reflection_layout();
        const auto identity = identify(bindings, table, AssetState::Loading);
        if (!identity)
            throw std::runtime_error("the table cannot be changed: " + identity.error().message);
        const auto structure =
            platform::safe_read_at<void*>(table, layout.table_row_struct).value_or(nullptr);
        const auto used = identify(bindings, structure, AssetState::Used);
        if (!used)
            throw std::runtime_error("the table's row struct cannot be used: " + used.error().message);
        const auto size = platform::safe_read_at<std::int32_t>(structure, layout.structure_size).value_or(0);
        if (size <= 0)
            throw std::runtime_error("the table's row struct has no size");
        values.validate_table(table);
        return {identity.value(), used.value(), size};
    }
    TableRows read_rows(void* table) {
        auto rows = table_rows(bindings, table);
        if (!rows)
            throw std::runtime_error("the table's rows cannot be read");
        return std::move(*rows);
    }

    void apply(void* object) {
        if (!publication.ready() || !is_asset_class(bindings, object, "/Script/Engine.DataTable"))
            return;
        const auto asset = object_path(bindings, object);
        if (asset.empty())
            return;
        const auto definitions = publication.table_definitions(asset);
        if (definitions.empty())
            return;

        const auto started = std::chrono::steady_clock::now();
        IF_TableState outcome{};
        outcome.application = ++applications;
        bool changed{};
        std::optional<ObjectIdentity> identity;
        const auto unknown_before = values.unknown_events();
        try {
            const auto source = read_source(object);
            identity = source.table;
            if (quarantine.holds(source.table)) {
                outcome.state = IF_TABLE_OUTCOME_UNKNOWN;
                outcome.error = IF_WRITE_FAILED;
                publication.table_observed(service, asset, outcome,
                                           "an earlier change of it failed halfway; it is not touched again");
                return;
            }
            auto* const structure = source.structure.object;
            const auto row_path = object_path(bindings, structure);
            const auto rows = read_rows(object);
            const auto live = [](const TableRows& from, Name key) {
                const auto found = from.find(key);
                return found == from.end() ? nullptr : found->second;
            };

            struct Original {
                void* row{};
                Scratch copy;
            };
            std::unordered_map<Name, Original, NameHash> originals;
            const auto remember = [&](Name key) {
                const auto [found, added] = originals.try_emplace(key);
                if (added && (found->second.row = live(rows, key)))
                    found->second.copy = values.scratch(structure, found->second.row);
                return found->second.row;
            };
            struct Prepared {
                std::string row;
                Name key{};
                bool existed{};
                Scratch value;
            };
            std::vector<Prepared> prepared;
            std::unordered_set<Name, NameHash> taken;

            std::vector<core::Refusal> refused;
            std::string added;

            for (const auto& definition : definitions) {
                const auto refuse_row = [&](const std::string& reason) {
                    refused.push_back({definition.row, {}, "row " + definition.row + " refused: " + reason});
                };
                if (const auto guard =
                        std::find_if(definition.guards.begin(), definition.guards.end(),
                                     [&](const auto& given) { return !PathEqual{}(given, row_path); });
                    guard != definition.guards.end()) {
                    refuse_row("row_struct is " + *guard + ", but the table's is " + row_path);
                    continue;
                }
                const auto key = values.make_name(definition.row);
                if (!taken.insert(key).second) {
                    refuse_row("another definition names the same row, spelled differently");
                    continue;
                }
                auto* const existing = remember(key);
                const void* from = existing;
                const bool remove = definition.operation == "remove";
                if (definition.operation.starts_with("clone:")) {
                    const auto name = definition.operation.substr(6);
                    from = remember(values.make_name(name));
                    if (!from) {
                        refuse_row("from names " + name + ", which the table does not have");
                        continue;
                    }
                }

                const auto unknown_before_row = values.unknown_events();
                try {
                    if (!definition.expected_fields.empty() &&
                        (!existing ||
                         !values.matches_expected(structure, existing, definition.expected_fields, object))) {
                        refuse_row(existing ? "the loaded row does not hold the expected values"
                                            : "the row is missing, so its expected values fail");
                        continue;
                    }
                    Prepared row{definition.row, key, existing != nullptr, {}};
                    if (!remove) {
                        row.value = values.scratch(structure, from);
                        outcome.imported_fields +=
                            import_fields(bindings, values, publication, definition, structure,
                                          source.row_size, row.value.data(), object);
                    }
                    prepared.push_back(std::move(row));
                } catch (const std::exception& error) {
                    if (values.unknown_events() != unknown_before_row)
                        throw;
                    refuse_row(error.what());
                }
            }

            if (read_source(object) != source)
                throw std::runtime_error("the table changed while its rows were made");
            const auto now = read_rows(object);
            for (const auto& [key, original] : originals)
                if (live(now, key) != original.row ||
                    (original.row && !values.identical(structure, original.row, original.copy.data())))
                    throw std::runtime_error("a row of the table changed while the others were made: " +
                                             bindings.name(key));

            for (const auto& row : prepared) {
                if (!row.value.data() && !row.existed)
                    continue;
                changed = true;
                if (row.value.data())
                    values.add_row(object, row.key, row.value);
                else
                    values.remove_row(object, row.key);
            }
            const auto published = read_rows(object);
            for (const auto& row : prepared) {
                const auto* found = live(published, row.key);
                if (row.value.data() ? !found || !values.identical(structure, found, row.value.data())
                                     : found != nullptr)
                    throw std::runtime_error("the table does not hold what was written: row " + row.row);
                if (!row.value.data())
                    outcome.removed_rows += row.existed;
                else if (row.existed)
                    ++outcome.updated_rows;
                else {
                    ++outcome.added_rows;
                    added += (added.empty() ? "" : ", ") + row.row;
                }
            }
            for (auto& row : prepared)
                row.value.cleanup();
            for (auto& [key, original] : originals)
                original.copy.cleanup();
            outcome.state = IF_TABLE_APPLIED;
            const auto took = std::chrono::duration_cast<std::chrono::microseconds>(
                std::chrono::steady_clock::now() - started);
            publication.table_observed(service, asset, outcome,
                                       (added.empty() ? std::string{} : "added rows: " + added + "; ") +
                                           std::to_string(refused.size()) +
                                           (refused.size() == 1 ? " row" : " rows") +
                                           " refused; elapsed_us=" + std::to_string(took.count()),
                                       refused);
        } catch (const std::exception& error) {
            const bool unknown = changed || values.unknown_events() != unknown_before;
            if (unknown && identity)
                quarantine.add(*identity);
            outcome.state = unknown ? IF_TABLE_OUTCOME_UNKNOWN : IF_TABLE_REJECTED;
            outcome.error = unknown ? IF_WRITE_FAILED : IF_INVALID_ARGUMENT;
            publication.table_observed(service, asset, outcome, error.what());
        }
    }
};

TableDefinitions::TableDefinitions(ReflectionBindings& bindings, ValueOperations& operations,
                                   EngineAllocator& allocator, PublicationContext& publication)
    : impl_(std::make_unique<Impl>(bindings, operations, allocator, publication)) {}

TableDefinitions::~TableDefinitions() = default;

void TableDefinitions::observe(void* object) noexcept {
    if (!object || !impl_->bindings.on_game_thread())
        return;
    try {
        if (const InUse use(impl_->active, object); use)
            impl_->apply(object);
    } catch (const std::exception& error) {
        impl_->publication.log("WARN",
                               std::string("A table's definitions could not be used: ") + error.what());
    } catch (...) {
        impl_->publication.log("WARN", "A table's definitions could not be used: a fault in the engine");
    }
}

}
