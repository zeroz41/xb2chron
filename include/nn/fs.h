#ifndef NN_FS_H
#define NN_FS_H

#include "nn/account.h"
#include "nn/result.h"

namespace nn { struct ApplicationId; }  // nn/ec.h

// NintendoSDK's nn::fs, as far as the module imports it
namespace nn { namespace fs {

struct FileHandle {
    void* handle;
};

enum OpenMode {
    OpenMode_Read = 1,
    OpenMode_Write = 2,
    OpenMode_AllowAppend = 4,
};

// a write's options (flags 0: no flush)
struct WriteOption {
    int flags;
};

Result OpenFile(FileHandle* handle, const char* path, int mode);
void CloseFile(FileHandle handle);
Result GetFileSize(long* size, FileHandle handle);
// creates an empty file of `size` bytes at path (the Wwise IO sample's open for writing)
Result CreateFile(const char* path, long size);
Result WriteFile(FileHandle handle, long offset, const void* buffer, unsigned long size, const WriteOption& option);
Result FlushFile(FileHandle handle);
Result ReadFile(unsigned long* readSize, FileHandle handle, long offset, void* buffer, unsigned long size);
// reads size bytes at offset, failing unless all of them come (ml::detail::FileLoader::readFile)
Result ReadFile(FileHandle handle, long offset, void* buffer, unsigned long size);

// the file system's allocator hooks (ml::DeviceNx::initializeSDK hands it device_detail::allocateFile and
// deallocateFile)
void SetAllocator(void* (*allocate)(unsigned long), void (*deallocate)(void*, unsigned long));

enum DirectoryEntryType {
    DirectoryEntryType_Directory = 0,
    DirectoryEntryType_File = 1,
};
// whether path names a file or a directory (ml::DevFileJobValidNxTh::asyncUpdate)
Result GetEntryType(DirectoryEntryType* type, const char* path);

// deletes the file at path (ml::DevFileNxTh::deleteFileBlock)
Result DeleteFile(const char* path);

// commits a mounted save data's writes (DevFileTh::flushSave passes "save")
Result CommitSaveData(const char* name);

// commits a mount's writes (Switch 2's DevFileTh::flushSave calls this one, 0x7100BEFC30, for "save")
Result Commit(const char* name);

// the save data of a user: whether it exists, its creation, its mount under `name` (ml::DevFileNxTh::initializeSave
// mounts "save")
bool IsSaveDataExisting(const account::Uid& uid);
Result EnsureSaveData(const account::Uid& uid);
Result MountSaveData(const char* name, const account::Uid& uid);
// the largest save data size and journal size the application may have, and the growth of a user's save data to
// them (Switch 2's ml::DevFileNxTh::initializeSave extends an existing save of the first user; the SDK's names)
void GetSaveDataSizeMax(long* outSaveDataSize, long* outSaveDataJournalSize);
Result ExtendSaveData(const account::Uid& uid, long saveDataSize, long saveDataJournalSize);
// the cache the ROM and an add-on content need to mount, and their mounts under `name` (Switch 2's
// ml::DevFileNxTh::initializeSDK mounts "rom" and each add-on content as "aoc%d"; the SDK's names)
Result QueryMountRomCacheSize(unsigned long* outSize);
Result MountRom(const char* name, void* cache, unsigned long cacheSize);
Result QueryMountAddOnContentCacheSize(unsigned long* outSize, int index);
Result MountAddOnContent(const char* name, int index, void* cache, unsigned long cacheSize);
// releases the mount `name` (ml::DevFileNxTh::finalizeSDK: "save", "rom", "aoc%d")
void Unmount(const char* name);
// another application's save data of a user: whether it exists, its mount under `name` for reading
// (gf::LoadIraSaveData::loadData)
bool IsSaveDataExisting(ApplicationId id, const account::Uid& uid);
Result MountSaveDataReadOnly(const char* name, ApplicationId id, const account::Uid& uid);

// single results of the file system (module 2), matched on the module and description bits: a missing path, a path
// that already exists, a target in use (the Wwise IO sample's open for writing; the SDK's names)
struct ResultPathNotFound {
    static bool Includes(Result result) { return (result.m_value & 0x3FFFFF) == 0x202; }
};
struct ResultPathAlreadyExists {
    static bool Includes(Result result) { return (result.m_value & 0x3FFFFF) == 0x402; }
};
struct ResultTargetLocked {
    static bool Includes(Result result) { return (result.m_value & 0x3FFFFF) == 0xE02; }
};

// the results of a lack of space (module 2, descriptions 30 to 45): EnsureSaveData's failure initializeSave gives
// up on (the SDK's name for the range)
struct ResultUsableSpaceNotEnough {
    static bool Includes(Result result) {
        return (result.m_value & 0x1FF) == 2 && ((result.m_value >> 9) & 0x1FFF) - 30 < 16;
    }
};
}}  // namespace nn::fs

#endif
