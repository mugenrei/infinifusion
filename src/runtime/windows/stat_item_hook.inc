namespace stat_item_hook {
using Items = infinifusion::runtime::windows::build::StatItems;
using Limit = infinifusion::game::StatItemLimit;
using Site = infinifusion::game::CodeSite;
using Word = std::uint64_t;

struct Function {
    const char* name;
    std::span<const Site> hp, mp;
    std::uint32_t hp_value = Limit::hp.original, mp_value = Limit::mp.original;
    bool broken{};
    void* original{};
};
enum : std::size_t { NahobinoAdd, DemonAdd, NahobinoPreview, DemonPreview, DemonUse, NahobinoUse };
struct State {
    infinifusion::game::code_sites::Replace replace;
    std::array<Function, 6> functions{{
        {"Stat item add (Nahobino)", Items::nahobino_add_hp, Items::nahobino_add_mp},
        {"Stat item add (demon)", Items::demon_add_hp, Items::demon_add_mp},
        {"Stat item preview (Nahobino)", Items::nahobino_preview_hp, Items::nahobino_preview_mp},
        {"Stat item preview (demon)", Items::demon_preview_hp, Items::demon_preview_mp},
        {"Stat item use (demon)", {}, Items::demon_use_mp},
        {"Stat item use (Nahobino)", {}, Items::nahobino_use_mp},
    }};
};
State* g_state{};

void move(Function& function, const infinifusion::game::GameConstant& constant, std::span<const Site> sites,
          std::uint32_t& current, std::uint32_t to) {
    if (function.broken || sites.empty() || current == to)
        return;
    const auto result = infinifusion::game::code_sites::change(constant, sites, current, to, g_state->replace);
    if (result.changed) {
        current = to;
        return;
    }
    function.broken = true;
    log_line("ERROR", std::string(function.name) + ": " + std::string(constant.name) + " " +
                          std::to_string(current) + " -> " + std::to_string(to) + " failed (" + result.message +
                          (result.uncertain ? "; sites disagree" : "") + "); this function keeps its limit");
}

Function& prepare(std::size_t index, Limit::Unit unit, Word demon) noexcept {
    auto& function = g_state->functions[index];
    try {
        if (auto* api = g_native_api.load(std::memory_order_acquire)) {
            const auto limits = api->engine().stat_item_limits(unit, static_cast<std::int32_t>(demon));
            move(function, Limit::hp, function.hp, function.hp_value, limits.hp);
            move(function, Limit::mp, function.mp, function.mp_value, limits.mp);
        }
    } catch (...) {
        native_api_fault();
    }
    return function;
}
using Fn2 = Word(__fastcall*)(Word, Word);
using Fn3 = Word(__fastcall*)(Word, Word, Word);
using Fn4 = Word(__fastcall*)(Word, Word, Word, Word);
using Fn5 = Word(__fastcall*)(Word, Word, Word, Word, Word);
Word __fastcall nahobino_add(Word stat, Word gain, Word dry_run) {
    return reinterpret_cast<Fn3>(prepare(NahobinoAdd, Limit::Unit::Nahobino, 0).original)(stat, gain, dry_run);
}
Word __fastcall demon_add(Word stat, Word index, Word gain, Word dry_run) {
    return reinterpret_cast<Fn4>(prepare(DemonAdd, Limit::Unit::Demon, index).original)(stat, index, gain, dry_run);
}
Word __fastcall nahobino_preview(Word out, Word item) {
    return reinterpret_cast<Fn2>(prepare(NahobinoPreview, Limit::Unit::Nahobino, 0).original)(out, item);
}
Word __fastcall demon_preview(Word out, Word item, Word index) {
    return reinterpret_cast<Fn3>(prepare(DemonPreview, Limit::Unit::Demon, index).original)(out, item, index);
}
Word __fastcall demon_use(Word out, Word item, Word unit, Word index, Word dry_run) {
    return reinterpret_cast<Fn5>(prepare(DemonUse, Limit::Unit::Demon, index).original)(out, item, unit, index,
                                                                                         dry_run);
}
Word __fastcall nahobino_use(Word out, Word item, Word unit, Word dry_run) {
    return reinterpret_cast<Fn4>(prepare(NahobinoUse, Limit::Unit::Nahobino, 0).original)(out, item, unit,
                                                                                          dry_run);
}

bool install(Runtime& runtime) {
    if (runtime.exe_timestamp != Items::Image::timestamp || runtime.image_size != Items::Image::image_size)
        return false;
    auto state = std::make_unique<State>();
    state->replace = code_sites::writer(runtime);
    for (const auto& function : state->functions)
        for (const auto sites : {function.hp, function.mp})
            for (const auto& site : sites)
                if (site.rva + site.size > runtime.image_size ||
                    !code_sites::holds(runtime.image_base + site.rva, site.original_bytes())) {
                    log_line("WARN", std::string(function.name) + ": a limit site does not match this build");
                    return false;
                }
    const struct {
        const Items::Entry& entry;
        void* wrapper;
    } entries[]{{Items::nahobino_add, reinterpret_cast<void*>(&nahobino_add)},
                {Items::demon_add, reinterpret_cast<void*>(&demon_add)},
                {Items::nahobino_preview, reinterpret_cast<void*>(&nahobino_preview)},
                {Items::demon_preview, reinterpret_cast<void*>(&demon_preview)},
                {Items::demon_use, reinterpret_cast<void*>(&demon_use)},
                {Items::nahobino_use, reinterpret_cast<void*>(&nahobino_use)}};
    g_state = state.release();
    for (std::size_t i = 0; i < std::size(entries); ++i) {
        const auto& entry = entries[i].entry;
        auto& function = g_state->functions[i];
        auto* trampoline = prologue_trampoline(runtime, entry.rva, entry.prologue);
        if (!trampoline)
            return false;
        function.original = trampoline;
        auto hook = std::make_unique<CertifiedEntryHook>(runtime, function.name, entry.rva, entry.prologue,
                                                         entry.rva + entry.prologue.size(), entry.following,
                                                         trampoline, entries[i].wrapper);
        if (!hook->install()) {
            VirtualFree(trampoline, 0, MEM_RELEASE);
            return false;
        }
        hook.release();
    }
    return true;
}
}
