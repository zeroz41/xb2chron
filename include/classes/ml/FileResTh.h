#ifndef CLASSES_ML_FILERESTH_H
#define CLASSES_ML_FILERESTH_H

#include "classes/ml/BaseObjectM.h"
#include "classes/ml/IWorkEvent.h"
#include "classes/ml/FileHandleTh.h"

namespace ml { class EventFileTh; }
namespace ml { enum FILE_PRIO : int; }
namespace mm { namespace mtl { class IAllocator; }}
namespace mtl { class ALLOC_HANDLE; }

namespace ml {
// table 0x7100B76DB8
// 16-byte aligned on Switch 2: its data ends at 0x108 but the D0 and readTextureMapFile's new take 0x110 bytes, and
// fw::AssetLoader's first field sits at 0x108, in this class's tail padding (the aligned member is not identified)
class alignas(16) FileResTh : public ::ml::BaseObjectM, public ::ml::IWorkEvent {
public:
    FileResTh();
    virtual ~FileResTh();  // slot 0
    virtual void setMem(void*, int, char const*, bool);  // slot 5
    // SW2's table (0x7100E62FE0) has two more slots here, so loadBlock is slot 8 (readTextureMapFile calls +0x40)
    // slot 6: sets m_data, m_size, m_timeStamp, m_extra and m_allocator from its arguments
    virtual void fn_7100BA0360(void* data, int size, unsigned long timeStamp, unsigned long extra,
                               mm::mtl::IAllocator* allocator);
    // slot 7: hands its argument, m_data and m_size to an SDK call (not recovered)
    virtual void fn_7100BA0380(void*);
    // whether the read started (fw::BdatManager::Impl's loadBdat and reloadBdat test the result)
    virtual bool loadBlock(mtl::ALLOC_HANDLE, char const*, unsigned int, unsigned int);  // slot 6
    virtual bool loadBlock(mm::mtl::IAllocator*, char const*, unsigned int);  // slot 7 (returns whether the read started, like slot 6)
    virtual bool load(mtl::ALLOC_HANDLE, char const*, unsigned int, ml::FILE_PRIO);  // slot 8
    virtual bool load(mm::mtl::IAllocator*, char const*, unsigned int, ml::FILE_PRIO);  // slot 9 (returns whether the read started)
    virtual void release();  // slot 10
    virtual bool OnFileEvent(ml::EventFileTh*);  // slot 11
    // whether its file's data is there (the data pointer is set)
    bool isExist() const;

    // the names are not the original's
    FileHandleTh* m_handle;  // set while the file is being read (fw::SoundResource::update waits for it to clear)
    void* m_data;  // the file's data (isExist tests it)
    int m_size;  // the data's size; -2 when there is no file (fw::SoundResource::update skips the data then)
    unsigned char pad_d4[0xC];
    // handed to fw::AssetData::AssignFromMemory's last parameter with the data (fw::CommonResource::update), where
    // CommonResource::updateBlock hands it what DevFileTh::readFileBlock returned through its VAL64 (the name is
    // not the original's; 1.0.0's CommonResource has a getAssetTimeStamp)
    unsigned long m_timeStamp;
    unsigned long m_extra;  // the handle's, set by OnFileEvent (the name is not the original's)
    bool m_ownsData;  // cleared when fw::AssetData::AssignFromMemory takes the data over
    unsigned char pad_f1[0x3];
    int m_state;  // 0 when built, 2 when a read ended, 3 when it failed (OnFileEvent; the name is not the original's)
    // the handle's, set by OnFileEvent (the name is not the original's): release frees m_data through it when set
    // (slot 3), else through mtl::MemManager; to 0x100, the size DrShdLgtMan::reloadShader allocates
    mm::mtl::IAllocator* m_allocator;
    // SW2's is 0x110 bytes (readTextureMapFile's new). The names are not the original's.
    // where the file's reads start: zeroed by the constructor, passed as the DevFileParamTh's m_offset by
    // loadBlock and load (all four)
    unsigned int m_readOffset;
    int m_fileResult;  // OnFileEvent copies the handle's 0x1EC (a DevFileResult) here
};
}  // namespace ml

#endif
