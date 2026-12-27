#include "unreal/message_definition_provider.hpp"

#include "formats/message_number.hpp"
#include "platform/services.hpp"
#include "unreal/asset_publication.hpp"
#include "unreal/managed_value_bridge.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/property_path.hpp"
#include "unreal/publication_context.hpp"

#include <algorithm>
#include <chrono>
#include <limits>
#include <map>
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
constexpr std::string_view service = "smtvv.script_message";
using Scratch = ManagedValueBridge::Scratch;

bool write(void* destination, const auto& value) noexcept {
    return platform::write_bytes_safely(destination, reinterpret_cast<const std::uint8_t*>(&value),
                                        sizeof(value));
}
}

struct MessageDefinitions::Impl {
    ReflectionBindings& bindings;
    EngineAllocator& allocator;
    PublicationContext& publication;
    ManagedValueBridge values;
    std::set<void*> active;
    Quarantine quarantine;
    std::uint64_t applications{};

    Impl(ReflectionBindings& reflection, ValueOperations& operations, EngineAllocator& memory,
         PublicationContext& context)
        : bindings(reflection), allocator(memory), publication(context),
          values(reflection, operations, memory,
                 [&context](std::string_view level, std::string_view message) {
                     context.log(level, message);
                 }) {}

    struct Source {
        ObjectIdentity asset;
        void *header{}, *structure{};
        StringHeader array;
        std::int32_t stride{}, label{};
        std::int32_t number{-1};
        bool operator==(const Source&) const = default;

        std::uint8_t* entry(std::int32_t index) const {
            return reinterpret_cast<std::uint8_t*>(array.data) + static_cast<std::size_t>(index) * stride;
        }
    };
    Source read_source(void* object) {
        const auto identity = identify(bindings, object, AssetState::Loading);
        if (!identity)
            throw std::runtime_error("the messages cannot be changed: " + identity.error().message);
        Source result{identity.value(), {}, {}, {}, {}, {}, -1};
        const auto inner_offset = bindings.reflection_layout().property_inner;
        std::string reason;
        auto* const list = match_property(bindings, result.asset.klass, "Messages", reason);
        auto* const inner = platform::safe_read_at<void*>(list, inner_offset).value_or(nullptr);
        result.structure = platform::safe_read_at<void*>(inner, inner_offset).value_or(nullptr);
        const auto info = list ? bindings.property(list) : PropertyMetadata{};
        const auto element = inner ? bindings.property(inner) : PropertyMetadata{};
        if (info.type != "ArrayProperty" || info.offset < 0 || info.array_dim != 1 ||
            info.element_size != static_cast<std::int32_t>(sizeof(StringHeader)) || !result.structure ||
            element.type != "StructProperty" || element.array_dim != 1 || element.element_size <= 0 ||
            values.struct_stride(result.structure) != static_cast<std::size_t>(element.element_size))
            throw std::runtime_error("the asset's Messages is not a list of structs");
        result.stride = element.element_size;
        auto* const name = match_property(bindings, result.structure, "MessageLabel", reason);
        const auto label = name ? bindings.property(name) : PropertyMetadata{};
        if (label.type != "NameProperty" || label.offset < 0 ||
            label.offset > result.stride - static_cast<std::int32_t>(sizeof(Name)))
            throw std::runtime_error("the entries of the asset have no MessageLabel");
        result.label = label.offset;
        auto* const id = match_property(bindings, result.structure, "MessageID", reason);
        if (const auto number = id ? bindings.property(id) : PropertyMetadata{};
            number.type == "IntProperty" && number.offset >= 0 &&
            number.offset <= result.stride - static_cast<std::int32_t>(sizeof(std::int32_t)))
            result.number = number.offset;
        result.header = static_cast<std::uint8_t*>(object) + info.offset;
        const auto array = platform::safe_read<StringHeader>(result.header);
        if (!array || array->num < 0 || array->max < array->num || (array->num && !array->data) ||
            (array->num &&
             !platform::is_readable_range(array->data, static_cast<std::size_t>(array->num) *
                                                           static_cast<std::size_t>(result.stride))) ||
            !platform::is_writable_range(result.header, sizeof(StringHeader)))
            throw std::runtime_error("the asset's Messages cannot be read");
        result.array = *array;
        return result;
    }

    void apply(void* object) {
        if (!publication.ready() || !is_script_message_asset(bindings, object))
            return;
        const auto asset = object_path(bindings, object);
        if (asset.empty())
            return;
        publication.begin(service, asset);
        auto asked = publication.message_definitions(asset);
        if (asked.empty())
            return;
        ++applications;
        const auto started = std::chrono::steady_clock::now();
        for (std::vector<core::Refusal> refused; !publish(object, asset, started, asked, refused);)
            asked = publication.message_definitions(asset);
    }

    bool publish(void* object, const std::string& asset, std::chrono::steady_clock::time_point started,
                 const std::vector<core::TablePatchProvider::Definition>& asked,
                 std::vector<core::Refusal>& refused) {
        const auto before = refused.size();
        IF_TableState outcome{};
        outcome.application = applications;
        bool changed{};
        std::optional<ObjectIdentity> identity;
        const auto unknown_before = values.unknown_events();
        try {
            const auto source = read_source(object);
            identity = source.asset;
            if (quarantine.holds(source.asset)) {
                outcome.state = IF_TABLE_OUTCOME_UNKNOWN;
                outcome.error = IF_WRITE_FAILED;
                publication.table_observed(service, asset, outcome,
                                           "an earlier change of it failed halfway; it is not touched again");
                return true;
            }
            auto* const structure = source.structure;
            const auto entry_path = object_path(bindings, structure);
            EngineAllocator::Certificate memory;
            if (!allocator.certify(memory))
                throw std::runtime_error("the engine's allocator is unavailable");

            std::unordered_map<Name, std::int32_t, NameHash> places;
            places.reserve(static_cast<std::size_t>(source.array.num));
            for (std::int32_t i = 0; i < source.array.num; ++i) {
                const auto label = platform::safe_read_at<Name>(source.entry(i), source.label);
                if (!label)
                    throw std::runtime_error("a label of the asset cannot be read");
                if (!places.emplace(*label, i).second)
                    throw std::runtime_error("the asset has the label " + bindings.name(*label) + " twice");
            }
            const auto place = [&](Name label) {
                const auto found = places.find(label);
                return found == places.end() ? -1 : found->second;
            };

            std::map<std::int32_t, Scratch> originals;
            const auto remember = [&](std::int32_t index) -> const void* {
                if (index < 0)
                    return nullptr;
                const auto [found, added] = originals.try_emplace(index);
                if (added)
                    found->second = values.scratch(structure, source.entry(index));
                return found->second.data();
            };

            struct Prepared {
                std::string label;
                std::int32_t place{-1};
                Scratch value;
                std::optional<std::int32_t> number;
                std::optional<std::int32_t> at;
            };
            std::vector<Prepared> prepared;
            std::unordered_set<Name, NameHash> taken;
            std::string added;

            const auto empty_label = [&](std::int32_t index) {
                return values.make_name("Infinifusion_NotUsed_" + std::to_string(index));
            };

            std::optional<Prepared> ready;
            std::uint32_t imported{};
            const auto make = [&](const core::TablePatchProvider::Definition& definition) -> std::string {
                ready.reset();
                imported = 0;
                if (const auto guard =
                        std::find_if(definition.guards.begin(), definition.guards.end(),
                                     [&](const auto& given) { return !PathEqual{}(given, entry_path); });
                    guard != definition.guards.end())
                    return "row_struct is " + *guard + ", but the asset's is " + entry_path;
                const auto label = values.make_name(definition.row);
                Prepared entry{definition.row, place(label), {}, {}, {}};
                const auto* const existing = remember(entry.place);
                if (!existing)
                    if (auto why = definition.unmade(std::span(refused).first(before)); !why.empty())
                        return why;
                const auto* from = existing;
                if (!definition.place.empty()) {
                    const auto wanted = static_cast<std::int32_t>(std::stol(definition.place));
                    if (entry.place < 0 && wanted < source.array.num) {
                        const auto held = platform::safe_read_at<Name>(source.entry(wanted), source.label);
                        if (held != empty_label(wanted))
                            return "the asset already has a line at its place, " + definition.place + ": " +
                                   (held ? bindings.name(*held) : std::string{});
                        entry.place = wanted;
                    } else if (entry.place < 0)
                        entry.at = wanted;
                    else if (entry.place != wanted)
                        return "the asset already has it at another place, " + std::to_string(entry.place) +
                               " and not " + definition.place;
                }
                if (definition.operation.starts_with("line:")) {
                    const auto line = static_cast<std::int32_t>(std::stol(definition.operation.substr(5)));
                    from = line < source.array.num ? remember(line) : nullptr;
                    if (!from)
                        return "it starts from line " + std::to_string(line) +
                               ", which the asset does not have";
                }
                if (definition.operation.starts_with("clone:")) {
                    const auto name = definition.operation.substr(6);
                    from = remember(place(values.make_name(name)));
                    if (!from)
                        return "from names " + name + ", which the asset does not have";
                }

                const auto unknown_before_label = values.unknown_events();
                const auto holds = [&](const core::TablePatchProvider::Definition& part) {
                    return part.expected_fields.empty() ||
                           (existing &&
                            values.matches_expected(structure, existing, part.expected_fields, object));
                };
                try {
                    if (!holds(definition) || !std::ranges::all_of(definition.parts, holds))
                        return existing ? "the loaded entry does not hold the expected values"
                                        : "the label is missing, so its expected values fail";
                    if (definition.operation != "remove") {
                        entry.value = values.scratch(structure, from);
                        auto* const own = static_cast<std::uint8_t*>(entry.value.data()) + source.label;
                        if (!write(own, label))
                            throw std::runtime_error("its label cannot be written");
                        const auto fields =
                            import_fields(bindings, values, publication, definition, structure, source.stride,
                                          entry.value.data(), object);
                        if (platform::safe_read<Name>(own) != label)
                            throw std::runtime_error("MessageLabel names another label");
                        if (!existing && source.number >= 0 &&
                            std::none_of(
                                definition.fields.begin(), definition.fields.end(),
                                [](const auto& field) {
                                    return core::TablePatchProvider::field_key(field.first) ==
                                           core::TablePatchProvider::field_key("MessageID");
                                })) {

                            const auto number = definition.place.empty() ? formats::message_number(definition.row)
                                                                         : std::stoi(definition.place);
                            if (!write(static_cast<std::uint8_t*>(entry.value.data()) + source.number, number))
                                throw std::runtime_error("its MessageID cannot be written");
                            if (definition.place.empty())
                                entry.number = number;
                        }
                        imported = fields;
                    }
                    ready = std::move(entry);
                    return {};
                } catch (const std::exception& error) {
                    if (values.unknown_events() != unknown_before_label)
                        throw;
                    return error.what();
                }
            };

            for (const auto& definition : asked) {
                const auto label = values.make_name(definition.row);
                std::string why = "another definition names the same label, spelled differently";
                if (!taken.insert(label).second) {
                    refused.push_back({definition.row, {}, "label " + definition.row + " refused: " + why});
                    continue;
                }
                if (why = make(definition); !why.empty()) {
                    definition.refuse("label", why, make, refused);
                    continue;
                }
                prepared.push_back(std::move(*ready));
                outcome.imported_fields += imported;
            }

            if (std::any_of(prepared.begin(), prepared.end(),
                            [](const auto& entry) { return entry.number; })) {
                std::unordered_map<std::int32_t, std::string> used;
                const auto use = [&](const void* entry, std::string label) {
                    if (const auto number = platform::safe_read_at<std::int32_t>(entry, source.number))
                        used.try_emplace(*number, std::move(label));
                };
                for (const auto& [label, index] : places)
                    use(source.entry(index), bindings.name(label));
                for (const auto& entry : prepared)
                    if (entry.value.data())
                        use(entry.value.data(), entry.label);
                std::erase_if(prepared, [&](const Prepared& entry) {
                    if (!entry.number || used.at(*entry.number) == entry.label)
                        return false;
                    refused.push_back({entry.label,
                                       {},
                                       "label " + entry.label + " refused: the number made for it, " +
                                           std::to_string(*entry.number) + ", belongs to " +
                                           used.at(*entry.number) + "; give it one with MessageID in set"});
                    return true;
                });
            }

            if (publication.refuse(service, asset, std::span(refused).subspan(before)))
                return false;

            const auto unchanged = [&] {
                if (read_source(object) != source || !allocator.unchanged(memory))
                    throw std::runtime_error("the asset changed while its entries were made");
                for (const auto& [index, original] : originals)
                    if (!values.identical(structure, source.entry(index), original.data()))
                        throw std::runtime_error("an entry of the asset changed while the others were made");
            };
            const auto must_hold = [&](const void* live, const void* wanted) {
                if (!values.identical(structure, live, wanted))
                    throw std::runtime_error("the asset does not hold what was written");
            };
            const bool same_labels = std::all_of(prepared.begin(), prepared.end(), [](const Prepared& entry) {
                return (entry.value.data() != nullptr) == (entry.place >= 0);
            });
            if (same_labels) {
                unchanged();
                for (const auto& entry : prepared) {
                    if (!entry.value.data())
                        continue;
                    auto* const live = source.entry(entry.place);
                    if (!values.identical(structure, live, entry.value.data())) {
                        changed = true;
                        values.copy(structure, live, entry.value.data());
                        must_hold(live, entry.value.data());
                    }
                    ++outcome.updated_rows;
                }
            } else {

                Scratch empty;
                std::vector<const void*> entries(static_cast<std::size_t>(source.array.num));
                for (std::int32_t i = 0; i < source.array.num; ++i)
                    entries[static_cast<std::size_t>(i)] = source.entry(i);
                for (const auto& entry : prepared) {
                    if (entry.place >= 0) {
                        entries[static_cast<std::size_t>(entry.place)] = entry.value.data();
                        ++(entry.value.data() ? outcome.updated_rows : outcome.removed_rows);
                    } else if (entry.value.data() && !entry.at) {
                        entries.push_back(entry.value.data());
                        ++outcome.added_rows;
                        added += (added.empty() ? "" : ", ") + entry.label;
                    }
                }
                std::erase(entries, nullptr);
                std::vector<const Prepared*> placed_entries;
                for (const auto& entry : prepared)
                    if (entry.at)
                        placed_entries.push_back(&entry);
                std::sort(placed_entries.begin(), placed_entries.end(),
                          [](const auto* a, const auto* b) { return *a->at < *b->at; });
                for (const auto* entry : placed_entries) {
                    const auto at = static_cast<std::size_t>(*entry->at);
                    if (entries.size() > at) {
                        refused.push_back({entry->label,
                                           {},
                                           "label " + entry->label + " refused: another new line has its place, " +
                                               std::to_string(at)});
                        continue;
                    }
                    if (entries.size() < at && !empty.data()) {

                        empty = values.scratch(structure);
                        core::TablePatchProvider::Definition blank;
                        blank.asset = asset;
                        blank.fields.emplace("MessageTextPages", "(INVTEXT(\"\"))");
                        import_fields(bindings, values, publication, blank, structure, source.stride, empty.data(),
                                      object);
                    }
                    entries.resize(at, empty.data());
                    entries.push_back(entry->value.data());
                    ++outcome.added_rows;
                    added += (added.empty() ? "" : ", ") + entry->label;
                }
                const auto entry_of = [&](std::int32_t index) {
                    const auto* const entry = entries[static_cast<std::size_t>(index)];
                    if (entry == empty.data() &&
                        (!write(static_cast<std::uint8_t*>(empty.data()) + source.label, empty_label(index)) ||
                         (source.number >= 0 &&
                          !write(static_cast<std::uint8_t*>(empty.data()) + source.number, index))))
                        throw std::runtime_error("an empty line cannot be written");
                    return entry;
                };
                if (entries.size() > static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max()))
                    throw std::runtime_error("the asset would have more entries than the engine can count");
                const auto count = static_cast<std::int32_t>(entries.size());
                auto replacement = values.scratch_array(structure, count);
                const auto placed = [&](std::int32_t index) {
                    return static_cast<std::uint8_t*>(replacement.data()) +
                           static_cast<std::size_t>(index) * source.stride;
                };
                for (std::int32_t i = 0; i < count; ++i)
                    values.copy(structure, placed(i), entry_of(i));
                unchanged();
                for (std::int32_t i = 0; i < count; ++i)
                    must_hold(placed(i), entry_of(i));
                const StringHeader array{static_cast<char16_t*>(replacement.data()), count, count};
                changed = true;
                replacement.quarantine();
                if (!write(source.header, array) || platform::safe_read<StringHeader>(source.header) != array)
                    throw std::runtime_error("the asset does not hold its new entries");
                replacement.release();
                values.retire_array(structure, source.array.data, source.array.num, memory);
                empty.cleanup();
            }
            for (auto& entry : prepared)
                entry.value.cleanup();
            for (auto& [index, original] : originals)
                original.cleanup();
            outcome.state = IF_TABLE_APPLIED;
            const auto took = std::chrono::duration_cast<std::chrono::microseconds>(
                std::chrono::steady_clock::now() - started);
            publication.table_observed(service, asset, outcome,
                                       (added.empty() ? std::string{} : "added labels: " + added + "; ") +
                                           std::to_string(refused.size()) +
                                           (refused.size() == 1 ? " label" : " labels") +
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
        return true;
    }
};

MessageDefinitions::MessageDefinitions(ReflectionBindings& bindings, ValueOperations& operations,
                                       EngineAllocator& allocator, PublicationContext& publication)
    : impl_(std::make_unique<Impl>(bindings, operations, allocator, publication)) {}

MessageDefinitions::~MessageDefinitions() = default;

void MessageDefinitions::observe(void* object) noexcept {
    if (!object || !impl_->bindings.on_game_thread())
        return;
    try {
        if (const InUse use(impl_->active, object); use)
            impl_->apply(object);
    } catch (const std::exception& error) {
        impl_->publication.log("WARN", std::string("A message asset's definitions could not be used: ") +
                                           error.what());
    } catch (...) {
        impl_->publication.log("WARN",
                               "A message asset's definitions could not be used: a fault in the engine");
    }
}

}
