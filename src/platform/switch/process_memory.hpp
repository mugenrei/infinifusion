#pragma once

extern "C" {
#include <switch/kernel/svc.h>
}

namespace infinifusion::platform::switch_runtime {
struct MemoryProbe {
    const char* stage;
    Result result;
    u64 source;
    u64 alias;
    bool same_bytes;
    bool alias_rw;
    bool unmapped;
    bool source_unchanged;
    bool alias_retained;
};

MemoryProbe probe_code_alias(u64 code_address);

struct CodePatch {
    Result result;
    bool installed;
    bool restored_on_failure;
    bool alias_unmapped;
};

CodePatch replace_startup_code(u64 address, const u8* expected, const u8* replacement, unsigned size);
}
