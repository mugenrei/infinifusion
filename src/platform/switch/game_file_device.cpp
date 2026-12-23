#include "game_file_device.hpp"

#include "game_filesystem.hpp"
#include "runtime/switch/build_descriptor.hpp"

#include <limits>

#include <cerrno>
#include <cstdio>
#include <fcntl.h>
#include <sys/iosupport.h>
#include <sys/stat.h>
#include <unistd.h>

namespace infinifusion::platform::switch_runtime {
namespace {
constexpr unsigned device_name_capacity = 32;
constexpr unsigned path_capacity = 4096;
namespace build = infinifusion::runtime::switch_runtime::build;

struct FileState {
    SdkFileHandle handle{};
    off_t offset{};
    int flags{};
};

struct DirectoryState {
    SdkDirectoryHandle handle{};
    s64 remaining{};
    char path[path_capacity + 1]{};
};

static_assert(sizeof(off_t) == sizeof(s64));
static_assert(sizeof(SdkFileHandle) == sizeof(void*));
static_assert(sizeof(SdkDirectoryHandle) == sizeof(void*));

char device_name[device_name_capacity]{};
bool registered{};
devoptab_t game_device{};

unsigned bounded_length(const char* text, unsigned limit) {
    if (!text)
        return limit;
    unsigned length{};
    while (length < limit && text[length])
        ++length;
    return length;
}

void set_error(struct _reent* reent, int error) {
    if (reent)
        reent->_errno = error;
}

int errno_from_result(Result result) {

    switch (result) {
    case build::SdkFilesystem::path_not_found:
        return ENOENT;
    case build::SdkFilesystem::path_already_exists:
        return EEXIST;
    case build::SdkFilesystem::invalid_path:
        return EINVAL;
    case build::SdkFilesystem::path_too_long:
        return ENAMETOOLONG;
    case GameFilesystemNotBound:
        return ENODEV;
    case GameFilesystemInvalidArgument:
        return EINVAL;
    case GameFilesystemWriteNotBound:
        return EROFS;
    default:
        return EIO;
    }
}

int fail(struct _reent* reent, int error) {
    set_error(reent, error);
    return -1;
}

int fail_result(struct _reent* reent, Result result) {
    return fail(reent, errno_from_result(result));
}

bool make_sdk_path(const char* input, char (&output)[path_capacity + 1], struct _reent* reent) {
    if (!registered || !input) {
        set_error(reent, registered ? EFAULT : ENODEV);
        return false;
    }
    const unsigned input_length = bounded_length(input, path_capacity + 1);
    if (input_length > path_capacity) {
        set_error(reent, ENAMETOOLONG);
        return false;
    }

    const unsigned name_length = bounded_length(device_name, device_name_capacity);
    unsigned colon = input_length;
    for (unsigned i = 0; i < input_length; ++i) {
        if (input[i] == ':') {
            colon = i;
            break;
        }
    }
    if (colon != input_length) {
        if (colon != name_length) {
            set_error(reent, ENODEV);
            return false;
        }
        for (unsigned i = 0; i < name_length; ++i) {
            if (input[i] != device_name[i]) {
                set_error(reent, ENODEV);
                return false;
            }
        }
        for (unsigned i = colon + 1; i < input_length; ++i) {
            if (input[i] == ':') {
                set_error(reent, ENODEV);
                return false;
            }
        }
        for (unsigned i = 0; i <= input_length; ++i)
            output[i] = input[i];
        return true;
    }

    const unsigned prefix_length = name_length + 1;
    const unsigned separator = input_length && input[0] == '/' ? 0 : 1;
    if (prefix_length + separator + input_length > path_capacity) {
        set_error(reent, ENAMETOOLONG);
        return false;
    }
    for (unsigned i = 0; i < name_length; ++i)
        output[i] = device_name[i];
    output[name_length] = ':';
    unsigned out = name_length + 1;
    if (!input_length || input[0] != '/')
        output[out++] = '/';
    for (unsigned i = 0; i < input_length; ++i)
        output[out++] = input[i];
    output[out] = '\0';
    return true;
}

void clear_stat(struct stat* output, mode_t mode, s64 size) {
    *output = {};
    output->st_mode = mode;
    output->st_nlink = 1;
    output->st_size = static_cast<off_t>(size);
    output->st_blksize = 512;
    output->st_blocks = static_cast<blkcnt_t>(size / 512 + (size % 512 != 0));
}

bool query_path_stat(struct _reent* reent, const char* input, struct stat* output) {
    char path[path_capacity + 1]{};
    if (!output || !make_sdk_path(input, path, reent)) {
        if (!output)
            set_error(reent, EFAULT);
        return false;
    }
    SdkDirectoryEntryType type{};
    const Result type_result = game_entry_type(&type, path);
    if (type_result) {
        set_error(reent, errno_from_result(type_result));
        return false;
    }
    if (type == SdkDirectoryEntryType::Directory) {
        clear_stat(output, S_IFDIR | (game_filesystem_write_bound() ? 0777 : 0555), 0);
        return true;
    }
    if (type != SdkDirectoryEntryType::File) {
        set_error(reent, EIO);
        return false;
    }

    SdkFileHandle file{};
    Result result = game_open_file(&file, path);
    if (!result && !file.handle)
        result = GameFilesystemInvalidArgument;
    s64 size{};
    if (!result)
        result = game_file_size(&size, file);
    Result close_result{};
    if (file.handle)
        close_result = game_close_file(file);
    if (result || close_result || size < 0) {
        set_error(reent, result ? errno_from_result(result)
                                : (close_result ? errno_from_result(close_result) : EIO));
        return false;
    }
    clear_stat(output, S_IFREG | (game_filesystem_write_bound() ? 0666 : 0444), size);
    return true;
}

int file_open(struct _reent* reent, void* opaque, const char* input, int flags, int) {
    auto* state = static_cast<FileState*>(opaque);
    if (!state)
        return fail(reent, EFAULT);
    *state = {};
    SdkFileOpenMode mode{};
    switch (flags & O_ACCMODE) {
    case O_RDONLY:
        if (flags & (O_APPEND | O_TRUNC))
            return fail(reent, EINVAL);
        mode = SdkFileOpenMode::Read;
        break;

    case O_WRONLY:
        mode = SdkFileOpenMode::WriteAppend;
        break;
    case O_RDWR:
        mode = SdkFileOpenMode::ReadWriteAppend;
        break;
    default:
        return fail(reent, EINVAL);
    }
    char path[path_capacity + 1]{};
    if (!make_sdk_path(input, path, reent))
        return -1;
    if (flags & O_CREAT) {
        const auto created = game_create_file(path, 0);
        if (created && (created != build::SdkFilesystem::path_already_exists || (flags & O_EXCL)))
            return fail_result(reent, created);
    }
    Result result = game_open_file(&state->handle, path, mode);
    if (!result && state->handle.handle && (flags & O_TRUNC))
        result = game_set_file_size(state->handle, 0);
    if (result || !state->handle.handle) {
        if (state->handle.handle)
            (void)game_close_file(state->handle);
        *state = {};
        return fail_result(reent, result ? result : GameFilesystemInvalidArgument);
    }
    state->flags = flags & (O_ACCMODE | O_APPEND | O_SYNC);
    return 0;
}

int file_close(struct _reent* reent, void* opaque) {
    auto* state = static_cast<FileState*>(opaque);
    if (!state || !state->handle.handle)
        return fail(reent, EBADF);

    const Result flushed = (state->flags & O_ACCMODE) == O_RDONLY ? 0 : game_flush_file(state->handle);
    const Result closed = game_close_file(state->handle);
    *state = {};
    const Result result = flushed ? flushed : closed;
    return result ? fail_result(reent, result) : 0;
}

ssize_t file_write(struct _reent* reent, void* opaque, const char* buffer, size_t length) {
    auto* state = static_cast<FileState*>(opaque);
    if (!state || !state->handle.handle || (state->flags & O_ACCMODE) == O_RDONLY)
        return fail(reent, EBADF);
    if (length && !buffer)
        return fail(reent, EFAULT);
    if (!length)
        return 0;
    if (state->flags & O_APPEND) {
        s64 end{};
        const auto result = game_file_size(&end, state->handle);
        if (result)
            return fail_result(reent, result);
        if (end < 0)
            return fail(reent, EIO);
        state->offset = end;
    }
    const auto requested = length > static_cast<size_t>(std::numeric_limits<ssize_t>::max())
                               ? static_cast<size_t>(std::numeric_limits<ssize_t>::max())
                               : length;
    if (state->offset < 0 || requested > static_cast<u64>(std::numeric_limits<off_t>::max() - state->offset))
        return fail(reent, EOVERFLOW);
    const auto result =
        game_write_file(state->handle, state->offset, buffer, requested, {state->flags & O_SYNC ? 1 : 0});
    if (result)
        return fail_result(reent, result);
    state->offset += static_cast<off_t>(requested);
    return static_cast<ssize_t>(requested);
}

ssize_t file_read(struct _reent* reent, void* opaque, char* buffer, size_t length) {
    auto* state = static_cast<FileState*>(opaque);
    if (!state || !state->handle.handle || (state->flags & O_ACCMODE) == O_WRONLY)
        return fail(reent, EBADF);
    if (length && !buffer)
        return fail(reent, EFAULT);
    if (!length)
        return 0;
    constexpr u64 max_read = ~u64{0} >> 1;
    const u64 requested = length > max_read ? max_read : static_cast<u64>(length);
    constexpr off_t max_offset = static_cast<off_t>(~uint64_t{0} >> 1);
    if (state->offset < 0 || requested > static_cast<u64>(max_offset - state->offset))
        return fail(reent, EOVERFLOW);
    u64 bytes_read{};
    const Result result = game_read_file(&bytes_read, state->handle, state->offset, buffer, requested);
    if (result)
        return fail_result(reent, result);
    if (bytes_read > requested)
        return fail(reent, EIO);
    state->offset += static_cast<off_t>(bytes_read);
    return static_cast<ssize_t>(bytes_read);
}

off_t file_seek(struct _reent* reent, void* opaque, off_t position, int direction) {
    auto* state = static_cast<FileState*>(opaque);
    if (!state || !state->handle.handle) {
        set_error(reent, EBADF);
        return static_cast<off_t>(-1);
    }
    off_t base{};
    if (direction == SEEK_CUR) {
        base = state->offset;
    } else if (direction == SEEK_END) {
        s64 size{};
        const Result result = game_file_size(&size, state->handle);
        if (result) {
            set_error(reent, errno_from_result(result));
            return static_cast<off_t>(-1);
        }
        if (size < 0) {
            set_error(reent, EIO);
            return static_cast<off_t>(-1);
        }
        base = static_cast<off_t>(size);
    } else if (direction != SEEK_SET) {
        set_error(reent, EINVAL);
        return static_cast<off_t>(-1);
    }

    constexpr off_t max_offset = static_cast<off_t>(~uint64_t{0} >> 1);
    constexpr off_t min_offset = -max_offset - 1;
    off_t next{};
    if ((position > 0 && base > max_offset - position) ||
        (position < 0 && (position == min_offset || base < -position))) {
        set_error(reent, position < 0 ? EINVAL : EOVERFLOW);
        return static_cast<off_t>(-1);
    }
    next = base + position;
    if (next < 0) {
        set_error(reent, EINVAL);
        return static_cast<off_t>(-1);
    }
    state->offset = next;
    return next;
}

int file_fstat(struct _reent* reent, void* opaque, struct stat* output) {
    auto* state = static_cast<FileState*>(opaque);
    if (!state || !state->handle.handle)
        return fail(reent, EBADF);
    if (!output)
        return fail(reent, EFAULT);
    s64 size{};
    const Result result = game_file_size(&size, state->handle);
    if (result)
        return fail_result(reent, result);
    if (size < 0)
        return fail(reent, EIO);
    clear_stat(output, S_IFREG | (game_filesystem_write_bound() ? 0666 : 0444), size);
    return 0;
}

int path_stat(struct _reent* reent, const char* path, struct stat* output) {
    return query_path_stat(reent, path, output) ? 0 : -1;
}

int unsupported_link(struct _reent* reent, const char*, const char*) {
    return fail(reent, ENOSYS);
}
int unsupported_chmod(struct _reent* reent, const char*, mode_t) {
    return fail(reent, ENOSYS);
}
int unsupported_fchmod(struct _reent* reent, void*, mode_t) {
    return fail(reent, ENOSYS);
}
int unsupported_utimes(struct _reent* reent, const char*, const struct timeval[2]) {
    return fail(reent, ENOSYS);
}

int path_unlink(struct _reent* reent, const char* input) {
    char path[path_capacity + 1]{};
    if (!make_sdk_path(input, path, reent))
        return -1;
    SdkDirectoryEntryType type{};
    const auto queried = game_entry_type(&type, path);
    if (queried)
        return fail_result(reent, queried);
    if (type == SdkDirectoryEntryType::Directory)
        return fail(reent, EISDIR);
    if (type != SdkDirectoryEntryType::File)
        return fail(reent, EIO);
    const auto result = game_delete_file(path);
    return result ? fail_result(reent, result) : 0;
}
int path_rename(struct _reent* reent, const char* source, const char* destination) {
    char from[path_capacity + 1]{}, to[path_capacity + 1]{};
    if (!make_sdk_path(source, from, reent))
        return -1;
    if (!make_sdk_path(destination, to, reent)) {
        if (reent && reent->_errno == ENODEV)
            set_error(reent, EXDEV);
        return -1;
    }
    SdkDirectoryEntryType type{};
    const auto queried = game_entry_type(&type, from);
    if (queried)
        return fail_result(reent, queried);
    Result result{};
    if (type == SdkDirectoryEntryType::Directory)
        result = game_rename_directory(from, to);
    else if (type == SdkDirectoryEntryType::File)
        result = game_rename_file(from, to);
    else
        return fail(reent, EIO);
    return result ? fail_result(reent, result) : 0;
}
int path_mkdir(struct _reent* reent, const char* input, int) {
    char path[path_capacity + 1]{};
    if (!make_sdk_path(input, path, reent))
        return -1;
    const auto result = game_create_directory(path);
    return result ? fail_result(reent, result) : 0;
}
int path_rmdir(struct _reent* reent, const char* input) {
    char path[path_capacity + 1]{};
    if (!make_sdk_path(input, path, reent))
        return -1;
    SdkDirectoryEntryType type{};
    const auto queried = game_entry_type(&type, path);
    if (queried)
        return fail_result(reent, queried);
    if (type != SdkDirectoryEntryType::Directory)
        return fail(reent, ENOTDIR);
    const auto result = game_delete_directory(path);
    return result ? fail_result(reent, result) : 0;
}
int file_truncate(struct _reent* reent, void* opaque, off_t size) {
    auto* state = static_cast<FileState*>(opaque);
    if (!state || !state->handle.handle || (state->flags & O_ACCMODE) == O_RDONLY)
        return fail(reent, EBADF);
    if (size < 0)
        return fail(reent, EINVAL);
    const auto result = game_set_file_size(state->handle, size);
    return result ? fail_result(reent, result) : 0;
}
int file_sync(struct _reent* reent, void* opaque) {
    auto* state = static_cast<FileState*>(opaque);
    if (!state || !state->handle.handle)
        return fail(reent, EBADF);
    const auto result = game_flush_file(state->handle);
    return result ? fail_result(reent, result) : 0;
}

DirectoryState* directory_state(DIR_ITER* iterator) {
    return iterator ? static_cast<DirectoryState*>(iterator->dirStruct) : nullptr;
}

bool open_directory_state(struct _reent* reent, DirectoryState* state, const char* path) {
    const Result open_result = game_open_directory(&state->handle, path);
    if (open_result || !state->handle.handle) {
        if (state->handle.handle)
            (void)game_close_directory(state->handle);
        state->handle = {};
        set_error(reent, errno_from_result(open_result ? open_result : GameFilesystemInvalidArgument));
        return false;
    }
    const Result count_result = game_directory_entry_count(&state->remaining, state->handle);
    if (count_result || state->remaining < 0) {
        const Result close_result = game_close_directory(state->handle);
        state->handle = {};
        state->remaining = 0;
        set_error(reent, count_result ? errno_from_result(count_result)
                                      : (close_result ? errno_from_result(close_result) : EIO));
        return false;
    }
    return true;
}

DIR_ITER* directory_open(struct _reent* reent, DIR_ITER* iterator, const char* input) {
    auto* state = directory_state(iterator);
    if (!state) {
        set_error(reent, EFAULT);
        return nullptr;
    }
    *state = {};
    if (!make_sdk_path(input, state->path, reent))
        return nullptr;
    if (!open_directory_state(reent, state, state->path))
        return nullptr;
    return iterator;
}

int directory_reset(struct _reent* reent, DIR_ITER* iterator) {
    auto* state = directory_state(iterator);
    if (!state)
        return fail(reent, EFAULT);
    if (state->handle.handle) {
        const Result close_result = game_close_directory(state->handle);
        state->handle = {};
        if (close_result)
            return fail_result(reent, close_result);
    }
    state->remaining = 0;
    if (!open_directory_state(reent, state, state->path))
        return -1;
    return 0;
}

int directory_next(struct _reent* reent, DIR_ITER* iterator, char* filename, struct stat* output) {
    auto* state = directory_state(iterator);
    if (!state || !state->handle.handle)
        return fail(reent, EBADF);
    if (!filename || !output)
        return fail(reent, EFAULT);
    if (!state->remaining)
        return fail(reent, ENOENT);

    SdkDirectoryEntry entry{};
    s64 entries_read{};
    const Result result = game_read_directory(&entries_read, &entry, state->handle, 1);
    if (result)
        return fail_result(reent, result);
    if (!entries_read) {
        state->remaining = 0;
        return fail(reent, ENOENT);
    }
    if (entries_read != 1)
        return fail(reent, EIO);
    --state->remaining;

    const unsigned name_length = bounded_length(entry.name, sizeof(entry.name));
    if (name_length == sizeof(entry.name))
        return fail(reent, EIO);
    if (name_length >= 256)
        return fail(reent, ENAMETOOLONG);
    for (unsigned i = 0; i <= name_length; ++i)
        filename[i] = entry.name[i];

    if (entry.type == static_cast<u8>(SdkDirectoryEntryType::Directory)) {
        clear_stat(output, S_IFDIR | (game_filesystem_write_bound() ? 0777 : 0555), 0);
        return 0;
    }
    if (entry.type != static_cast<u8>(SdkDirectoryEntryType::File))
        return fail(reent, EIO);

    char child[path_capacity + 1]{};
    const unsigned parent_length = bounded_length(state->path, path_capacity + 1);
    if (parent_length > path_capacity)
        return fail(reent, ENAMETOOLONG);
    unsigned used = parent_length;
    for (unsigned i = 0; i < parent_length; ++i)
        child[i] = state->path[i];
    if (!used || child[used - 1] != '/') {
        if (used == path_capacity)
            return fail(reent, ENAMETOOLONG);
        child[used++] = '/';
    }
    if (used + name_length > path_capacity)
        return fail(reent, ENAMETOOLONG);
    for (unsigned i = 0; i < name_length; ++i)
        child[used++] = filename[i];
    child[used] = '\0';
    if (!query_path_stat(reent, child, output))
        return -1;
    return 0;
}

int directory_close(struct _reent* reent, DIR_ITER* iterator) {
    auto* state = directory_state(iterator);
    if (!state)
        return fail(reent, EFAULT);
    if (!state->handle.handle)
        return 0;
    const Result result = game_close_directory(state->handle);
    state->handle = {};
    state->remaining = 0;
    return result ? fail_result(reent, result) : 0;
}

int device_chdir(struct _reent* reent, const char* path) {
    struct stat info{};
    if (!query_path_stat(reent, path, &info))
        return -1;
    if (!S_ISDIR(info.st_mode))
        return fail(reent, ENOTDIR);
    return 0;
}

}

bool register_game_device(const char* mounted_name) {
    if (registered) {
        unsigned length = bounded_length(mounted_name, device_name_capacity);
        if (!mounted_name || length >= device_name_capacity)
            return false;
        if (length != bounded_length(device_name, device_name_capacity))
            return false;
        for (unsigned i = 0; i <= length; ++i)
            if (mounted_name[i] != device_name[i])
                return false;
        return true;
    }
    if (!mounted_name)
        return false;
    const unsigned length = bounded_length(mounted_name, device_name_capacity);
    if (!length || length >= device_name_capacity)
        return false;
    for (unsigned i = 0; i < length; ++i)
        if (mounted_name[i] == ':' || mounted_name[i] == '/' || mounted_name[i] == '\\')
            return false;

    for (unsigned i = 0; i < length; ++i)
        device_name[i] = mounted_name[i];
    device_name[length] = '\0';
    char probe_path[device_name_capacity + 2]{};
    for (unsigned i = 0; i < length; ++i)
        probe_path[i] = device_name[i];
    probe_path[length] = ':';
    probe_path[length + 1] = '/';
    const int existing = FindDevice(probe_path);
    if (existing >= 0) {
        if (devoptab_list[existing] == &game_device) {
            registered = true;
            return true;
        }
        device_name[0] = '\0';
        return false;
    }

    game_device = {};
    game_device.name = device_name;
    game_device.structSize = sizeof(FileState);
    game_device.open_r = file_open;
    game_device.close_r = file_close;
    game_device.write_r = file_write;
    game_device.read_r = file_read;
    game_device.seek_r = file_seek;
    game_device.fstat_r = file_fstat;
    game_device.stat_r = path_stat;
    game_device.link_r = unsupported_link;
    game_device.unlink_r = path_unlink;
    game_device.chdir_r = device_chdir;
    game_device.rename_r = path_rename;
    game_device.mkdir_r = path_mkdir;
    game_device.dirStateSize = sizeof(DirectoryState);
    game_device.diropen_r = directory_open;
    game_device.dirreset_r = directory_reset;
    game_device.dirnext_r = directory_next;
    game_device.dirclose_r = directory_close;
    game_device.ftruncate_r = file_truncate;
    game_device.fsync_r = file_sync;
    game_device.chmod_r = unsupported_chmod;
    game_device.fchmod_r = unsupported_fchmod;
    game_device.rmdir_r = path_rmdir;
    game_device.lstat_r = path_stat;
    game_device.utimes_r = unsupported_utimes;

    if (AddDevice(&game_device) < 0) {
        device_name[0] = '\0';
        game_device = {};
        return false;
    }
    registered = true;
    return true;
}

}
