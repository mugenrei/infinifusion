#include "unreal/mmi_source_publisher.hpp"

#include "platform/services.hpp"
#include "unreal/engine_allocator.hpp"
#include "unreal/engine_bindings.hpp"
#include "unreal/object_discovery.hpp"
#include "unreal/object_serial.hpp"
#include "unreal/publication_context.hpp"
#include "unreal/property_chain.hpp"
#include "unreal/property_path.hpp"
#include "unreal/tbcr_materializer.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstring>
#include <limits>
#include <mutex>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_set>
#include <utility>

namespace infinifusion::unreal {
namespace {

constexpr std::uint32_t kInvalidObjectFlags =
    0x200u | 0x400u | 0x4000u | 0x8000u | 0x10000u | 0x20000u | 0x08000000u;
constexpr std::uint32_t kInvalidInternalFlags = (1u << 28) | (1u << 29) | (1u << 31);
constexpr std::uint32_t kGarbageInternalFlag = 1u << 26;
constexpr std::uint32_t kAsyncLoadingInternalFlag = 1u << 27;
constexpr std::uint32_t kAsyncObjectFlag = 0x1000u;
constexpr std::uint32_t kWasLoadedObjectFlag = 0x00080000u;
constexpr std::uint32_t kRootedNativeClassFlags = (1u << 25) | (1u << 30);

template <class T> std::optional<T> read(const ReflectionBindings& bindings, const void* address) noexcept {
    static_assert(std::is_trivially_copyable_v<T>);
    if (!address)
        return std::nullopt;
    T result{};
    if (!bindings.read_memory(address, std::as_writable_bytes(std::span<T>(&result, 1))))
        return std::nullopt;
    return result;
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

std::optional<void*> address_at(void* base, std::ptrdiff_t offset) noexcept {
    if (!base || offset < 0)
        return std::nullopt;
    const auto address = reinterpret_cast<std::uintptr_t>(base);
    const auto delta = static_cast<std::uintptr_t>(offset);
    if (delta > std::numeric_limits<std::uintptr_t>::max() - address)
        return std::nullopt;
    return reinterpret_cast<void*>(address + delta);
}

bool same_name(Name left, Name right) noexcept {
    return left.comparison_index == right.comparison_index && left.number == right.number;
}

struct Identity {
    void* object{};
    void* registry{};
    void* klass{};
    void* outer{};
    Name name{};
    std::int32_t index{-1};
    std::int32_t serial{-1};
    std::uint32_t object_flags{};
    std::uint32_t slot_flags{};
};

std::optional<Identity> capture_identity(ReflectionBindings& bindings, void* object, bool fresh_source,
                                         std::string* why = nullptr) {
    const auto refuse = [&](const char* reason) -> std::optional<Identity> {
        if (why)
            *why = reason;
        return std::nullopt;
    };
    if (!object)
        return refuse("no object");
    const auto registry = bindings.registry();
    const auto record = bindings.object(object);
    if (!registry || !registry->header.objects || registry->header.num_elements < 0 ||
        registry->header.max_elements < registry->header.num_elements || registry->header.num_chunks <= 0 ||
        registry->header.max_chunks < registry->header.num_chunks ||
        registry->chunks.size() != static_cast<std::size_t>(registry->header.num_chunks))
        return refuse("object registry unavailable");
    if (!record || record->index < 0 || record->index >= registry->header.num_elements || !record->klass)
        return refuse("object header unavailable");
    const auto slot = bindings.slot(*registry, record->index);
    if (!slot || slot->object != object || slot->serial < 0)
        return refuse("registry slot does not hold the object");
    if (slot->serial == 0 && !fresh_source)
        return refuse("retained source has no weak-object serial, so it cannot be told from a reused slot");
    if (fresh_source && !(record->flags & 0x1000u))
        return refuse("fresh source is not waiting for PostLoad");
    if ((slot->flags & kInvalidInternalFlags) || (record->flags & kInvalidObjectFlags) ||
        !(record->flags & kWasLoadedObjectFlag))
        return refuse("object is unreachable, being destroyed or not loaded");
    if ((slot->flags & kGarbageInternalFlag) &&
        !(fresh_source && (slot->flags & kAsyncLoadingInternalFlag) && (record->flags & kAsyncObjectFlag)))
        return refuse("object is still owned by the loading thread");
    return Identity{object,        registry->header.objects,
                    record->klass, record->outer,
                    record->name,  record->index,
                    slot->serial,  record->flags,
                    slot->flags};
}

bool same_identity(ReflectionBindings& bindings, const Identity& before, bool fresh_source) {
    const auto after = capture_identity(bindings, before.object, fresh_source);
    return after && after->registry == before.registry && after->klass == before.klass &&
           after->outer == before.outer && same_name(after->name, before.name) &&
           after->index == before.index && after->serial == before.serial &&
           after->object_flags == before.object_flags && after->slot_flags == before.slot_flags &&
           bindings.mmi_postload_certified(before.object);
}

PropertyMetadata find_field(ReflectionBindings& bindings, void* structure, std::string_view wanted) {
    PropertyMetadata result;
    bool found{};
    const auto& layout = bindings.reflection_layout();
    const bool complete = visit_property_names(structure, layout.fields, [&](void* field, const Name& name) {
        if (bindings.name(name) != wanted)
            return true;
        result = bindings.property(field);
        found = true;
        return false;
    });
    if (!complete || !found)
        throw std::runtime_error("MMI reflected MyFmtData field unavailable");
    return result;
}

PropertyMetadata require_byte_array(ReflectionBindings& bindings, void* klass) {
    auto info = find_field(bindings, klass, "MyFmtData");
    const auto& layout = bindings.reflection_layout();
    const auto inner_address = read_at<void*>(bindings, info.address, layout.property_inner);
    if (info.type != "ArrayProperty" || info.offset < 0 || info.element_size != 16 || info.array_dim != 1 ||
        !inner_address || !*inner_address)
        throw std::runtime_error("MMI MyFmtData is not the certified array property");
    const auto inner = bindings.property(*inner_address);
    if (inner.type != "ByteProperty" || inner.element_size != 1 || inner.array_dim != 1)
        throw std::runtime_error("MMI MyFmtData inner property is not a single byte");
    return info;
}

}

struct MmiSourcePublisher::Impl {
    ReflectionBindings& bindings;
    EngineAllocator& allocator;
    ObjectSerialOperation& serials;
    PublicationContext& publication;
    TbcrSourceMaterializer materializer;
    std::mutex mutex;
    std::unordered_set<void*> active;

    std::unordered_set<void*> serial_quarantined;
    std::uint64_t applications{};
    Published published;

    Impl(ReflectionBindings& b, EngineAllocator& a, ObjectSerialOperation& s, PublicationContext& p)
        : bindings(b), allocator(a), serials(s), publication(p) {}

    void admit_serial(void* object) {
        const auto before = capture_identity(bindings, object, true);
        if (!before || before->serial > 0)
            return;
        if (serial_quarantined.contains(object))
            throw std::runtime_error("MMI source serial call faulted earlier; no native retry");
        const auto outcome = serials.assign(object, before->index);
        if (!outcome.entered)
            return;
        const auto after = capture_identity(bindings, object, true);
        const bool admitted = outcome.returned && outcome.index == before->index && outcome.serial > 0 &&
                              after && after->serial == outcome.serial && after->index == before->index &&
                              after->klass == before->klass && after->outer == before->outer &&
                              same_name(after->name, before->name) &&
                              after->object_flags == before->object_flags &&
                              after->slot_flags == before->slot_flags;
        if (!admitted) {
            serial_quarantined.insert(object);
            throw std::runtime_error("MMI source serial admission outcome unknown");
        }
    }

    void report(std::string_view path, IF_TbcrState state, std::string_view message) noexcept {
        try {
            publication.tbcr_observed(path, state, message);
        } catch (...) {
            publication.log("WARN", "TBCR observation could not be committed to the host");
        }
    }

    TbcrPublication observe_cpp(void* object, bool fresh_source) {
        if (!object || !bindings.on_game_thread() || !publication.ready())
            return TbcrPublication::Unchanged;
        std::unique_lock lock(mutex, std::try_to_lock);
        if (!lock.owns_lock() || active.contains(object))
            return TbcrPublication::Unchanged;
        active.insert(object);
        struct ActiveGuard {
            std::unordered_set<void*>& active;
            void* object;
            ~ActiveGuard() { active.erase(object); }
        } guard{active, object};

        if (!bindings.mmi_postload_certified(object) ||
            !is_asset_class(bindings, object, "/Script/Project.MMIAsset"))
            return TbcrPublication::Unchanged;

        const auto record = bindings.object(object);
        if (!record || !record->klass)
            return TbcrPublication::Unchanged;
        void* base_class = record->klass;
        std::unordered_set<void*> visited;
        bool found_base{};
        while (base_class && visited.insert(base_class).second) {
            if (object_path(bindings, base_class) == "/Script/Project.MMIAsset") {
                found_base = true;
                break;
            }
            base_class =
                platform::safe_read_at<void*>(
                    base_class, static_cast<std::ptrdiff_t>(bindings.reflection_layout().fields.super))
                    .value_or(nullptr);
        }
        if (!found_base)
            return TbcrPublication::Unchanged;
        const auto class_record = bindings.object(base_class);
        const auto registry = bindings.registry();
        if (!class_record || !registry || class_record->index < 0 ||
            class_record->index >= registry->header.num_elements)
            return TbcrPublication::Unchanged;
        const auto class_slot = bindings.slot(*registry, class_record->index);
        if (!class_slot || class_slot->object != base_class ||
            (class_slot->flags & kRootedNativeClassFlags) != kRootedNativeClassFlags)
            return TbcrPublication::Unchanged;

        const auto path = object_path(bindings, object);
        if (path.empty())
            return TbcrPublication::Unchanged;
        const auto definitions = publication.tbcr_definitions();
        const bool selected = std::any_of(definitions.begin(), definitions.end(),
                                          [&](const auto& definition) { return definition.asset == path; });
        if (!selected && !materializer.has_projection(path))
            return TbcrPublication::Unchanged;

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
            std::string why;
            const auto identity = capture_identity(bindings, object, fresh_source, &why);
            if (!identity || identity->klass != record->klass || !bindings.mmi_postload_certified(object))
                throw std::runtime_error("MMI source identity/load state unavailable: " +
                                         (identity ? std::string("class or PostLoad route changed") : why));
            const auto property = require_byte_array(bindings, record->klass);
            const auto inner =
                read_at<void*>(bindings, property.address, bindings.reflection_layout().property_inner);
            const auto header_size = bindings.reflection_layout().property.extent;
            std::array<std::byte, 80> property_certificate{}, inner_certificate{};
            if (!inner || !*inner || !header_size || header_size > property_certificate.size() ||
                !bindings.read_memory(property.address, std::span(property_certificate).first(header_size)) ||
                !bindings.read_memory(*inner, std::span(inner_certificate).first(header_size)))
                throw std::runtime_error("MMI property schema certificate unreadable");
            const auto header_address = address_at(object, property.offset);
            const auto header =
                header_address ? read<TbcrBufferHeader>(bindings, *header_address) : std::nullopt;
            if (!header || !header->data || header->num < 12 || header->max < header->num)
                throw std::runtime_error("MMI MyFmtData source header unavailable");

            const auto valid_identity = [&]() noexcept {
                try {
                    if (!same_identity(bindings, *identity, fresh_source))
                        return false;
                    const auto current = require_byte_array(bindings, identity->klass);
                    const auto current_inner = read_at<void*>(bindings, current.address,
                                                              bindings.reflection_layout().property_inner);
                    std::array<std::byte, 80> current_property{}, current_element{};
                    return current.address == property.address && current.offset == property.offset &&
                           current_inner && *current_inner == *inner &&
                           bindings.read_memory(current.address,
                                                std::span(current_property).first(header_size)) &&
                           bindings.read_memory(*current_inner,
                                                std::span(current_element).first(header_size)) &&
                           current_property == property_certificate && current_element == inner_certificate;
                } catch (...) {
                    return false;
                }
            };
            EngineAllocator::Certificate certificate;
            auto access = TbcrMaterializerAccess{
                valid_identity,
                [&](TbcrBufferHeader& output) noexcept {
                    const auto current = read<TbcrBufferHeader>(bindings, *header_address);
                    if (!current)
                        return false;
                    output = *current;
                    return true;
                },
                [&](void* pointer, std::span<std::uint8_t> bytes) noexcept {
                    return bindings.read_memory(pointer, std::as_writable_bytes(bytes));
                },
                [&](void* pointer, std::span<const std::uint8_t> bytes) noexcept {
                    return platform::write_bytes_safely(pointer, bytes.data(), bytes.size());
                },
                [&](void* pointer, std::size_t count) noexcept {
                    return platform::is_writable_range(pointer, count);
                },
                [&]() noexcept {
                    return valid_identity() &&
                           platform::is_writable_range(*header_address, sizeof(TbcrBufferHeader)) &&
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
                               *header_address, reinterpret_cast<const std::uint8_t*>(&value), sizeof(value));
                }};
            const TbcrSourceIdentity source_identity{reinterpret_cast<std::uintptr_t>(object),
                                                     reinterpret_cast<std::uintptr_t>(identity->outer),
                                                     identity->index,
                                                     identity->serial,
                                                     identity->name.comparison_index,
                                                     identity->name.number};
            const auto started = std::chrono::steady_clock::now();
            const auto result =
                materializer.apply(path, source_identity, reinterpret_cast<std::uintptr_t>(header->data),
                                   fresh_source, *header, definitions, access, materialization);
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
            for (const auto& refusal : materialization.refused)
                publication.log("ERROR", "TBCR source asset=" + path + " " + refusal);
            outcome.state = materialization.cleanup_certain ? IF_TBCR_APPLIED : IF_TBCR_OUTCOME_UNKNOWN;
            outcome.error = materialization.cleanup_certain ? IF_OK : IF_WRITE_FAILED;
            report(path, outcome,
                   result == TbcrPublication::Unchanged ? "source already matches current definitions"
                   : materialization.cleanup_certain
                       ? "source published with matched readback before consumer"
                       : "source published; old allocation retirement uncertain");
            publication.log(
                materialization.cleanup_certain ? "INFO" : "WARN",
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
        } catch (...) {
            copy_materialization();
            outcome.state = materialization.source_published ? IF_TBCR_OUTCOME_UNKNOWN : IF_TBCR_REJECTED;
            outcome.error = materialization.source_published ? IF_WRITE_FAILED : IF_GUARD_MISMATCH;
            report(path, outcome, "MMI source publication preparation failed");
            return materialization.source_published ? TbcrPublication::RecoveryUncertain
                                                    : TbcrPublication::Rejected;
        }
    }
};

MmiSourcePublisher::MmiSourcePublisher(ReflectionBindings& bindings, EngineAllocator& allocator,
                                       ObjectSerialOperation& serials, PublicationContext& publication)
    : impl_(std::make_unique<Impl>(bindings, allocator, serials, publication)) {}

MmiSourcePublisher::~MmiSourcePublisher() = default;

void MmiSourcePublisher::on_published(Published listener) {
    impl_->published = std::move(listener);
}

TbcrPublication MmiSourcePublisher::observe(void* object, bool fresh_source) noexcept {
    try {
        return impl_->observe_cpp(object, fresh_source);
    } catch (...) {
        if (impl_)
            impl_->publication.log(
                "WARN", "MMI source publication boundary rejected an exception before outcome capture");
        return TbcrPublication::Rejected;
    }
}

}
