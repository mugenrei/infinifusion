#include "runtime/windows/log.hpp"

#include "platform/worker.hpp"
#include "runtime/build_profile.hpp"
#include "runtime/log_queue.hpp"

#include <Windows.h>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

namespace infinifusion::runtime::windows {
namespace {
struct Log {
    LogQueue queue;
    std::ofstream file;
};
std::atomic<Log*> g_log{};
bool g_debug{};

std::string timestamp() {
    SYSTEMTIME now{};
    GetSystemTime(&now);
    char text[64]{};
    std::snprintf(text, sizeof(text), "%04u-%02u-%02uT%02u:%02u:%02u.%03uZ", now.wYear, now.wMonth, now.wDay,
                  now.wHour, now.wMinute, now.wSecond, now.wMilliseconds);
    return text;
}

void write(Log& log, std::vector<std::string>& records) {
    log.queue.take(records);
    for (const auto& record : records)
        log.file << record;
    const auto lost = log.queue.take_lost();
    if (lost)
        log.file << '[' << timestamp() << "] [ERROR] Runtime log out of memory; records lost=" << lost
                 << '\n';
    if (!records.empty() || lost)
        log.file.flush();
}

void work(void* context) noexcept {
    try {
        auto& log = *static_cast<Log*>(context);
        std::vector<std::string> records;
        for (;;) {
            write(log, records);
            platform::sleep_for(std::chrono::milliseconds(10));
        }
    } catch (...) {
        OutputDebugStringW(L"Infinifusion log worker failed\n");
    }
}
}

void start_log(const std::filesystem::path& folder, bool debug) {
    g_debug = debug;
    const auto current = folder / L"infinifusion.log", previous = folder / L"infinifusion.previous.log";
    std::error_code ignored;
    std::filesystem::remove(previous, ignored);
    std::filesystem::rename(current, previous, ignored);
    auto log = std::make_unique<Log>();
    log->file.open(current, std::ios::binary | std::ios::trunc);
    if (!log->file)
        return;
    if (platform::start_worker(work, log.get()))
        OutputDebugStringW(L"Infinifusion log worker could not start\n");
    else
        g_log.store(log.release(), std::memory_order_release);
}

bool debug_logging() noexcept {
    return g_debug;
}

void log_line(std::string_view level, std::string_view message) noexcept {
    auto* log = g_log.load(std::memory_order_acquire);
    if (!log || !log_enabled(level, g_debug))
        return;
    try {
        std::string record = '[' + timestamp() + "] [";
        record.append(level).append("] ").append(message).push_back('\n');
        log->queue.push(std::move(record));
    } catch (...) {
        log->queue.lost();
    }
}

}
