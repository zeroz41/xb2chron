#ifndef AK_SOUNDENGINE_UNIT_7100195770_H
#define AK_SOUNDENGINE_UNIT_7100195770_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/unit_7100194AC0.h"
#include "nn/fs.h"

// Wwise 2024.1 low-level IO sample code (split unit unit_7100195770), no symbols, no RTTI: the base paths a file is
// looked for in, and the file system calls on Switch (nn::fs). Read like the SDK samples' CAkMultipleFileLocation
// and its NX file helpers; an inference from the code, not a name from a symbol.

// The longest path, its terminator included (inferred AK_MAX_PATH: the path buffers are 0x104 bytes).
#define AK_MAX_PATH 260
// The id of no file (inferred AK_INVALID_FILE_ID).
#define AK_INVALID_FILE_ID 0xFFFFFFFFu
// The id of no device (inferred AK_INVALID_DEVICE_ID).
#define AK_INVALID_DEVICE_ID 0xFFFFFFFFu

// The SDK's placement new: a non-throwing allocation function, so the result is checked for null before the
// object is built (TUnk_E1FAA0::fn_7100196110 tests the block once per branch).
struct AkPlacementNewKey {};
inline void* operator new(size_t size, void* memory, const AkPlacementNewKey&) throw() {
    return memory;
}
#define AkPlacementNew(_memory) ::new (_memory, AkPlacementNewKey())

// An open file (inferred AkFileDesc; 0x20 bytes, made by TUnk_E1FAA0::fn_7100196110). The names are not the
// original's.
struct TUnk_FileDesc {
    long m_fileSize = 0;
    // 0x8: the file's first block in its package, 0 outside one (TUnk_E4DC40::fn_71007324C0; inferred uSector)
    AkUInt64 m_startBlock = 0;
    nn::fs::FileHandle m_handle = {};
    AkDeviceID m_deviceId = AK_INVALID_DEVICE_ID;
    AkUInt8 pad_1C[4];
};

// The SDK packs the stream manager's structures to 4 bytes: the flags pointer sits at +0xC.
#pragma pack(push, 4)

// What the stream manager asks to open: a name, or an id with flags to make one (inferred AkFileOpenData). The names
// are not the original's.
struct TUnk_FileOpenData {
    // no name, no id, no flags, read mode (inferred AkFileOpenData's default constructor; the deferred open data's
    // constructor fn_7100B64E10 builds it)
    TUnk_FileOpenData() : m_fileName(nullptr), m_fileId(AK_INVALID_FILE_ID), m_flags(nullptr), m_openMode(0) {}
    // a file by name: no id, read mode (inferred AkFileOpenData's name constructor)
    TUnk_FileOpenData(const char* fileName, const TUnk_FileFlags* flags)
        : m_fileName(fileName), m_fileId(AK_INVALID_FILE_ID), m_flags(flags), m_openMode(0) {}
    // a file by id: no name, read mode (inferred AkFileOpenData's id constructor; the pin fn_7100B61CA0 builds one)
    TUnk_FileOpenData(AkUInt32 fileId, const TUnk_FileFlags* flags)
        : m_fileName(nullptr), m_fileId(fileId), m_flags(flags), m_openMode(0) {}

    const char* m_fileName;
    AkUInt32 m_fileId;
    const TUnk_FileFlags* m_flags;
    AkUInt32 m_openMode;  // 0 read, 1 write, 2 write with overwrite, 3 read and write

    bool isValid() const { return m_fileName != nullptr || m_fileId != AK_INVALID_FILE_ID; }
};

// An open request of a batch: the request, then the callback that gets its result and the descriptor it made
// (inferred AkAsyncFileOpenData). Its destructor (fn_7100B60E20, unit_7100B60DF0) gives back the copy of the file
// name at +0x38 (pool 7); the deferred open data's destructor (fn_7100B64E50) ends with it.
struct TUnk_AsyncFileOpenData : TUnk_FileOpenData {
    // no callback, cookie, descriptor, custom data or name copy (inferred AkAsyncFileOpenData's default constructor)
    TUnk_AsyncFileOpenData()
        : m_callback(nullptr), m_cookie(nullptr), m_fileDesc(nullptr), m_customData(nullptr),
          m_streamFileName(nullptr) {}
    ~TUnk_AsyncFileOpenData();

    void (*m_callback)(TUnk_AsyncFileOpenData* openData, AKRESULT result);
    void* m_cookie;
    TUnk_FileDesc* m_fileDesc;
    void* m_customData;      // +0x30 (role unproven; inferred pCustomData)
    char* m_streamFileName;  // +0x38: the stream's own copy of the file name (inferred pszStreamFileName)
};

// One read or write: file position, buffer size, the bytes asked for, the buffer, the callback that gets the result,
// the caller's cookie and user data (inferred AkAsyncIOTransferInfo; the queuing device's fn_7100B62F00 fills all of
// it, its cookie the transfer itself).
struct TUnk_IOTransferInfo {
    AkUInt64 m_filePosition;
    AkUInt32 m_bufferSize;
    AkUInt32 m_requestedSize;
    void* m_buffer;
    void (*m_callback)(TUnk_IOTransferInfo* transferInfo, AKRESULT result);
    void* m_cookie;
    void* m_userData;
};

#pragma pack(pop)

// What a transfer's urgency is: its deadline in ms and its priority (inferred AkIoHeuristics; the queuing device's
// fn_7100B62BE0 fills both from the task). The names are not the original's.
struct TUnk_IoHeuristics {
    AkReal32 m_deadline;
    AkInt8 m_priority;
};

// One transfer of a batch: the file, its heuristics (deadline, priority), the transfer (inferred
// BatchIoTransferItem).
struct TUnk_BatchIoTransferItem {
    TUnk_FileDesc* m_fileDesc;
    TUnk_IoHeuristics m_heuristics;
    TUnk_IOTransferInfo* m_transferInfo;
};

// The base paths files are looked for in (vtable lbl_7100E1FA78, three slots; its own table and the two classes
// that derive from it, lbl_7100E1FAA0 slots 29-31 and fn_710072E4F0's table slots 33-35, share them; inferred
// CAkMultipleFileLocation).
class TUnk_E1FA78 {
public:
    // One base path: the next one, then the characters (inferred CAkMultipleFileLocation::FilePath).
    struct FilePath {
        FilePath* m_next;
        char m_path[1];
    };

    TUnk_E1FA78();

    // opens a file through fn_7100195E60
    virtual int fn_7100195E40(const char* path, AkUInt32 openMode, bool overlapped, TUnk_FileDesc& fileDesc);
    // turns a path's backslashes into slashes
    virtual void fn_7100195FA0(char* path);
    // 1 (AK_Success) when the path names a directory, else 2 (AK_Fail)
    virtual AKRESULT fn_7100195FD0(const char* path);

    // frees every base path (inferred CAkMultipleFileLocation::Term)
    void fn_71001957A0();
    // opens a file in the first base path that has it (inferred CAkMultipleFileLocation::Open)
    AKRESULT fn_7100195800(const TUnk_FileOpenData& openData, bool overlapped, TUnk_FileDesc& fileDesc);
    // a file's full path under a base path (the first one for none): the name as given when it holds ":/", else the
    // base path, the subfolders (TUnk_PathBuilder::fn_7100195300) and the name (inferred
    // CAkMultipleFileLocation::GetFullFilePath)
    AKRESULT fn_7100195930(const TUnk_FileOpenData& openData, char* fullPath, const char* basePath);
    // every path a file was looked for at, "; " between them; 2 (AK_Fail) for none (inferred
    // CAkMultipleFileLocation::OutputSearchedPaths)
    AKRESULT fn_7100195B80(const TUnk_FileOpenData& openData, char* searchedPaths, AkInt32 size);
    // puts a base path first, a separator after it (inferred CAkMultipleFileLocation::AddBasePath)
    AKRESULT fn_7100195D00(const char* basePath);

    // opens or creates a file by mode (0 read, 1 to 2 write) through nn::fs; 1 (AK_Success), 31 for a bad mode,
    // 36, 66 or 104 for the file system's failures (inferred CAkFileHelpers::OpenFile). Inline: fn_7100195E40 still
    // passes `overlapped`, which a body the compiler may rely on would let it drop.
    static int fn_7100195E60(const char* path, AkUInt32 openMode, bool overlapped, TUnk_FileDesc& fileDesc) {
        if (openMode == 0) {
            nn::Result result = nn::fs::OpenFile(&fileDesc.m_handle, path, nn::fs::OpenMode_Read);
            if (result.IsSuccess()) {
                nn::fs::GetFileSize(&fileDesc.m_fileSize, fileDesc.m_handle);
                return AK_Success;
            }
            return nn::fs::ResultPathNotFound::Includes(result) ? AK_FileNotFound : AK_FilePermissionError;
        } else if (openMode <= 2) {
            nn::Result result = nn::fs::CreateFile(path, 0);
            if (nn::fs::ResultPathNotFound::Includes(result)) {
                return AK_PathNotFound;
            }
            if (!nn::fs::ResultPathAlreadyExists::Includes(result) && !nn::fs::ResultTargetLocked::Includes(result) &&
                nn::fs::ResultUsableSpaceNotEnough::Includes(result)) {
                return AK_FilePermissionError;
            }
            result = nn::fs::OpenFile(&fileDesc.m_handle, path, nn::fs::OpenMode_Write | nn::fs::OpenMode_AllowAppend);
            if (nn::fs::ResultPathNotFound::Includes(result)) {
                return AK_FileNotFound;
            }
            if (result.IsFailure()) {
                return AK_FilePermissionError;
            }
            fileDesc.m_fileSize = 0;
            return AK_Success;
        }
        return AK_InvalidParameter;
    }

private:
    FilePath* m_paths;
    bool m_useSubfolders;  // cleared by the constructor; the name is not the original's
};

struct TUnk_DeviceSettings;
struct TUnk_DeviceDesc;

// What the stream manager asks for the device a file opens on (vtable lbl_7100E1FBA0: its destructors, then one
// slot that returns 0; inferred AK::StreamMgr::IAkFileLocationResolver).
class TUnk_E1FBA0 {
public:
    virtual ~TUnk_E1FBA0() {}
    // 0 (AK_NotImplemented): the device is the default one (inferred GetNextPreferredDevice; the arguments are the
    // SDK's)
    virtual AKRESULT fn_71001967A0(TUnk_AsyncFileOpenData& openData, AkDeviceID& deviceId) { return AK_NotImplemented; }
};

// The calls a streaming device makes on its low-level IO (vtable lbl_7100E1FBC8: its destructors, seven pure
// slots, then one that returns 0; inferred AK::StreamMgr::IAkLowLevelIOHook). The arguments are read from
// TUnk_E1FAA0's overriders and the slots BatchOpen calls.
class TUnk_E1FBC8 {
public:
    virtual ~TUnk_E1FBC8() {}
    // closes a file and frees its descriptor (inferred Close)
    virtual AKRESULT fn_7100196320(TUnk_FileDesc* fileDesc) = 0;
    // the block size of a file's reads (inferred GetBlockSize)
    virtual AkUInt32 fn_71001963C0(TUnk_FileDesc& fileDesc) = 0;
    // describes the device for the profiler (inferred GetDeviceDesc)
    virtual void fn_71001963E0(TUnk_DeviceDesc& deviceDesc) = 0;
    // the device's data for the profiler (inferred GetDeviceData)
    virtual AkUInt32 fn_7100196400() = 0;
    // opens a batch of files, each one's callback getting the result (inferred BatchOpen)
    virtual void fn_7100196420(int count, TUnk_AsyncFileOpenData** items) = 0;
    // reads a batch of transfers (inferred BatchRead)
    virtual void fn_7100196520(int count, TUnk_BatchIoTransferItem* items) = 0;
    // writes a batch of transfers (inferred BatchWrite)
    virtual void fn_7100196660(int count, TUnk_BatchIoTransferItem* items) = 0;
    // every path a file was looked for at; 0 (AK_NotImplemented) here (inferred OutputSearchedPaths). TUnk_E1FAA0's
    // override at 0x71001962E0 carries this function's name.
    virtual AKRESULT fn_71001967F0(AKRESULT result, const TUnk_FileOpenData& openData, char* searchedPaths,
                                   AkInt32 size) {
        return AK_NotImplemented;
    }
};

// The game's low-level IO: a device that opens files in its base paths and reads and writes them through nn::fs at
// once (vtable lbl_7100E1FAA0; 0x28 bytes, its D0 frees 0x28; inferred CAkDefaultIOHookDeferred). Its code sits in
// SoundLayerManager.cpp's split range.
class TUnk_E1FAA0 : public TUnk_E1FBA0, public TUnk_E1FBC8, public TUnk_E1FA78 {
public:
    TUnk_E1FAA0();
    virtual ~TUnk_E1FAA0();

    // a new descriptor, a copy of `copy` or a closed one (inferred CreateDescriptor)
    virtual TUnk_FileDesc* fn_7100196110(const TUnk_FileDesc* copy);
    AKRESULT fn_71001967F0(AKRESULT result, const TUnk_FileOpenData& openData, char* searchedPaths,
                           AkInt32 size) override;
    void fn_7100196420(int count, TUnk_AsyncFileOpenData** items) override;
    void fn_7100196520(int count, TUnk_BatchIoTransferItem* items) override;
    void fn_7100196660(int count, TUnk_BatchIoTransferItem* items) override;
    AKRESULT fn_7100196320(TUnk_FileDesc* fileDesc) override;
    AkUInt32 fn_71001963C0(TUnk_FileDesc& fileDesc) override;
    void fn_71001963E0(TUnk_DeviceDesc& deviceDesc) override;
    AkUInt32 fn_7100196400() override;
    // opens a file into a new descriptor, freed again when the open fails (inferred Open)
    virtual AKRESULT fn_7100196230(const TUnk_FileOpenData& openData, TUnk_FileDesc*& fileDesc);

    // becomes the stream manager's resolver when it has none, creates the device (inferred Init)
    AKRESULT fn_7100196180(const TUnk_DeviceSettings& settings);
    // frees the base paths, stops being the resolver, destroys the device (inferred Term)
    void fn_71001961D0();

private:
    AkDeviceID m_deviceId;
};

#endif
