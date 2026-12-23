#include "core/engine_state.hpp"

#include <algorithm>
#include <chrono>
#include <deque>
#include <tuple>
#include <utility>

namespace infinifusion::core {
namespace {
constexpr const char* left_alone = "the game changed this value after the mod did, so it was left alone; "
                                   "a definition with persistent = true writes the mod's value back";
std::uint64_t now_us() {
    return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(
                                          std::chrono::steady_clock::now().time_since_epoch())
                                          .count());
}
bool overlap(std::uint64_t a, std::span<const std::uint8_t> a_mask, std::uint64_t b,
             std::span<const std::uint8_t> b_mask) {
    for (std::size_t i = 0; i < a_mask.size(); ++i)
        if (const auto at = a + i; at >= b && at - b < b_mask.size() && (a_mask[i] & b_mask[at - b]))
            return true;
    return false;
}

bool same_part(const Region& a, const Region& b) {
    const auto& outer = a.part.size() < b.part.size() ? a.part : b.part;
    const auto& inner = a.part.size() < b.part.size() ? b.part : a.part;
    return inner.starts_with(outer) && (outer.empty() || inner.size() == outer.size() ||
                                        inner[outer.size()] == '.' || inner[outer.size()] == '[');
}
}

struct Engine::Impl::Visit {

    struct Candidate {
        Operation operation;
        Storage* storage;
        Region region;
        EncodedValue desired;
        std::vector<std::uint8_t> current;
        OperationResult* result;
        Candidate* winner = nullptr;
    };

    struct Found {
        std::uint8_t drifted = 0;
        std::uint8_t claimed = 0;
        bool changed = false;
        bool skipped = false;
        bool expired = false;
        Error failure;
    };
    Storage* storage;
    bool all = false;
    std::vector<std::pair<std::uint64_t, std::vector<std::uint8_t>>> spans;
    std::vector<Candidate*> winners;
    std::map<std::uint64_t, Found> found;
    bool includes(std::uint64_t offset, std::uint8_t mask) const {
        return all || std::any_of(spans.begin(), spans.end(), [&](const auto& span) {
                   return overlap(offset, {&mask, 1}, span.first, span.second);
               });
    }
    bool keeps(std::string_view part) const {
        return std::any_of(winners.begin(), winners.end(),
                           [&](const auto* claim) { return claim->region.part == part; });
    }
};

struct Engine::Impl::Pass {
    using Candidate = Visit::Candidate;
    struct Bound {
        Storage* storage = nullptr;
        Region region;
        Error error;
    };
    struct Before {
        Request* request;
        OperationResult* result;
        Outcome outcome;
    };

    Impl& engine;
    std::vector<Service*> services;
    ReconcileReport report;
    std::deque<Visit> visits;
    std::vector<Operation> reached;
    std::map<Operation, Bound> operations;
    std::vector<Candidate> candidates;
    std::vector<Before> before;

    std::shared_ptr<const Region> sliced;
    Region slice;

    Pass(Impl& impl, std::vector<Service*> looks_at) : engine(impl), services(std::move(looks_at)) {}
    Pass(const Pass&) = delete;
    ~Pass() {
        for (auto& visit : visits)
            visit.storage->visit = nullptr;
    }

    ReconcileReport run(std::vector<Operation> due) {
        const auto started = now_us();
        report.active_operations = engine.active;
        reached = std::move(due);
        collect();
        for (auto& visit : visits)
            if (visit.storage->whole)
                check_whole(visit);
        for (auto& visit : visits)
            check_bytes(visit);
        candidates.reserve(operations.size());
        before.reserve(operations.size());
        for (auto& [operation, bound] : operations)
            prepare(operation, bound);
        choose();
        for (auto& candidate : candidates)
            if (candidate.winner)
                apply(candidate);
        for (auto& visit : visits)
            if (visit.storage->whole)
                release_whole(visit);
        for (auto& visit : visits)
            release_bytes(visit);
        settle();
        report.journal_bytes = engine.journal_bytes;
        report.elapsed_us = now_us() - started;
        return report;
    }

    template <class Call> static auto timed(std::uint64_t& total, Call&& call) {
        const auto begun = now_us();
        auto result = call();
        total += now_us() - begun;
        return result;
    }
    static Provider& provider(const Storage& storage) { return *storage.service->provider; }
    Result<std::vector<std::uint8_t>> read(const Storage& storage, const Region& region) {
        ++report.provider_calls;
        return timed(report.read_us, [&] { return provider(storage).read(region); });
    }
    Error validate(const Storage& storage, const Region& region) {
        ++report.provider_calls;
        return timed(report.validate_us, [&] { return provider(storage).validate(region); });
    }
    Error write(const Storage& storage, const Region& region, std::span<const std::uint8_t> bytes) {
        ++report.provider_calls;
        return timed(report.write_us, [&] { return provider(storage).write(region, bytes); });
    }
    const Region& slice_of(const Journal& journal, std::uint64_t offset, std::uint8_t mask) {
        if (sliced != journal.source) {
            slice = *journal.source;
            sliced = journal.source;
        }
        slice.offset = offset;
        slice.byte_mask.assign(1, mask);
        return slice;
    }

    Visit& visit(Storage& storage) {
        if (!storage.visit)
            storage.visit = &visits.emplace_back(Visit{&storage});
        return *storage.visit;
    }

    void touch(Storage& storage, bool whole, std::uint64_t offset, const std::vector<std::uint8_t>& mask) {
        auto& visited = visit(storage);
        if (visited.all)
            return;
        if (whole)
            visited.all = true;
        else
            visited.spans.emplace_back(offset, mask);
        for (const auto& user : storage.users) {
            const auto& region = user.binding().region;
            if ((whole || region.whole_value || overlap(offset, mask, region.offset, region.byte_mask)) &&
                !operations.contains(user))
                reached.push_back(user);
        }
    }
    void touch(Storage& storage, const Region& region) {
        touch(storage, region.whole_value, region.offset, region.byte_mask);
    }
    void collect() {
        for (const auto& removal : engine.removals)
            for (const auto& part : removal.parts)
                if (part.binding.storage && includes(part.service))
                    touch(*part.binding.storage, part.binding.region);
        for (auto* service : services) {
            for (auto* storage : std::exchange(service->failed, {})) {
                if (storage->whole)
                    touch(*storage, storage->whole->region);
                for (const auto& [offset, journal] : storage->bytes)
                    if (!journal.quarantine.ok())
                        touch(*storage, false, offset, {journal.mask});
            }
        }
        for (std::size_t next = 0; next < reached.size(); ++next)
            bind(Operation(reached[next]));
    }

    void bind(const Operation& operation) {
        const auto [entry, added] = operations.try_emplace(operation);
        if (!added)
            return;
        if (const auto& last = operation.binding(); last.storage)
            touch(*last.storage, last.region);
        const auto& assignment = operation.assignment();
        auto& service = engine.service(assignment);
        ++report.provider_calls;
        auto region = timed(report.bind_us, [&] {
            return service.provider->bind_owned(assignment.locator, assignment.path,
                                                operation.owner->info.id);
        });
        auto& bound = entry->second;
        bound.error = region ? valid_region(region.value()) : region.error();
        if (!bound.error.ok())
            return;
        bound.region = std::move(region).value();
        bound.storage = &engine.storage(service, bound.region);
        touch(*bound.storage, bound.region);
    }

    static bool part_changed(Provider& provider, const WholeJournal& journal,
                             const std::vector<std::uint8_t>& current) {
        return std::any_of(journal.parts.begin(), journal.parts.end(), [&](const auto& item) {
            if (item.first.empty())
                return true;
            const auto now = provider.decode(item.second.region, current);
            const auto then = provider.decode(item.second.region, journal.last);
            return !now || !then || now.value() != then.value();
        });
    }
    void check_whole(Visit& visit) {
        auto& storage = *visit.storage;
        auto& journal = *storage.whole;
        auto& found = visit.found[0];

        const auto current = read(storage, journal.region);
        const auto error = current ? Error{} : current.error();
        if (error.code == ErrorCode::TargetExpired) {
            expire_whole(visit);
            return;
        }
        if (error.ok() && !journal.uncertain && current.value() != journal.last) {
            found.changed = true;
            if (part_changed(provider(storage), journal, current.value())) {
                found.drifted = 0xFF;
                journal.suspended |= journal.preserve;
            }
        }
        journal.quarantine = error;
        found.failure = error;
    }
    void check_bytes(Visit& visit) {
        auto& storage = *visit.storage;
        for (auto item = storage.bytes.begin(); item != storage.bytes.end();) {
            auto& [offset, journal] = *item;
            if (!visit.includes(offset, journal.mask)) {
                ++item;
                continue;
            }
            const auto current = read(storage, slice_of(journal, offset, journal.mask));
            auto error = !current ? current.error()
                         : current->size() != 1
                             ? make_error(ErrorCode::ReadFailed, "Journal read width mismatch")
                             : Error{};
            if (error.code == ErrorCode::TargetExpired) {
                item = expire_byte(visit, item);
                continue;
            }
            ++item;
            journal.quarantine = error;
            if (!error.ok()) {
                visit.found[offset].failure = std::move(error);
                continue;
            }
            const auto drifted =
                static_cast<std::uint8_t>((current.value()[0] ^ journal.last) & journal.mask);
            if (!drifted)
                continue;
            visit.found[offset].drifted = drifted;

            for (unsigned bit = 0; bit < 8; ++bit)
                if (const auto* scope = drifted & (1u << bit) ? journal.preserve_scopes.get(bit) : nullptr)
                    for (std::size_t byte = 0; byte < scope->byte_mask.size(); ++byte)
                        if (const auto claimed = storage.bytes.find(scope->offset + byte);
                            claimed != storage.bytes.end())
                            claimed->second.suspended |=
                                static_cast<std::uint8_t>(scope->byte_mask[byte] & claimed->second.preserve);
        }
    }
    void expire_whole(Visit& visit) {
        visit.found[0].expired = true;
        report.expired_journal_bytes += visit.storage->whole->baseline.size();
        engine.forget_whole(*visit.storage);
    }
    Bytes::iterator expire_byte(Visit& visit, Bytes::iterator item) {
        visit.found[item->first].expired = true;
        ++report.expired_journal_bytes;
        return engine.forget_byte(*visit.storage, item);
    }

    static void refuse(OperationResult& result, Error error) {
        result.state = error.code == ErrorCode::NotReady        ? OperationState::WaitingForRuntime
                       : error.code == ErrorCode::NotFound      ? OperationState::WaitingForTarget
                       : error.code == ErrorCode::TargetExpired ? OperationState::TargetExpired
                                                                : OperationState::Rejected;
        result.error = std::move(error);
    }
    void prepare(const Operation& operation, Bound& bound) {
        auto& request = engine.requests.at(operation.set->request);
        engine.observe(request.status);
        ++report.processed_operations;
        auto& result = request.status.operations[operation.index];
        before.push_back({&request, &result, std::exchange(static_cast<Outcome&>(result), {})});
        result.state = OperationState::Prepared;
        if (!bound.storage)
            return refuse(result, std::move(bound.error));
        auto& storage = *bound.storage;
        auto& provider = this->provider(storage);
        const auto& region = bound.region;
        const auto& assignment = operation.assignment();
        result.identity = region.identity;
        engine.rebind(operation, storage, region);
        auto desired = timed(report.prepare_us, [&] { return provider.prepare(region, assignment.value); });
        if (!desired)
            return refuse(result, desired.error());

        if (auto error = valid_encoding(region, desired.value()); !error.ok())
            return refuse(result, std::move(error));
        if (region.whole_value ? !storage.bytes.empty() : storage.whole.has_value())
            return refuse(result, mixed_storage());
        if (assignment.restore_policy == RestorePolicy::Required &&
            (!region.restorable || region.identity_tracking == IdentityTracking::ObservedOnly))
            return refuse(result, make_error(ErrorCode::LifetimeUnverifiable,
                                             "Provider cannot certify durable restoration"));
        if (region.identity_tracking == IdentityTracking::ObservedOnly &&
            assignment.drift_policy == DriftPolicy::PreserveExternalChange)
            return refuse(result, make_error(ErrorCode::CapabilityUnavailable,
                                             "Observed-only leases cannot preserve external changes; require "
                                             "explicit PersistentOverlay"));
        auto current = read(storage, region);
        if (!current)
            return refuse(result, current.error());
        if (!region.whole_value && current->size() != region.byte_mask.size())
            return refuse(result, make_error(ErrorCode::ReadFailed, "Provider read width mismatch"));
        auto baseline = current.value();
        Error quarantine;
        if (storage.whole) {
            baseline = storage.whole->baseline;
            quarantine = storage.whole->quarantine;
        } else
            for (std::size_t i = 0; i < region.byte_mask.size(); ++i)
                if (const auto journal = storage.bytes.find(region.offset + i);
                    journal != storage.bytes.end()) {
                    baseline[i] = journal->second.baseline;
                    if (!journal->second.quarantine.ok())
                        quarantine = journal->second.quarantine;
                }
        if (!quarantine.ok()) {
            result.state = OperationState::RestoreFailed;
            result.error = std::move(quarantine);
            return;
        }
        if (assignment.expected_original) {
            const auto expected = timed(report.prepare_us, [&] {
                return region.whole_value
                           ? provider.prepare_on(region, *assignment.expected_original, baseline)
                           : provider.prepare(region, *assignment.expected_original);
            });
            if (!expected)
                return refuse(result, expected.error());
            if (auto error = valid_encoding(region, expected.value()); !error.ok())
                return refuse(result, std::move(error));
            if (!(region.whole_value ? baseline == expected->bytes
                                     : mask_equal(baseline, expected->bytes, region.byte_mask)))
                return refuse(result,
                              make_error(ErrorCode::ExpectationFailed, "Original-value expectation failed"));
        }
        candidates.push_back({operation, &storage, std::move(bound.region), std::move(desired).value(),
                              std::move(current).value(), &result});
    }
    static Error mixed_storage() {
        return make_error(ErrorCode::InvalidArgument, "Incompatible physical storage certificate");
    }

    void choose() {
        std::sort(candidates.begin(), candidates.end(), [](const auto& left, const auto& right) {
            const auto& [a_owner, a_set, a_index] = left.operation;
            const auto& [b_owner, b_set, b_index] = right.operation;
            const auto &a = a_owner->info, &b = b_owner->info;
            return std::tie(a.priority, a.ordering_key, a.id, a_set->patch.order, a_set->patch.id, a_index) >
                   std::tie(b.priority, b.ordering_key, b.id, b_set->patch.order, b_set->patch.id, b_index);
        });
        for (auto& candidate : candidates) {
            const auto& region = candidate.region;
            auto& winners = candidate.storage->visit->winners;
            const auto found = std::find_if(winners.begin(), winners.end(), [&](const auto* winner) {
                const auto& other = winner->region;
                return region.whole_value != other.whole_value ||
                       (region.whole_value
                            ? same_part(region, other)
                            : overlap(region.offset, region.byte_mask, other.offset, other.byte_mask));
            });
            if (found == winners.end()) {
                candidate.winner = &candidate;
                winners.push_back(&candidate);
            } else if ((*found)->region.whole_value != region.whole_value)
                refuse(*candidate.result, mixed_storage());
            else
                candidate.winner = *found;
        }

        for (auto& visit : visits)
            for (const auto& user : visit.storage->users) {
                if (operations.contains(user))
                    continue;
                const auto state = engine.result(user).state;
                if (state == OperationState::Applied || state == OperationState::AlreadyEffective ||
                    state == OperationState::Shadowed || state == OperationState::Drifted)
                    claim(visit, user.binding().region);
            }
    }
    static void claim(Visit& visit, const Region& region) {
        for (std::size_t i = 0; i < region.byte_mask.size(); ++i)
            visit.found[region.offset + i].claimed |= region.byte_mask[i];
    }

    void apply(Candidate& candidate) {
        auto& storage = *candidate.storage;
        auto& visit = *storage.visit;
        auto& result = *candidate.result;
        const auto& winner = *candidate.winner;
        const bool selected = &winner == &candidate;
        result.effective_owner = winner.operation.owner->token;
        result.effective_set = winner.operation.set->patch.id;
        result.effective_revision = winner.operation.set->patch.revision;
        if (selected)
            claim(visit, candidate.region);
        bool suspended = false;
        if (candidate.region.whole_value) {
            result.drift_detected = visit.found[0].drifted != 0;
            suspended = storage.whole && storage.whole->suspended;

            if (suspended && std::any_of(storage.whole->parts.begin(), storage.whole->parts.end(),
                                         [&](const auto& item) { return !visit.keeps(item.first); }))
                visit.found[0].skipped = true;
        } else
            for (std::size_t i = 0; i < candidate.region.byte_mask.size(); ++i) {
                const auto offset = candidate.region.offset + i;
                const auto mask = candidate.region.byte_mask[i];
                if (const auto found = visit.found.find(offset); found != visit.found.end())
                    result.drift_detected |= (found->second.drifted & mask) != 0;
                if (const auto journal = storage.bytes.find(offset); journal != storage.bytes.end())
                    suspended |= (journal->second.suspended & mask) != 0;
            }

        if (suspended) {
            result.state = OperationState::Drifted;
            result.error = make_error(ErrorCode::ExternalChange, left_alone);
        } else if (!selected) {

            const bool same = candidate.region.offset == winner.region.offset &&
                              candidate.region.byte_mask == winner.region.byte_mask &&
                              candidate.desired.bytes == winner.desired.bytes &&
                              candidate.desired.mask == winner.desired.mask;
            result.state = OperationState::Shadowed;
            result.error.message =
                "won by " + winner.operation.owner->info.id + (same ? " (same value)" : "");
        } else if (!candidate.region.whole_value)
            apply_bytes(candidate);
        else if (visit.winners.front() == &candidate)
            apply_whole(visit);
    }
    static void fail(Candidate& claim, const Error& error, OperationState failed) {
        claim.result->state = error.code == ErrorCode::TargetExpired ? OperationState::TargetExpired : failed;
        claim.result->error = error;
    }
    void apply_bytes(Candidate& candidate) {
        auto& storage = *candidate.storage;
        const auto& region = candidate.region;
        const auto& assignment = candidate.operation.assignment();

        if (const auto error = validate(storage, region); !error.ok())
            return fail(candidate, error, OperationState::Rejected);
        const bool equal = mask_equal(candidate.current, candidate.desired.bytes, region.byte_mask);

        const auto claim = std::make_shared<const Region>(region);
        std::vector<Journal*> journals;
        for (std::size_t i = 0; i < region.byte_mask.size(); ++i) {
            const auto [journal, added] = storage.bytes.try_emplace(region.offset + i);
            if (added) {
                ++engine.journal_bytes;
                journal->second.source = claim;
                journal->second.baseline = journal->second.last = candidate.current[i];
            }
            journal->second.mask |= region.byte_mask[i];
            journals.push_back(&journal->second);
        }
        if (!equal)
            if (const auto error = write(storage, region, candidate.desired.bytes); !error.ok()) {
                for (std::size_t i = 0; i < region.byte_mask.size(); ++i)
                    storage.visit->found[region.offset + i].failure = error;
                return fail(candidate, error, OperationState::Faulted);
            }
        const bool preserve = assignment.drift_policy == DriftPolicy::PreserveExternalChange;
        const auto put = [](std::uint8_t& bits, std::uint8_t mask, unsigned value) {
            bits = static_cast<std::uint8_t>((bits & ~mask) | (value & mask));
        };
        for (std::size_t i = 0; i < journals.size(); ++i) {
            auto& journal = *journals[i];
            const auto mask = region.byte_mask[i];
            put(journal.last, mask, candidate.desired.bytes[i]);
            put(journal.preserve, mask, preserve ? 0xFF : 0);
            put(journal.no_restore, mask, assignment.restore_policy == RestorePolicy::NoRestore ? 0xFF : 0);
            for (unsigned bit = 0; bit < 8; ++bit)
                if (mask & (1u << bit)) {
                    if (preserve)
                        journal.preserve_scopes.set(bit, claim);
                    else
                        journal.preserve_scopes.reset(bit);
                }
        }
        candidate.result->state = equal ? OperationState::AlreadyEffective : OperationState::Applied;
    }

    std::vector<std::uint8_t> put_back(Visit& visit, std::vector<std::uint8_t> bytes) {
        auto& record = *visit.storage->whole;
        auto& provider = this->provider(*visit.storage);
        std::erase_if(record.parts, [&](const auto& item) {
            const auto& [name, part] = item;
            if (visit.keeps(name))
                return false;
            if (part.no_restore) {
                visit.found[0].skipped = true;
                return true;
            }
            const auto original = provider.decode(part.region, record.baseline);
            auto next = original ? provider.prepare_on(part.region, original.value(), bytes)
                                 : Result<EncodedValue>(original.error());
            if (!next) {
                visit.found[0].failure = next.error();
                return false;
            }
            bytes = std::move(next->bytes);
            return true;
        });
        return bytes;
    }

    void apply_whole(Visit& visit) {
        auto& storage = *visit.storage;
        auto& provider = this->provider(storage);
        std::vector<Candidate*> valid;
        for (auto* claim : visit.winners)
            if (const auto error = validate(storage, claim->region); error.ok())
                valid.push_back(claim);
            else
                fail(*claim, error, OperationState::Rejected);
        if (valid.empty())
            return;
        const auto& current = valid.front()->current;
        if (!storage.whole) {
            auto& journal = storage.whole.emplace();
            journal.region = valid.front()->region;
            journal.baseline = journal.last = current;
            engine.journal_bytes += current.size();
        }
        auto& record = *storage.whole;
        record.preserve = false;
        for (const auto* claim : valid) {
            const auto& assignment = claim->operation.assignment();
            record.preserve |= assignment.drift_policy == DriftPolicy::PreserveExternalChange;
            record.parts.insert_or_assign(
                claim->region.part,
                WholeJournal::Part{claim->region, assignment.restore_policy == RestorePolicy::NoRestore});
        }
        auto parts = record.parts;
        auto desired = put_back(visit, current);
        Error error;
        if (valid.size() == 1 && desired == current)
            desired = valid.front()->desired.bytes;
        else
            for (const auto* claim : valid) {
                auto next = timed(report.prepare_us, [&] {
                    return provider.prepare_on(claim->region, claim->operation.assignment().value, desired);
                });
                if (!next) {
                    error = next.error();
                    break;
                }
                desired = std::move(next->bytes);
            }

        if (error.ok() && (desired != current || record.uncertain)) {
            error = write(storage, valid.front()->region, desired);
            record.uncertain = !error.ok() && error.code != ErrorCode::ExpectationFailed;
        }
        if (!error.ok()) {
            record.parts = std::move(parts);

            const bool refused = error.code == ErrorCode::ExpectationFailed;
            if (refused)
                visit.found[0].claimed = 0;
            else
                visit.found[0].failure = error;
            for (auto* claim : valid)
                fail(*claim, error, refused ? OperationState::Rejected : OperationState::Faulted);
            return;
        }
        record.last = std::move(desired);
        for (auto* claim : valid)
            claim->result->state = claim->current == claim->desired.bytes ? OperationState::AlreadyEffective
                                                                          : OperationState::Applied;
    }

    static Error restorable(const Region& region) {
        return region.restorable && region.identity_tracking != IdentityTracking::ObservedOnly
                   ? Error{}
                   : make_error(ErrorCode::LifetimeUnverifiable, "Restoration lifetime no longer certified");
    }
    void release_whole(Visit& visit) {
        auto& storage = *visit.storage;
        auto& journal = *storage.whole;
        auto& found = visit.found[0];
        if (found.claimed || !journal.quarantine.ok())
            return;
        const auto lasting = [](const auto& item) {
            return item.second.no_restore;
        };
        if (journal.suspended || std::all_of(journal.parts.begin(), journal.parts.end(), lasting)) {
            found.skipped = true;
            engine.forget_whole(storage);
            return;
        }
        auto error = validate(storage, journal.region);
        if (error.code == ErrorCode::TargetExpired) {
            expire_whole(visit);
            return;
        }
        if (error.ok())
            error = restorable(journal.region);
        auto restored = journal.baseline;
        auto parts = journal.parts;

        if (error.ok() && !journal.uncertain &&
            (found.changed || std::any_of(parts.begin(), parts.end(), lasting))) {
            auto current = read(storage, journal.region);
            if (current) {
                restored = put_back(visit, std::move(current).value());
                if (!journal.parts.empty())
                    error = found.failure;
            } else
                error = current.error();
        }
        if (error.ok()) {
            error = write(storage, journal.region, restored);
            journal.uncertain |= !error.ok();
        }
        if (error.ok()) {
            engine.forget_whole(storage);
            return;
        }
        journal.parts = std::move(parts);
        journal.quarantine = error;
        found.failure = std::move(error);
    }

    void release_bytes(Visit& visit) {
        auto& storage = *visit.storage;
        for (auto item = storage.bytes.begin(); item != storage.bytes.end();) {
            auto& [offset, journal] = *item;
            if (!visit.includes(offset, journal.mask) || !journal.quarantine.ok()) {
                ++item;
                continue;
            }
            auto& found = visit.found[offset];
            const auto released = static_cast<std::uint8_t>(journal.mask & ~found.claimed);
            if (!released) {
                ++item;
                continue;
            }

            journal.suspended |= static_cast<std::uint8_t>(released & journal.preserve & found.drifted);
            const auto abandoned =
                static_cast<std::uint8_t>(released & (journal.suspended | journal.no_restore));
            found.skipped |= abandoned != 0;
            if (const auto restore = static_cast<std::uint8_t>(released & ~abandoned)) {
                auto error = validate(storage, slice_of(journal, offset, journal.mask));
                if (error.code == ErrorCode::TargetExpired) {
                    item = expire_byte(visit, item);
                    continue;
                }
                if (error.ok())
                    error = restorable(*journal.source);
                if (error.ok())
                    error = write(storage, slice_of(journal, offset, restore), {&journal.baseline, 1});
                if (!error.ok()) {
                    journal.quarantine = error;
                    found.failure = std::move(error);
                    ++item;
                    continue;
                }
            }
            journal.mask &= static_cast<std::uint8_t>(~released);
            journal.suspended &= journal.mask;
            journal.preserve &= journal.mask;
            journal.no_restore &= journal.mask;
            for (unsigned bit = 0; bit < 8; ++bit)
                if (!(journal.mask & (1u << bit)))
                    journal.preserve_scopes.reset(bit);
            if (journal.mask)
                ++item;
            else
                item = engine.forget_byte(storage, item);
        }
    }

    bool includes(const Service* service) const {
        return std::find(services.begin(), services.end(), service) != services.end();
    }

    void removed(OperationResult& result, const Binding& binding) const {
        result.state = OperationState::Removed;
        result.error = {};
        if (!binding.storage)
            return;
        const auto& region = binding.region;
        const auto& found = binding.storage->visit->found;
        for (std::size_t i = 0; i < region.byte_mask.size(); ++i) {
            const auto at = found.find(region.offset + i);
            if (at == found.end())
                continue;

            const bool ended =
                at->second.expired && region.identity_tracking == IdentityTracking::ObservedOnly;
            result.baseline_restore_skipped |= at->second.skipped || ended;
            if (at->second.expired && !ended)
                result.state = OperationState::TargetExpired;
            if (!at->second.failure.ok()) {
                result.state = OperationState::RestoreFailed;
                result.error = at->second.failure;
            }
        }
    }
    void settle() {
        std::vector<std::uint64_t> done;
        std::erase_if(engine.removals, [&](Removal& removal) {
            auto& request = engine.requests.at(removal.request);
            bool waits = false;
            for (std::size_t i = 0; i < removal.parts.size(); ++i) {
                auto& [service, binding] = removal.parts[i];
                auto& result = request.status.operations[i];
                if (pending(result.state) && includes(service)) {
                    engine.observe(request.status);
                    before.push_back({&request, &result, result});
                    removed(result, binding);
                    if (binding.storage && !pending(result.state)) {
                        --binding.storage->removals;
                        binding.storage = nullptr;
                    }
                }
                waits |= pending(result.state);
            }
            if (!waits)
                done.push_back(removal.request);
            return !waits;
        });
        for (auto& [request, result, outcome] : before) {

            if (outcome.state == OperationState::Applied && result->state == OperationState::AlreadyEffective)
                result->state = OperationState::Applied;
            if (*result != outcome)
                engine.touch(request->status);
        }
        const Request* summarized = nullptr;
        for (const auto& item : before)
            if (item.request != summarized) {
                engine.summarize(item.request->status);
                summarized = item.request;
            }
        for (const auto request : done)
            engine.drop(request);
        for (const auto& [operation, bound] : operations) {
            auto& service = engine.service(operation.assignment());
            engine.not_due(service, operation);
            if (engine.retries(operation)) {
                auto& turn = operation.binding().turn = retry_turn + engine.next_turn++;
                service.due.emplace(turn, operation);
            }
        }
        for (auto& visit : visits)
            if (auto& storage = *visit.storage; storage.failed())
                storage.service->failed.push_back(&storage);
        while (!visits.empty()) {
            auto& storage = *visits.back().storage;
            visits.pop_back();
            storage.visit = nullptr;
            if (storage.unused())
                storage.service->storages.erase(storage.service->storages.find(*storage.key));
        }
    }
};

ReconcileReport& ReconcileReport::operator+=(const ReconcileReport& next) {
    active_operations = next.active_operations;
    journal_bytes = next.journal_bytes;
    processed_operations += next.processed_operations;
    provider_calls += next.provider_calls;
    expired_journal_bytes += next.expired_journal_bytes;
    elapsed_us += next.elapsed_us;
    bind_us += next.bind_us;
    prepare_us += next.prepare_us;
    read_us += next.read_us;
    validate_us += next.validate_us;
    write_us += next.write_us;
    return *this;
}
ReconcileReport Engine::reconcile(std::span<const std::string_view> providers,
                                  std::chrono::steady_clock::time_point deadline) {

    constexpr std::size_t slice = 16;
    const bool sliced = deadline != std::chrono::steady_clock::time_point::max();
    if (!sliced)
        retry(providers);
    const auto services = impl_->selected(providers);
    ReconcileReport report;
    bool unfinished;
    do {
        std::vector<Impl::Operation> due;
        unfinished = false;
        for (const auto* service : services)
            for (const auto& [turn, operation] : service->due) {
                if (turn >= Impl::retry_turn)
                    break;

                if (sliced && due.size() >= slice && operation.set != due.back().set) {
                    unfinished = true;
                    break;
                }
                due.push_back(operation);
            }
        report += Impl::Pass(*impl_, services).run(std::move(due));
    } while (unfinished && std::chrono::steady_clock::now() < deadline);
    report.unfinished = unfinished;
    return report;
}
ReconcileReport Engine::reconcile_target(std::string_view provider, std::string_view target) {
    const std::string_view providers[] = {provider};
    const auto services = impl_->selected(providers);
    std::vector<Impl::Operation> due;
    for (const auto* service : services)
        if (const auto found = service->targets.find(std::string(target)); found != service->targets.end())
            std::copy_if(found->second.begin(), found->second.end(), std::back_inserter(due),
                         [](const auto& operation) { return operation.binding().turn != 0; });
    return Impl::Pass(*impl_, services).run(std::move(due));
}

}
