#pragma once

#include <cstddef>

extern "C" {
#include <switch/kernel/svc.h>
}

namespace infinifusion::platform::switch_runtime {

struct SdkFileHandle {
    void* handle;
};
struct SdkDirectoryHandle {
    void* handle;
};

struct SdkDirectoryEntry {
    char name[0x301];
    u8 padding_301[3];
    u8 type;
    u8 padding_305[3];
    s64 file_size;
};

enum class SdkFileOpenMode : s32 { Read = 1, Write = 2, ReadWrite = 3, WriteAppend = 6, ReadWriteAppend = 7 };

struct SdkWriteOption {
    s32 flags;
};

enum class SdkDirectoryEntryType : s32 { Directory = 0, File = 1 };

static_assert(sizeof(SdkFileHandle) == sizeof(void*));
static_assert(sizeof(SdkDirectoryHandle) == sizeof(void*));
static_assert(sizeof(SdkWriteOption) == sizeof(s32));
static_assert(offsetof(SdkDirectoryEntry, name) == 0x000);
static_assert(sizeof(SdkDirectoryEntry::name) == 0x301);
static_assert(offsetof(SdkDirectoryEntry, type) == 0x304);
static_assert(offsetof(SdkDirectoryEntry, file_size) == 0x308);
static_assert(sizeof(SdkDirectoryEntry) == 0x310);
static_assert(sizeof(SdkDirectoryEntryType) == sizeof(s32));

inline constexpr Result GameFilesystemNotBound = 0xF001;
inline constexpr Result GameFilesystemInvalidArgument = 0xF002;
inline constexpr Result GameFilesystemWriteNotBound = 0xF003;
inline constexpr Result GameFilesystemAlreadyExists = 0xF004;
inline constexpr Result GameFilesystemLogLimitExceeded = 0xF005;

bool bind_game_filesystem(u64 main_base);

bool certified_sdk_entry(u64 sdk_base, u64 rva, const u8* bytes, unsigned size, u64* address);

bool bind_sdk_threads(u64 sdk_base);

Result mount_game_sd_card(u64 sdk_base, const char* mount_name);

Result game_entry_type(SdkDirectoryEntryType* type, const char* path);
Result game_open_file(SdkFileHandle* file, const char* path, SdkFileOpenMode mode = SdkFileOpenMode::Read);
Result game_file_size(s64* size, SdkFileHandle file);
Result game_read_file(u64* bytes_read, SdkFileHandle file, s64 offset, void* buffer, u64 buffer_size);
Result game_close_file(SdkFileHandle file);
bool game_filesystem_write_bound() noexcept;
Result game_create_file(const char* path, s64 size);
Result game_set_file_size(SdkFileHandle file, s64 size);
Result game_flush_file(SdkFileHandle file);
Result game_write_file(SdkFileHandle file, s64 offset, const void* buffer, u64 buffer_size,
                       SdkWriteOption option);
Result game_create_directory(const char* path);
Result game_delete_file(const char* path);
Result game_delete_directory(const char* path);

Result game_rename_file(const char* source, const char* destination);
Result game_rename_directory(const char* source, const char* destination);

Result game_open_directory(SdkDirectoryHandle* directory, const char* path);
Result game_directory_entry_count(s64* count, SdkDirectoryHandle directory);
Result game_read_directory(s64* entries_read, SdkDirectoryEntry* entries, SdkDirectoryHandle directory,
                           s64 entry_count);
Result game_close_directory(SdkDirectoryHandle directory);

}
