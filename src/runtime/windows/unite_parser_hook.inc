namespace unite_parser_hook {
using UniteParser = infinifusion::runtime::windows::build::UniteParser;

using ParserFn = std::uint64_t(__fastcall*)(void*, void*);
std::atomic<ParserFn> g_original{};

std::uint64_t __fastcall parser(void* table, void* asset) {
    runtime_tbcr_before_parser(asset);
    return g_original.load(std::memory_order_relaxed)(table, asset);
}

bool install(Runtime& runtime) {
    auto* trampoline = prologue_trampoline(runtime, UniteParser::entry_rva, UniteParser::prologue);
    if (!trampoline)
        return false;
    g_original.store(reinterpret_cast<ParserFn>(trampoline), std::memory_order_release);
    auto hook = std::make_unique<CertifiedEntryHook>(
        runtime, "Unite table parser", UniteParser::entry_rva, UniteParser::prologue,
        UniteParser::entry_rva + UniteParser::prologue.size(), UniteParser::following, trampoline,
        reinterpret_cast<void*>(&parser));
    if (!hook->install()) {
        g_original.store(nullptr, std::memory_order_release);
        VirtualFree(trampoline, 0, MEM_RELEASE);
        return false;
    }
    hook.release();
    return true;
}
}
