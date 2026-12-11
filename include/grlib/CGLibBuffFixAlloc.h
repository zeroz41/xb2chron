#ifndef GRLIB_CGLIBBUFFFIXALLOC_H
#define GRLIB_CGLIBBUFFFIXALLOC_H

#include "mtl/AllocHandle.h"
#include "grlib/CGLibMemPool.h"
#include "mm/threading/SpinLock.h"
#include "grlib/CGLibObjList.h"
#include "grlib/CGLibMemHandle.h"

namespace grlib {

// fixed-size slots handed out by id: a bit per slot says it is in use (1.0.0's symbols name the functions; the
// field names are not the original's)
class CGLibBuffFixAlloc {
public:
    CGLibBuffFixAlloc();
    ~CGLibBuffFixAlloc();
    // frees the slots and the bits
    void releaseTbl();
    // the bits for num slots of size bytes (from hTbl), and the slots themselves (from hBuff, at the alignment)
    void setupTbl(mtl::ALLOC_HANDLE hTbl, mtl::ALLOC_HANDLE hBuff, unsigned int num, unsigned int size,
                  unsigned int alignment);
    void setupTbl(mtl::ALLOC_HANDLE hTbl, unsigned int num, unsigned int size);
    // as setupTbl, the slots' memory being buffSize bytes
    void setupFixTbl(mtl::ALLOC_HANDLE hTbl, mtl::ALLOC_HANDLE hBuff, unsigned int num, unsigned int size,
                     unsigned int buffSize, unsigned int alignment);
    // SW2: allocSub under m_lock (out of line at 0x71008D6880, inlined in its own unit)
    unsigned int allocID();
    // takes the next id (marks it used, moves on to the following one) and returns it
    int createBuff();
    // allocID's search without the lock: the next id when free, else the first free bit from m_bitsIdx on,
    // wrapping; -1 when full (SW2 keeps the same bookkeeping as SW1's, the word scan moved out to fn_71008D69F0).
    // CGLibVtlMemPool::setupBuffer calls it under the share table's own lock
    int allocSub();
    void freeID(unsigned int id);
    // frees the slot p points to
    void freeBuffer(void* p);
    // a slot's memory (the name is not the original's)
    unsigned char* getBuffer(unsigned int id) const { return m_pBuff + id * m_elemSize; }
    unsigned char* m_pBuff;       // 0x00: the slots
    unsigned long* m_pBits;       // 0x08: a bit per slot, set while it is used
    unsigned int m_elemSize;      // 0x10: the bytes of one slot
    int m_useNum;                 // 0x14: the slots in use
    int m_nextID;                 // 0x18: where the next allocID looks first
    int m_num;                    // 0x1C: the slots
    unsigned int m_bitsNum;       // 0x20: the words of m_pBits
    unsigned int m_bitsIdx;       // 0x24: the word allocID searches from
    // SW2 adds a lock (every CGLibBuffFixAlloc constructor there builds a SpinLock at 0x28, e.g. CGLibBuffOcclusion's
    // at 0x71008D7470): the table is 0x30 bytes
    // freeID, freeBuffer and allocID hold it (the name is not the original's)
    mm::threading::SpinLock m_lock;
};
// the occlusion report slots (CGLibSystemContext::m_occlusion; 1.0.0's CGLibBuffOcclusion_plf functions are its
// platform part's, an empty base: getBufferSize is the slot size)
class CGLibBuffOcclusion_plf {
public:
    unsigned int getBufferSize();
    void createPlf(unsigned int num, unsigned char* pBuff) {}
    void releasePlf() {}
};
class CGLibBuffOcclusion : public CGLibBuffFixAlloc, public CGLibBuffOcclusion_plf {
public:
    CGLibBuffOcclusion();
    ~CGLibBuffOcclusion();
    void release();
    void createOcclusion(unsigned int num);
};
// the texture slots (SW2: 0x80 bytes each, createTexture; SW1 0xC0); the platform part keeps the slots' top (1.0.0: createPlf stores it, at 0)
class CGLibBuffTexture_plf {
public:
    CGLibBuffTexture_plf() : m_pTop(nullptr) {}
    void createPlf(unsigned int num, unsigned char* pBuff) { m_pTop = pBuff; }
    void releasePlf() { m_pTop = nullptr; }
    unsigned char* m_pTop;  // 0x0
};
class CGLibBuffTexture : public CGLibBuffFixAlloc, public CGLibBuffTexture_plf {
public:
    CGLibBuffTexture();
    ~CGLibBuffTexture();
    void release();
    void createTexture(unsigned int num);
};
// the NVNmemoryPool slots CGLibMemPool takes its pool object from (0x100 bytes each)
// SW2: an entry of CGLibMemPoolShareTbl, a pool several CGLibVtlMemPool share (0x20 bytes; the names are not the
// original's)
class CGLibMemPoolShareObj {
public:
    // SW2: out of line (0x71008D7B20, CGLibVtlMemPool::setupBuffer calls it)
    CGLibMemPoolShareObj(unsigned long key);
    // SW2: out of line and empty (0x71008D7B30, CGLibMemPoolShareTbl::fn_71008D82C0 calls it before freeing the slot)
    ~CGLibMemPoolShareObj();

    CGLibMemPoolShareObj* m_pPrev;  // 0x00: in its bucket's list
    CGLibMemPoolShareObj* m_pNext;  // 0x08
    unsigned long m_key;            // 0x10: what it is found by; bits 8..14 pick the bucket
    int m_refCount;                 // 0x18: its users
    unsigned int m_poolID;          // 0x1C: the context's m_memPoolTbl slot of the pool (CGLibVtlMemPool::setupBuffer)
};

// SW2: the pool entries CGLibVtlMemPool shares, in slots of its own CGLibBuffFixAlloc and 128 bucket lists
// (CGLibBuffMemPoolTbl's at 0x30, 0xC30 bytes; the name is not the original's)
class CGLibMemPoolShareTbl : public CGLibBuffFixAlloc {
public:
    // SW2: out of line (0x71008D7B40, CGLibBuffMemPoolTbl's constructor ends with a branch to it)
    CGLibMemPoolShareTbl();
    // SW2: out of line (0x71008D81A0, CGLibBuffMemPoolTbl's destructor calls it between its own two releases)
    ~CGLibMemPoolShareTbl();
    // drops a reference to the entry under the lock, unlinks and frees it when none is left; clears the pointer and
    // returns whether the entry went (CGLibVtlMemPool::release finalizes the pool then)
    bool fn_71008D82C0(CGLibMemPoolShareObj*& pObj);
    // frees the slots and empties the lists (the destructor's and createMemPoolTbl's inline part; the name is not
    // the original's)
    void release() {
        releaseTbl();
        for (int i = 0; i < 128; i++) {
            m_hashList[i].clear();
        }
    }
    // num entries of 0x20 bytes (createMemPoolTbl's inline part: its stack slots come before the caller's; the name
    // is not the original's)
    void create(unsigned int num) {
        release();
        setupTbl(CGLibMemHandle::s_hDefHandle, CGLibMemHandle::s_hDefHandle, num, 0x20, 0x100);
    }

    CGLibObjList<CGLibMemPoolShareObj> m_hashList[128];  // 0x30
};

class CGLibBuffMemPoolTbl : public CGLibBuffFixAlloc {
public:
    CGLibBuffMemPoolTbl();
    ~CGLibBuffMemPoolTbl();
    void release();
    // SW2: also sets up the share table, shareNum entries (CGLibSystemContext::setup passes 0x2000, 0x1000)
    void createMemPoolTbl(unsigned int num, unsigned int shareNum);
    // SW2 (0xC60 bytes, constructor 0x71008D83E0): the shared pools (the name is not the original's)
    CGLibMemPoolShareTbl m_shareTbl;
};
// fixed-size uniform slots in one GPU memory pool
class CGLibBuffMinUniform : public CGLibBuffFixAlloc {
public:
    CGLibBuffMinUniform();
    ~CGLibBuffMinUniform();
    void release();
    void createUniform(unsigned int size, unsigned int elemSize);
    CGLibMemPool m_pool;  // 0x28: holds m_pBuff (the name is not the original's)
};

}  // namespace grlib

#endif
