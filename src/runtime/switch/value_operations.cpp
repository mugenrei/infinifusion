#include "platform/services.hpp"
#include "runtime/shared/value_operations.hpp"
#include "runtime/switch/build_descriptor.hpp"
#include "runtime/switch/engine_bindings.hpp"
#include "runtime/switch/object_access.hpp"

namespace infinifusion::runtime::switch_runtime {
namespace {

struct Backend {
    using Values = build::Values;
    using Objects = build::Objects;
    std::uintptr_t base;

    explicit Backend(std::uint64_t certified_main_base) : base(certified_main_base) {}
    bool admitted() const { return on_game_thread(base); }
    void* entry(std::uintptr_t rva, std::span<const std::uint8_t> bytes) const {
        return rva < build::MainImage::text_end && platform::code_matches(base + rva, bytes)
                   ? reinterpret_cast<void*>(base + rva)
                   : nullptr;
    }
    void* slot(void* object, std::ptrdiff_t offset) const {
        if (!object || (reinterpret_cast<std::uintptr_t>(object) & 7) || offset < 0)
            return nullptr;
        const auto table = platform::safe_read<std::uintptr_t>(object);

        if (!table || (*table & 7) || *table < base + build::MainImage::data_begin ||
            *table > base + build::MainImage::data_end - sizeof(void*) ||
            std::uintptr_t(offset) > base + build::MainImage::data_end - *table - sizeof(void*))
            return nullptr;
        auto* function =
            platform::safe_read_at<void*>(reinterpret_cast<const void*>(*table), offset).value_or(nullptr);
        const auto at = reinterpret_cast<std::uintptr_t>(function);
        platform::MemoryRegion region{};
        return at >= base && at - base < build::MainImage::text_end && !(at & 3) &&
                       platform::query_region(function, region) && region.executable
                   ? function
                   : nullptr;
    }

    bool import_certified() const {
        return entry(Values::validator_rva, Values::validator_bytes) &&
               entry(Values::diagnostic_rva, Values::diagnostic_bytes);
    }

    template <class... P> static bool call(void (*function)(P...), std::type_identity_t<P>... args) {
        function(args...);
        return true;
    }
    template <class R, class... P>
    static bool call(R& result, R (*function)(P...), std::type_identity_t<P>... args) {
        result = function(args...);
        return true;
    }

    static bool remove_entry(bool& removed, void* function, void* property, void* map, const void* key) {
        struct Helper {
            void *key_property, *value_property, *map;
            std::array<std::uint8_t, 24> layout;
            std::uint32_t flags;
        } helper{};
        static_assert(offsetof(Helper, layout) == 0x18 && offsetof(Helper, flags) == 0x30);
        const auto* from = static_cast<const std::uint8_t*>(property);
        if (!platform::safe_copy(from + 0x78, &helper.key_property, 2 * sizeof(void*)) ||
            !platform::safe_copy(from + 0x88, &helper.layout, sizeof(helper.layout)) ||
            !platform::safe_copy(from + 0xA0, &helper.flags, sizeof(helper.flags)))
            return false;
        helper.map = map;
        using Remove = bool (*)(Helper*, const void*);
        return call(removed, reinterpret_cast<Remove>(function), &helper, key);
    }

    static bool make_name(void* function, std::vector<char16_t>& text, unreal::Name& name) {
        using Construct = void (*)(unreal::Name*, const char16_t*, std::uint32_t);
        return call(reinterpret_cast<Construct>(function), &name, text.data(), 1);
    }

    static const void* const* diagnostics() {
        static const void* const table[]{
            reinterpret_cast<const void*>(&ErrorDevice::destroy),
            reinterpret_cast<const void*>(&ErrorDevice::destroy),
            reinterpret_cast<const void*>(&ErrorDevice::serialize),
            reinterpret_cast<const void*>(&ErrorDevice::serialize_timed),
            reinterpret_cast<const void*>(&ErrorDevice::nothing),
            reinterpret_cast<const void*>(&ErrorDevice::nothing),
            reinterpret_cast<const void*>(&ErrorDevice::nothing),
            reinterpret_cast<const void*>(&ErrorDevice::yes),
            reinterpret_cast<const void*>(&ErrorDevice::no),
            reinterpret_cast<const void*>(&ErrorDevice::no)};
        return table;
    }
};

}

std::unique_ptr<unreal::ValueOperations> make_value_operations(std::uint64_t certified_main_base) {
    return std::make_unique<NativeValues<Backend>>(certified_main_base);
}

}
