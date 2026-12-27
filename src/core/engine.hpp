#pragma once

#include "core/provider.hpp"
#include <chrono>
#include <functional>
#include <optional>

namespace infinifusion::core {

using OwnerToken = std::uint64_t;

struct OwnerInfo {
    std::string id;
    std::string display_name;
    std::int32_t priority = 0;
    std::string ordering_key;
};

enum class DriftPolicy { PreserveExternalChange, PersistentOverlay };
enum class RestorePolicy { Required, NoRestore };
enum class OperationState {
    Accepted,
    WaitingForRuntime,
    WaitingForTarget,
    Prepared,
    Applied,
    AlreadyEffective,
    Shadowed,
    Rejected,
    Drifted,
    Removing,
    Removed,
    RestoreFailed,
    TargetExpired,
    Cancelled,
    Faulted,
    OutcomeUnknown
};
std::string_view to_string(OperationState) noexcept;

struct Assignment {
    ResourceLocator locator;
    Shared<PropertyPath> path;
    Value value;
    Shared<Value> expected_original;
    DriftPolicy drift_policy = DriftPolicy::PreserveExternalChange;
    RestorePolicy restore_policy = RestorePolicy::Required;
    SharedText label;
    SharedText lasts;
};
bool same_assignment(const Assignment&, const Assignment&);

struct PatchSet {
    std::string id;
    std::uint64_t revision = 0;
    std::int64_t order = 0;
    std::vector<Assignment> assignments;
};

struct RequestReceipt {
    std::uint64_t request_id = 0;
    std::uint64_t revision = 0;
};

struct Outcome {
    OperationState state = OperationState::Accepted;
    Error error;
    TargetIdentity identity;
    OwnerToken effective_owner = 0;
    bool baseline_restore_skipped = false;
    bool drift_detected = false;
    bool operator==(const Outcome&) const = default;
};

struct OperationResult : Outcome {
    std::shared_ptr<const PatchSet> set;
    std::size_t index = 0;
    const Assignment& assignment() const { return set->assignments[index]; }
};

struct RequestStatus {
    RequestReceipt receipt;
    OwnerToken owner = 0;
    std::string owner_id;
    std::vector<OperationResult> operations;
    bool observed = false;
    bool settled = false;
    std::size_t pending_count = 0;
    std::size_t rejected_count = 0;
};

struct InEffect {
    const OwnerInfo* owner;
    const Assignment* assignment;
    std::uint64_t request_id;
    std::uint64_t operation_index;
};

struct ReconcileReport {
    std::size_t active_operations = 0;
    std::size_t processed_operations = 0;
    std::size_t provider_calls = 0;
    std::size_t journal_bytes = 0;
    std::size_t expired_journal_bytes = 0;
    std::uint64_t elapsed_us = 0;
    std::uint64_t bind_us = 0;
    std::uint64_t prepare_us = 0;

    std::uint64_t read_us = 0, validate_us = 0, write_us = 0;
    bool unfinished = false;
    ReconcileReport& operator+=(const ReconcileReport& next);
};

class Engine {
public:
    Engine();
    ~Engine();
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;
    Error add_provider(std::shared_ptr<Provider>);
    Result<OwnerToken> register_owner(OwnerInfo);
    Result<RequestReceipt> replace_set(OwnerToken, PatchSet);
    Result<RequestReceipt> remove_set(OwnerToken, std::string_view set_id);
    Result<RequestReceipt> disable_owner(OwnerToken);

    const PatchSet* set(OwnerToken, std::string_view set_id) const;
    Result<ReadResult> read(OwnerToken, const ResourceLocator&, const PropertyPath&);

    const RequestStatus* status(std::uint64_t request_id) const;

    std::vector<std::uint64_t> take_changed();

    void release_request(std::uint64_t request_id);

    Error resume(OwnerToken, std::string_view set_id, std::uint64_t revision, std::size_t operation_index,
                 const Value& observed_external);

    void notify_target(std::string_view provider, std::string_view target);

    void end(std::string_view provider, const std::function<bool(const Assignment&)>& over);

    using Why = std::function<std::optional<Error>(const OwnerInfo&, const Assignment&)>;
    bool refuse(std::string_view provider, std::string_view target, const Why& why);
    bool readmit(std::string_view provider, std::string_view target);

    std::vector<std::string> targets(std::string_view provider) const;

    std::vector<InEffect> in_effect(std::string_view provider, std::string_view target) const;

    ReconcileReport reconcile(
        std::span<const std::string_view> providers = {},
        std::chrono::steady_clock::time_point deadline = (std::chrono::steady_clock::time_point::max)());

    ReconcileReport reconcile_target(std::string_view provider, std::string_view target);

    bool retry(std::span<const std::string_view> providers);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}
