#ifndef CLASSES_ML_DEVFILENXTH_H
#define CLASSES_ML_DEVFILENXTH_H

#include "classes/ml/DevFileAccessor.h"
#include "classes/ml/Device.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "ml/CriticalSection.h"
#include "ml/OpenReadParam.h"
#include "mm/mtl/FixedArray.h"
#include "mm/mtl/UniquePtr.h"
#include "mtl/MemManager.h"
#include "nn/account.h"

namespace ml { class DevFileParamTh; }
namespace ml { enum DevFileResult : int; }  // an enum: writeBlock stores 0 through it as an int
namespace ml { class FileHandleTh; }
namespace mm { class VAL64; }
namespace mm { namespace mtl { template <int LEN> class FixStr; } }

namespace ml {
// table 0x7100B76AE0; base at 0x8 mm::mtl::PtrSingleton<DevFileNxTh> (the constructor stores its table there)
class DevFileNxTh : public ::ml::DevFileAccessor, public ::mm::mtl::PtrSingleton<DevFileNxTh> {
public:
    virtual ~DevFileNxTh();  // slot 0
    virtual bool initialize();  // slot 2
    virtual bool finalize();  // slot 3
    virtual void tail();  // slot 4
    virtual int addressAlignment();  // slot 5
    virtual bool readBlock(ml::FileHandleTh*, char const*);  // slot 7
    virtual bool readBlockSlice(ml::FileHandleTh*, char const*, void*, unsigned int);  // slot 8
    virtual int getFileSize(char const*, mm::VAL64*, char const*);  // slot 9
    virtual bool writeBlock(ml::FileHandleTh*, ml::DevFileResult&);  // slot 10
    virtual ml::DevFileJobTh* createLoader(mtl::ALLOC_HANDLE);  // slot 11
    virtual ml::DevFileWriterTh* createWriter(mtl::ALLOC_HANDLE);  // slot 12
    virtual ml::DevFileJobTh* createFileValid(mtl::ALLOC_HANDLE);  // slot 13
    virtual bool rfOpen(ml::FileHandleTh*, char const*);  // slot 14
    virtual bool rfRead(ml::FileHandleTh*, ml::DevFileParamTh const&);  // slot 15
    virtual bool rfIsBusy(ml::FileHandleTh*);  // slot 16
    virtual bool rfClose(ml::FileHandleTh*);  // slot 17
    virtual bool rfIsUsedChannel(unsigned int);  // slot 18
    virtual bool getFilesBlock(char*&, int&, mtl::ALLOC_HANDLE, char const*, char const*);  // slot 19
    // slot 20, 0x7100B96AE0: dir with a '/' appended unless it ends in '/' or '\', out emptied, then
    // fn_7100B96BA0 walks it
    virtual bool fn_7100B96AE0(std::vector<mm::mtl::FixStr<768>>& out, char const* dir, char const* ext);
    // 0x7100B96BA0: opens the media path of dir (nn::fs::OpenDirectory), appends every file's dir-relative path
    // (filtered by extension when ext is given) to out and recurses into the subdirectories except . and ..
    static bool fn_7100B96BA0(std::vector<mm::mtl::FixStr<768>>& out, char const* dir, char const* ext);
    virtual bool deleteFileBlock(char const*);  // slot 21
    virtual const char* getMediaRootPath() const;  // slot 22

    DevFileNxTh(mtl::ALLOC_HANDLE handle);

    // what the constructor allocates (0x1828 bytes, value-initialized); the field names are inferred
    struct Impl {
        mm::mtl::FixedArray<OpenReadParam, 13> m_params;  // the read channels (rfIsUsedChannel indexes them)
        // set by finalize: the read channels' threads leave their loop (stored atomically)
        bool m_quit;
        // how many read channel threads run (thFileLoader counts itself in and out; finalize waits for 0)
        int m_threadCount;
        CriticalSection m_cs;
    };

    unsigned char pad_10[4];
    mtl::ALLOC_HANDLE m_alloc;  // the handle the constructor is given (the name is not the original's)
    // 0 before initialize, 1 its loader threads run; finalize steps 2 (told to quit), 3 (all stopped), 4 (released)
    // (the name is not the original's)
    int m_state;
    mm::mtl::UniquePtr<Impl> m_impl;
    // named by the symbols: DeviceNx::initializeSDK calls them (the SDK's file setup, then the save data's)
    // Switch 2's takes no parameter: it never reads x0 and DeviceNx::initializeSDK passes none
    static void initializeSDK();
    static void initializeSave();
    // named by the symbols: releases what initializeSDK and initializeSave mounted and opened
    static void finalizeSDK();
    // named by the symbols: a read channel's thread (its argument is the channel's OpenReadParam): waits for
    // DevFileTh's setup, then runs thUpdate
    static unsigned int thFileLoader(void* arg);
    // named by the symbols: a read channel's loop (reads what the channel's request asks for until the Impl stops);
    // thFileLoader calls it with no object set up, so it reads only its argument
    void thUpdate(void* arg);
    // named by the symbols: the path the file system opens for path (the medium's root, then path;
    // DevFileJobValidNxTh::asyncUpdate passes its request's path)
    static void getMediaPath(mm::mtl::FixStr<256>& out, const char* path);
    // set while the save data is mounted (DevFileTh::flushSave commits it then; named by the symbols)
    static bool m_mountSave;
    // named by the symbols: set once initializeSDK has mounted "rom"
    static bool m_mountRom;
    // named by the symbols: set by initializeSave once the preselected user is open (m_appuser)
    static bool m_validuser;
    static nn::account::UserHandle m_appuser;
    // named by the symbols: the installed add-on content indices, and the mount cache of each (null when unmounted)
    static int m_AocListupBuffer[16];
    static void* m_mountAoc[16];
};

// the open preselected user's id: zero until a user is open, then nn::account::TryOpenPreselectedUser opens one
// into a handle of its own unit (0x71011DA010) and GetUserId fills the cached id (0x71011DA000). Out of line after
// MicroThread's code; DevFileNxTh::initializeSave and LoadIraSaveData::loadData call it (Switch 1 read
// DevFileNxTh::m_appuser in their place).
nn::account::Uid fn_7100BC2350();
// closes that user handle (0x71011DA010: nn::account::CloseUser, tail call); 0x7100BC23B0, right after
// fn_7100BC2350. Switch 2's DevFileNxTh::finalizeSDK calls it unconditionally where Switch 1 closed m_appuser
void fn_7100BC23B0();
}  // namespace ml

#endif
