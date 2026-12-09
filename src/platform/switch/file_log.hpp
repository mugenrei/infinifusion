#pragma once

#include "platform/switch/game_filesystem.hpp"

#include <cstddef>
#include <cstdint>

namespace infinifusion::platform::switch_runtime {

class FileLog final {
public:
    FileLog() = default;
    ~FileLog();
    FileLog(const FileLog&) = delete;
    FileLog& operator=(const FileLog&) = delete;
    FileLog(FileLog&&) = delete;
    FileLog& operator=(FileLog&&) = delete;

    Result open(const char* path, u64 maximum_bytes = 2 * 1024 * 1024);
    Result append(const void* data, u64 size);
    Result flush();
    Result close();

    Result last_result() const noexcept { return last_result_; }
    u64 bytes_written() const noexcept { return bytes_written_; }
    bool is_open() const noexcept { return file_.handle != nullptr; }

private:
    Result record(Result result) noexcept;

    SdkFileHandle file_{};
    u64 maximum_bytes_{};
    u64 bytes_written_{};
    Result last_result_{};
    bool write_failed_{};
};

}
