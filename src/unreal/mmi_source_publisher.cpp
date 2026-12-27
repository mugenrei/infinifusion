#include "unreal/mmi_source_publisher.hpp"

#include "platform/services.hpp"
#include "unreal/asset_publication.hpp"
#include "unreal/engine_allocator.hpp"
#include "unreal/engine_bindings.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/object_operations.hpp"
#include "unreal/publication_context.hpp"
#include "unreal/property_path.hpp"
#include "unreal/tbcr_materializer.hpp"

#include <chrono>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_set>
#include <utility>

namespace infinifusion::unreal {
namespace {

constexpr std::uint32_t native_rooted = 1u << 25 | 1u << 30;

std::int32_t payload_offset(ReflectionBindings& bindings, void* klass) {
    std::string reason;
    auto* const field = match_property(bindings, klass, "MyFmtData", reason);
    if (!field)
        throw std::runtime_error("the asset has no MyFmtData: " + reason);
    const auto info = bindings.property(field);
    auto* const inner =
        platform::safe_read_at<void*>(field, bindings.reflection_layout().property_inner).value_or(nullptr);
    const auto element = inner ? bindings.property(inner) : PropertyMetadata{};
    if (info.type != "ArrayProperty" || info.offset < 0 || info.array_dim != 1 ||
        info.element_size != static_cast<std::int32_t>(sizeof(TbcrBufferHeader)) ||
        element.type != "ByteProperty" || element.element_size != 1 || element.array_dim != 1)
        throw std::runtime_error("the asset's MyFmtData is not a list of bytes");
    return info.offset;
}

}

struct MmiSourcePublisher::Impl {
    ReflectionBindings& bindings;
    EngineAllocator& allocator;
    ObjectOperations& serials;
    PublicationContext& publication;
    TbcrSourceMaterializer materializer;
    std::set<void*> active;

    std::unordered_set<void*> serial_quarantined;
    std::uint64_t applications{};
    Published published;
    Counted counted;

    Impl(ReflectionBindings& b, EngineAllocator& a, ObjectOperations& s, PublicationContext& p)
        : bindings(b), allocator(a), serials(s), publication(p) {}

    void admit_serial(void* object) {
        const auto before = identify(bindings, object, AssetState::Loading);
        if (!before || before->serial > 0)
            return;
        if (serial_quarantined.contains(object))
            throw std::runtime_error("MMI source serial call faulted earlier; no native retry");
        const auto outcome = serials.assign(object, before->index);
        if (!outcome.entered)
            return;
        auto expected = before.value();
        expected.serial = outcome.serial;
        const auto after = identify(bindings, object, AssetState::Loading);
        if (!outcome.returned || outcome.index != before->index || outcome.serial <= 0 || !after ||
            after.value() != expected) {
            serial_quarantined.insert(object);
            throw std::runtime_error("MMI source serial admission outcome unknown");
        }
    }

    void report(std::string_view path, IF_TbcrState state, std::string_view message,
                std::span<const core::Refusal> refused = {}) noexcept {
        try {
            publication.tbcr_observed(path, state, message, refused);
        } catch (...) {
            publication.log("WARN", "TBCR observation could not be committed to the host");
        }
    }

    std::vector<std::uint32_t> record_counts(void* object, void* klass) {
        const auto header = platform::safe_read_at<TbcrBufferHeader>(object, payload_offset(bindings, klass));
        if (!header || !header->data || header->num < 12 || header->max < header->num)
            throw std::runtime_error("the asset holds no TBCR data");
        tbcr::Bytes bytes(static_cast<std::size_t>(header->num));
        if (!platform::safe_copy(header->data, bytes.data(), bytes.size()))
            throw std::runtime_error("the asset's TBCR data cannot be read");
        const auto document = tbcr::Document::parse(bytes);
        std::vector<std::uint32_t> counts;
        for (const auto& section : document.sections())
            counts.push_back(section.record_count);
        return counts;
    }

    TbcrPublication apply(void* object, bool fresh_source) {
        if (!publication.ready() || !bindings.mmi_postload_certified(object))
            return TbcrPublication::Unchanged;
        const auto record = bindings.object(object);
        auto* const asset_class =
            record ? base_class(bindings, record->klass, "/Script/Project.MMIAsset") : nullptr;
        const auto class_record = asset_class ? bindings.object(asset_class) : std::nullopt;
        const auto registry = bindings.registry();
        const auto class_slot =
            class_record && registry ? bindings.slot(*registry, class_record->index) : std::nullopt;
        if (!class_slot || class_slot->object != asset_class ||
            (class_slot->flags & native_rooted) != native_rooted)
            return TbcrPublication::Unchanged;

        const auto path = object_path(bindings, object);
        if (path.empty())
            return TbcrPublication::Unchanged;
        constexpr std::string_view service = "smtvv.tbcr";
        publication.begin(service, path);
        auto definitions = publication.tbcr_definitions(path);
        if (definitions.empty() && !materializer.has_projection(path)) {
            if (fresh_source && counted && counted(path))
                published(path, record_counts(object, record->klass));
            return TbcrPublication::Unchanged;
        }

        IF_TbcrState outcome{};
        outcome.size = sizeof(outcome);
        outcome.application = ++applications;
        TbcrMaterialization materialization;
        const auto copy_materialization = [&]() noexcept {
            outcome.before_bytes = materialization.before_bytes;
            outcome.after_bytes = materialization.after_bytes;
            outcome.update_records = materialization.update_records;
            outcome.append_records = materialization.append_records;
        };

        try {
            if (fresh_source)
                admit_serial(object);
            const auto state = fresh_source ? AssetState::Loading : AssetState::Loaded;
            const auto identity = identify(bindings, object, state);
            if (!identity)
                throw std::runtime_error("the asset cannot be changed: " + identity.error().message);
            auto* const header_address =
                static_cast<std::uint8_t*>(object) + payload_offset(bindings, record->klass);
            const auto header = platform::safe_read<TbcrBufferHeader>(header_address);
            if (!header || !header->data || header->num < 12 || header->max < header->num)
                throw std::runtime_error("the asset holds no TBCR data");

            const auto valid_identity = [&]() noexcept {
                try {
                    const auto now = identify(bindings, object, state);
                    return now && now.value() == identity.value() && bindings.mmi_postload_certified(object);
                } catch (...) {
                    return false;
                }
            };
            EngineAllocator::Certificate certificate;
            auto access = TbcrMaterializerAccess{
                valid_identity,
                [&](TbcrBufferHeader& output) noexcept {
                    const auto current = platform::safe_read<TbcrBufferHeader>(header_address);
                    if (!current)
                        return false;
                    output = *current;
                    return true;
                },
                [&](void* pointer, std::span<std::uint8_t> bytes) noexcept {
                    return platform::safe_copy(pointer, bytes.data(), bytes.size());
                },
                [&](void* pointer, std::span<const std::uint8_t> bytes) noexcept {
                    return platform::write_bytes_safely(pointer, bytes.data(), bytes.size());
                },
                [&](void* pointer, std::size_t count) noexcept {
                    return platform::is_writable_range(pointer, count);
                },
                [&]() noexcept {
                    return valid_identity() &&
                           platform::is_writable_range(header_address, sizeof(TbcrBufferHeader)) &&
                           allocator.certify(certificate);
                },
                [&](std::size_t count, void** pointer) noexcept {
                    return valid_identity() && allocator.unchanged(certificate) &&
                           allocator.resize(certificate, nullptr, count, pointer);
                },
                [&](void* pointer) noexcept {
                    if (!valid_identity() || !allocator.unchanged(certificate))
                        return false;
                    void* released{};
                    return allocator.resize(certificate, pointer, 0, &released) && !released;
                },
                [&](const TbcrBufferHeader& value) noexcept {
                    return valid_identity() &&
                           platform::write_bytes_safely(
                               header_address, reinterpret_cast<const std::uint8_t*>(&value), sizeof(value));
                }};
            const TbcrSourceIdentity source_identity{reinterpret_cast<std::uintptr_t>(object),
                                                     reinterpret_cast<std::uintptr_t>(identity->outer),
                                                     identity->index,
                                                     identity->serial,
                                                     identity->name.comparison_index,
                                                     identity->name.number};
            const auto started = std::chrono::steady_clock::now();
            const auto result = materializer.apply(
                path, source_identity, reinterpret_cast<std::uintptr_t>(header->data), fresh_source, *header,
                definitions, access, materialization,
                [&](const auto& definition, std::uint32_t entry, std::span<std::uint8_t> bytes) {
                    return publication.change_record(definition, entry, bytes);
                },
                [&](std::span<const core::Refusal> refused)
                    -> std::optional<std::span<const core::TbcrPatchProvider::Definition>> {
                    if (!publication.refuse(service, path, refused))
                        return std::nullopt;
                    return definitions = publication.tbcr_definitions(path);
                });
            copy_materialization();

            if (result == TbcrPublication::RecoveryUncertain) {
                publication.log("ERROR", "TBCR source/header recovery uncertain asset=" + path);
                return TbcrPublication::RecoveryUncertain;
            }
            if (result == TbcrPublication::Rejected || result == TbcrPublication::Recovered) {
                outcome.state = materialization.cleanup_certain ? IF_TBCR_REJECTED : IF_TBCR_OUTCOME_UNKNOWN;
                outcome.error = IF_WRITE_FAILED;
                report(path, outcome,
                       result == TbcrPublication::Recovered
                           ? "publication failed; source recovered"
                           : "publication rejected; source unchanged; allocation cleanup may be uncertain");
                return result;
            }

            const auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
                                     std::chrono::steady_clock::now() - started)
                                     .count();
            outcome.state = materialization.cleanup_certain ? IF_TBCR_APPLIED : IF_TBCR_OUTCOME_UNKNOWN;
            outcome.error = materialization.cleanup_certain ? IF_OK : IF_WRITE_FAILED;
            report(path, outcome,
                   result == TbcrPublication::Unchanged ? "source already matches current definitions"
                   : materialization.cleanup_certain
                       ? "source published with matched readback before consumer"
                       : "source published; old allocation retirement uncertain",
                   materialization.refused);
            publication.log(
                materialization.cleanup_certain ? "DEBUG" : "WARN",
                "TBCR source asset=" + path + " phase=" + (fresh_source ? "PostLoad" : "before-parser") +
                    " application=" + std::to_string(outcome.application) +
                    " updates=" + std::to_string(outcome.update_records) +
                    " appends=" + std::to_string(outcome.append_records) + " bytes=" +
                    std::to_string(outcome.before_bytes) + "->" + std::to_string(outcome.after_bytes) +
                    " before_hash=" + std::to_string(materialization.before_hash) + " after_hash=" +
                    std::to_string(materialization.after_hash) + " elapsed_us=" + std::to_string(elapsed) +
                    " readback=" + (result == TbcrPublication::Unchanged ? "unchanged" : "matched"));
            if (published && materialization.cleanup_certain)
                published(path, materialization.table_records);
            return result;
        } catch (const std::exception& error) {
            copy_materialization();
            outcome.state = materialization.source_published ? IF_TBCR_OUTCOME_UNKNOWN : IF_TBCR_REJECTED;
            outcome.error = materialization.source_published ? IF_WRITE_FAILED : IF_GUARD_MISMATCH;
            report(path, outcome, error.what());
            return materialization.source_published ? TbcrPublication::RecoveryUncertain
                                                    : TbcrPublication::Rejected;
        }
    }
};

MmiSourcePublisher::MmiSourcePublisher(ReflectionBindings& bindings, EngineAllocator& allocator,
                                       ObjectOperations& serials, PublicationContext& publication)
    : impl_(std::make_unique<Impl>(bindings, allocator, serials, publication)) {}

MmiSourcePublisher::~MmiSourcePublisher() = default;

void MmiSourcePublisher::on_published(Published listener, Counted counted) {
    impl_->published = std::move(listener);
    impl_->counted = std::move(counted);
}

TbcrPublication MmiSourcePublisher::observe(void* object, bool fresh_source) noexcept {
    if (!object || !impl_->bindings.on_game_thread())
        return TbcrPublication::Unchanged;
    try {
        const InUse use(impl_->active, object);
        return use ? impl_->apply(object, fresh_source) : TbcrPublication::Unchanged;
    } catch (const std::exception& error) {
        impl_->publication.log("WARN",
                               std::string("An MMI asset's definitions could not be used: ") + error.what());
    } catch (...) {
        impl_->publication.log("WARN", "An MMI asset's definitions could not be used: a fault in the engine");
    }
    return TbcrPublication::Rejected;
}

}
