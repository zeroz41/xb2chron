#ifndef GRLIB_CGLIBCMDBUFFER_H
#define GRLIB_CGLIBCMDBUFFER_H

#include "grlib/CGLibMemPool.h"
#include "nvn/nvn.h"

namespace grlib {
// a command buffer (0xF0 bytes: CGLibSystemContext builds five in a row from 0x88) recording into a part of a
// memory pool: control memory at the part's start, command memory after it. The constructor and destructor are
// out of line (ScnRenderDrSysParmAcc's unit). The field names are not the original's.
class CGLibCmdBuffer {
public:
    CGLibCmdBuffer();
    ~CGLibCmdBuffer();
    void release();
    // the part at offset (size bytes) of the pool as command memory. SW2 (0x71008D91A0) takes no control size: it
    // reads no fourth argument and CGLibSystemContext::setup (0x71008E8C00) passes none
    void setup(unsigned int offset, unsigned int size, CGLibMemPool& pool);
    void begin();
    void end();
    // calls the recorded commands into the context's command buffer
    void call();

    // SW2 (0x118 bytes; constructor 0x71008D8FE0, setup 0x71008D91A0, begin 0x71008D92E0, end 0x71008D9350): the
    // command buffer is 0xC0 bytes, so everything after it is 0x20 on; the control memory is a buffer of its own
    NVNcommandBuffer m_cmdBuf;   // 0x00
    CGLibMemPool m_memPool;      // 0xC0: released with the buffer (nothing in this unit sets it up)
    NVNcommandHandle m_handle;   // 0xE0: end's
    unsigned int m_offset;       // 0xE8: where the command memory starts in m_pPool
    unsigned int m_cmdSize;      // 0xEC
    unsigned int m_ctrlSize;     // 0xF0: begin hands m_pCtrlMem with this size as control memory
    CGLibMemPool* m_pPool;       // 0xF8
    void* m_pCtrlMem;            // 0x100: release frees it while m_ownsCtrlMem holds (the name is not the original's)
    unsigned int m_cmdUsed;      // 0x108: end's
    unsigned int m_ctrlUsed;     // 0x10C: end's
    bool m_init;                 // 0x110: setup sets it
    bool m_ownsCtrlMem;          // 0x111: m_pCtrlMem was allocated for this buffer (the name is not the original's)
};
}  // namespace grlib

#endif
