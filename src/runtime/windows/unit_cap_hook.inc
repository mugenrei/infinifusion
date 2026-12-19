namespace unit_cap_hook {
using UnitCap = infinifusion::runtime::windows::build::UnitCap;
using FactCode = infinifusion::runtime::windows::build::Facts;
struct SkillArray {
    const std::int32_t* data;
    std::int32_t count, capacity;
};
using FinalizeFn = void(__fastcall*)(std::int32_t*, SkillArray*, bool);
struct Boundary {
    FinalizeFn original;
    const std::uint8_t*(__fastcall* passive_record)(std::int32_t);
};
std::atomic<const Boundary*> g_boundary{};

class GameFacts final : public infinifusion::game::Facts {
    const Boundary& boundary_;

public:
    explicit GameFacts(const Boundary& boundary) : boundary_(boundary) {}
    const std::uint8_t* passive_record(std::int32_t skill) override { return boundary_.passive_record(skill); }
};

void __fastcall finalize(std::int32_t* stats, SkillArray* skills, bool big_cap) {
    const auto& boundary = *g_boundary.load(std::memory_order_acquire);
    std::optional<infinifusion::game::UnitCapProvider::Caps> caps;
    try {
        if (auto* state = g_native_api.load(std::memory_order_acquire)) {
            std::span<const std::int32_t> list;
            if (skills && skills->data && skills->count > 0)
                list = {skills->data, static_cast<std::size_t>(skills->count)};
            GameFacts facts(boundary);
            caps = state->engine().party_caps(big_cap, list, facts);
        }
    } catch (...) {
        native_api_fault();
    }
    boundary.original(stats, skills, caps ? true : big_cap);
    if (caps)
        infinifusion::game::UnitCapProvider::apply(stats, *caps);
}

template <std::size_t N>
bool certified(const Runtime& runtime, std::uintptr_t rva, const std::array<std::uint8_t, N>& expected) {
    if (!runtime.image_base || rva > runtime.image_size || N > runtime.image_size - rva)
        return false;
    const auto actual = safe_read<std::array<std::uint8_t, N>>(runtime.image_base + rva);
    return actual && *actual == expected;
}

bool install(Runtime& runtime) {
    if (runtime.exe_timestamp != UnitCap::Image::timestamp || runtime.image_size != UnitCap::Image::image_size ||
        !certified(runtime, FactCode::passive_record_rva, FactCode::passive_record) ||
        !certified(runtime, FactCode::passive_record_body_rva, FactCode::passive_record_body)) {
        log_line("WARN", "Unit stat finalization: the passive skill record function does not match this build");
        return false;
    }
    auto* trampoline = prologue_trampoline(runtime, UnitCap::entry_rva, UnitCap::prologue);
    if (!trampoline)
        return false;
    const auto at = [&](std::uintptr_t rva) { return runtime.image_base + rva; };
    auto boundary = std::make_unique<Boundary>(
        Boundary{reinterpret_cast<FinalizeFn>(trampoline),
                 reinterpret_cast<decltype(Boundary::passive_record)>(at(FactCode::passive_record_rva))});
    g_boundary.store(boundary.get(), std::memory_order_release);
    auto hook = std::make_unique<CertifiedEntryHook>(
        runtime, "Unit stat finalization", UnitCap::entry_rva, UnitCap::prologue,
        UnitCap::entry_rva + UnitCap::prologue.size(), UnitCap::following, trampoline,
        reinterpret_cast<void*>(&finalize));
    if (!hook->install()) {
        g_boundary.store(nullptr, std::memory_order_release);
        VirtualFree(trampoline, 0, MEM_RELEASE);
        return false;
    }
    boundary.release();
    hook.release();
    return true;
}
}
