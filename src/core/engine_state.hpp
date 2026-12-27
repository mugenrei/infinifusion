#pragma once

#include "core/engine.hpp"
#include "core/path_identity.hpp"

#include <algorithm>
#include <array>
#include <iterator>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <utility>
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

    class Claim {
        struct Shared {
            Region region;
            std::size_t users = 1;
        };
        Shared* shared = nullptr;

    public:
        Claim() = default;
        explicit Claim(Region region) : shared(new Shared{std::move(region)}) {}
        Claim(const Claim& other) : shared(other.shared) {
            if (shared)
                ++shared->users;
        }
        Claim(Claim&& other) noexcept : shared(std::exchange(other.shared, nullptr)) {}
        Claim& operator=(Claim other) noexcept {
            std::swap(shared, other.shared);
            return *this;
        }
        ~Claim() {
            if (shared && !--shared->users)
                delete shared;
        }
        explicit operator bool() const { return shared != nullptr; }
        const Region& operator*() const { return shared->region; }
        const Region* operator->() const { return &shared->region; }

        void share_key(const Region& other) { shared->region.storage_key = other.storage_key; }
        bool operator==(const Claim&) const = default;
    };

    struct Binding {
        Storage* storage = nullptr;
        Claim region;
        std::uint64_t turn = 0;
        bool over = false;

        bool fresh = false, passed = false;
        std::shared_ptr<const Error> refused;
    };
    struct Set {
        std::shared_ptr<const PatchSet> patch;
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
        const Assignment& assignment() const { return set->patch->assignments[index]; }
        Binding& binding() const { return set->bindings[index]; }
        bool operator<(const Operation& other) const {
            if (set == other.set)
                return index < other.index;
            return owner == other.owner ? set->patch->id < other.set->patch->id
                                        : owner->token < other.owner->token;
        }

        bool weaker(const Operation& other) const {
            const auto rank = [](const Operation& operation) {
                const auto& [id, name, priority, ordering_key] = operation.owner->info;
                const auto& patch = *operation.set->patch;
                return std::tie(priority, ordering_key, id, patch.order, patch.id, operation.index);
            };
            return rank(*this) < rank(other);
        }
    };

    class Operations {
        std::vector<Operation> items;

    public:
        auto begin() const { return items.begin(); }
        auto end() const { return items.end(); }
        bool empty() const { return items.empty(); }
        void insert(const Operation& operation) {
            const auto at = std::lower_bound(items.begin(), items.end(), operation);
            if (at == items.end() || operation < *at)
                items.insert(at, operation);
        }
        void erase(const Operation& operation) {
            const auto at = std::lower_bound(items.begin(), items.end(), operation);
            if (at != items.end() && !(operation < *at))
                items.erase(at);
        }

        void add(const Operation& operation) { items.push_back(operation); }
        void sort() { std::sort(items.begin(), items.end()); }
        void erase(const Set& set) {
            std::erase_if(items, [&](const auto& operation) { return operation.set == &set; });
        }
    };

    struct Journal {
        Claim source;
        std::uint8_t baseline = 0;
        std::uint8_t last = 0;
        std::uint8_t mask = 0;
        std::uint8_t suspended = 0;
        std::uint8_t preserve = 0;
        std::uint8_t no_restore = 0;
        std::uint8_t claimed = 0;

        const Region* scope(unsigned bit) const {
            return by_source >> bit & 1u       ? &*source
                   : rare && rare->scopes[bit] ? &*rare->scopes[bit]
                                               : nullptr;
        }
        void scope(unsigned bit, const Claim& claim) {
            const auto own = static_cast<std::uint8_t>(1u << bit);
            by_source =
                static_cast<std::uint8_t>(claim && claim == source ? by_source | own : by_source & ~own);
            if (claim && claim != source)
                extra().scopes[bit] = claim;
            else if (rare)
                rare->scopes[bit] = {};
        }

        const Error& quarantine() const {
            static const Error none;
            return rare ? rare->quarantine : none;
        }
        void quarantine(Error error) {
            if (!error.ok())
                extra().quarantine = std::move(error);
            else if (rare)
                rare->quarantine = {};
        }

    private:
        struct Rare {
            std::array<Claim, 8> scopes;
            Error quarantine;
        };
        Rare& extra() { return rare ? *rare : *(rare = std::make_unique<Rare>()); }
        std::uint8_t by_source = 0;
        std::unique_ptr<Rare> rare;
    };

    class Bytes {
        std::vector<std::pair<std::uint64_t, Journal>> items;

    public:
        auto begin() { return items.begin(); }
        auto end() { return items.end(); }
        auto begin() const { return items.begin(); }
        auto end() const { return items.end(); }
        bool empty() const { return items.empty(); }
        auto lower_bound(std::uint64_t offset) {
            return std::lower_bound(items.begin(), items.end(), offset,
                                    [](const auto& item, std::uint64_t at) { return item.first < at; });
        }
        auto find(std::uint64_t offset) {
            const auto found = lower_bound(offset);
            return found != items.end() && found->first == offset ? found : items.end();
        }

        template <class Open> auto claim(std::uint64_t offset, std::size_t count, Open&& open) {
            auto at = lower_bound(offset);
            const auto first = at - items.begin();
            const auto there = static_cast<std::size_t>(
                std::find_if(at, items.end(),
                             [&](const auto& item) { return item.first - offset >= count; }) -
                at);
            if (there != count) {
                std::vector<std::pair<std::uint64_t, Journal>> grown;
                grown.reserve(items.size() + count - there);
                std::move(items.begin(), at, std::back_inserter(grown));
                for (std::size_t place = 0; place < count; ++place)
                    if (at != items.end() && at->first == offset + place)
                        grown.push_back(std::move(*at++));
                    else
                        open(place, grown.emplace_back(offset + place, Journal{}).second);
                std::move(at, items.end(), std::back_inserter(grown));
                items = std::move(grown);
            }
            return items.begin() + first;
        }
        void sweep() {
            std::erase_if(items, [](const auto& item) { return !item.second.mask; });
        }
    };
    struct WholeJournal {
        Claim region;
        std::vector<std::uint8_t> baseline;
        std::vector<std::uint8_t> last;

        struct Part {
            Claim region;
            bool no_restore;
        };
        std::map<SharedText, Part, std::less<>> parts;
        bool suspended = false;
        bool preserve = false;

        bool uncertain = false;
        Error quarantine;
    };
    struct StorageKey {
        Claim region;
        bool operator==(const StorageKey& other) const {
            return region->identity == other.region->identity &&
                   region->storage_key == other.region->storage_key;
        }
    };
    struct StorageHash {
        std::size_t operator()(const StorageKey& key) const noexcept {
            const auto& identity = key.region->identity;
            return std::hash<std::string>{}(key.region->storage_key) ^
                   static_cast<std::size_t>((identity.object_index * 31 + identity.object_serial) *
                                            0x9E3779B97F4A7C15ull);
        }
    };

    struct Storage {
        Service* service = nullptr;
        const StorageKey* key = nullptr;
        Bytes bytes;
        std::unique_ptr<WholeJournal> whole;
        Operations users;
        std::size_t removals = 0;
        Visit* visit = nullptr;
        Storage* outer = nullptr;
        std::set<Storage*> entries;
        bool failed() const;
        bool unused() const {
            return bytes.empty() && !whole && users.empty() && !removals && entries.empty();
        }
    };

    struct Service {
        std::shared_ptr<Provider> provider;
        std::unordered_map<StorageKey, Storage, StorageHash> storages;
        std::unordered_map<std::string, Operations, PathHash, PathEqual> targets;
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

    template <class Call> bool each_on(std::string_view provider, std::string_view target, Call&& call) {
        const auto service = services.find(provider);
        if (service == services.end())
            return false;
        const auto found = service->second.targets.find(std::string(target));
        bool any = false;
        if (found != service->second.targets.end())
            for (const auto& operation : found->second)
                any |= call(service->second, operation);
        return any;
    }

    ReconcileReport pass(const std::vector<Service*>&, std::vector<Operation> due);

    std::vector<Removal::Part> retire(Owner&, Set&);
    void await_removal(std::uint64_t request, std::vector<Removal::Part>);

    Storage& storage(Service&, const Claim&);
    void rebind(const Operation&, Storage&, Claim);

    Result<std::vector<std::uint8_t>> read(Service&, const Region&);

    bool acknowledge(Storage&, const Region&, const std::vector<std::uint8_t>& seen, bool restore);

    void forget_whole(Storage&);
    void forget(Journal&);
};

}
