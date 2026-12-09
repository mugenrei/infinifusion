#include "runtime/switch/build_descriptor.hpp"
#include "game_filesystem.hpp"

namespace infinifusion::platform::switch_runtime {
namespace {
namespace build = infinifusion::runtime::switch_runtime::build;
struct Thunks {
    u64 entry_type{};
    u64 open_file{};
    u64 file_size{};
    u64 read_file{};
    u64 close_file{};
    u64 open_directory{};
    u64 directory_entry_count{};
    u64 close_directory{};
    u64 read_directory{};
    u64 create_file{};
    u64 set_file_size{};
    u64 flush_file{};
    u64 write_file{};
    u64 create_directory{};
    u64 delete_file{}, delete_directory{}, rename_file{}, rename_directory{};
};

Thunks game_fs;
bool is_bound{};
bool is_write_bound{};

bool read_only_executable(u64 address, const u8* expected, unsigned size = 16) {
    MemoryInfo info{};
    u32 page_info{};
    if (svcQueryMemory(&info, &page_info, address) != 0 ||
        (info.type & MemState_Type) != MemType_CodeStatic || info.perm != Perm_Rx || info.addr > address ||
        info.size < size || address - info.addr > info.size - size)
        return false;
    const auto* actual = reinterpret_cast<const volatile u8*>(address);
    for (unsigned i = 0; i < size; ++i)
        if (actual[i] != expected[i])
            return false;
    return true;
}

template <class Function> Function thunk(u64 address) {
    return reinterpret_cast<Function>(address);
}

}

bool certified_sdk_entry(u64 sdk_base, u64 rva, const u8* bytes, unsigned size, u64* address) {
    if (!sdk_base || sdk_base > ~u64{0} - rva)
        return false;
    const u64 candidate = sdk_base + rva;
    if (!read_only_executable(candidate, bytes, size))
        return false;
    *address = candidate;
    return true;
}

Result mount_game_sd_card(u64 sdk_base, const char* mount_name) {

    if (!is_bound || !sdk_base || sdk_base > ~u64{0} - build::SdkFilesystem::mount_sd_rva || !mount_name)
        return GameFilesystemInvalidArgument;
    if (!read_only_executable(sdk_base + build::SdkFilesystem::mount_sd_rva,
                              build::SdkFilesystem::mount_sd_bytes,
                              sizeof(build::SdkFilesystem::mount_sd_bytes)))
        return GameFilesystemNotBound;
    using Mount = Result (*)(const char*);
    Thunks writable{};
    if (!certified_sdk_entry(sdk_base, build::SdkFilesystem::sdk_create_file_rva,
                             build::SdkFilesystem::sdk_create_file_bytes,
                             sizeof(build::SdkFilesystem::sdk_create_file_bytes), &writable.create_file) ||
        !certified_sdk_entry(sdk_base, build::SdkFilesystem::sdk_set_file_size_rva,
                             build::SdkFilesystem::sdk_set_file_size_bytes,
                             sizeof(build::SdkFilesystem::sdk_set_file_size_bytes),
                             &writable.set_file_size) ||
        !certified_sdk_entry(sdk_base, build::SdkFilesystem::sdk_flush_file_rva,
                             build::SdkFilesystem::sdk_flush_file_bytes,
                             sizeof(build::SdkFilesystem::sdk_flush_file_bytes), &writable.flush_file) ||
        !certified_sdk_entry(sdk_base, build::SdkFilesystem::sdk_write_file_rva,
                             build::SdkFilesystem::sdk_write_file_bytes,
                             sizeof(build::SdkFilesystem::sdk_write_file_bytes), &writable.write_file) ||
        !certified_sdk_entry(sdk_base, build::SdkFilesystem::sdk_create_directory_rva,
                             build::SdkFilesystem::sdk_create_directory_bytes,
                             sizeof(build::SdkFilesystem::sdk_create_directory_bytes),
                             &writable.create_directory) ||
        !certified_sdk_entry(sdk_base, build::SdkFilesystem::delete_file_rva,
                             build::SdkFilesystem::delete_file_bytes,
                             sizeof(build::SdkFilesystem::delete_file_bytes), &writable.delete_file) ||
        !certified_sdk_entry(sdk_base, build::SdkFilesystem::delete_directory_rva,
                             build::SdkFilesystem::delete_directory_bytes,
                             sizeof(build::SdkFilesystem::delete_directory_bytes),
                             &writable.delete_directory) ||
        !certified_sdk_entry(sdk_base, build::SdkFilesystem::rename_file_rva,
                             build::SdkFilesystem::rename_file_bytes,
                             sizeof(build::SdkFilesystem::rename_file_bytes), &writable.rename_file) ||
        !certified_sdk_entry(sdk_base, build::SdkFilesystem::rename_directory_rva,
                             build::SdkFilesystem::rename_directory_bytes,
                             sizeof(build::SdkFilesystem::rename_directory_bytes),
                             &writable.rename_directory))
        return GameFilesystemNotBound;
    const Result result = thunk<Mount>(sdk_base + build::SdkFilesystem::mount_sd_rva)(mount_name);
    if (!result) {
        game_fs.create_file = writable.create_file;
        game_fs.set_file_size = writable.set_file_size;
        game_fs.flush_file = writable.flush_file;
        game_fs.write_file = writable.write_file;
        game_fs.create_directory = writable.create_directory;
        game_fs.delete_file = writable.delete_file;
        game_fs.delete_directory = writable.delete_directory;
        game_fs.rename_file = writable.rename_file;
        game_fs.rename_directory = writable.rename_directory;
        is_write_bound = true;
    }
    return result;
}

bool bind_game_filesystem(u64 main_base) {
    if (is_bound || !main_base)
        return false;

    Thunks candidate{};
    u64* addresses[]{&candidate.entry_type,
                     &candidate.open_file,
                     &candidate.file_size,
                     &candidate.read_file,
                     &candidate.close_file,
                     &candidate.open_directory,
                     &candidate.directory_entry_count,
                     &candidate.close_directory,
                     &candidate.read_directory};
    for (unsigned i = 0;
         i < sizeof(build::Filesystem::certificates) / sizeof(build::Filesystem::certificates[0]); ++i) {
        if (build::Filesystem::certificates[i].rva > ~u64{0} - main_base)
            return false;
        const u64 address = main_base + build::Filesystem::certificates[i].rva;
        if (!read_only_executable(address, build::Filesystem::certificates[i].bytes))
            return false;
        *addresses[i] = address;
    }

    game_fs = candidate;
    is_bound = true;
    return true;
}

Result game_entry_type(SdkDirectoryEntryType* type, const char* path) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!type || !path)
        return GameFilesystemInvalidArgument;
    using Function = Result (*)(SdkDirectoryEntryType*, const char*);
    return thunk<Function>(game_fs.entry_type)(type, path);
}

Result game_open_file(SdkFileHandle* file, const char* path, SdkFileOpenMode mode) {
    if (file)
        file->handle = nullptr;
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!file || !path)
        return GameFilesystemInvalidArgument;
    switch (mode) {
    case SdkFileOpenMode::Read:
        break;
    case SdkFileOpenMode::Write:
    case SdkFileOpenMode::ReadWrite:
    case SdkFileOpenMode::WriteAppend:
    case SdkFileOpenMode::ReadWriteAppend:
        if (!is_write_bound)
            return GameFilesystemWriteNotBound;
        break;
    default:
        return GameFilesystemInvalidArgument;
    }
    using Function = Result (*)(SdkFileHandle*, const char*, s32);
    return thunk<Function>(game_fs.open_file)(file, path, static_cast<s32>(mode));
}

Result game_file_size(s64* size, SdkFileHandle file) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!size || !file.handle)
        return GameFilesystemInvalidArgument;
    using Function = Result (*)(s64*, SdkFileHandle);
    return thunk<Function>(game_fs.file_size)(size, file);
}

Result game_read_file(u64* bytes_read, SdkFileHandle file, s64 offset, void* buffer, u64 buffer_size) {
    if (bytes_read)
        *bytes_read = 0;
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!bytes_read || !file.handle || (buffer_size && !buffer))
        return GameFilesystemInvalidArgument;
    using Function = Result (*)(u64*, SdkFileHandle, s64, void*, u64);
    return thunk<Function>(game_fs.read_file)(bytes_read, file, offset, buffer, buffer_size);
}

Result game_close_file(SdkFileHandle file) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!file.handle)
        return GameFilesystemInvalidArgument;
    using Function = void (*)(SdkFileHandle);
    thunk<Function>(game_fs.close_file)(file);
    return 0;
}

bool game_filesystem_write_bound() noexcept {
    return is_bound && is_write_bound;
}

Result game_create_file(const char* path, s64 size) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!path || size < 0)
        return GameFilesystemInvalidArgument;
    if (!is_write_bound)
        return GameFilesystemWriteNotBound;
    using Function = Result (*)(const char*, s64);
    return thunk<Function>(game_fs.create_file)(path, size);
}

Result game_set_file_size(SdkFileHandle file, s64 size) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!file.handle || size < 0)
        return GameFilesystemInvalidArgument;
    if (!is_write_bound)
        return GameFilesystemWriteNotBound;
    using Function = Result (*)(SdkFileHandle, s64);
    return thunk<Function>(game_fs.set_file_size)(file, size);
}

Result game_flush_file(SdkFileHandle file) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!file.handle)
        return GameFilesystemInvalidArgument;
    if (!is_write_bound)
        return GameFilesystemWriteNotBound;
    using Function = Result (*)(SdkFileHandle);
    return thunk<Function>(game_fs.flush_file)(file);
}

Result game_write_file(SdkFileHandle file, s64 offset, const void* buffer, u64 buffer_size,
                       SdkWriteOption option) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!file.handle || offset < 0 || (buffer_size && !buffer))
        return GameFilesystemInvalidArgument;
    if (!is_write_bound)
        return GameFilesystemWriteNotBound;
    using Function = Result (*)(SdkFileHandle, s64, const void*, u64, const SdkWriteOption&);
    return thunk<Function>(game_fs.write_file)(file, offset, buffer, buffer_size, option);
}

Result game_create_directory(const char* path) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!path)
        return GameFilesystemInvalidArgument;
    if (!is_write_bound)
        return GameFilesystemWriteNotBound;
    using Function = Result (*)(const char*);
    return thunk<Function>(game_fs.create_directory)(path);
}

Result game_delete_file(const char* path) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!path)
        return GameFilesystemInvalidArgument;
    if (!is_write_bound)
        return GameFilesystemWriteNotBound;
    using Function = Result (*)(const char*);
    return thunk<Function>(game_fs.delete_file)(path);
}

Result game_delete_directory(const char* path) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!path)
        return GameFilesystemInvalidArgument;
    if (!is_write_bound)
        return GameFilesystemWriteNotBound;
    using Function = Result (*)(const char*);
    return thunk<Function>(game_fs.delete_directory)(path);
}

Result game_rename_file(const char* source, const char* destination) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!source || !destination)
        return GameFilesystemInvalidArgument;
    if (!is_write_bound)
        return GameFilesystemWriteNotBound;
    using Function = Result (*)(const char*, const char*);
    return thunk<Function>(game_fs.rename_file)(source, destination);
}

Result game_rename_directory(const char* source, const char* destination) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!source || !destination)
        return GameFilesystemInvalidArgument;
    if (!is_write_bound)
        return GameFilesystemWriteNotBound;
    using Function = Result (*)(const char*, const char*);
    return thunk<Function>(game_fs.rename_directory)(source, destination);
}

Result game_open_directory(SdkDirectoryHandle* directory, const char* path) {
    if (directory)
        directory->handle = nullptr;
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!directory || !path)
        return GameFilesystemInvalidArgument;
    using Function = Result (*)(SdkDirectoryHandle*, const char*, s32);
    return thunk<Function>(game_fs.open_directory)(directory, path, 3);
}

Result game_directory_entry_count(s64* count, SdkDirectoryHandle directory) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!count || !directory.handle)
        return GameFilesystemInvalidArgument;
    using Function = Result (*)(s64*, SdkDirectoryHandle);
    return thunk<Function>(game_fs.directory_entry_count)(count, directory);
}

Result game_read_directory(s64* entries_read, SdkDirectoryEntry* entries, SdkDirectoryHandle directory,
                           s64 entry_count) {
    if (entries_read)
        *entries_read = 0;
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!entries_read || !directory.handle || entry_count < 0 || (entry_count && !entries))
        return GameFilesystemInvalidArgument;
    using Function = Result (*)(s64*, SdkDirectoryEntry*, SdkDirectoryHandle, s64);
    return thunk<Function>(game_fs.read_directory)(entries_read, entries, directory, entry_count);
}

Result game_close_directory(SdkDirectoryHandle directory) {
    if (!is_bound)
        return GameFilesystemNotBound;
    if (!directory.handle)
        return GameFilesystemInvalidArgument;
    using Function = void (*)(SdkDirectoryHandle);
    thunk<Function>(game_fs.close_directory)(directory);
    return 0;
}

}
