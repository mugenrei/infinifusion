#include "platform/services.hpp"
#include "runtime/switch/build_descriptor.hpp"
#include "runtime/switch/engine_bindings.hpp"
#include "runtime/switch/object_access.hpp"

namespace infinifusion::runtime::switch_runtime {
namespace {

struct WeakReference {
    std::int32_t index{-1}, serial{};
};
using Set = void (*)(const void* property, WeakReference* value, void* object);

class ObjectOperations final : public unreal::ObjectOperations {
    std::uintptr_t base_;

public:
    explicit ObjectOperations(std::uint64_t certified_main_base) : base_(certified_main_base) {}

    Outcome assign(void* object, std::int32_t) noexcept override {
        const auto set = base_ + build::Serial::setter_rva;
        if (!on_game_thread(base_) || !platform::code_matches(set, build::Serial::code))
            return {};
        WeakReference weak;
        reinterpret_cast<Set>(set)(nullptr, &weak, object);
        return {true, true, weak.index, weak.serial};
    }
    void* archetype(void* object) noexcept override {
        using Get = void* (*)(const void* klass, const void* outer, unreal::Name name, std::uint32_t flags,
                              bool up_to_date);
        const auto get = base_ + build::Archetypes::get_rva;
        const auto header = platform::safe_read<ObjectHeader>(object);
        if (!header || !on_game_thread(base_) || !platform::code_matches(get, build::Archetypes::get_prefix))
            return nullptr;
        return reinterpret_cast<Get>(get)(header->klass, header->outer, header->name, header->flags, false);
    }
    bool refresh_defaults(void* klass) noexcept override {
        const auto refresh = base_ + build::Archetypes::refresh_rva,
                   lock = base_ + build::Archetypes::lock_rva, unlock = base_ + build::Archetypes::unlock_rva;
        if (!klass || !on_game_thread(base_) ||
            !platform::code_matches(refresh, build::Archetypes::refresh) ||
            !platform::code_matches(lock, build::Archetypes::lock) ||
            !platform::code_matches(unlock, build::Archetypes::unlock))
            return false;
        auto* const mutex = static_cast<std::uint8_t*>(klass) + build::Archetypes::class_lock;
        reinterpret_cast<void (*)(void*)>(lock)(mutex);
        reinterpret_cast<void (*)(void*)>(refresh)(klass);
        reinterpret_cast<void (*)(void*)>(unlock)(mutex);
        return true;
    }
};

}

std::unique_ptr<unreal::ObjectOperations> make_object_operations(std::uint64_t certified_main_base) {
    return std::make_unique<ObjectOperations>(certified_main_base);
}

}
