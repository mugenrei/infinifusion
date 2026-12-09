void runtime_before_asset_postload(void*) noexcept;
void runtime_tbcr_before_parser(void*) noexcept;
void runtime_object_loaded(void*) noexcept;
using ConditionalPostLoadFn = void(__fastcall*)(void*);
class AssetLoadBoundary;
std::atomic<AssetLoadBoundary*> g_asset_load_boundary{};
void __fastcall asset_postload_wrapper(void*);
class AssetLoadBoundary {
    Runtime runtime_;
    DWORD expected_thread_{};
    void* trampoline_{};
    std::unique_ptr<CertifiedEntryHook> hook_;
    ConditionalPostLoadFn original_{};
#ifdef INFINIFUSION_DEVELOPMENT
    TableEngineProbe table_probe_;
#endif
public:
    AssetLoadBoundary(Runtime& runtime, DWORD thread)
        : runtime_(runtime), expected_thread_(thread)
#ifdef INFINIFUSION_DEVELOPMENT
          ,
          table_probe_(runtime_, thread)
#endif
    {
    }
    bool install() {
        trampoline_ = VirtualAlloc(nullptr, 20, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        if (!trampoline_)
            return false;
        auto* bytes = static_cast<std::uint8_t*>(trampoline_);
        std::copy(infinifusion::runtime::windows::build::Hooks::prologue.begin(),
                  infinifusion::runtime::windows::build::Hooks::prologue.end(), bytes);
        emit_absolute_jump(bytes + infinifusion::runtime::windows::build::Hooks::prologue.size(),
                           runtime_.image_base + infinifusion::runtime::windows::build::Hooks::entry_rva +
                               infinifusion::runtime::windows::build::Hooks::prologue.size());
        DWORD protection{};
        if (!VirtualProtect(trampoline_, 20, PAGE_EXECUTE_READ, &protection) ||
            !FlushInstructionCache(GetCurrentProcess(), trampoline_, 20)) {
            VirtualFree(trampoline_, 0, MEM_RELEASE);
            trampoline_ = nullptr;
            return false;
        }
        original_ = reinterpret_cast<ConditionalPostLoadFn>(trampoline_);
        hook_ = std::make_unique<CertifiedEntryHook>(
            runtime_, "Shared asset boundary", infinifusion::runtime::windows::build::Hooks::entry_rva,
            infinifusion::runtime::windows::build::Hooks::prologue,
            infinifusion::runtime::windows::build::Hooks::entry_rva +
                infinifusion::runtime::windows::build::Hooks::prologue.size(),
            infinifusion::runtime::windows::build::Hooks::following, trampoline_,
            reinterpret_cast<void*>(&asset_postload_wrapper));
        AssetLoadBoundary* expected{};
        if (!g_asset_load_boundary.compare_exchange_strong(expected, this))
            return false;
        if (hook_->install())
            return true;
        g_asset_load_boundary.store(nullptr);
        VirtualFree(trampoline_, 0, MEM_RELEASE);
        trampoline_ = nullptr;
        return false;
    }
    void invoke(void* object) {
        const auto flags = safe_read_at<std::uint32_t>(object, 8).value_or(0);
        if ((flags & infinifusion::runtime::windows::build::Objects::need_postload) &&
            !(flags & infinifusion::runtime::windows::build::Objects::class_default) &&
            GetCurrentThreadId() == expected_thread_) {
#ifdef INFINIFUSION_DEVELOPMENT
            table_probe_.observe(object);
#endif
            runtime_before_asset_postload(object);
        }
        original_(object);
        if ((flags & infinifusion::runtime::windows::build::Objects::need_postload) &&
            GetCurrentThreadId() == expected_thread_)
            runtime_object_loaded(object);
    }
};
void __fastcall asset_postload_wrapper(void* object) {
    g_asset_load_boundary.load(std::memory_order_acquire)->invoke(object);
}
