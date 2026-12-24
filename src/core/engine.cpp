#include "core/engine_state.hpp"

#include <algorithm>
#include <limits>
#include <tuple>
#include <utility>

namespace infinifusion::core {
namespace {
Error valid_path(const PropertyPath& path) {
    auto parsed = PropertyPath::parse(path.string());
    if (!parsed || parsed->segments != path.segments)
        return make_error(ErrorCode::InvalidArgument, "PropertyPath has invalid segments");
    return {};
}
bool same_locator(const ResourceLocator& a, const ResourceLocator& b) {
    return a.provider == b.provider && a.target == b.target && a.row == b.row &&
           a.class_guard == b.class_guard;
}
bool same_assignment(const Assignment& a, const Assignment& b) {
    return same_locator(a.locator, b.locator) && a.path.segments == b.path.segments && a.value == b.value &&
           a.expected_original == b.expected_original && a.drift_policy == b.drift_policy &&
           a.restore_policy == b.restore_policy;
}

bool same_content(const PatchSet& a, const PatchSet& b) {
    return a.id == b.id && a.order == b.order &&
           std::equal(a.assignments.begin(), a.assignments.end(), b.assignments.begin(), b.assignments.end(),
                      same_assignment);
}
}

std::string_view to_string(OperationState state) noexcept {
#define IF_STATE_NAME(name)                                                                                  \
    case OperationState::name:                                                                               \
        return #name
    switch (state) {
        IF_STATE_NAME(Accepted);
        IF_STATE_NAME(WaitingForRuntime);
        IF_STATE_NAME(WaitingForTarget);
        IF_STATE_NAME(Prepared);
        IF_STATE_NAME(Applied);
        IF_STATE_NAME(AlreadyEffective);
        IF_STATE_NAME(Shadowed);
        IF_STATE_NAME(Rejected);
        IF_STATE_NAME(Drifted);
        IF_STATE_NAME(Removing);
        IF_STATE_NAME(Removed);
        IF_STATE_NAME(RestoreFailed);
        IF_STATE_NAME(TargetExpired);
        IF_STATE_NAME(Cancelled);
        IF_STATE_NAME(Faulted);
        IF_STATE_NAME(OutcomeUnknown);
    }
#undef IF_STATE_NAME
    return "Unknown";
}
bool pending(OperationState state) noexcept {
    return state == OperationState::Accepted || state == OperationState::Prepared ||
           state == OperationState::WaitingForRuntime || state == OperationState::WaitingForTarget ||
           state == OperationState::Removing || state == OperationState::RestoreFailed;
}
bool mask_equal(std::span<const std::uint8_t> a, std::span<const std::uint8_t> b,
                std::span<const std::uint8_t> mask) {
    if (a.size() != b.size() || a.size() != mask.size())
        return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if ((a[i] ^ b[i]) & mask[i])
            return false;
    return true;
}
Error valid_region(const Region& region) {
    const auto width = region.byte_mask.size();
    if (region.storage_key.empty() || !width ||
        region.offset > std::numeric_limits<std::uint64_t>::max() - width)
        return make_error(ErrorCode::InvalidArgument, "Provider returned invalid region");
    if (region.whole_value) {
        if (region.byte_sequence || region.offset || width != 1 || region.byte_mask.front() != 0xFF)
            return make_error(ErrorCode::InvalidArgument, "Provider returned invalid whole-value region");
    } else if (!region.byte_sequence && (width != region.type.size || width > 8))
        return make_error(ErrorCode::InvalidArgument, "Provider returned invalid scalar region");
    return {};
}
Error valid_encoding(const Region& region, const EncodedValue& value) {
    if ((!region.whole_value && value.bytes.size() != region.byte_mask.size()) ||
        value.mask != region.byte_mask)
        return make_error(ErrorCode::InvalidArgument, "Codec/storage width or mask mismatch");
    return {};
}

bool Engine::Impl::Storage::failed() const {
    return (whole && (!whole->quarantine.ok() || whole->uncertain)) ||
           std::any_of(bytes.begin(), bytes.end(),
                       [](const auto& item) { return !item.second.quarantine.ok(); });
}
Engine::Impl::Storage& Engine::Impl::storage(Service& service, const Region& region) {
    const auto [found, added] = service.storages.try_emplace(StorageKey{region.identity, region.storage_key});
    auto& storage = found->second;
    if (added) {
        storage.service = &service;
        storage.key = &found->first;
    }
    return storage;
}
std::vector<Engine::Impl::Service*> Engine::Impl::selected(std::span<const std::string_view> providers) {
    std::vector<Service*> result;
    for (auto& [id, service] : services)
        if (providers.empty() || std::find(providers.begin(), providers.end(), id) != providers.end())
            result.push_back(&service);
    return result;
}
Result<Engine::Impl::Owner*> Engine::Impl::owner(OwnerToken token) {
    auto found = owners.find(token);
    if (found == owners.end())
        return make_error(ErrorCode::UnknownOwner, "Unknown owner token");
    if (!found->second.enabled)
        return make_error(ErrorCode::StaleToken, "Owner session was revoked");
    return &found->second;
}

Error Engine::Impl::valid_assignments(const std::vector<Assignment>& assignments) const {
    for (const auto& assignment : assignments) {
        if (!services.contains(assignment.locator.provider))
            return make_error(ErrorCode::ProviderUnknown, "Provider is not registered");
        if (assignment.locator.target.empty())
            return make_error(ErrorCode::InvalidArgument, "Resource target needs an ID");
        if (auto error = valid_path(assignment.path); !error.ok())
            return error;
        if ((assignment.drift_policy != DriftPolicy::PreserveExternalChange &&
             assignment.drift_policy != DriftPolicy::PersistentOverlay) ||
            (assignment.restore_policy != RestorePolicy::Required &&
             assignment.restore_policy != RestorePolicy::NoRestore))
            return make_error(ErrorCode::InvalidArgument, "Unknown assignment policy");
    }
    return {};
}
void Engine::Impl::set_due(Service& service, const Operation& operation) {
    auto& turn = operation.binding().turn;
    if (turn && turn < retry_turn)
        return;
    not_due(service, operation);
    turn = next_turn++;
    service.due.emplace(turn, operation);
}
void Engine::Impl::not_due(Service& service, const Operation& operation) {
    if (const auto turn = std::exchange(operation.binding().turn, 0))
        service.due.erase(turn);
}
bool Engine::Impl::retries(const Operation& operation) {
    const auto& provider = *service(operation.assignment()).provider;
    const auto state = result(operation).state;

    const bool polled =
        !provider.change_driven() || (operation.assignment().drift_policy == DriftPolicy::PersistentOverlay &&
                                      !provider.logical_definition());
    return polled || state == OperationState::Faulted || state == OperationState::TargetExpired ||
           (pending(state) && state != OperationState::WaitingForTarget);
}
void Engine::Impl::observe(RequestStatus& status) {
    if (!status.observed) {
        status.observed = true;
        touch(status);
    }
}
void Engine::Impl::summarize(RequestStatus& status) {
    std::size_t pending_count = 0, rejected_count = 0;
    for (const auto& operation : status.operations) {
        if (pending(operation.state))
            ++pending_count;
        if (operation.state == OperationState::Rejected || operation.state == OperationState::Faulted ||
            operation.state == OperationState::OutcomeUnknown)
            ++rejected_count;
    }
    const bool settled = status.observed && !pending_count;
    if (pending_count == status.pending_count && rejected_count == status.rejected_count &&
        settled == status.settled)
        return;
    status.pending_count = pending_count;
    status.rejected_count = rejected_count;
    status.settled = settled;
    touch(status);
}
RequestReceipt Engine::Impl::add_request(RequestStatus status) {
    const auto receipt = status.receipt;
    status.observed = status.operations.empty();
    touch(status);
    summarize(status);
    requests[receipt.request_id].status = std::move(status);
    return receipt;
}
void Engine::Impl::erase_released(std::unordered_map<std::uint64_t, Request>::iterator request) {
    if (request->second.released && !request->second.holders) {
        changed.erase(request->first);
        requests.erase(request);
    }
}
void Engine::Impl::drop(std::uint64_t id) {
    const auto request = requests.find(id);
    --request->second.holders;
    erase_released(request);
}
void Engine::Impl::await_removal(std::uint64_t request, std::vector<Removal::Part> parts) {
    if (parts.empty())
        return;
    for (const auto& part : parts)
        if (part.binding.storage)
            ++part.binding.storage->removals;
    ++requests.at(request).holders;
    removals.push_back({request, std::move(parts)});
}
std::vector<Engine::Impl::Removal::Part> Engine::Impl::retire(Owner& owner, Set& set) {
    auto& status = requests.at(set.request).status;
    for (auto& operation : status.operations)
        operation.state = operation.state == OperationState::Accepted ? OperationState::Cancelled
                                                                      : OperationState::Removing;
    touch(status);
    summarize(status);
    std::vector<Removal::Part> parts;
    parts.reserve(set.bindings.size());
    for (std::size_t index = 0; index < set.bindings.size(); ++index) {
        const Operation operation{&owner, &set, index};
        auto& service = this->service(operation.assignment());
        const auto target = service.targets.find(operation.assignment().locator.target);
        target->second.erase(operation);
        if (target->second.empty())
            service.targets.erase(target);
        not_due(service, operation);
        auto& binding = operation.binding();
        if (binding.storage)
            binding.storage->users.erase(operation);
        parts.push_back({&service, std::move(binding)});
    }
    active -= parts.size();
    await_removal(set.request, parts);
    drop(set.request);
    return parts;
}
void Engine::Impl::rebind(const Operation& operation, Storage& storage, const Region& region) {
    auto& binding = operation.binding();
    if (binding.storage != &storage) {
        if (binding.storage)
            binding.storage->users.erase(operation);
        storage.users.insert(operation);
        binding.storage = &storage;
    }
    binding.region = region;
}
void Engine::Impl::forget_whole(Storage& storage) {
    journal_bytes -= storage.whole->baseline.size();
    storage.whole.reset();
}
Engine::Impl::Bytes::iterator Engine::Impl::forget_byte(Storage& storage, Bytes::iterator journal) {
    --journal_bytes;
    return storage.bytes.erase(journal);
}

Engine::Engine() : impl_(std::make_unique<Impl>()) {}
Engine::~Engine() = default;

Error Engine::add_provider(std::shared_ptr<Provider> provider) {
    if (!provider || provider->id().empty())
        return make_error(ErrorCode::InvalidArgument, "Provider needs an ID");
    const auto [service, added] = impl_->services.try_emplace(std::string(provider->id()));
    if (!added)
        return make_error(ErrorCode::InvalidArgument, "Duplicate provider ID");
    service->second.provider = std::move(provider);
    return {};
}

Result<OwnerToken> Engine::register_owner(OwnerInfo info) {
    if (info.id.empty())
        return make_error(ErrorCode::InvalidArgument, "Owner needs an ID");
    if (impl_->live_ids.contains(info.id))
        return make_error(ErrorCode::DuplicateOwner, "Duplicate live owner ID");
    if (info.ordering_key.empty())
        info.ordering_key = info.id;
    if (impl_->next_owner == std::numeric_limits<OwnerToken>::max())
        return make_error(ErrorCode::LimitExceeded, "Owner token space exhausted");
    const auto token = impl_->next_owner++;
    impl_->live_ids.emplace(info.id, token);
    impl_->owners.emplace(token, Impl::Owner{token, std::move(info), true, {}, {}});
    return token;
}

Result<RequestReceipt> Engine::replace_set(OwnerToken token, PatchSet patch) {
    auto owner_result = impl_->owner(token);
    if (!owner_result)
        return owner_result.error();
    auto& owner = *owner_result.value();
    if (patch.id.empty() || !patch.revision)
        return make_error(ErrorCode::InvalidArgument, "Patch set needs an ID and nonzero revision");
    const auto existing = owner.sets.find(patch.id);
    const auto revision = owner.revisions.find(patch.id);
    if (existing != owner.sets.end() && patch.revision == existing->second.patch.revision) {

        if (same_content(existing->second.patch, patch)) {

            impl_->requests.at(existing->second.request).released = false;
            return RequestReceipt{existing->second.request, existing->second.patch.revision};
        }
        return make_error(ErrorCode::RevisionConflict, "Revision already exists with different content");
    }
    if (revision != owner.revisions.end()) {
        if (patch.revision < revision->second)
            return make_error(ErrorCode::StaleRevision, "Revision must increase monotonically");
        if (patch.revision == revision->second)
            return make_error(ErrorCode::RevisionConflict, "A removed revision cannot be resubmitted");
    }
    if (impl_->next_request == std::numeric_limits<std::uint64_t>::max())
        return make_error(ErrorCode::LimitExceeded, "Request ID space exhausted");
    if (auto error = impl_->valid_assignments(patch.assignments); !error.ok())
        return error;
    RequestStatus status;
    status.receipt = {impl_->next_request++, patch.revision};
    for (std::size_t i = 0; i < patch.assignments.size(); ++i) {
        OperationResult operation;
        operation.owner = token;
        operation.owner_id = owner.info.id;
        operation.set_id = patch.id;
        operation.operation_index = i;
        operation.label = patch.assignments[i].label;
        operation.target = patch.assignments[i].locator.provider + " " + patch.assignments[i].locator.target;
        operation.revision = patch.revision;
        operation.request_id = status.receipt.request_id;
        status.operations.push_back(std::move(operation));
    }
    if (existing != owner.sets.end())
        impl_->retire(owner, existing->second);
    const auto receipt = impl_->add_request(std::move(status));
    ++impl_->requests.at(receipt.request_id).holders;
    owner.revisions[patch.id] = patch.revision;
    auto& set = owner.sets[patch.id];
    set.bindings.assign(patch.assignments.size(), {});
    set.patch = std::move(patch);
    set.request = receipt.request_id;
    for (std::size_t index = 0; index < set.bindings.size(); ++index) {
        const Impl::Operation operation{&owner, &set, index};
        auto& service = impl_->service(operation.assignment());
        service.targets[operation.assignment().locator.target].insert(operation);
        impl_->set_due(service, operation);
    }
    impl_->active += set.bindings.size();
    return receipt;
}

Result<RequestReceipt> Engine::remove_set(OwnerToken token, std::string_view set_id) {
    auto owner_result = impl_->owner(token);
    if (!owner_result)
        return owner_result.error();
    auto& owner = *owner_result.value();
    auto found = owner.sets.find(set_id);
    if (found == owner.sets.end())
        return make_error(ErrorCode::NotFound, "Patch set not found");
    if (impl_->next_request == std::numeric_limits<std::uint64_t>::max())
        return make_error(ErrorCode::LimitExceeded, "Request ID space exhausted");
    auto status = impl_->requests.at(found->second.request).status;
    status.receipt = {impl_->next_request++, found->second.patch.revision};
    for (auto& operation : status.operations) {
        operation.request_id = status.receipt.request_id;
        operation.state = OperationState::Removing;
        operation.error = {};
    }
    auto parts = impl_->retire(owner, found->second);
    owner.sets.erase(found);
    const auto receipt = impl_->add_request(std::move(status));
    impl_->await_removal(receipt.request_id, std::move(parts));
    return receipt;
}

Result<RequestReceipt> Engine::disable_owner(OwnerToken token) {
    auto owner_result = impl_->owner(token);
    if (!owner_result)
        return owner_result.error();
    if (impl_->next_request == std::numeric_limits<std::uint64_t>::max())
        return make_error(ErrorCode::LimitExceeded, "Request ID space exhausted");
    RequestStatus status;
    status.receipt = {impl_->next_request++, 0};
    auto& owner = *owner_result.value();
    for (auto& [id, set] : owner.sets)
        impl_->retire(owner, set);

    std::vector<Impl::Removal::Part> parts;
    std::set<std::tuple<std::string, std::uint64_t, std::uint64_t>> included;
    for (const auto& prior : impl_->removals) {
        const auto& operations = impl_->requests.at(prior.request).status.operations;
        for (std::size_t i = 0; i < operations.size(); ++i) {
            const auto& operation = operations[i];
            if (operation.owner != token ||
                !included.emplace(operation.set_id, operation.revision, operation.operation_index).second)
                continue;
            status.operations.push_back(operation);
            status.operations.back().request_id = status.receipt.request_id;
            status.operations.back().state = OperationState::Removing;
            status.operations.back().error = {};
            parts.push_back(prior.parts[i]);
        }
    }
    owner.sets.clear();
    owner.revisions.clear();
    owner.enabled = false;
    impl_->live_ids.erase(owner.info.id);
    const auto receipt = impl_->add_request(std::move(status));
    impl_->await_removal(receipt.request_id, std::move(parts));
    return receipt;
}

Result<ReadResult> Engine::read(OwnerToken token, const ResourceLocator& locator, const PropertyPath& path) {
    const auto owner = impl_->owner(token);
    if (!owner)
        return owner.error();
    if (auto error = valid_path(path); !error.ok())
        return error;
    auto found = impl_->services.find(locator.provider);
    if (found == impl_->services.end())
        return make_error(ErrorCode::ProviderUnknown, "Provider is not registered");
    auto& provider = *found->second.provider;
    if (auto answer = provider.read_value(locator, path))
        return std::move(*answer);
    auto region = provider.bind_owned(locator, path, owner.value()->info.id);
    if (!region)
        return region.error();
    if (auto error = valid_region(region.value()); !error.ok())
        return error;
    if (auto error = provider.validate(region.value()); !error.ok())
        return error;
    auto bytes = provider.read(region.value());
    if (!bytes)
        return bytes.error();
    if (!region->whole_value && bytes->size() != region->byte_mask.size())
        return make_error(ErrorCode::ReadFailed, "Provider read width mismatch");
    auto value = provider.decode(region.value(), bytes.value());
    if (!value)
        return value.error();
    return ReadResult{std::move(region).value(), std::move(value).value()};
}

Result<RequestStatus> Engine::status(std::uint64_t request_id) const {
    const auto found = impl_->requests.find(request_id);
    if (found == impl_->requests.end())
        return make_error(ErrorCode::NotFound, "Request status not found");
    return found->second.status;
}

std::vector<std::uint64_t> Engine::take_changed() {
    const auto changed = std::exchange(impl_->changed, {});
    return {changed.begin(), changed.end()};
}

void Engine::release_request(std::uint64_t request_id) {
    const auto found = impl_->requests.find(request_id);
    if (found == impl_->requests.end())
        return;
    found->second.released = true;
    impl_->erase_released(found);
}

Error Engine::resume(OwnerToken token, std::string_view set_id, std::uint64_t revision, std::size_t index,
                     const Value& observed) {
    auto owner = impl_->owner(token);
    if (!owner)
        return owner.error();
    auto set = owner.value()->sets.find(set_id);
    if (set == owner.value()->sets.end())
        return make_error(ErrorCode::NotFound, "Patch set not found");
    if (set->second.patch.revision != revision)
        return make_error(ErrorCode::StaleRevision, "Resume revision mismatch");
    if (index >= set->second.patch.assignments.size())
        return make_error(ErrorCode::InvalidArgument, "Operation index out of range");
    const Impl::Operation operation{owner.value(), &set->second, index};
    const auto& assignment = operation.assignment();
    auto& service = impl_->service(assignment);
    auto& provider = *service.provider;
    auto region = provider.bind_owned(assignment.locator, assignment.path, owner.value()->info.id);
    if (!region)
        return region.error();
    if (auto error = valid_region(region.value()); !error.ok())
        return error;
    const auto& [storage, bound, turn] = set->second.bindings[index];
    if (!storage || bound.identity != region->identity || bound.storage_key != region->storage_key ||
        bound.offset != region->offset || bound.byte_mask != region->byte_mask ||
        bound.whole_value != region->whole_value || bound.byte_sequence != region->byte_sequence)
        return make_error(ErrorCode::TargetExpired, "Resume cannot acknowledge a replacement binding");
    if (auto error = provider.validate(region.value()); !error.ok())
        return error;
    auto expected = provider.prepare(region.value(), observed);
    if (!expected)
        return expected.error();
    if (auto error = valid_encoding(region.value(), expected.value()); !error.ok())
        return error;
    auto current = provider.read(region.value());
    if (!current)
        return current.error();
    if (!region->whole_value && current->size() != region->byte_mask.size())
        return make_error(ErrorCode::ReadFailed, "Provider read width mismatch");
    const bool matches = region->whole_value
                             ? current.value() == expected->bytes
                             : mask_equal(current.value(), expected->bytes, region->byte_mask);
    if (!matches)
        return make_error(ErrorCode::ExpectationFailed, "External value changed before resume");
    const auto journal_at = [&](std::size_t i) {
        const auto found = storage->bytes.find(region->offset + i);
        return found == storage->bytes.end() ? nullptr : &found->second;
    };
    bool suspended = storage->whole && storage->whole->suspended;
    for (std::size_t i = 0; i < region->byte_mask.size(); ++i)
        if (const auto* journal = journal_at(i))
            suspended |= (journal->suspended & region->byte_mask[i]) != 0;
    if (!suspended)
        return make_error(ErrorCode::InvalidArgument, "Region is not drift suspended");

    if (storage->whole) {
        storage->whole->suspended = false;
        storage->whole->last = std::move(current).value();
    } else
        for (std::size_t i = 0; i < region->byte_mask.size(); ++i)
            if (auto* journal = journal_at(i)) {
                const auto mask = region->byte_mask[i];
                journal->suspended &= static_cast<std::uint8_t>(~mask);
                journal->last =
                    static_cast<std::uint8_t>((journal->last & ~mask) | (current.value()[i] & mask));
            }
    impl_->set_due(service, operation);
    return {};
}

std::vector<Origin> Engine::origins(std::string_view provider, std::string_view target) const {
    std::vector<Origin> result;
    const auto service = impl_->services.find(provider);
    if (service == impl_->services.end())
        return result;
    const auto found = service->second.targets.find(std::string(target));
    if (found == service->second.targets.end())
        return result;
    for (const auto& operation : found->second) {
        const auto state = impl_->result(operation).state;
        if (state == OperationState::Applied || state == OperationState::AlreadyEffective)
            result.push_back({operation.owner->info.id, operation.assignment().locator.row,
                              operation.set->request, operation.index});
    }
    return result;
}

std::vector<std::string> Engine::targets(std::string_view provider) const {
    std::vector<std::string> result;
    if (const auto service = impl_->services.find(provider); service != impl_->services.end())
        for (const auto& [target, operations] : service->second.targets)
            result.push_back(target);
    std::sort(result.begin(), result.end());
    return result;
}

bool Engine::retry(std::span<const std::string_view> providers) {
    const auto services = impl_->selected(providers);
    for (auto* service : services)
        for (auto item = service->due.lower_bound(Impl::retry_turn); item != service->due.end();)
            impl_->set_due(*service, Impl::Operation((item++)->second));
    for (const auto& removal : impl_->removals)
        for (std::size_t i = 0; i < removal.parts.size(); ++i)
            if (pending(impl_->requests.at(removal.request).status.operations[i].state) &&
                std::find(services.begin(), services.end(), removal.parts[i].service) != services.end())
                return true;
    return std::any_of(services.begin(), services.end(),
                       [](const auto* service) { return !service->due.empty() || !service->failed.empty(); });
}

void Engine::notify_target(std::string_view provider, std::string_view target) {
    const auto service = impl_->services.find(provider);
    if (service == impl_->services.end())
        return;
    if (const auto found = service->second.targets.find(std::string(target));
        found != service->second.targets.end())
        for (const auto& operation : found->second)
            impl_->set_due(service->second, operation);
}

}
