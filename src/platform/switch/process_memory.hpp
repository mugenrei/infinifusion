#pragma once

extern "C" {
#include <switch/kernel/svc.h>
}

namespace infinifusion::platform::switch_runtime {
struct CodePatch {
    Result result;
    bool installed;
    bool restored_on_failure;
    bool alias_unmapped;
};

CodePatch replace_code(u64 address, const u8* expected, const u8* replacement, unsigned size);

CodePatch hook_entry(u64 entry, const u8* expected, u64 callback, u64& resume);
}
