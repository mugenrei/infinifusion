namespace script_body_hook {
using ScriptCalls = infinifusion::runtime::windows::build::ScriptCalls;
std::atomic<infinifusion::unreal::ScriptBody> g_original{};

void __fastcall body(void* context, void* stack, void* result) {
    infinifusion::unreal::run_script_function(context, stack, result, g_original.load(std::memory_order_relaxed));
}

bool install(Runtime& runtime) {
    auto* trampoline = prologue_trampoline(runtime, ScriptCalls::script_body_rva, ScriptCalls::script_body_prologue);
    if (!trampoline)
        return false;
    g_original.store(reinterpret_cast<infinifusion::unreal::ScriptBody>(trampoline), std::memory_order_release);
    auto hook = std::make_unique<CertifiedEntryHook>(
        runtime, "Blueprint function bodies", ScriptCalls::script_body_rva, ScriptCalls::script_body_prologue,
        ScriptCalls::script_body_rva + ScriptCalls::script_body_prologue.size(), ScriptCalls::script_body_following,
        trampoline, reinterpret_cast<void*>(&body));
    if (!hook->install()) {
        g_original.store(nullptr, std::memory_order_release);
        VirtualFree(trampoline, 0, MEM_RELEASE);
        return false;
    }
    hook.release();
    return true;
}
}
