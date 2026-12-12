#ifndef CLASSES_EVENT_MEMORYMANAGER_H
#define CLASSES_EVENT_MEMORYMANAGER_H

#include "mtl/AllocHandle.h"
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"
#include "mm/mtl/FixedVector.h"

namespace event { enum MSG_TYPE : int; }

namespace event {
// table 0x7100B3BE68; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::MemoryManager>
class MemoryManager : public IManager, public mm::mtl::Singleton<MemoryManager> {
public:
    // out of line (mm::mtl::Singleton<event::MemoryManager>::getPtr's static calls it)
    MemoryManager();
    // in-class: D0 and the thunks inline the destructor (the D1 symbol is clang's D2)
    virtual ~MemoryManager() {}  // slot 0
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
    // Manager's destructor calls it on the singleton (0x71000B3918, 3.0.1 symbol)
    void destroy();
    void create();
    void login();
    void render();
    // a copy of str in m_txtbufs (null for null, "" for an empty string)
    const char* createTxtbuf(const char* str);
    // inline (login's tail and OnEventProc's message 2 inline the same code): createTxtbuf's buffer str delete[]d and
    // erased from m_txtbufs; null and "" (never added) are left alone (the name is not the original's)
    void deleteTxtbuf(const char* str) {
        if (str == nullptr || *str == '\0') {
            return;
        }
        for (mm::mtl::FixedVector<char*, 512>::iterator it = m_txtbufs.begin(); it != m_txtbufs.end(); ++it) {
            if (*it == str) {
                delete[] *it;
                m_txtbufs.erase(it);
                return;
            }
        }
    }
    // inline (login's tail and OnEventProc's message 2): every buffer deleted, then the counters cleared (the name is
    // not the original's)
    void releaseTxtbufs() {
        m_reserved1048 = 0;
        m_reserved1050 = 0;
        while (!m_txtbufs.empty()) {
            deleteTxtbuf(m_txtbufs[0]);
        }
        m_txtbufs.clear();
        m_reserved14 = 0;
    }

    // bit 0: render draws the "SYS" and "RES" meters without ml::ProcDesktop::isDispInfo; the name is not the
    // original's
    unsigned int m_flags;  // 0x10
    // zeroed by the constructor and by releaseTxtbufs (login, OnEventProc's message 2); no reader seen (the name
    // is not the original's)
    unsigned int m_reserved14;  // 0x14
    // login's choice of sizes (0, or 1 to 3 for scenes of the Ira game type); the name is not the original's
    unsigned int m_sizeType;  // 0x18
    // create's "EvStatic" memory; the name is not the original's
    mtl::ALLOC_HANDLE m_static;  // 0x1c
    // the allocator the script commands come from (every event::Script*::exec passes it to operator new); create's
    // "EvSys" memory; the name is not the original's
    mtl::ALLOC_HANDLE m_handle;  // 0x20
    // create's and login's "EvRes" memory (the GPU cache's memory pool): StmPackHeader::create (0x71000C1790)
    // requests its resource from it (the name is not the original's)
    mtl::ALLOC_HANDLE m_res;  // 0x24
    // create's and login's "EvMotstm" memory; the name is not the original's
    mtl::ALLOC_HANDLE m_motstm;  // 0x28
    // the sizes of the EvStatic, EvSys, EvRes and EvMotstm memories (create sets them, login resets the last two);
    // the name is not the original's
    unsigned int m_sizes[4];  // 0x2c
    unsigned char pad_3c[0x4];
    // the buffers createTxtbuf allocates (login delete[]s each one and erases it; the destructor only clears the
    // count); the name is not the original's
    mm::mtl::FixedVector<char*, 512> m_txtbufs;  // 0x40 (count at 0x1040)
    // zeroed by the constructor and by OnEventProc's messages 2 and 4 (and login); no reader seen (the names are
    // not the original's)
    long m_reserved1048;  // 0x1048
    long m_reserved1050;  // 0x1050
    // render's frame counter (0 to 31; bit 4 blinks the full meters); the name is not the original's
    int m_frame;  // 0x1058
    unsigned char pad_105c[0x4];
};
}  // namespace event

#endif
