#pragma once

#include "core/engine.hpp"
#include "core/path_identity.hpp"

#include <array>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

namespace infinifusion::core {

bool pending(OperationState) noexcept;
bool mask_equal(std::span<const std::uint8_t> a, std::span<const std::uint8_t> b,
                std::span<const std::uint8_t> mask);
Error valid_region(const Region&);
Error valid_encoding(const Region&, const EncodedValue&);

struct Engine::Impl {
    struct Owner;
    struct Service;
    struct Set;
    struct Storage;
    struct Visit;
    struct Pass;

    struct Binding {
        Storage* storage = nullptr;
        Region region;
        std::uint64_t turn = 0;
    };
    struct Set {
        PatchSet patch;
        std::uint64_t request = 0;
        std::vector<Binding> bindings;
    };
    struct Owner {
        OwnerToken token = 0;
        OwnerInfo info;
        bool enabled = true;
        std::map<std::string, Set, std::less<>> sets;
        std::map<std::string, std::uint64_t> revisions;
    };

    struct Operation {
        Owner* owner;
        Set* set;
        std::size_t index;
        const Assignment& assignment() const { return set->patch.assignments[index]; }
        Binding& binding() const { return set->bindings[index]; }
        bool operator<(const Operation& other) const {
            if (set == other.set)
                return index < other.index;
            return owner == other.owner ? set->patch.id < other.set->patch.id
                                        : owner->token < other.owner->token;
        }
    };

    struct PreserveScopes {
        std::shared_ptr<const Region> common;
        std::uint8_t bits = 0;
        std::unique_ptr<std::array<std::shared_ptr<const Region>, 8>> mixed;
        const Region* get(unsigned bit) const {
            return mixed ? (*mixed)[bit].get() : (bits >> bit & 1u) ? common.get() : nullptr;
        }
        void set(unsigned bit, const std::shared_ptr<const Region>& scope) {
            if (!mixed && (!bits || common == scope)) {
                common = scope;
                bits = static_cast<std::uint8_t>(bits | 1u << bit);
                return;
            }
            if (!mixed) {
                mixed = std::make_unique<std::array<std::shared_ptr<const Region>, 8>>();
                for (unsigned other = 0; other < 8; ++other)
                    if (bits >> other & 1u)
                        (*mixed)[other] = common;
                common.reset();
                bits = 0;
            }
            (*mixed)[bit] = scope;
        }
        void reset(unsigned bit) {
            if (mixed) {
                (*mixed)[bit].reset();
                return;
            }
            bits = static_cast<std::uint8_t>(bits & ~(1u << bit));
            if (!bits)
                common.reset();
        }
    };

    struct Quarantine {
        std::unique_ptr<Error> error;
        bool ok() const { return !error; }
        void operator=(Error next) { error = next.ok() ? nullptr : std::make_unique<Error>(std::move(next)); }
        operator const Error&() const {
            static const Error none;
            return error ? *error : none;
        }
    };

    struct Journal {
        std::shared_ptr<const Region> source;
        std::uint8_t baseline = 0;
        std::uint8_t last = 0;
        std::uint8_t mask = 0;
        std::uint8_t suspended = 0;
        std::uint8_t preserve = 0;
        std::uint8_t no_restore = 0;
        PreserveScopes preserve_scopes;
        Quarantine quarantine;
    };
    struct WholeJournal {
        Region region;
        std::vector<std::uint8_t> baseline;
        std::vector<std::uint8_t> last;

        struct Part {
            Region region;
            bool no_restore;
        };
        std::map<std::string, Part> parts;
        bool suspended = false;
        bool preserve = false;

        bool uncertain = false;
        Error quarantine;
    };
    struct StorageKey {
        TargetIdentity identity;
        std::string name;
        bool operator==(const StorageKey&) const = default;
    };
    struct StorageHash {
        std::size_t operator()(const StorageKey& key) const noexcept {
            return std::hash<std::string>{}(key.name) ^
                   static_cast<std::size_t>((key.identity.object_index * 31 + key.identity.object_serial) *
                                            0x9E3779B97F4A7C15ull);
        }
    };
    using Bytes = std::map<std::uint64_t, Journal>;

    struct Storage {
        Service* service = nullptr;
        const StorageKey* key = nullptr;
        Bytes bytes;
        std::optional<WholeJournal> whole;
        std::set<Operation> users;
        std::size_t removals = 0;
        Visit* visit = nullptr;
        bool failed() const;
        bool unused() const { return bytes.empty() && !whole && users.empty() && !removals; }
    };

    struct Service {
        std::shared_ptr<Provider> provider;
        std::unordered_map<StorageKey, Storage, StorageHash> storages;
        std::unordered_map<std::string, std::set<Operation>, PathHash, PathEqual> targets;
        std::map<std::uint64_t, Operation> due;
        std::vector<Storage*> failed;
    };

    struct Removal {
        struct Part {
            Service* service;
            Binding binding;
        };
        std::uint64_t request;
        std::vector<Part> parts;
    };
    struct Request {
        RequestStatus status;
        std::size_t holders = 0;
        bool released = false;
    };

    std::map<std::string, Service, std::less<>> services;
    std::map<OwnerToken, Owner> owners;
    std::map<std::string, OwnerToken> live_ids;
    std::unordered_map<std::uint64_t, Request> requests;
    std::set<std::uint64_t> changed;
    std::vector<Removal> removals;
    OwnerToken next_owner = 1;
    std::uint64_t next_request = 1, next_turn = 1;
    std::size_t active = 0, journal_bytes = 0;

    Service& service(const Assignment& assignment) {
        return services.find(assignment.locator.provider)->second;
    }
    std::vector<Service*> selected(std::span<const std::string_view> providers);
    Result<Owner*> owner(OwnerToken);
    Error valid_assignments(const std::vector<Assignment>&) const;

    RequestReceipt add_request(RequestStatus);
    void drop(std::uint64_t request);
    void erase_released(std::unordered_map<std::uint64_t, Request>::iterator);
    void touch(const RequestStatus& status) { changed.insert(status.receipt.request_id); }
    void observe(RequestStatus&);
    void summarize(RequestStatus&);
    OperationResult& result(const Operation& operation) {
        return requests.at(operation.set->request).status.operations[operation.index];
    }
    static constexpr std::uint64_t retry_turn = std::uint64_t{1} << 63;
    void set_due(Service&, const Operation&);
    void not_due(Service&, const Operation&);

    bool retries(const Operation&);

    std::vector<Removal::Part> retire(Owner&, Set&);
    void await_removal(std::uint64_t request, std::vector<Removal::Part>);

    Storage& storage(Service&, const Region&);
    void rebind(const Operation&, Storage&, const Region&);

    void forget_whole(Storage&);
    Bytes::iterator forget_byte(Storage&, Bytes::iterator);
};

}
