#pragma once

#include <cstdint>

namespace infinifusion::runtime::switch_runtime {

enum class BuildIdentityResult : std::uint8_t {
    Matched,
    InvalidBases,
    MainMappingRejected,
    MainNoteMismatch,
    SdkMappingRejected,
    SdkNoteMismatch
};

BuildIdentityResult certify_build_identity(std::uint64_t main_base, std::uint64_t sdk_base) noexcept;
const char* build_identity_message(BuildIdentityResult) noexcept;

}
