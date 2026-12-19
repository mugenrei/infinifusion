namespace code_sites {
using Capacity = infinifusion::runtime::windows::build::Capacity;

bool holds(const std::uint8_t* at, std::span<const std::uint8_t> bytes) noexcept {
    std::array<std::uint8_t, 8> current{};
    return bytes.size() <= current.size() &&
           infinifusion::platform::safe_copy(at, current.data(), bytes.size()) &&
           std::equal(bytes.begin(), bytes.end(), current.begin());
}

bool certified(const Runtime& runtime, const infinifusion::game::CapacitySites& binding) noexcept {
    if (runtime.exe_timestamp != Capacity::Image::timestamp || runtime.image_size != Capacity::Image::image_size)
        return false;
    return std::all_of(binding.sites.begin(), binding.sites.end(), [&](const auto& site) {
        return site.rva + site.size <= runtime.image_size &&
               holds(runtime.image_base + site.rva, site.original_bytes());
    });
}

infinifusion::game::code_sites::Replace writer(const Runtime& runtime) {
    return [base = runtime.image_base](const infinifusion::game::CodeSite& site,
                                       std::span<const std::uint8_t> expected,
                                       std::span<const std::uint8_t> replacement) {
        auto* at = base + site.rva;
        DWORD protection{}, ignored{};
        if (expected.size() != replacement.size() || !holds(at, expected) ||
            !VirtualProtect(at, replacement.size(), PAGE_EXECUTE_READWRITE, &protection))
            return false;
        std::memcpy(at, replacement.data(), replacement.size());
        FlushInstructionCache(GetCurrentProcess(), at, replacement.size());
        VirtualProtect(at, replacement.size(), protection, &ignored);
        return holds(at, replacement);
    };
}

std::vector<infinifusion::game::CapacitySites> certified_bindings(const Runtime& runtime) {
    std::vector<infinifusion::game::CapacitySites> out;
    for (const auto& binding : Capacity::bindings) {
        if (certified(runtime, binding))
            out.push_back(binding);
        else
            log_line("WARN", std::string(binding.capacity->constant.name) +
                                 " code does not match this build; it stays " +
                                 std::to_string(binding.capacity->constant.original));
    }
    return out;
}
}
