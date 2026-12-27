#include "unreal/table_definition_provider.hpp"

#include "platform/services.hpp"
#include "unreal/asset_publication.hpp"
#include "unreal/managed_value_bridge.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/property_path.hpp"
#include "unreal/publication_context.hpp"
#include "unreal/sparse_containers.hpp"

#include <algorithm>
#include <array>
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
using Definition = core::TablePatchProvider::Definition;

struct Prepared {
    const Definition* definition{};
    Name key{};
    bool existed{};
    Scratch value;
    Name beside{};
    bool before{};
};
bool present(const Prepared& row) {
    return row.value.data() != nullptr;
}

std::vector<Name> in_order(const std::vector<Name>& slots, const std::vector<Prepared>& prepared) {
    std::unordered_map<Name, const Prepared*, NameHash> defined;
    std::unordered_map<Name, std::array<std::vector<Name>, 2>, NameHash> neighbours;
    std::vector<Name> own;
    for (const auto& row : prepared) {
        defined.emplace(row.key, &row);
        if (present(row) && row.beside != Name{})
            neighbours[row.beside][row.before ? 0 : 1].push_back(row.key);
    }
    for (const auto name : slots) {
        const auto found = defined.find(name);
        if (name != Name{} &&
            (found == defined.end() || (present(*found->second) && found->second->beside == Name{})))
            own.push_back(name);
    }
    for (const auto& row : prepared)
        if (present(row) && !row.existed && row.beside == Name{})
            own.push_back(row.key);
    std::vector<Name> order;
    std::vector<std::pair<Name, bool>> open;
    const auto push = [&](const std::vector<Name>& names) {
        for (auto name = names.rbegin(); name != names.rend(); ++name)
            open.emplace_back(*name, false);
    };
    push(own);
    while (!open.empty()) {
        const auto [name, placed] = open.back();
        open.pop_back();
        const auto found = placed ? neighbours.end() : neighbours.find(name);
        if (found == neighbours.end()) {
            order.push_back(name);
            continue;
        }
        push(found->second[1]);
        open.emplace_back(name, true);
        push(found->second[0]);
    }
    return order;
}
}

struct TableDefinitions::Impl {
    ReflectionBindings& bindings;
    PublicationContext& publication;
    ManagedValueBridge values;
    std::set<void*> active;
    Quarantine quarantine;
    std::vector<ObjectIdentity> unfinished;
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
    Source read_source(void* table, AssetState state) {
        const auto& layout = bindings.reflection_layout();
        const auto identity = identify(bindings, table, state);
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
    TableRows read_rows(void* table, std::vector<Name>* slots = nullptr) {
        auto rows = table_rows(bindings, table, slots);
        if (!rows)
            throw std::runtime_error("the table's rows cannot be read");
        return std::move(*rows);
    }

    std::vector<Name> arrange(const std::vector<Name>& slots, std::vector<Prepared>& prepared,
                              std::vector<core::Refusal>& refused) {
        const auto prefix = [](const std::string& row) {
            return "row " + row + " refused: ";
        };
        std::unordered_map<Name, std::string, NameHash>
            why;
        for (const auto& refusal : refused)
            why.emplace(values.make_name(refusal.row), "row " + refusal.row + ", which was refused: " +
                                                           refusal.text.substr(prefix(refusal.row).size()));
        for (;;) {
            const auto order = in_order(slots, prepared);
            std::unordered_set<Name, NameHash> there(order.begin(), order.end());
            std::unordered_set<Name, NameHash>
                waiting;
            for (const auto& row : prepared)
                if (present(row) && !there.contains(row.key))
                    waiting.insert(row.key);
            const auto refuse = [&](const Prepared& row, const std::string& reason,
                                    const std::string& cause) {
                const auto& name = row.definition->row;
                refused.push_back({name, {}, prefix(name) + reason + cause});
                why.emplace(row.key,
                            cause.empty() ? "row " + name + ", which was refused: " + reason : cause);
                waiting.erase(row.key);
                if (row.existed)
                    there.insert(row.key);
                else
                    there.erase(row.key);
                return true;
            };
            const auto lacks = [&](const Prepared& row, std::string_view lead, std::string_view name) {
                const auto other = values.make_name(name);
                if (there.contains(other) || waiting.contains(other))
                    return false;
                if (const auto known = why.find(other); known != why.end())
                    return refuse(row, "it goes with ", known->second);
                return refuse(row, std::string(lead) + std::string(name) + ", which the table does not have",
                              {});
            };
            const auto unfit = [&](const Prepared& row) {
                if (!present(row))
                    return false;
                if (row.beside != Name{} &&
                    lacks(row, row.before ? "it goes before " : "it goes after ",
                          std::string_view(row.definition->place).substr(row.before ? 7 : 6)))
                    return true;
                return std::any_of(
                    row.definition->needs.begin(), row.definition->needs.end(), [&](std::string_view need) {
                        if (need != "next")
                            return lacks(row, "it leads to ", need.substr(4));
                        return !order.empty() && order.back() == row.key &&
                               refuse(row,
                                      "it is the last row of the table, and a script that does "
                                      "not end there never gives control back; finish with END",
                                      {});
                    });
            };
            const auto circling = [&](const Prepared& row) {
                return waiting.contains(row.key) && refuse(row, "before and after lead in a circle", {});
            };
            if (!std::erase_if(prepared, unfit) && !std::erase_if(prepared, circling))
                return order;
        }
    }

    void apply(void* object, AssetState state) {
        if (!publication.ready() || !is_asset_class(bindings, object, "/Script/Engine.DataTable"))
            return;
        const auto asset = object_path(bindings, object);
        if (asset.empty())
            return;
        publication.begin(service, asset);
        auto asked = publication.table_definitions(asset);
        if (asked.empty())
            return;
        ++applications;
        const auto started = std::chrono::steady_clock::now();
        for (std::vector<core::Refusal> refused; !publish(object, asset, state, started, asked, refused);)
            asked = publication.table_definitions(asset);
    }

    bool publish(void* object, const std::string& asset, AssetState state,
                 std::chrono::steady_clock::time_point started, const std::vector<Definition>& asked,
                 std::vector<core::Refusal>& refused) {
        const auto before = refused.size();
        IF_TableState outcome{};
        outcome.application = applications;
        bool changed{};
        std::optional<ObjectIdentity> identity;
        const auto unknown_before = values.unknown_events();
        try {
            const auto source = read_source(object, state);
            identity = source.table;
            if (quarantine.holds(source.table)) {
                outcome.state = IF_TABLE_OUTCOME_UNKNOWN;
                outcome.error = IF_WRITE_FAILED;
                publication.table_observed(service, asset, outcome,
                                           "an earlier change of it failed halfway; it is not touched again");
                return true;
            }
            auto* const structure = source.structure.object;
            const auto row_path = object_path(bindings, structure);
            std::vector<Name> slots;
            const auto rows = read_rows(object, &slots);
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
            std::vector<Prepared> prepared;
            std::unordered_set<Name, NameHash> taken;

            std::unordered_map<std::string, std::string> further;

            auto told = before;
            const auto others = [&] {

                for (auto at = told; at < refused.size(); ++at)
                    if (const auto of = further.find(refused[at].row); of != further.end())
                        refused[at].row = of->second;
                const auto now = std::span(refused).subspan(told);
                told = refused.size();
                return publication.refuse(service, asset, now);
            };
            std::string added;

            std::vector<Definition> definitions;
            for (const auto& definition : asked) {
                const bool there = definition.if_new && live(rows, values.make_name(definition.row));
                if (definition.operation != "clone" || there) {
                    definitions.push_back(definition);
                    if (there)
                        definitions.back().starts("upsert");
                    continue;
                }
                const auto refuse = [&](const std::string& reason) {
                    definition.refuse(
                        "row", reason,
                        [&](const auto& part) { return part.starts() ? reason : std::string{}; }, refused);
                };
                std::vector<std::string> found;
                const auto unknown_before_row = values.unknown_events();
                try {
                    for (const auto& name :
                         values.rows_holding(structure, slots, rows, definition.from_fields, object))
                        found.push_back(bindings.name(name));
                } catch (const NotLoaded&) {
                    throw;
                } catch (const std::exception& error) {
                    if (values.unknown_events() != unknown_before_row)
                        throw;
                    refuse(error.what());
                    continue;
                }
                const auto copies = definition.copies(found, [&](const std::string& name) {
                    return live(rows, values.make_name(name)) ||
                           std::ranges::any_of(asked, [&](const auto& other) {
                               return core::name_key(other.row) == core::name_key(name);
                           });
                });
                for (const auto& copy : copies)
                    if (&copy != &copies.front())
                        further.emplace(copy.row, definition.row);
                definitions.insert(definitions.end(), copies.begin(), copies.end());
                if (!copies.empty())
                    continue;
                std::string held;
                for (const auto& [field, text] : definition.from_fields)
                    held += (held.empty() ? "" : ", ") + field + " " + text;
                if (definition.missing != core::TablePatchProvider::Missing::LeftOut)
                    refuse("from: no row of the table holds " + held);
                else if (auto rest = definition.without_source();
                         rest && live(rows, values.make_name(definition.row)))
                    definitions.push_back(std::move(*rest));
            }

            std::optional<Prepared> ready;
            std::uint32_t imported{};
            const auto make = [&](const Definition& definition) -> std::string {
                ready.reset();
                imported = 0;
                if (const auto guard =
                        std::find_if(definition.guards.begin(), definition.guards.end(),
                                     [&](const auto& given) { return !PathEqual{}(given, row_path); });
                    guard != definition.guards.end())
                    return "row_struct is " + *guard + ", but the table's is " + row_path;
                const auto key = values.make_name(definition.row);
                auto* const existing = remember(key);
                if (!existing)
                    if (auto why = definition.unmade(std::span(refused).first(before)); !why.empty())
                        return why;
                const void* from = existing;
                const bool remove = definition.operation == "remove";
                if (definition.operation.starts_with("line:")) {
                    const auto place = std::stoull(definition.operation.substr(5));
                    if (place >= slots.size() || slots[place] == Name{})
                        return "the table has no row at place " + std::to_string(place);
                    from = remember(slots[place]);
                } else if (definition.operation.starts_with("clone:")) {
                    const auto name = definition.operation.substr(6);
                    from = remember(values.make_name(name));
                    if (!from && definition.missing == core::TablePatchProvider::Missing::LeftOut)
                        return {};
                    if (!from && definition.missing == core::TablePatchProvider::Missing::New)
                        from = existing;
                    else if (!from)
                        return "from names " + name + ", which the table does not have";
                }

                const auto unknown_before_row = values.unknown_events();
                const auto holds = [&](const Definition& part) {
                    return part.expected_fields.empty() ||
                           (existing &&
                            values.matches_expected(structure, existing, part.expected_fields, object));
                };
                try {
                    if (!holds(definition) || !std::ranges::all_of(definition.parts, holds))
                        return existing ? "the loaded row does not hold the expected values"
                                        : "the row is missing, so its expected values fail";
                    Prepared row{&definition, key, existing != nullptr, {}};
                    if (!definition.place.empty()) {
                        const auto colon = definition.place.find(':');
                        row.beside = values.make_name(definition.place.substr(colon + 1));
                        row.before = definition.place.starts_with("before");
                    }
                    if (!remove) {
                        row.value = values.scratch(structure, from);
                        imported = import_fields(bindings, values, publication, definition, structure,
                                                 source.row_size, row.value.data(), object);
                    }
                    ready = std::move(row);
                    return {};
                } catch (const NotLoaded& missing) {
                    throw NotLoaded("row " + definition.row + ": " + missing.what());
                } catch (const std::exception& error) {
                    if (values.unknown_events() != unknown_before_row)
                        throw;
                    return error.what();
                }
            };
            const auto prepare = [&](Definition& definition) {
                auto why = make(definition);
                if (why.empty() && !ready)
                    if (auto rest = definition.without_source();
                        rest && live(rows, values.make_name(definition.row))) {
                        definition = std::move(*rest);
                        why = make(definition);
                    }
                if (!why.empty())
                    definition.refuse("row", why, make, refused);
                else if (ready) {
                    prepared.push_back(std::move(*ready));
                    outcome.imported_fields += imported;
                }
            };
            for (auto& definition : definitions)
                if (taken.insert(values.make_name(definition.row)).second)
                    prepare(definition);
                else
                    refused.push_back(
                        {definition.row,
                         {},
                         "row " + definition.row +
                             " refused: another definition names the same row, spelled differently"});
            if (others())
                return false;

            const auto has = [&](auto&& what) {
                return std::any_of(prepared.begin(), prepared.end(), what);
            };
            const bool ordered = has([](const Prepared& row) {
                                     return row.beside != Name{} || !row.definition->needs.empty();
                                 }) ||
                                 (has([](const Prepared& row) { return present(row) && !row.existed; }) &&
                                  has([](const Prepared& row) { return !present(row) && row.existed; }));
            std::vector<Name> order;
            auto kept = slots.size();
            if (ordered) {

                if (std::find(slots.begin(), slots.end(), Name{}) != slots.end())
                    throw std::runtime_error(
                        "the table has empty places, so its rows cannot be put in order");
                const auto known = refused.size();
                order = arrange(slots, prepared, refused);

                std::vector<core::Refusal> misplaced(refused.begin() + static_cast<std::ptrdiff_t>(known),
                                                     refused.end());
                refused.resize(known);
                for (const auto& refusal : misplaced) {
                    const auto of = std::ranges::find(definitions, refusal.row, &Definition::row);
                    const auto reason = refusal.text.substr(refusal.row.size() + 14);
                    of->refuse(
                        "row", reason,
                        [&](const auto& part) {
                            return part.place.empty() && part.needs.empty() ? std::string{} : reason;
                        },
                        refused);
                }
                if (others())
                    return false;
                kept = static_cast<std::size_t>(
                    std::mismatch(slots.begin(), slots.end(), order.begin(), order.end()).first -
                    slots.begin());
            }
            for (auto at = kept; at < slots.size(); ++at)
                remember(slots[at]);

            if (read_source(object, state) != source)
                throw std::runtime_error("the table changed while its rows were made");
            const auto now = read_rows(object);
            for (const auto& [key, original] : originals)
                if (live(now, key) != original.row ||
                    (original.row && !values.identical(structure, original.row, original.copy.data())))
                    throw std::runtime_error("a row of the table changed while the others were made: " +
                                             bindings.name(key));

            std::unordered_map<Name, const Scratch*, NameHash> made;
            const std::unordered_set<Name, NameHash> moved(slots.begin() + static_cast<std::ptrdiff_t>(kept),
                                                           slots.end());
            for (const auto& row : prepared) {
                if (present(row))
                    made.emplace(row.key, &row.value);
                if (moved.contains(row.key) || (!row.existed && (ordered || !present(row))))
                    continue;
                changed = true;
                if (present(row) && row.existed &&
                    state != AssetState::Loading)
                    values.copy(structure, originals.at(row.key).row, row.value.data());
                else if (present(row))
                    values.add_row(object, row.key, row.value);
                else
                    values.remove_row(object, row.key);
            }
            for (auto at = slots.size(); at > kept; --at) {
                changed = true;
                values.remove_row(object, slots[at - 1]);
            }
            for (auto at = kept; ordered && at < order.size(); ++at) {
                changed = true;
                const auto found = made.find(order[at]);
                values.add_row(object, order[at],
                               found == made.end() ? originals.at(order[at]).copy : *found->second);
            }
            std::vector<Name> now_slots;
            const auto published = read_rows(object, &now_slots);
            if (ordered && !std::equal(order.begin(), order.end(), now_slots.begin(),
                                       now_slots.begin() + static_cast<std::ptrdiff_t>(
                                                               std::min(order.size(), now_slots.size()))))
                throw std::runtime_error("the table's rows are not in the order they were written");
            for (const auto& row : prepared) {
                const auto* found = live(published, row.key);
                if (present(row) ? !found || !values.identical(structure, found, row.value.data())
                                 : found != nullptr)
                    throw std::runtime_error("the table does not hold what was written: row " +
                                             row.definition->row);
                if (!present(row))
                    outcome.removed_rows += row.existed;
                else if (row.existed)
                    ++outcome.updated_rows;
                else {
                    ++outcome.added_rows;
                    added += (added.empty() ? "" : ", ") + row.definition->row;
                }
            }
            for (auto at = kept; at < slots.size(); ++at)
                if (const auto* found = live(published, slots[at]);
                    found && !made.contains(slots[at]) &&
                    !values.identical(structure, found, originals.at(slots[at]).copy.data()))
                    throw std::runtime_error("the table does not hold what it had: row " +
                                             bindings.name(slots[at]));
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
        } catch (const NotLoaded& missing) {
            unfinished.push_back(*identity);
            outcome.state = IF_TABLE_WAITING;
            publication.table_observed(service, asset, outcome,
                                       std::string("its rows go in with the next frame: ") + missing.what());
        } catch (const std::exception& error) {
            const bool unknown = changed || values.unknown_events() != unknown_before;
            if (unknown && identity)
                quarantine.add(*identity);
            outcome.state = unknown ? IF_TABLE_OUTCOME_UNKNOWN : IF_TABLE_REJECTED;
            outcome.error = unknown ? IF_WRITE_FAILED : IF_INVALID_ARGUMENT;
            publication.table_observed(service, asset, outcome, error.what());
        }
        return true;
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
            impl_->apply(object, AssetState::Loading);
    } catch (const std::exception& error) {
        impl_->publication.log("WARN",
                               std::string("A table's definitions could not be used: ") + error.what());
    } catch (...) {
        impl_->publication.log("WARN", "A table's definitions could not be used: a fault in the engine");
    }
}

void TableDefinitions::observe_waiting() noexcept {
    if (impl_->unfinished.empty() || !impl_->bindings.on_game_thread())
        return;
    for (const auto& before : std::exchange(impl_->unfinished, {}))
        try {

            const auto registry = impl_->bindings.registry();
            const auto slot = registry ? impl_->bindings.slot(*registry, before.index) : std::nullopt;
            if (!slot || slot->object != before.object)
                continue;
            const auto now = identify(impl_->bindings, before.object, AssetState::Used);
            if (!now || now->klass != before.klass || now->outer != before.outer || now->name != before.name)
                continue;
            if (const InUse use(impl_->active, before.object); use)
                impl_->apply(before.object, AssetState::Used);
        } catch (const std::exception& error) {
            impl_->publication.log("WARN",
                                   std::string("A table's definitions could not be used: ") + error.what());
        } catch (...) {
            impl_->publication.log("WARN", "A table's definitions could not be used: a fault in the engine");
        }
}

}
