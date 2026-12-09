#pragma once

#include <stddef.h>
#include <stdint.h>

namespace infinifusion::platform::switch_runtime {

bool initialize_cxx_runtime();

bool initialize_module_cxx_runtime();
bool module_cxx_runtime_initialized();

void release_current_thread();
uint32_t cxx_runtime_context_count();

struct HeapUsage {
    uint64_t bootstrap;
    uint64_t bootstrap_used;
    uint64_t bootstrap_peak;
    uint64_t regions;
    uint64_t region_bytes;
    uint64_t region_free;
    bool regions_bound;
    uint32_t growth_error;
};
struct HeapReport {
    HeapUsage now;
    HeapUsage failure;
    uint64_t failures;
    uint64_t failed_size;
};
HeapReport heap_report();

bool bind_sdk_memory(uint64_t sdk_base);

}
