#ifndef GRLIB_CGLIBVTLMEMPOOL_H
#define GRLIB_CGLIBVTLMEMPOOL_H

#include "nvn/nvn.h"

namespace grlib {
class CGLibMemPoolShareObj;

// a pool of GPU memory that vertex buffers take parts of (CGLibVtxVertex::createMemVertexBuff). setupBuffer
// shares the pool of a CGLibMemPoolAdder pool holding the buffer, else makes its own. The field names are not the
// original's.
class CGLibVtlMemPool {
public:
    CGLibVtlMemPool();
    ~CGLibVtlMemPool();
    void release();
    void setupBuffer(void* buffer, unsigned int size);
    // Switch 2 only, empty: ml::DebDrawCmd::end passes the frame's byte offset and size where Switch 1 flushed its
    // vertex buffer's cache (CGLibVtxVertex::unlock)
    void fn_71008D8D10(unsigned int offset, unsigned int size);
    // frees the pool once the GPU is done with it
    void delayRelease();
    NVNmemoryPool* m_pPool;        // 0x0: its own (a slot of the context's m_memPoolTbl) or the shared one
    unsigned long m_gpuAddress;    // 0x8, the GPU address of m_pMem
    // SW2 adds 8 bytes here: m_size is at 0x18, m_pMem at 0x30 and the pool is 0x38 bytes. The constructor clears it;
    // release hands it to the system context's m_memPoolTbl.m_shareTbl.fn_71008D82C0 (the name is not the original's)
    CGLibMemPoolShareObj* m_pShareEntry;
    unsigned int m_size;           // 0x10: 0 while there is no buffer
    unsigned long m_offset;        // 0x18: m_pMem's offset into the shared pool
    bool m_isOwner;                // 0x20: m_pPool is its own
    unsigned char* m_pMem;         // 0x28, the pool's memory
};
}  // namespace grlib

#endif
