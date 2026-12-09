#include "platform/switch/file_log.hpp"

#include <limits>
#include <string>

namespace infinifusion::platform::switch_runtime {
namespace {

Result ensure_directory(const std::string& path) {
    SdkDirectoryEntryType type{};
    const Result initial = game_entry_type(&type, path.c_str());
    if (!initial)
        return type == SdkDirectoryEntryType::Directory ? 0 : GameFilesystemInvalidArgument;

    const Result created = game_create_directory(path.c_str());
    const Result check = game_entry_type(&type, path.c_str());
    if (!check && type == SdkDirectoryEntryType::Directory)
        return 0;
    return created ? created : (check ? check : GameFilesystemInvalidArgument);
}

Result ensure_parent_directories(const std::string& path) {
    const auto colon = path.find(':');
    if (colon == std::string::npos || colon + 1 >= path.size() || path[colon + 1] != '/')
        return GameFilesystemInvalidArgument;

    const std::size_t root_end = colon + 2;
    if (root_end >= path.size() || path.back() == '/')
        return GameFilesystemInvalidArgument;
    for (std::size_t start = root_end; start < path.size();) {
        const auto slash = path.find('/', start);
        const auto end = slash == std::string::npos ? path.size() : slash;
        if (end == start || (end - start == 1 && path[start] == '.') ||
            (end - start == 2 && path[start] == '.' && path[start + 1] == '.'))
            return GameFilesystemInvalidArgument;
        start = slash == std::string::npos ? path.size() : slash + 1;
    }

    const std::string root = path.substr(0, root_end);
    SdkDirectoryEntryType root_type{};
    const Result root_result = game_entry_type(&root_type, root.c_str());
    if (root_result)
        return root_result;
    if (root_type != SdkDirectoryEntryType::Directory)
        return GameFilesystemInvalidArgument;

    const auto last_slash = path.find_last_of('/');
    if (last_slash == root_end - 1)
        return 0;
    for (std::size_t index = root_end; index <= last_slash; ++index) {
        if (path[index] != '/')
            continue;
        const Result result = ensure_directory(path.substr(0, index));
        if (result)
            return result;
    }
    return 0;
}

}

FileLog::~FileLog() {
    if (file_.handle)
        (void)close();
}

Result FileLog::record(Result result) noexcept {
    last_result_ = result;
    return result;
}

Result FileLog::open(const char* path, u64 maximum_bytes) {
    if (file_.handle)
        return record(GameFilesystemInvalidArgument);
    if (!game_filesystem_write_bound())
        return record(GameFilesystemWriteNotBound);
    if (!path || !*path || !maximum_bytes ||
        maximum_bytes > static_cast<u64>(std::numeric_limits<s64>::max()))
        return record(GameFilesystemInvalidArgument);

    const std::string selected_path(path);
    const Result directories = ensure_parent_directories(selected_path);
    if (directories)
        return record(directories);

    SdkDirectoryEntryType existing_type{};
    const Result existing = game_entry_type(&existing_type, selected_path.c_str());
    if (!existing)
        return record(GameFilesystemAlreadyExists);

    Result result = game_create_file(selected_path.c_str(), 0);
    if (result)
        return record(result);
    result = game_entry_type(&existing_type, selected_path.c_str());
    if (result)
        return record(result);
    if (existing_type != SdkDirectoryEntryType::File)
        return record(GameFilesystemInvalidArgument);

    result = game_open_file(&file_, selected_path.c_str(), SdkFileOpenMode::WriteAppend);
    if (result || !file_.handle) {
        if (file_.handle)
            (void)game_close_file(file_);
        file_.handle = nullptr;
        return record(result ? result : GameFilesystemInvalidArgument);
    }
    maximum_bytes_ = maximum_bytes;
    bytes_written_ = 0;
    write_failed_ = false;
    return record(0);
}

Result FileLog::append(const void* data, u64 size) {
    if (!file_.handle)
        return record(GameFilesystemInvalidArgument);
    if (write_failed_)
        return last_result_;
    if (size && !data)
        return record(GameFilesystemInvalidArgument);
    if (size > maximum_bytes_ - bytes_written_)
        return record(GameFilesystemLogLimitExceeded);
    if (!size)
        return record(0);

    const Result result = game_write_file(file_, static_cast<s64>(bytes_written_), data, size, {0});
    if (result) {
        write_failed_ = true;
        return record(result);
    }
    bytes_written_ += size;
    return record(0);
}

Result FileLog::flush() {
    if (!file_.handle)
        return record(GameFilesystemInvalidArgument);
    if (write_failed_)
        return last_result_;
    const Result result = game_flush_file(file_);
    if (result)
        write_failed_ = true;
    return record(result);
}

Result FileLog::close() {
    if (!file_.handle)
        return record(0);
    const Result flush_result = game_flush_file(file_);
    const Result close_result = game_close_file(file_);
    if (!close_result) {
        file_.handle = nullptr;
        maximum_bytes_ = 0;
        bytes_written_ = 0;
    }
    return record(write_failed_ ? last_result_ : (flush_result ? flush_result : close_result));
}

}
