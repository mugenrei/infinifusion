#include "core/engine_state.hpp"

#include <algorithm>
#include <chrono>
#include <deque>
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
    std::string_view outer = a.part, inner = b.part;
    if (inner.size() < outer.size())
        std::swap(outer, inner);
    return inner.starts_with(outer) && (outer.empty() || inner.size() == outer.size() ||
                                        inner[outer.size()] == '.' || inner[outer.size()] == '[');
}
}

struct Engine::Impl::Visit {

    struct Candidate {
        Operation operation;
        Storage* storage;
        Claim region;
        EncodedValue desired;
        std::vector<std::uint8_t> current;
        OperationResult* result;
        Candidate* winner = nullptr;
    };

    struct Found {
        std::uint8_t drifted = 0;
        bool changed = false;
        bool skipped = false;
        bool expired = false;
        Error failure;
    };
    Storage* storage;
    bool all = false;
    bool claimed = false;
    bool waits = false;
    std::vector<std::pair<std::uint64_t, std::vector<std::uint8_t>>> spans;
    std::optional<std::pair<TargetIdentity, std::vector<std::uint8_t>>>
        whole;
    std::vector<Candidate*> winners;
    std::map<std::uint64_t, Found> found;
    bool includes(std::uint64_t offset, std::uint8_t mask) const {
        return all || std::any_of(spans.begin(), spans.end(), [&](const auto& span) {
                   return overlap(offset, {&mask, 1}, span.first, span.second);
               });
    }
    bool keeps(std::string_view part) const {
        return std::any_of(winners.begin(), winners.end(),
                           [&](const auto* claim) { return claim->region->part == part; });
    }
};

struct Engine::Impl::Pass {
    using Candidate = Visit::Candidate;
    struct Bound {
        Storage* storage = nullptr;
        Claim region;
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
    std::vector<Operation> waiting;

    Claim sliced;
    Region slice;

    Pass(Impl& impl, std::vector<Service*> looks_at) : engine(impl), services(std::move(looks_at)) {}
    Pass(const Pass&) = delete;
    ~Pass() {

        for (auto& visit : visits) {
            visit.storage->visit = nullptr;
            for (auto& [offset, journal] : visit.storage->bytes)
                journal.claimed = 0;
        }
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

        for (const bool entries : {false, true})
            for (auto& candidate : candidates)
                if (candidate.winner && entries == (candidate.storage->outer != nullptr))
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
            const auto& region = *user.binding().region;
            if ((whole || region.whole_value || overlap(offset, mask, region.offset, region.byte_mask)) &&
                !operations.contains(user))
                reached.push_back(user);
        }

        if (storage.outer && (storage.outer->whole || !storage.outer->users.empty()))
            touch(*storage.outer, true, 0, {});
        for (auto* entry : storage.entries)
            touch(*entry, true, 0, {});
    }
    void touch(Storage& storage, const Region& region) {
        touch(storage, region.whole_value, region.offset, region.byte_mask);
    }
    void collect() {
        for (const auto& removal : engine.removals)
            for (const auto& part : removal.parts)
                if (part.binding.storage && includes(part.service))
                    touch(*part.binding.storage, *part.binding.region);
        for (auto* service : services) {
            for (auto* storage : std::exchange(service->failed, {})) {
                if (storage->whole)
                    touch(*storage, *storage->whole->region);
                for (const auto& [offset, journal] : storage->bytes)
                    if (!journal.quarantine().ok())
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
        const auto& last = operation.binding();
        if (last.storage)
            touch(*last.storage, *last.region);
        if (last.over)
            return;
        const auto& assignment = operation.assignment();
        auto& service = engine.service(assignment);
        ++report.provider_calls;
        auto region = timed(report.bind_us, [&] {
            return service.provider->bind_owned(assignment.locator, *assignment.path,
                                                operation.owner->info.id);
        });
        auto& bound = entry->second;
        bound.error = region ? valid_region(region.value()) : region.error();
        if (!bound.error.ok())
            return;
        bound.region =
            last.region && *last.region == region.value() ? last.region : Claim(std::move(region).value());
        bound.storage = &engine.storage(service, bound.region);
        bound.region.share_key(*bound.storage->key->region);
        touch(*bound.storage, *bound.region);
    }

    static bool part_changed(Provider& provider, const WholeJournal& journal,
                             const std::vector<std::uint8_t>& current) {
        return std::any_of(journal.parts.begin(), journal.parts.end(), [&](const auto& item) {
            if (item.first.empty())
                return true;
            const auto now = provider.decode(*item.second.region, current);
            const auto then = provider.decode(*item.second.region, journal.last);
            return !now || !then || now.value() != then.value();
        });
    }
    void check_whole(Visit& visit) {
        auto& storage = *visit.storage;
        auto& journal = *storage.whole;
        auto& found = visit.found[0];

        const auto current = read(storage, *journal.region);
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
        if (error.ok())
            visit.whole.emplace(journal.region->identity, current.value());
        journal.quarantine = error;
        found.failure = error;
    }
    void check_bytes(Visit& visit) {
        auto& storage = *visit.storage;
        for (auto& [offset, journal] : storage.bytes) {
            if (!visit.includes(offset, journal.mask))
                continue;
            const auto current = read(storage, slice_of(journal, offset, journal.mask));
            auto error = !current ? current.error()
                         : current->size() != 1
                             ? make_error(ErrorCode::ReadFailed, "Journal read width mismatch")
                             : Error{};
            if (error.code == ErrorCode::TargetExpired) {
                expire_byte(visit, offset, journal);
                continue;
            }
            journal.quarantine(error);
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
                if (const auto* scope = drifted & (1u << bit) ? journal.scope(bit) : nullptr)
                    for (std::size_t byte = 0; byte < scope->byte_mask.size(); ++byte)
                        if (const auto claimed = storage.bytes.find(scope->offset + byte);
                            claimed != storage.bytes.end())
                            claimed->second.suspended |=
                                static_cast<std::uint8_t>(scope->byte_mask[byte] & claimed->second.preserve);
        }
        storage.bytes.sweep();
    }
    void expire_whole(Visit& visit) {
        visit.found[0].expired = true;
        report.expired_journal_bytes += visit.storage->whole->baseline.size();
        engine.forget_whole(*visit.storage);
    }
    void expire_byte(Visit& visit, std::uint64_t offset, Journal& journal) {
        visit.found[offset].expired = true;
        ++report.expired_journal_bytes;
        engine.forget(journal);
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
        if (operation.binding().over)
            return;
        if (!bound.storage)
            return refuse(result, std::move(bound.error));
        auto& storage = *bound.storage;
        auto& provider = this->provider(storage);
        const auto& region = *bound.region;
        const auto& assignment = operation.assignment();
        result.identity = region.identity;
        engine.rebind(operation, storage, bound.region);
        if (const auto& why = operation.binding().refused)
            return refuse(result, *why);
        auto desired = timed(report.prepare_us, [&] { return provider.prepare(region, assignment.value); });
        if (!desired)
            return refuse(result, desired.error());

        if (auto error = valid_encoding(region, desired.value()); !error.ok())
            return refuse(result, std::move(error));
        if (region.whole_value ? !storage.bytes.empty() : storage.whole != nullptr)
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
        if (!provider.stores()) {
            if (assignment.expected_original)
                return refuse(result, make_error(ErrorCode::ExpectationFailed,
                                                 "a definition has no original value to compare with"));
            candidates.push_back(
                {operation, &storage, bound.region, std::move(desired).value(), {}, &result});
            return;
        }

        auto& known = visit(storage).whole;
        const bool same = region.whole_value && known && known->first == region.identity;
        auto current = same ? Result<std::vector<std::uint8_t>>(known->second) : read(storage, region);
        if (!current)
            return refuse(result, current.error());
        if (region.whole_value && !same)
            known.emplace(region.identity, current.value());
        if (!region.whole_value && current->size() != region.byte_mask.size())
            return refuse(result, make_error(ErrorCode::ReadFailed, "Provider read width mismatch"));
        if (std::exchange(operation.binding().fresh, false))
            begin_anew(operation, storage, region, current.value());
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
                    if (!journal->second.quarantine().ok())
                        quarantine = journal->second.quarantine();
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
        candidates.push_back({operation, &storage, bound.region, std::move(desired).value(),
                              std::move(current).value(), &result});
    }

    void begin_anew(const Operation& operation, Storage& storage, const Region& region,
                    const std::vector<std::uint8_t>& current) {

        if (storage.whole &&
            (storage.whole->parts.size() != 1 || storage.whole->parts.begin()->first != region.part))
            return;
        if (!engine.acknowledge(storage, region, current, true))
            return;
        for (const auto& user : storage.users)
            if (auto& other = user.binding();
                &other != &operation.binding() && !other.fresh &&
                user.assignment().drift_policy == DriftPolicy::PreserveExternalChange &&
                (region.whole_value ||
                 overlap(region.offset, region.byte_mask, other.region->offset, other.region->byte_mask))) {
                other.passed = true;
                other.over |= !user.assignment().lasts.empty();
            }
    }
    static Error mixed_storage() {
        return make_error(ErrorCode::InvalidArgument, "Incompatible physical storage certificate");
    }

    void choose() {
        std::sort(candidates.begin(), candidates.end(),
                  [](const auto& left, const auto& right) { return right.operation.weaker(left.operation); });
        for (auto& candidate : candidates) {
            if (candidate.operation.binding().passed) {
                refuse(*candidate.result, make_error(ErrorCode::ExternalChange, left_alone));
                candidate.result->state = OperationState::Drifted;
                candidate.result->drift_detected = true;
                continue;
            }
            const auto& region = *candidate.region;
            auto& storage = *candidate.storage;
            const auto winner_in = [&](const Storage& other) -> Candidate* {
                if (!other.visit)
                    return nullptr;
                const auto& winners = other.visit->winners;
                const auto found = std::find_if(winners.begin(), winners.end(), [&](const auto* winner) {
                    const auto& taken = *winner->region;
                    return region.whole_value != taken.whole_value ||
                           (region.whole_value
                                ? same_part(region, taken)
                                : overlap(region.offset, region.byte_mask, taken.offset, taken.byte_mask));
                });
                return found == winners.end() ? nullptr : *found;
            };
            auto* found = winner_in(storage);
            if (!found && storage.outer)
                found = winner_in(*storage.outer);
            for (auto entry = storage.entries.begin(); !found && entry != storage.entries.end(); ++entry)
                found = winner_in(**entry);
            if (!found) {
                candidate.winner = &candidate;
                storage.visit->winners.push_back(&candidate);
            } else if (found->region->whole_value != region.whole_value)
                refuse(*candidate.result, mixed_storage());
            else
                candidate.winner = found;
        }
        for (auto& visit : visits) {
            const auto lost_in = [&](const Storage* other) {
                return other && other->whole &&
                       std::any_of(visit.winners.begin(), visit.winners.end(), [&](const auto* winner) {
                           return std::any_of(other->whole->parts.begin(), other->whole->parts.end(),
                                              [&](const auto& part) {
                                                  return same_part(*winner->region, *part.second.region);
                                              });
                       });
            };
            visit.waits = lost_in(visit.storage->outer) ||
                          std::any_of(visit.storage->entries.begin(), visit.storage->entries.end(), lost_in);
        }

        for (auto& visit : visits)
            for (const auto& user : visit.storage->users) {
                if (operations.contains(user) || user.binding().passed)
                    continue;
                const auto state = engine.result(user).state;
                if (state == OperationState::Applied || state == OperationState::AlreadyEffective ||
                    state == OperationState::Shadowed || state == OperationState::Drifted)
                    claim(visit, *user.binding().region);
            }
    }
    static void claim(Visit& visit, const Region& region) {
        if (region.whole_value)
            visit.claimed = true;
        else
            for (std::size_t i = 0; i < region.byte_mask.size(); ++i)
                if (const auto journal = visit.storage->bytes.find(region.offset + i);
                    journal != visit.storage->bytes.end())
                    journal->second.claimed |= region.byte_mask[i];
    }

    void apply(Candidate& candidate) {
        auto& storage = *candidate.storage;
        auto& visit = *storage.visit;
        auto& result = *candidate.result;
        const auto& winner = *candidate.winner;
        const auto& region = *candidate.region;
        const bool selected = &winner == &candidate;
        result.effective_owner = winner.operation.owner->token;
        if (!provider(storage).stores()) {
            if (selected)
                result.state = OperationState::Applied;
            else
                shadow(candidate);
            return;
        }
        if (selected)
            claim(visit, region);
        bool suspended = false;
        if (region.whole_value) {
            result.drift_detected = visit.found[0].drifted != 0;
            suspended = storage.whole && storage.whole->suspended;

            if (suspended && std::any_of(storage.whole->parts.begin(), storage.whole->parts.end(),
                                         [&](const auto& item) { return !visit.keeps(item.first); }))
                visit.found[0].skipped = true;
        } else
            for (std::size_t i = 0; i < region.byte_mask.size(); ++i) {
                const auto offset = region.offset + i;
                const auto mask = region.byte_mask[i];
                if (const auto found = visit.found.find(offset); found != visit.found.end())
                    result.drift_detected |= (found->second.drifted & mask) != 0;
                if (const auto journal = storage.bytes.find(offset); journal != storage.bytes.end())
                    suspended |= (journal->second.suspended & mask) != 0;
            }

        if (suspended) {
            result.state = OperationState::Drifted;
            result.error = make_error(ErrorCode::ExternalChange, left_alone);
        } else if (!selected)
            shadow(candidate);
        else if (!region.whole_value)
            apply_bytes(candidate);
        else if (visit.winners.front() == &candidate)
            apply_whole(visit);
    }
    static void shadow(Candidate& candidate) {
        const auto& winner = *candidate.winner;

        const bool same = candidate.region->offset == winner.region->offset &&
                          candidate.region->byte_mask == winner.region->byte_mask &&
                          candidate.desired.bytes == winner.desired.bytes &&
                          candidate.desired.mask == winner.desired.mask;
        candidate.result->state = OperationState::Shadowed;
        candidate.result->error.message =
            "won by " + winner.operation.owner->info.id + (same ? " (same value)" : "");
    }
    static void fail(Candidate& claim, const Error& error, OperationState failed) {
        claim.result->state = error.code == ErrorCode::TargetExpired ? OperationState::TargetExpired : failed;
        claim.result->error = error;
    }
    void apply_bytes(Candidate& candidate) {
        auto& storage = *candidate.storage;
        const auto& claim = candidate.region;
        const auto& region = *claim;
        const auto& assignment = candidate.operation.assignment();

        if (const auto error = validate(storage, region); !error.ok())
            return fail(candidate, error, OperationState::Rejected);
        const bool equal = mask_equal(candidate.current, candidate.desired.bytes, region.byte_mask);

        const auto journals =
            storage.bytes.claim(region.offset, region.byte_mask.size(), [&](std::size_t i, Journal& journal) {
                ++engine.journal_bytes;
                journal.source = claim;
                journal.baseline = journal.last = candidate.current[i];
            });
        for (std::size_t i = 0; i < region.byte_mask.size(); ++i) {
            journals[i].second.mask |= region.byte_mask[i];
            journals[i].second.claimed |= region.byte_mask[i];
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
        Claim older;
        for (std::size_t i = 0; i < region.byte_mask.size(); ++i) {
            auto& journal = journals[i].second;
            const auto mask = region.byte_mask[i];
            if (journal.source != claim && (journal.source == older || *journal.source == region))
                older = std::exchange(journal.source, claim);
            put(journal.last, mask, candidate.desired.bytes[i]);
            put(journal.preserve, mask, preserve ? 0xFF : 0);
            put(journal.no_restore, mask, assignment.restore_policy == RestorePolicy::NoRestore ? 0xFF : 0);
            for (unsigned bit = 0; bit < 8; ++bit)
                if (mask & (1u << bit))
                    journal.scope(bit, preserve ? claim : Claim{});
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
            const auto original = provider.decode(*part.region, record.baseline);
            auto next = original ? provider.prepare_on(*part.region, original.value(), bytes)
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
            if (const auto error = validate(storage, *claim->region); error.ok())
                valid.push_back(claim);
            else
                fail(*claim, error, OperationState::Rejected);
        if (valid.empty())
            return;
        if (visit.waits) {
            for (auto* claim : valid) {
                fail(*claim,
                     make_error(ErrorCode::NotReady, "what another mod changed there goes back first"),
                     OperationState::Prepared);
                waiting.push_back(claim->operation);
            }
            return;
        }
        const auto& current = valid.front()->current;
        if (!storage.whole) {
            auto& journal = *(storage.whole = std::make_unique<WholeJournal>());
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
                claim->region->part,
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
                    return provider.prepare_on(*claim->region, claim->operation.assignment().value, desired);
                });
                if (!next) {
                    error = next.error();
                    break;
                }
                desired = std::move(next->bytes);
            }

        if (error.ok() && (desired != current || record.uncertain)) {
            error = write(storage, *valid.front()->region, desired);
            record.uncertain = !error.ok() && error.code != ErrorCode::ExpectationFailed;
        }
        if (!error.ok()) {
            record.parts = std::move(parts);

            const bool refused = error.code == ErrorCode::ExpectationFailed;
            if (refused)
                visit.claimed = false;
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
        if (visit.claimed || !journal.quarantine.ok())
            return;
        const auto lasting = [](const auto& item) {
            return item.second.no_restore;
        };
        if (journal.suspended || std::all_of(journal.parts.begin(), journal.parts.end(), lasting)) {
            found.skipped = true;
            engine.forget_whole(storage);
            return;
        }
        auto error = validate(storage, *journal.region);
        if (error.code == ErrorCode::TargetExpired) {
            expire_whole(visit);
            return;
        }
        if (error.ok())
            error = restorable(*journal.region);
        auto restored = journal.baseline;
        auto parts = journal.parts;

        if (error.ok() && !journal.uncertain &&
            (found.changed || !storage.entries.empty() || std::any_of(parts.begin(), parts.end(), lasting))) {
            auto current = read(storage, *journal.region);
            if (current) {
                restored = put_back(visit, std::move(current).value());
                if (!journal.parts.empty())
                    error = found.failure;
            } else
                error = current.error();
        }
        if (error.ok()) {
            error = write(storage, *journal.region, restored);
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
        for (auto& [offset, journal] : storage.bytes) {
            const auto released =
                static_cast<std::uint8_t>(journal.mask & ~std::exchange(journal.claimed, std::uint8_t{}));
            if (!released || !visit.includes(offset, journal.mask) || !journal.quarantine().ok())
                continue;
            auto& found = visit.found[offset];

            journal.suspended |= static_cast<std::uint8_t>(released & journal.preserve & found.drifted);
            const auto abandoned =
                static_cast<std::uint8_t>(released & (journal.suspended | journal.no_restore));
            found.skipped |= abandoned != 0;
            if (const auto restore = static_cast<std::uint8_t>(released & ~abandoned)) {
                auto error = validate(storage, slice_of(journal, offset, journal.mask));
                if (error.code == ErrorCode::TargetExpired) {
                    expire_byte(visit, offset, journal);
                    continue;
                }
                if (error.ok())
                    error = restorable(*journal.source);
                if (error.ok())
                    error = write(storage, slice_of(journal, offset, restore), {&journal.baseline, 1});
                if (!error.ok()) {
                    journal.quarantine(error);
                    found.failure = std::move(error);
                    continue;
                }
            }
            if (released == journal.mask) {
                engine.forget(journal);
                continue;
            }
            journal.mask &= static_cast<std::uint8_t>(~released);
            journal.suspended &= journal.mask;
            journal.preserve &= journal.mask;
            journal.no_restore &= journal.mask;
            for (unsigned bit = 0; bit < 8; ++bit)
                if (!(journal.mask & (1u << bit)))
                    journal.scope(bit, {});
        }
        storage.bytes.sweep();
    }

    bool includes(const Service* service) const {
        return std::find(services.begin(), services.end(), service) != services.end();
    }

    void removed(OperationResult& result, const Binding& binding) const {
        result.state = OperationState::Removed;
        result.error = {};
        if (!binding.storage)
            return;
        const auto& region = *binding.region;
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
        for (const auto& [operation, bound] : operations)
            if (auto& binding = operation.binding(); binding.over) {
                auto& result = engine.result(operation);
                removed(result, binding);
                if (result.state == OperationState::TargetExpired)
                    result.state = OperationState::Removed;
                if (binding.storage && !pending(result.state)) {
                    binding.storage->users.erase(operation);
                    binding.storage = nullptr;
                }
            }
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
            if (!storage.unused())
                continue;
            auto& storages = storage.service->storages;
            auto* const outer = storage.outer;
            if (outer)
                outer->entries.erase(&storage);
            storages.erase(storages.find(*storage.key));
            if (outer && !outer->visit && outer->unused())
                storages.erase(storages.find(*outer->key));
        }
    }
};

ReconcileReport Engine::Impl::pass(const std::vector<Service*>& looks_at, std::vector<Operation> due) {
    ReconcileReport report;
    for (int turn = 0; turn < 2 && (!turn || !due.empty()); ++turn) {
        Pass one(*this, looks_at);
        report += one.run(std::move(due));
        due = std::move(one.waiting);
    }
    return report;
}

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
    const bool timed = deadline != std::chrono::steady_clock::time_point::max();
    if (!timed)
        retry(providers);
    const auto services = impl_->selected(providers);

    const bool defines = std::all_of(services.begin(), services.end(), [](const auto* service) {
        return service->provider->logical_definition();
    });

    const auto slice = timed ? std::size_t{16} : defines ? std::size_t{256} : std::size_t(-1);
    ReconcileReport report;
    bool unfinished;
    do {
        std::vector<Impl::Operation> due;
        unfinished = false;
        for (const auto* service : services)
            for (const auto& [turn, operation] : service->due) {
                if (turn >= Impl::retry_turn)
                    break;

                if (due.size() >= slice && (!timed || operation.set != due.back().set)) {
                    unfinished = true;
                    break;
                }
                due.push_back(operation);
            }
        report += impl_->pass(services, std::move(due));
    } while (unfinished && (!timed || std::chrono::steady_clock::now() < deadline));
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
    return impl_->pass(services, std::move(due));
}

}
