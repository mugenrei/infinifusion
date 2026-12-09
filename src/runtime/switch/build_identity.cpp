#include "runtime/switch/build_identity.hpp"
#include "runtime/switch/build_descriptor.hpp"

extern "C" {
#include <switch/kernel/svc.h>
}

namespace infinifusion::runtime::switch_runtime {
namespace {

template <class Image>
BuildIdentityResult certify_note(std::uint64_t base, BuildIdentityResult mapping_error,
                                 BuildIdentityResult mismatch) noexcept {
    static_assert(Image::build_id_note_rva >= Image::rodata_begin);
    static_assert(Image::build_id_note_rva + Image::build_id_note.size() <= Image::rodata_end);
    const auto address = base + Image::build_id_note_rva;
    MemoryInfo region{};
    u32 page_info{};
    if (svcQueryMemory(&region, &page_info, address) || (region.type & MemState_Type) != MemType_CodeStatic ||
        region.perm != Perm_R || region.addr > address || address - region.addr > region.size ||
        Image::build_id_note.size() > region.size - (address - region.addr))
        return mapping_error;

    const auto* actual = reinterpret_cast<const volatile std::uint8_t*>(address);
    for (std::size_t i = 0; i < Image::build_id_note.size(); ++i)
        if (actual[i] != Image::build_id_note[i])
            return mismatch;
    return BuildIdentityResult::Matched;
}

}

BuildIdentityResult certify_build_identity(std::uint64_t main_base, std::uint64_t sdk_base) noexcept {
    using Result = BuildIdentityResult;
    if (!main_base || !sdk_base || main_base == sdk_base || (main_base & 4095) || (sdk_base & 4095) ||
        main_base >= build::MainImage::max_address - build::MainImage::rodata_end ||
        sdk_base >= build::MainImage::max_address - build::SdkImage::rodata_end)
        return Result::InvalidBases;
    const auto main =
        certify_note<build::MainImage>(main_base, Result::MainMappingRejected, Result::MainNoteMismatch);
    if (main != Result::Matched)
        return main;
    return certify_note<build::SdkImage>(sdk_base, Result::SdkMappingRejected, Result::SdkNoteMismatch);
}

const char* build_identity_message(BuildIdentityResult result) noexcept {
    switch (result) {
    case BuildIdentityResult::Matched:
        return "matching loaded main and SDK GNU build-ID notes";
    case BuildIdentityResult::InvalidBases:
        return "loaded image bases/alignment/extent rejected";
    case BuildIdentityResult::MainMappingRejected:
        return "main build-ID note is not in the certified immutable mapping";
    case BuildIdentityResult::MainNoteMismatch:
        return "loaded main GNU build-ID note mismatch";
    case BuildIdentityResult::SdkMappingRejected:
        return "SDK build-ID note is not in the certified immutable mapping";
    case BuildIdentityResult::SdkNoteMismatch:
        return "loaded SDK GNU build-ID note mismatch";
    }
    return "unknown build identity result";
}

}
