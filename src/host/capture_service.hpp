#pragma once
#include "core/result.hpp"
#include <chrono>
#include <cstdint>
#include <string>

namespace infinifusion::host {

struct CaptureQuery {
    std::string object;
    std::uint64_t expected_index{}, expected_serial{};
    std::uint32_t start_index{}, item_limit{64}, max_array_elements{1024}, max_depth{8};
    bool raw_fallback{true};
};

struct ReflectionQuery {
    std::uint32_t start_index{}, scan_limit{4096}, result_limit{64};
};
class CaptureService {
public:
    virtual ~CaptureService() = default;
    virtual core::Result<std::string> capture(const CaptureQuery&,
                                              std::chrono::steady_clock::time_point deadline) = 0;
    virtual core::Result<std::string> reflect(const ReflectionQuery&,
                                              std::chrono::steady_clock::time_point deadline) = 0;
};
}
