struct NativeApiRuntime : infinifusion::runtime::SharedRuntime {
    std::shared_ptr<Runtime> runtime;
    std::unique_ptr<TbcrTrace> tbcr_trace;
    DWORD game_thread{};
    std::atomic<bool> discovery_ready{};
    std::uint32_t callback_budget_us{1500};
    bool object_property_timing{};
    std::chrono::steady_clock::time_point next_object_timing{};
#ifdef INFINIFUSION_DEVELOPMENT
    std::unique_ptr<infinifusion::platform::NativeModuleLoader> module_loader{
        infinifusion::platform::make_native_module_loader()};
#endif
};
std::atomic<NativeApiRuntime*> g_native_api{};

void native_api_fault() noexcept {
    try {
        if (auto* state = g_native_api.load(std::memory_order_acquire))
            state->host.fault("native exception; further API writes stopped");
    } catch (...) {
    }
}
void runtime_before_asset_postload(void* object) noexcept {
    try {
        if (auto* state = g_native_api.load(std::memory_order_acquire))
            if (state->engine().before_postload(object) ==
                infinifusion::unreal::TbcrPublication::RecoveryUncertain) {
                RaiseFailFastException(nullptr, nullptr, 0);
                std::terminate();
            }
    } catch (...) {
        native_api_fault();
    }
}
void runtime_tbcr_before_parser(void* object) noexcept {
    try {
        if (auto* state = g_native_api.load(std::memory_order_acquire))
            if (state->engine().before_tbcr_parser(object) ==
                infinifusion::unreal::TbcrPublication::RecoveryUncertain) {
                RaiseFailFastException(nullptr, nullptr, 0);
                std::terminate();
            }
    } catch (...) {
        native_api_fault();
    }
}
void runtime_object_loaded(void* object) noexcept {
    try {
        if (auto* state = g_native_api.load(std::memory_order_acquire))
            state->engine().object_loaded(object);
    } catch (...) {
        native_api_fault();
    }
}
void runtime_object_before_component(void* actor, void* source) noexcept {
    try {
        if (auto* state = g_native_api.load(std::memory_order_acquire))
            state->engine().before_component_copy(actor, source);
    } catch (...) {
        native_api_fault();
    }
}
void native_api_tick_cpp() {
    auto* state = g_native_api.load(std::memory_order_acquire);
    if (!state || !state->discovery_ready.load(std::memory_order_acquire))
        return;
    const auto thread = GetCurrentThreadId();
    if (thread != state->game_thread) {
        state->host.fault("Tick executor moved to another thread; API stopped");
        return;
    }
    const auto started = std::chrono::steady_clock::now();
    if (state->tbcr_trace)
        state->tbcr_trace->tick(thread);
#ifdef INFINIFUSION_DEVELOPMENT
    if (auto* probe = g_blueprint_creation_probe.load(std::memory_order_acquire))
        probe->tick();
#endif
    state->engine().tick(started + std::chrono::microseconds(state->callback_budget_us), started);
    if (state->object_property_timing && started >= state->next_object_timing) {
        const auto stats = state->engine().objects().timings();
        const auto exports = state->engine().objects().export_timings();
        state->next_object_timing = started + std::chrono::seconds(1);
        log_line("API-OBJECT-PERF", "validations=" + std::to_string(stats.validations) +
                                        " roles_us=" + std::to_string(stats.roles_us) +
                                        " schema_us=" + std::to_string(stats.schema_us) +
                                        " exports_us=" + std::to_string(stats.exports_us) +
                                        " preparations_us=" + std::to_string(stats.preparations_us) +
                                        " prepared_cache_hits=" + std::to_string(stats.cache_hits) +
                                        " export_native_us=" + std::to_string(exports.native_us));
    }
}
void native_api_tick_cpp_guarded() noexcept {
    try {
        native_api_tick_cpp();
    } catch (...) {
        native_api_fault();
    }
}
void native_api_tick_guarded() noexcept {
    __try {
        native_api_tick_cpp_guarded();
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        native_api_fault();
    }
}
