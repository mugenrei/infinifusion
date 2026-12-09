#pragma once
#include "formats/id_spaces.hpp"
#include "infinifusion/api.h"
#include "infinifusion/sdk.hpp"
#include <filesystem>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace infinifusion::json_mods {

struct Symbol {
    std::string name;
};
struct Value {
    uint32_t kind{};
    int64_t integer{};
    uint64_t unsigned_integer{};
    double number{};
    std::string text;
    std::optional<Symbol> symbol;
    IF_Value view() const;
};
struct Edit {
    struct TbcrWrite {
        std::string property, type;
        uint32_t offset{};
        uint32_t flags{};
        std::vector<Value> values;
    };
    bool tbcr{};
    bool tbcr_update{};
    std::string tbcr_id, table_alias;
    uint32_t table_index{}, record_size{}, record_index{};
    std::vector<TbcrWrite> writes;
    std::string provider, object, row, guard, property, provenance;
    Value value;
    uint32_t flags{};
    std::optional<Symbol> row_symbol, index_symbol;
    IF_Assignment view() const;
};
struct Mod {
    std::string id, name, ordering_key;
    int32_t priority{};
    std::vector<Edit> edits;
    std::vector<formats::ids::Declaration> declarations;
    std::vector<formats::ids::Claim> claims;
};

struct Failure {
    std::string folder;
    std::string mod;
    std::string message;
};
struct Candidate {
    std::vector<Mod> mods;
    std::vector<Failure> errors;

    std::string fingerprint;
};
struct Resolution {
    std::vector<Failure> failures;
    std::vector<std::string> notes;
    bool ledger_changed{};
};

struct Compiled {
    const Mod* mod{};
    std::vector<IF_Assignment> assignments;
    std::vector<sdk::CompiledTbcr> tbcr;
};

Candidate load(const std::filesystem::path& directory, uint32_t flags);

Resolution resolve(std::vector<Mod>& mods, formats::ids::Ledger& ledger);

std::string compile(const IF_Api&, IF_Owner, const Mod&, Compiled&);
uint32_t publish(const IF_Api&, IF_Owner controller, std::span<const Compiled>, uint64_t revision, IF_Request*);

uint32_t publish(const IF_Api&, IF_Owner controller, const Candidate&, uint64_t revision, IF_Request*,
                 std::vector<Failure>* left_out = nullptr);

class Client {
public:

    Client(IF_Api api, std::filesystem::path directory, uint32_t flags, std::filesystem::path ids_file = {});
    ~Client();
    bool start();
    void poll(bool force = false, bool scan = true);
    bool has_active() const noexcept { return have_active_; }
    bool has_submission() const noexcept { return request_ != 0; }

    bool has_rejection() const noexcept { return have_rejected_ || !last_error_.empty(); }

private:
    struct Member {
        Mod mod;
        bool previous{};
    };
    void log(uint32_t level, const std::string& text);
    void log_once(uint32_t level, const std::string& text);
    void load_ledger();
    void save_ledger();
    void build_and_publish();

    bool fall_back(std::vector<Member>&, const std::string& folder, const std::string& mod,
                   const std::string& message);
    IF_Api api_{};
    IF_Owner owner_{};
    IF_Request request_{};
    uint64_t revision_{};
    std::filesystem::path directory_, ids_file_;
    uint32_t flags_{};
    Candidate candidate_;
    std::vector<Member> members_;
    std::vector<Mod> published_;
    std::map<std::string, Mod> admitted_;
    struct Refusal {
        bool previous{};
        Failure failure;
    };
    std::map<std::string, Refusal> refused_;
    formats::ids::Ledger ledger_;
    bool ledger_loaded_{};
    std::vector<std::string> logged_;
    std::string pending_fingerprint_, active_fingerprint_, rejected_fingerprint_, last_error_;
    bool awaiting_{}, have_active_{}, have_pending_{}, have_rejected_{}, manual_reload_{};
    std::string last_summary_;
    uint32_t last_admission_error_{IF_OK}, last_status_error_{IF_OK};
    std::vector<uint64_t> operation_states_;
    uint32_t removal_cursor_{};
};
}
