#include "unreal/message_definition_provider.hpp"

#include "platform/services.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/property_path.hpp"
#include "unreal/publication_context.hpp"

#include <algorithm>
#include <chrono>
#include <cstring>
#include <limits>
#include <map>
#include <mutex>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace infinifusion::unreal {
namespace {

template <class T> std::optional<T> read(const ReflectionBindings& bindings, const void* address) noexcept {
    static_assert(std::is_trivially_copyable_v<T>);
    T value{};
    if (!address || !bindings.read_memory(address, std::as_writable_bytes(std::span<T>(&value, 1))))
        return std::nullopt;
    return value;
}

template <class T>
std::optional<T> read_at(const ReflectionBindings& bindings, const void* base,
                         std::ptrdiff_t offset) noexcept {
    if (!base)
        return std::nullopt;
    auto address = reinterpret_cast<std::uintptr_t>(base);
    if (offset >= 0) {
        const auto delta = static_cast<std::uintptr_t>(offset);
        if (delta > std::numeric_limits<std::uintptr_t>::max() - address)
            return std::nullopt;
        address += delta;
    } else {
        const auto delta = static_cast<std::uintptr_t>(-(offset + 1)) + 1;
        if (delta > address)
            return std::nullopt;
        address -= delta;
    }
    return read<T>(bindings, reinterpret_cast<const void*>(address));
}

bool write_bytes(void* destination, const void* source, std::size_t size) noexcept {
    return platform::write_bytes_safely(destination, static_cast<const std::uint8_t*>(source), size);
}

bool same_name(Name a, Name b) noexcept {
    return a.comparison_index == b.comparison_index && a.number == b.number;
}

struct Identity {
    void* object{};
    void* registry{};
    void* klass{};
    void* outer{};
    Name name{};
    std::int32_t index{-1}, serial{-1};
    std::uint32_t object_flags{}, slot_flags{};
};

std::optional<Identity> capture_identity(ReflectionBindings& bindings, void* object) {
    if (!object)
        return std::nullopt;
    const auto registry = bindings.registry();
    const auto record = bindings.object(object);
    if (!registry || !registry->header.objects || registry->header.num_elements < 0 ||
        registry->header.max_elements < registry->header.num_elements || registry->header.num_chunks <= 0 ||
        registry->header.max_chunks < registry->header.num_chunks ||
        registry->chunks.size() != static_cast<std::size_t>(registry->header.num_chunks) || !record ||
        record->index < 0 || record->index >= registry->header.num_elements)
        return std::nullopt;
    const auto slot = bindings.slot(*registry, record->index);
    if (!slot || slot->object != object || slot->serial < 0 || !record->klass)
        return std::nullopt;
    return Identity{object,        registry->header.objects,
                    record->klass, record->outer,
                    record->name,  record->index,
                    slot->serial,  record->flags,
                    slot->flags};
}

bool same_identity(ReflectionBindings& bindings, const Identity& prior) {
    const auto current = capture_identity(bindings, prior.object);
    return current && current->registry == prior.registry && current->klass == prior.klass &&
           current->outer == prior.outer && same_name(current->name, prior.name) &&
           current->index == prior.index && current->serial == prior.serial &&
           current->object_flags == prior.object_flags && current->slot_flags == prior.slot_flags;
}

bool same_metadata(const PropertyMetadata& a, const PropertyMetadata& b) noexcept {
    return a.address == b.address && a.name == b.name && a.type == b.type && a.array_dim == b.array_dim &&
           a.element_size == b.element_size && a.offset == b.offset && a.flags == b.flags;
}

}

struct MessageDefinitions::Impl {
    ReflectionBindings& bindings;
    EngineAllocator& allocator;
    ManagedValueBridge values;
    PublicationContext& publication;
    ManagedValueBridge::Log log;
    std::recursive_mutex mutex;
    std::set<void*> active;
    std::map<void*, Identity> quarantined;
    std::uint64_t applications{};

    Impl(ReflectionBindings& b, ValueOperations& operations, EngineAllocator& a, PublicationContext& p,
         ManagedValueBridge::Log logger)
        : bindings(b), allocator(a), values(b, operations, a, logger), publication(p),
          log(std::move(logger)) {}

    void log_line(std::string_view level, std::string_view message) noexcept {
        try {
            if (log)
                log(level, message);
            else
                publication.log(level, message);
        } catch (...) {
        }
    }

    void apply(void* object) {
        if (!bindings.on_game_thread() || !publication.ready())
            return;
        if (!is_script_message_asset(bindings, object))
            return;
        const auto asset = object_path(bindings, object);
        if (asset.empty())
            return;
        const auto all_definitions = publication.message_definitions();
        std::vector<core::TablePatchProvider::Definition> selected;
        for (const auto& definition : all_definitions)
            if (definition.asset == asset)
                selected.push_back(definition);
        if (selected.empty())
            return;

        const auto started = std::chrono::steady_clock::now();
        IF_TableState outcome{};
        outcome.size = sizeof(outcome);
        outcome.application = ++applications;
        bool mutation_started{};
        std::optional<Identity> source_identity;
        std::size_t staged_copies{}, expected_copies{}, live_copies{}, array_copies{}, retained_copies{};
        const auto unknown_before = values.unknown_events();
        try {
            source_identity = capture_identity(bindings, object);
            const auto& identity = source_identity;
            if (!identity)
                throw std::runtime_error("message identity unavailable");
            constexpr std::uint32_t unavailable_object =
                0x10u | 0x200u | 0x400u | 0x4000u | 0x8000u | 0x10000u | 0x20000u | 0x08000000u;
            constexpr std::uint32_t unavailable_slot = (1u << 28) | (1u << 29) | (1u << 31);
            if ((identity->slot_flags & unavailable_slot) ||
                ((identity->slot_flags & (1u << 26)) && !(identity->slot_flags & (1u << 27))) ||
                (identity->object_flags & unavailable_object) || !(identity->object_flags & 0x1000u) ||
                !(identity->object_flags & 0x80000u))
                throw std::runtime_error("message serialized load state unavailable");
            if (const auto blocked = quarantined.find(object); blocked != quarantined.end()) {
                const auto& prior = blocked->second;
                const bool new_lifetime =
                    prior.serial > 0 && identity->serial > 0 &&
                    (prior.index != identity->index || prior.serial != identity->serial);
                if (!new_lifetime) {
                    outcome.state = IF_TABLE_OUTCOME_UNKNOWN;
                    outcome.error = IF_WRITE_FAILED;
                    publication.table_observed(asset, outcome,
                                               "source lifetime remains quarantined; no native retry");
                    return;
                }
                quarantined.erase(blocked);
            }

            std::string reason;
            void* property = match_property(bindings, identity->klass, "Messages", reason);
            const auto info = property ? bindings.property(property) : PropertyMetadata{};
            void* inner =
                property ? read_at<void*>(bindings, property, bindings.reflection_layout().property_inner)
                               .value_or(nullptr)
                         : nullptr;
            const auto element = inner ? bindings.property(inner) : PropertyMetadata{};
            void* structure =
                inner ? read_at<void*>(bindings, inner, bindings.reflection_layout().property_inner)
                            .value_or(nullptr)
                      : nullptr;
            if (info.type != "ArrayProperty" || info.offset < 0 || info.array_dim != 1 ||
                info.element_size != static_cast<std::int32_t>(sizeof(StringHeader)) || !structure ||
                element.type != "StructProperty" || element.array_dim != 1 || element.element_size <= 0)
                throw std::runtime_error("message element schema invalid");
            auto* header_address = static_cast<std::uint8_t*>(object) + info.offset;
            const auto header = read<StringHeader>(bindings, header_address);
            if (!header || header->num < 0 || header->max < header->num || (!header->data && header->num))
                throw std::runtime_error("Messages array invalid");
            void* label_property = match_property(bindings, structure, "MessageLabel", reason);
            const auto label = label_property ? bindings.property(label_property) : PropertyMetadata{};
            if (label.type != "NameProperty" || label.offset < 0 ||
                label.offset > element.element_size - static_cast<std::int32_t>(sizeof(Name)))
                throw std::runtime_error("message label layout invalid");
            const auto stride = values.struct_stride(structure);
            if (stride != static_cast<std::size_t>(element.element_size) ||
                static_cast<std::size_t>(header->max) > std::numeric_limits<std::size_t>::max() / stride ||
                (header->max &&
                 (!header->data || !platform::is_readable_range(
                                       header->data, stride * static_cast<std::size_t>(header->max)))) ||
                !platform::is_writable_range(header_address, sizeof(StringHeader)))
                throw std::runtime_error("Messages array storage/stride invalid");
            EngineAllocator::Certificate old_allocator;
            if (!allocator.certify(old_allocator))
                throw std::runtime_error("message allocator certificate unavailable");

            auto* original = reinterpret_cast<std::uint8_t*>(header->data);
            std::vector<Name> original_labels;
            original_labels.reserve(static_cast<std::size_t>(header->num));
            std::set<std::pair<std::int32_t, std::uint32_t>> unique_labels;
            std::map<int, ManagedValueBridge::Scratch> baseline;
            ManagedValueBridge::Scratch retained;
            for (int i = 0; i < header->num; ++i) {
                auto* source = original + static_cast<std::size_t>(i) * stride;
                const auto key = read_at<Name>(bindings, source, label.offset);
                if (!key)
                    throw std::runtime_error("message label unreadable");
                if (!unique_labels.emplace(key->comparison_index, key->number).second)
                    throw std::runtime_error("ambiguous original message FName labels");
                original_labels.push_back(*key);
            }
            const auto find = [&](Name key) -> int {
                for (int i = 0; i < header->num; ++i)
                    if (same_name(original_labels[static_cast<std::size_t>(i)], key))
                        return i;
                return -1;
            };
            const auto base_cell = [&](int i) -> void* {
                if (retained.data())
                    return static_cast<std::uint8_t*>(retained.data()) + static_cast<std::size_t>(i) * stride;
                const auto found = baseline.find(i);
                if (found != baseline.end())
                    return found->second.data();
                return baseline
                    .emplace(i, values.scratch(structure, original + static_cast<std::size_t>(i) * stride))
                    .first->second.data();
            };

            struct Entry {
                int original{-1};
                Name label{};
                bool remove{};
                std::string row;
                ManagedValueBridge::Scratch scratch;
            };

            std::vector<std::string> refused;
            std::string added;
            std::vector<Entry> prepared;
            prepared.reserve(selected.size());
            for (const auto& definition : selected) {
                for (const auto& guard : definition.guards)
                    if (guard != object_path(bindings, structure))
                        throw std::runtime_error("message struct guard mismatch");
                Entry entry;
                entry.label = values.make_name(definition.row);
                entry.original = find(entry.label);
                for (const auto& prior : prepared)
                    if (same_name(prior.label, entry.label))
                        throw std::runtime_error(
                            "label spellings alias one FName outside logical ownership normalization");
                entry.remove = definition.operation == "remove";
                entry.row = definition.row;
                const void* source = entry.original >= 0 ? base_cell(entry.original) : nullptr;
                if (!definition.expected_fields.empty()) {
                    if (!source ||
                        !values.matches_expected(structure, source, definition.expected_fields, object)) {
                        refused.push_back("label " + definition.row +
                                          (source ? " refused: the loaded entry does not hold the expected values"
                                                  : " refused: the label is missing, so its expected values fail"));
                        continue;
                    }
                    ++expected_copies;
                }
                if (definition.operation.starts_with("clone:")) {
                    const auto from = find(values.make_name(definition.operation.substr(6)));
                    if (from < 0)
                        throw std::runtime_error("message clone source missing: " + definition.row);
                    source = base_cell(from);
                } else if (definition.operation == "update" && !source) {
                    refused.push_back("label " + definition.row +
                                      " refused: update of a label the asset does not have");
                    continue;
                } else if (definition.operation != "update" && definition.operation != "upsert" &&
                           !entry.remove) {
                    throw std::runtime_error("unknown message operation: " + definition.operation);
                }
                if (entry.remove && !definition.fields.empty())
                    throw std::runtime_error("remove message cannot import fields");
                if (!entry.remove) {
                    entry.scratch = values.scratch(structure, source);
                    if (source)
                        ++staged_copies;
                    if (!write_bytes(entry.scratch.data()
                                         ? static_cast<std::uint8_t*>(entry.scratch.data()) + label.offset
                                         : nullptr,
                                     &entry.label, sizeof(entry.label)))
                        throw std::runtime_error("message staged label write failed");
                    for (const auto& [name, field_text] : definition.fields) {
                        const auto text = publication.field_text(asset, definition.row, name, field_text);
                        if (!text)
                            continue;
                        auto* field = values.field(structure, name);
                        const auto leaf = field ? bindings.property(field) : PropertyMetadata{};
                        if (!field || leaf.offset < 0 || leaf.offset >= element.element_size ||
                            leaf.element_size <= 0 || leaf.array_dim <= 0 ||
                            static_cast<std::uint64_t>(leaf.element_size) *
                                    static_cast<std::uint64_t>(leaf.array_dim) >
                                static_cast<std::uint64_t>(element.element_size - leaf.offset))
                            throw std::runtime_error("message field layout unavailable: " + name);
                        values.import(field, *text,
                                      static_cast<std::uint8_t*>(entry.scratch.data()) + leaf.offset, object);
                        ++outcome.imported_fields;
                    }
                    const auto final_key = read_at<Name>(bindings, entry.scratch.data(), label.offset);
                    if (!final_key || !same_name(*final_key, entry.label))
                        throw std::runtime_error("MessageLabel field conflicts with label locator: " +
                                                 definition.row);
                }
                prepared.push_back(std::move(entry));
            }

            const auto unchanged = [&] {
                const auto current = read<StringHeader>(bindings, header_address);
                const auto current_identity = capture_identity(bindings, object);
                const auto now_info = bindings.property(property);
                const auto now_element = bindings.property(inner);
                const auto now_label = bindings.property(label_property);
                if (!current || !current_identity || !same_identity(bindings, *identity) ||
                    current_identity->registry != identity->registry || !same_metadata(now_info, info) ||
                    !same_metadata(now_element, element) || !same_metadata(now_label, label) ||
                    current->data != header->data || current->num != header->num ||
                    current->max != header->max ||
                    read_at<void*>(bindings, property, bindings.reflection_layout().property_inner)
                            .value_or(nullptr) != inner ||
                    read_at<void*>(bindings, inner, bindings.reflection_layout().property_inner)
                            .value_or(nullptr) != structure ||
                    !allocator.unchanged(old_allocator))
                    throw std::runtime_error("message source changed during staging");
            };
            const auto original_unchanged = [&](int i) {
                const auto found = baseline.find(i);
                const auto snapshot = found != baseline.end()
                                          ? found->second.data()
                                          : (retained.data() ? static_cast<std::uint8_t*>(retained.data()) +
                                                                   static_cast<std::size_t>(i) * stride
                                                             : nullptr);
                if (!snapshot ||
                    !values.identical(structure, original + static_cast<std::size_t>(i) * stride, snapshot))
                    throw std::runtime_error("message original value changed during staging");
            };
            const bool membership_changed =
                std::any_of(prepared.begin(), prepared.end(), [](const Entry& entry) {
                    return entry.remove ? entry.original >= 0 : entry.original < 0;
                });
            if (!membership_changed) {
                unchanged();
                for (const auto& [i, value] : baseline) {
                    (void)value;
                    original_unchanged(i);
                }
                for (auto& entry : prepared) {
                    if (entry.remove)
                        continue;
                    unchanged();
                    original_unchanged(entry.original);
                    auto* destination = original + static_cast<std::size_t>(entry.original) * stride;
                    if (!values.identical(structure, destination, entry.scratch.data())) {
                        mutation_started = true;
                        values.copy(structure, destination, entry.scratch.data());
                        ++live_copies;
                    }
                    if (!values.identical(structure, destination, entry.scratch.data()))
                        throw std::runtime_error("message whole-entry publication readback failed");
                    ++outcome.updated_rows;
                }
            } else {
                retained = values.scratch_array(structure, header->num);
                for (int i = 0; i < header->num; ++i) {
                    const auto touched = baseline.find(i);
                    const auto source = touched != baseline.end()
                                            ? touched->second.data()
                                            : original + static_cast<std::size_t>(i) * stride;
                    values.copy(structure,
                                static_cast<std::uint8_t*>(retained.data()) +
                                    static_cast<std::size_t>(i) * stride,
                                source);
                    ++retained_copies;
                }
                std::vector<const void*> composed;
                composed.reserve(static_cast<std::size_t>(header->num) + prepared.size());
                for (int i = 0; i < header->num; ++i) {
                    const auto operation =
                        std::find_if(prepared.begin(), prepared.end(),
                                     [i](const Entry& entry) { return entry.original == i; });
                    if (operation == prepared.end())
                        composed.push_back(base_cell(i));
                    else if (!operation->remove) {
                        composed.push_back(operation->scratch.data());
                        ++outcome.updated_rows;
                    } else
                        ++outcome.removed_rows;
                }
                for (const auto& entry : prepared)
                    if (entry.original < 0 && !entry.remove) {
                        composed.push_back(entry.scratch.data());
                        ++outcome.added_rows;
                        added += (added.empty() ? "" : ", ") + entry.row;
                    }
                if (composed.size() > static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max()))
                    throw std::runtime_error("message count exceeds native int32 capacity");
                auto replacement_values =
                    values.scratch_array(structure, static_cast<std::int32_t>(composed.size()));
                for (std::size_t i = 0; i < composed.size(); ++i) {
                    values.copy(structure, static_cast<std::uint8_t*>(replacement_values.data()) + i * stride,
                                composed[i]);
                    ++array_copies;
                }
                unchanged();
                for (int i = 0; i < header->num; ++i)
                    original_unchanged(i);
                StringHeader replacement{static_cast<char16_t*>(replacement_values.data()),
                                         static_cast<std::int32_t>(composed.size()),
                                         static_cast<std::int32_t>(composed.size())};
                mutation_started = true;
                replacement_values.quarantine();
                if (!write_bytes(header_address, &replacement, sizeof(replacement)))
                    throw std::runtime_error("message array header publication outcome unknown");
                const auto observed = read<StringHeader>(bindings, header_address);
                if (!observed || observed->data != replacement.data || observed->num != replacement.num ||
                    observed->max != replacement.max)
                    throw std::runtime_error("message array header readback failed");
                for (std::size_t i = 0; i < composed.size(); ++i)
                    if (!values.identical(structure,
                                          reinterpret_cast<std::uint8_t*>(observed->data) + i * stride,
                                          composed[i]))
                        throw std::runtime_error("message array entry readback failed");
                replacement_values.release();
                values.retire_array(structure, header->data, header->num, old_allocator);
            }
            for (auto& entry : prepared)
                entry.scratch.cleanup();
            for (auto& [i, value] : baseline) {
                (void)i;
                value.cleanup();
            }
            retained.cleanup();
            for (const auto& refusal : refused)
                publication.log("ERROR", "MESSAGE source asset=" + asset + " " + refusal);
            outcome.state = IF_TBCR_APPLIED;
            publication.table_observed(
                asset, outcome,
                (added.empty() ? std::string{} : "added labels: " + added + "; ") +
                    std::to_string(refused.size()) + " labels refused; fresh ScriptMessage load; " +
                    (membership_changed ? "engine-owned array membership publication"
                                        : "engine-owned touched whole-entry publication") +
                    "; source_copies=" + std::to_string(baseline.size()) + " retained_copies=" +
                    std::to_string(retained_copies) + " staged_copies=" + std::to_string(staged_copies) +
                    " expected_copies=" + std::to_string(expected_copies) +
                    " live_copies=" + std::to_string(live_copies) +
                    " array_copies=" + std::to_string(array_copies) + "; elapsed_us=" +
                    std::to_string(std::chrono::duration_cast<std::chrono::microseconds>(
                                       std::chrono::steady_clock::now() - started)
                                       .count()));
        } catch (const std::exception& error) {
            const bool unknown = mutation_started || values.unknown_events() != unknown_before;
            if (unknown && source_identity)
                quarantined.insert_or_assign(object, *source_identity);
            outcome.state = unknown ? IF_TBCR_OUTCOME_UNKNOWN : IF_TBCR_REJECTED;
            outcome.error = unknown ? IF_WRITE_FAILED : IF_INVALID_ARGUMENT;
            publication.table_observed(asset, outcome, error.what());
        }
    }

    void observe_cpp(void* object) noexcept {
        try {
            std::unique_lock lock(mutex, std::try_to_lock);
            if (!lock.owns_lock() || !active.insert(object).second)
                return;
            struct Guard {
                std::set<void*>& values;
                void* item;
                ~Guard() { values.erase(item); }
            } guard{active, object};
            apply(object);
        } catch (const std::exception& error) {
            log_line("WARN", std::string("MESSAGE source publication unavailable: ") + error.what());
        } catch (...) {
            log_line("WARN", "MESSAGE source publication fault; no retry");
        }
    }
};

MessageDefinitions::MessageDefinitions(ReflectionBindings& bindings, ValueOperations& operations,
                                       EngineAllocator& allocator, PublicationContext& publication,
                                       ManagedValueBridge::Log log)
    : impl_(std::make_unique<Impl>(bindings, operations, allocator, publication, std::move(log))) {}
MessageDefinitions::~MessageDefinitions() = default;
void MessageDefinitions::observe(void* object) noexcept {
    impl_->observe_cpp(object);
}

}
