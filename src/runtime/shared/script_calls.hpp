#pragma once
#include "core/result.hpp"
#include "platform/services.hpp"
#include "unreal/engine_bindings.hpp"
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <optional>
#include <string>

namespace infinifusion::runtime {

template <class Descriptor>
class ScriptCallCertificate {
public:
    core::Result<const unreal::ScriptCallLayout*> get(std::uintptr_t base, bool script_bodies) {
        if (!checked_) {
            checked_ = true;
            failure_ = certify(base, script_bodies);
        }
        if (!failure_.empty())
            return core::make_error(core::ErrorCode::CapabilityUnavailable, failure_);
        return static_cast<const unreal::ScriptCallLayout*>(&layout_);
    }

private:
    static std::string hex(std::uintptr_t value) {
        char text[24]{};
        std::snprintf(text, sizeof(text), "0x%llX", static_cast<unsigned long long>(value));
        return text;
    }

    std::string certify(std::uintptr_t base, bool script_bodies) {
        if (!base)
            return "the game image base is unknown";
        layout_ = Descriptor::layout;
        layout_.natives = reinterpret_cast<unreal::ScriptCallLayout::Native*>(base + Descriptor::natives_rva);
        const auto code = [&](std::uintptr_t address, const auto& certificate) {
            std::array<std::uint8_t, 32> actual{};
            return certificate.size == 0 ||
                   (platform::safe_copy(reinterpret_cast<const void*>(address), actual.data(), certificate.size) &&
                    std::memcmp(actual.data(), certificate.prefix.data(), certificate.size) == 0);
        };
        for (const auto& handler : Descriptor::handlers) {
            const auto opcode = hex(handler.opcode);
            std::uintptr_t entry{};
            if (!platform::safe_copy(&layout_.natives[handler.opcode], &entry, sizeof(entry)))
                return "GNatives[" + opcode + "] at image+" + hex(Descriptor::natives_rva) + " is not readable";
            if (entry != base + handler.rva)
                return "GNatives[" + opcode + "] holds " + (entry >= base ? "image+" + hex(entry - base) : hex(entry)) +
                       ", not the certified handler image+" + hex(handler.rva);
            if (!code(entry, handler))
                return "the GNatives[" + opcode + "] handler at image+" + hex(handler.rva) +
                       " differs from its certificate";
        }
        if (!code(base + Descriptor::script_function.rva, Descriptor::script_function))
            return "Unreal's Blueprint function entry at image+" + hex(Descriptor::script_function.rva) +
                   " differs from its certificate";
        layout_.script_function = reinterpret_cast<unreal::ScriptCallLayout::Native>(base + Descriptor::script_function.rva);
        layout_.script_bodies = script_bodies;
        return {};
    }

    bool checked_{};
    std::string failure_;
    unreal::ScriptCallLayout layout_{};
};

}
