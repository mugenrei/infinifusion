#pragma once

#include <stddef.h>
#include <stdint.h>

namespace infinifusion::platform::switch_runtime {

bool initialize_cxx_runtime();

bool initialize_module_cxx_runtime();

void release_current_thread();

struct HeapUsage {
    uint64_t bootstrap;
    uint64_t bootstrap_used;
    uint64_t bootstrap_peak;
    uint64_t regions;
    uint64_t region_bytes;
    uint64_t region_free;
    bool regions_bound;
};
struct HeapReport {
    HeapUsage now;
    HeapUsage failure;
    uint64_t failures;
    uint64_t failed_size;
    uint64_t game_used;
    uint64_t game_limit;
    uint64_t game_left;
    uint64_t game_unused;
};
HeapReport heap_report();

bool bind_module_heap(uint64_t main_base, uint64_t sdk_base);

}
