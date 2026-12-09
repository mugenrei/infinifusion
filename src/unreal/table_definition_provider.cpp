#include "unreal/table_definition_provider.hpp"

#include "core/table_patch.hpp"
#include "unreal/engine_allocator.hpp"
#include "unreal/engine_bindings.hpp"
#include "unreal/managed_value_bridge.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/publication_context.hpp"
#include "unreal/sparse_containers.hpp"
#include "unreal/value_operations.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <map>
#include <mutex>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>
#include <vector>

namespace infinifusion::unreal {
namespace {

template <class T>
std::optional<T> read_at(const ReflectionBindings& bindings, const void* base,
                         std::ptrdiff_t offset) noexcept {
    if (!base || offset < 0 ||
        static_cast<std::uint64_t>(offset) >
            std::numeric_limits<std::uintptr_t>::max() - reinterpret_cast<std::uintptr_t>(base))
        return std::nullopt;
    T result{};
    auto* address = reinterpret_cast<const void*>(reinterpret_cast<std::uintptr_t>(base) +
                                                  static_cast<std::uintptr_t>(offset));
    auto bytes = std::span<std::byte>(reinterpret_cast<std::byte*>(&result), sizeof(result));
    if (!bindings.read_memory(address, bytes))
        return std::nullopt;
    return result;
}

constexpr std::uint32_t kInvalidObjectFlags =
    0x10u | 0x200u | 0x400u | 0x4000u | 0x8000u | 0x10000u | 0x20000u | 0x08000000u;
constexpr std::uint32_t kInvalidInternalFlags = (1u << 28) | (1u << 29) | (1u << 31);
constexpr std::uint32_t kAsyncInternalFlag = 1u << 26;
constexpr std::uint32_t kAsyncLoadingInternalFlag = 1u << 27;
constexpr std::uint32_t kNeedPostLoadObjectFlag = 0x1000u;
constexpr std::uint32_t kWasLoadedObjectFlag = 0x80000u;

struct Identity {
    void* object{};
    void* registry{};
    void* klass{};
    void* outer{};
    Name name{};
    std::int32_t index{-1};
    std::int32_t serial{-1};
    std::uint32_t flags{};
    std::uint32_t slot_flags{};
};

std::optional<Identity> certify_identity(ReflectionBindings& bindings, void* object, bool loading,
                                         std::string* rejection = nullptr) {
    if (!object)
        return std::nullopt;
    const auto registry = bindings.registry();
    if (!registry || !registry->header.objects || registry->header.num_elements < 0 ||
        registry->header.max_elements < registry->header.num_elements || registry->header.num_chunks <= 0 ||
        registry->header.max_chunks < registry->header.num_chunks ||
        registry->chunks.size() != static_cast<std::size_t>(registry->header.num_chunks))
        return std::nullopt;
    const auto record = bindings.object(object);
    if (!record || record->index < 0 || record->index >= registry->header.num_elements || !record->klass)
        return std::nullopt;
    const auto slot = bindings.slot(*registry, record->index);
    if (!slot || slot->object != object)
        return std::nullopt;

    const bool serialized = (record->flags & kWasLoadedObjectFlag) != 0;
    if (record->flags & kInvalidObjectFlags ||
        (loading && (!serialized || !(record->flags & kNeedPostLoadObjectFlag))) || slot->serial < 0 ||
        (slot->flags & kInvalidInternalFlags) ||
        ((slot->flags & kAsyncInternalFlag) && (!(slot->flags & kAsyncLoadingInternalFlag) || !serialized))) {
        if (rejection)
            *rejection =
                " flags=" + std::to_string(record->flags) + " internal=" + std::to_string(slot->flags) +
                " index=" + std::to_string(record->index) + " serial=" + std::to_string(slot->serial);
        return std::nullopt;
    }
    return Identity{object,        registry->header.objects,
                    record->klass, record->outer,
                    record->name,  record->index,
                    slot->serial,  record->flags,
                    slot->flags};
}

bool same_identity(const Identity& before, const Identity& after) noexcept {
    return before.object == after.object && before.registry == after.registry &&
           before.klass == after.klass && before.outer == after.outer && before.index == after.index &&
           before.serial == after.serial && before.name == after.name && before.flags == after.flags &&
           before.slot_flags == after.slot_flags;
}

bool is_data_table(ReflectionBindings& bindings, void* object) {
    const auto record = bindings.object(object);
    if (!record || !record->klass)
        return false;
    const auto super_offset = bindings.reflection_layout().fields.super;
    if (super_offset > static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max()))
        return false;
    std::unordered_set<void*> seen;
    auto current = record->klass;
    while (current) {
        if (!seen.insert(current).second)
            return false;
        if (object_path(bindings, current) == "/Script/Engine.DataTable")
            return true;
        const auto parent = read_at<void*>(bindings, current, static_cast<std::ptrdiff_t>(super_offset));
        if (!parent)
            return false;
        current = *parent;
    }
    return false;
}

}

struct TableDefinitions::Impl {
    ReflectionBindings& bindings;
    ManagedValueBridge values;
    PublicationContext& publication;
    std::recursive_mutex mutex;
    std::set<void*> active;
    std::map<void*, Identity> quarantined;
    std::uint64_t applications{};

    Impl(ReflectionBindings& reflection, ValueOperations& operations, EngineAllocator& allocator,
         PublicationContext& context)
        : bindings(reflection), values(reflection, operations, allocator,
                                       [&context](std::string_view level, std::string_view message) {
                                           context.log(level, message);
                                       }),
          publication(context) {}

    void recertify(const Identity& before, void* structure, const Identity& before_structure,
                   std::int32_t row_size) {
        const auto table_now = certify_identity(bindings, before.object, true);
        const auto structure_now = certify_identity(bindings, structure, false);
        if (!table_now || !same_identity(before, *table_now) || !structure_now ||
            !same_identity(before_structure, *structure_now))
            throw std::runtime_error("table source or RowStruct identity changed during staging");
        const auto& layout = bindings.reflection_layout();
        const auto current_map =
            read_at<SparseContainerHeader>(bindings, before.object, layout.table_row_map);
        if (read_at<void*>(bindings, before.object, layout.table_row_struct).value_or(nullptr) != structure ||
            read_at<std::int32_t>(bindings, structure, layout.structure_size).value_or(0) != row_size ||
            !current_map || !sparse_header_valid(*current_map))
            throw std::runtime_error("table RowStruct/RowMap layout changed during staging");
        values.validate_table(before.object);
    }

    void apply(void* object) {
        if (!bindings.on_game_thread() || !publication.ready() || !is_data_table(bindings, object))
            return;
        const auto asset = object_path(bindings, object);
        const auto all = publication.table_definitions();
        std::vector<core::TablePatchProvider::Definition> selected;
        for (const auto& definition : all)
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
        const auto unknown_before = values.unknown_events();
        try {
            source_identity = certify_identity(bindings, object, true);
            const auto& before = source_identity;
            if (!before)
                throw std::runtime_error("table source identity/load state unavailable");
            if (const auto blocked = quarantined.find(object); blocked != quarantined.end()) {
                const auto& prior = blocked->second;

                const bool new_lifetime = prior.serial > 0 && before->serial > 0 &&
                                          (prior.index != before->index || prior.serial != before->serial);
                if (!new_lifetime) {
                    outcome.state = IF_TABLE_OUTCOME_UNKNOWN;
                    outcome.error = IF_WRITE_FAILED;
                    publication.table_observed(asset, outcome,
                                               "source lifetime remains quarantined; no native retry");
                    return;
                }
                quarantined.erase(blocked);
            }
            const auto& layout = bindings.reflection_layout();
            const auto structure = read_at<void*>(bindings, object, layout.table_row_struct);
            if (!structure || !*structure)
                throw std::runtime_error("table RowStruct unavailable");
            std::string structure_rejection;
            const auto before_structure = certify_identity(bindings, *structure, false, &structure_rejection);
            if (!before_structure)
                throw std::runtime_error("table RowStruct identity unavailable" + structure_rejection);
            const auto map = read_at<SparseContainerHeader>(bindings, object, layout.table_row_map);
            if (!map || !sparse_header_valid(*map))
                throw std::runtime_error("table RowMap invalid");
            const auto size = read_at<std::int32_t>(bindings, *structure, layout.structure_size).value_or(0);
            if (size <= 0)
                throw std::runtime_error("table row size invalid");
            const auto row_path = object_path(bindings, *structure);
            if (row_path.empty())
                throw std::runtime_error("table RowStruct path unavailable");
            values.validate_table(object);

            struct Original {
                std::string row;
                Name key{};
                void* pointer{};
                ManagedValueBridge::Scratch storage;
            };
            std::vector<Original> originals;
            originals.reserve(selected.size() * 2);
            const auto remember = [&](const std::string& row, Name key, void* pointer) {
                for (const auto& prior : originals)
                    if (prior.key == key)
                        return;
                Original original;
                original.row = row;
                original.key = key;
                original.pointer = pointer;
                if (pointer)
                    original.storage = values.scratch(*structure, pointer);
                originals.push_back(std::move(original));
            };
            const auto recertify_source = [&] {
                recertify(*before, *structure, *before_structure, size);
            };
            struct Prepared {
                Name key{};
                bool remove{}, existed{};
                std::string row;
                ManagedValueBridge::Scratch storage;
            };
            std::vector<Prepared> staged;
            staged.reserve(selected.size());

            std::vector<std::string> refused;
            std::string added;

            for (const auto& definition : selected) {
                for (const auto& guard : definition.guards)
                    if (guard != row_path)
                        throw std::runtime_error("RowStruct guard mismatch row=" + definition.row);
                const auto key = values.make_name(definition.row);
                auto* existing = find_row(bindings, object, definition.row, key);
                const bool remove = definition.operation == "remove";
                if (remove && !definition.fields.empty())
                    throw std::runtime_error("remove row cannot import fields");
                remember(definition.row, key, existing);
                if (!definition.expected_fields.empty() &&
                    (!existing ||
                     !values.matches_expected(*structure, existing, definition.expected_fields, object))) {
                    refused.push_back("row " + definition.row +
                                      (existing ? " refused: the loaded row does not hold the expected values"
                                                : " refused: the row is missing, so its expected values fail"));
                    continue;
                }

                const void* source = existing;
                if (definition.operation.starts_with("clone:")) {
                    const auto source_name = definition.operation.substr(6);
                    const auto source_key = values.make_name(source_name);
                    source = find_row(bindings, object, source_name, source_key);
                    remember(source_name, source_key, const_cast<void*>(source));
                    if (!source)
                        throw std::runtime_error("clone source missing row=" + definition.row);
                } else if (definition.operation == "update" && !existing) {
                    refused.push_back("row " + definition.row + " refused: update of a row the table does not have");
                    continue;
                } else if (definition.operation != "update" && definition.operation != "upsert" && !remove) {
                    throw std::runtime_error("unknown row operation: " + definition.operation);
                }
                for (const auto& prior : staged)
                    if (prior.key == key)
                        throw std::runtime_error(
                            "row spellings alias one FName outside logical ownership normalization: " +
                            definition.row);

                Prepared prepared;
                prepared.key = key;
                prepared.remove = remove;
                prepared.existed = existing != nullptr;
                prepared.row = definition.row;
                if (!remove) {
                    prepared.storage = values.scratch(*structure, source);
                    for (const auto& [field_name, field_text] : definition.fields) {
                        const auto text = publication.field_text(asset, definition.row, field_name, field_text);
                        if (!text)
                            continue;
                        auto* field = values.field(*structure, field_name);
                        if (!field)
                            throw std::runtime_error("row=" + definition.row +
                                                     " reflected field missing: " + field_name);
                        const auto info = bindings.property(field);
                        if (info.address != field || info.offset < 0 || info.offset >= size ||
                            info.array_dim <= 0 || info.element_size <= 0 ||
                            static_cast<std::uint64_t>(info.element_size) *
                                    static_cast<std::uint64_t>(info.array_dim) >
                                static_cast<std::uint64_t>(size - info.offset))
                            throw std::runtime_error("row field layout invalid: " + field_name);
                        values.import(field, *text,
                                      static_cast<std::uint8_t*>(prepared.storage.data()) + info.offset,
                                      object);
                        ++outcome.imported_fields;
                    }
                }
                staged.push_back(std::move(prepared));
            }

            recertify_source();
            for (const auto& original : originals) {
                const auto current = find_row(bindings, object, original.row, original.key);
                if (current != original.pointer ||
                    (current && !values.identical(*structure, current, original.storage.data())))
                    throw std::runtime_error("table original row changed during staging: " + original.row);
            }
            for (auto& prepared : staged) {
                recertify_source();
                const auto original =
                    std::find_if(originals.begin(), originals.end(),
                                 [&](const Original& row) { return row.key == prepared.key; });
                const auto current = find_row(bindings, object, prepared.row, prepared.key);
                if (original == originals.end() || current != original->pointer ||
                    (current && !values.identical(*structure, current, original->storage.data())))
                    throw std::runtime_error("table target changed before mutation: " + prepared.row);
                if (prepared.remove) {
                    if (prepared.existed) {
                        mutation_started = true;
                        values.remove_row(object, prepared.key);
                        ++outcome.removed_rows;
                    }
                    if (find_row(bindings, object, prepared.row, prepared.key))
                        throw std::runtime_error("row removal readback failed: " + prepared.row);
                } else {
                    mutation_started = true;
                    values.add_row(object, prepared.key, prepared.storage.data());
                    const auto* published = find_row(bindings, object, prepared.row, prepared.key);
                    if (!published || !values.identical(*structure, published, prepared.storage.data()))
                        throw std::runtime_error("row publication value readback failed: " + prepared.row);
                    if (prepared.existed)
                        ++outcome.updated_rows;
                    else {
                        ++outcome.added_rows;
                        added += (added.empty() ? "" : ", ") + prepared.row;
                    }
                }
            }
            for (auto& prepared : staged)
                prepared.storage.cleanup();
            for (auto& original : originals)
                original.storage.cleanup();
            for (const auto& refusal : refused)
                publication.log("ERROR", "TABLE source asset=" + asset + " " + refusal);
            outcome.state = IF_TABLE_APPLIED;
            publication.table_observed(
                asset, outcome,
                (added.empty() ? std::string{} : "added rows: " + added + "; ") +
                    std::to_string(refused.size()) + " rows refused; fresh load; staged imports and row "
                "membership verified; row_struct_flags=" +
                    std::to_string(before_structure->flags) +
                    " internal=" + std::to_string(before_structure->slot_flags) + "; elapsed_us=" +
                    std::to_string(std::chrono::duration_cast<std::chrono::microseconds>(
                                       std::chrono::steady_clock::now() - started)
                                       .count()));
        } catch (const std::exception& error) {
            const bool unknown = mutation_started || values.unknown_events() != unknown_before;
            if (unknown && source_identity)
                quarantined.insert_or_assign(object, *source_identity);
            outcome.state = unknown ? IF_TABLE_OUTCOME_UNKNOWN : IF_TABLE_REJECTED;
            outcome.error = unknown ? IF_WRITE_FAILED : IF_INVALID_ARGUMENT;
            publication.table_observed(asset, outcome, error.what());
        }
    }

    void observe_cpp(void* object) noexcept {
        try {
            std::unique_lock lock(mutex, std::try_to_lock);
            if (!lock.owns_lock() || !object || active.contains(object))
                return;
            active.insert(object);
            struct ActiveGuard {
                std::set<void*>& set;
                void* object;
                ~ActiveGuard() { set.erase(object); }
            } guard{active, object};
            apply(object);
        } catch (const std::exception& error) {
            publication.log("WARN", std::string("TABLE source publication unavailable: ") + error.what());
        } catch (...) {
            publication.log("WARN", "TABLE source publication exception; no callback retry");
        }
    }
};

TableDefinitions::TableDefinitions(ReflectionBindings& bindings, ValueOperations& operations,
                                   EngineAllocator& allocator, PublicationContext& publication)
    : impl_(std::make_unique<Impl>(bindings, operations, allocator, publication)) {}

TableDefinitions::~TableDefinitions() = default;

void TableDefinitions::observe(void* object) noexcept {
    impl_->observe_cpp(object);
}

}
