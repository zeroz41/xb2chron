#ifndef ML_EVENTFILETH_H
#define ML_EVENTFILETH_H

#include "mtl/AllocHandle.h"

namespace mm { namespace mtl { class IAllocator; } }

namespace ml {

class FileHandleTh;

// the kind of a file event (2.0.0 ml::CBM, FileHandleTh::call's argument): 2 a finished read, 4 a canceled or failed
// one, 9 a checked file (fw::LocalizeResource::OnFileEvent); the handle's state is one too. The kinds' names are not
// known, so it names none
enum CBM : int {};

// what a file thread hands an ml::IWorkEvent's OnFileEvent (no table: its first word is the event's kind;
// fw::LocalizeResource::OnFileEvent takes 9 for its checked file's answer, fw::ScriptInfo::OnFileEvent 2 for a
// finished read). The names of the fields are not the original's.
class EventFileTh {
public:
    // out of line on Switch 2 (0x7100B9FAC0; 2.0.0 inlines it into FileHandleTh::call): the handle's memory,
    // allocator, path, data, size and event argument, all cleared without a handle
    EventFileTh(CBM kind, FileHandleTh* handle);
    // hands over the read's data (the receiver frees it)
    void* moveFileData();
    int m_kind;
    unsigned char pad_4[0x4];
    FileHandleTh* m_handle;  // the read's (DevFileTh::readFile returned it)
    // 0x10-0x28 and 0x38: copied from the handle's 0x2C, allocator, path, data and 0x68 (DevFileNxTh::tail)
    mtl::ALLOC_HANDLE m_allocHandle;  // the handle's memory (FileHandleTh::m_allocHandle)
    unsigned char pad_14[0x4];
    mm::mtl::IAllocator* m_allocator;
    const char* m_path;
    void* m_data;
    int m_result;  // nonzero when a read succeeded (fw::ScriptInfo::OnFileEvent; DevFileNxTh::tail passes the size)
    unsigned char pad_34[0x4];
    unsigned long m_eventArg;  // the handle's m_eventArg (the name is not the original's)
};

}  // namespace ml

#endif
