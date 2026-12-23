#pragma once

#include <chrono>
#include <cstdint>

namespace infinifusion::platform {

std::uint32_t start_worker(void (*work)(void* context) noexcept, void* context);

std::uint64_t current_thread_id() noexcept;
void sleep_for(std::chrono::milliseconds duration) noexcept;

}
