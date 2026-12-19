#ifndef ML_DRRESMDOSEAMMEMMAN_H
#define ML_DRRESMDOSEAMMEMMAN_H

#include <string.h>

#include "classes/ml/DrResMdoSeamMemObj.h"
#include "mm/mtl/Map.h"

namespace ml {
// A doubly linked list of T through T's m_prev/m_next (DrResMdoSeamMemMan keeps its memory blocks in two). The field
// names are not the original's.
template <class T>
class DrResChankList {
public:
    // the links a T can take from a base (DrCalcTexStmObj does: its constructor zeroes them before its table is
    // stored; the name is not the original's)
    struct Node {
        Node() : m_prev(), m_next() {}
        T* m_prev;
        T* m_next;
    };
    // obj and other swap their places in the list (the parameter names are not the original's)
    void changeList(T* obj, T* other);
    // unlinks obj (inline: the name is not the original's)
    void remove(T* obj) {
        T* prev = obj->m_prev;
        T* next = obj->m_next;
        if (prev == nullptr) {
            if (next == nullptr) {
                m_head = nullptr;
                m_tail = nullptr;
            } else {
                m_head = next;
                next->m_prev = nullptr;
            }
        } else if (next == nullptr) {
            m_tail = prev;
            prev->m_next = nullptr;
        } else {
            prev->m_next = next;
            T* objNext = obj->m_next;
            objNext->m_prev = obj->m_prev;
        }
        obj->m_prev = nullptr;
        obj->m_next = nullptr;
    }
    // links obj after pos (inline: the name is not the original's)
    void insertNext(T* pos, T* obj) {
        T* next = pos->m_next;
        pos->m_next = obj;
        obj->m_prev = pos;
        if (next == nullptr) {
            obj->m_next = nullptr;
            m_tail = obj;
        } else {
            obj->m_next = next;
            next->m_prev = obj;
        }
    }

    // deletes every object (virtual destructor) and empties the list (inline: the name is not the original's)
    void deleteAll() {
        T* obj = m_head;
        while (obj != nullptr) {
            T* next = obj->m_next;
            delete obj;
            obj = next;
        }
        m_head = nullptr;
        m_tail = nullptr;
    }
    // links obj at the end (inline: the name is not the original's)
    void pushBack(T* obj) {
        if (m_tail == nullptr) {
            m_head = obj;
            m_tail = obj;
            obj->m_prev = nullptr;
        } else {
            m_tail->m_next = obj;
            obj->m_prev = m_tail;
            m_tail = obj;
        }
        obj->m_next = nullptr;
    }
    // links obj at the front (inline in changeList: the name is not the original's)
    void pushFront(T* obj) {
        if (m_head == nullptr) {
            m_head = obj;
            m_tail = obj;
            obj->m_next = nullptr;
        } else {
            m_head->m_prev = obj;
            obj->m_next = m_head;
            m_head = obj;
        }
        obj->m_prev = nullptr;
    }
    T* m_head;  // 0x0
    T* m_tail;  // 0x8
};

template <class T>
void DrResChankList<T>::changeList(T* obj, T* other) {
    T* prev = obj->m_prev;
    T* otherPrev = other->m_prev;
    if (prev == other) {
        T* next = obj->m_next;
        if (otherPrev == nullptr) {
            m_head = obj;
        } else {
            otherPrev->m_next = obj;
        }
        obj->m_prev = otherPrev;
        if (next == nullptr) {
            m_tail = other;
        } else {
            next->m_prev = other;
        }
        other->m_prev = obj;
        other->m_next = next;
        obj->m_next = other;
    } else if (otherPrev == obj) {
        T* next = other->m_next;
        if (prev == nullptr) {
            m_head = other;
        } else {
            prev->m_next = other;
        }
        other->m_prev = prev;
        if (next == nullptr) {
            m_tail = obj;
        } else {
            next->m_prev = obj;
        }
        obj->m_prev = other;
        obj->m_next = next;
        other->m_next = obj;
    } else {
        remove(obj);
        remove(other);
        if (prev != nullptr) {
            insertNext(prev, other);
        } else {
            pushFront(other);
        }
        if (otherPrev != nullptr) {
            insertNext(otherPrev, obj);
        } else {
            pushFront(obj);
        }
    }
}
// The seam resource memory: m_objs (m_objNum blocks) linked into m_memList (the blocks covering the memory, in use or
// free) and m_spareList (unused block objects createFreeObj splits a free block with). The field names are not the
// original's.
class DrResMdoSeamMemMan {
public:
    DrResMdoSeamMemMan();
    ~DrResMdoSeamMemMan();
    // takes num block objects and the memory mem (size bytes): the first block covers it all, the rest are spares
    void setupMem(int num, unsigned char* mem, int size, unsigned int, unsigned int);
    void releaseMem();
    DrResMdoSeamMemObj* createFreeObj(unsigned int size);
    DrResMdoSeamMemObj* createBackFreeObj(unsigned int size);
    DrResMdoSeamMemObj* createParentFreeObj(DrResMdoSeamMemObj* parent, unsigned int size);
    void releaseFreeObj(DrResMdoSeamMemObj* obj);
    // SW2 (0x710087E000; calcMemOptimization calls it first, and inlines 2.0.0's cntMemUpdate after it): counts each
    // block releaseFreeObj recorded and clears it into the free memory at the 4th update, dropping it from m_cache
    // (placeholder name)
    void fn_710087E000();
    // SW2 (0x710087DD40, called by DrMdoCtlSeam::calcFastUpdate): after fn_710087E000 it steps the last copy
    // (cntMemUpdate), and when the memory list has free gaps (calcPieceMem) it picks the used blocks after the first
    // gap (up to the 2nd argument's limit) into m_cache and copies them forward (memTempCopy). Returns true when
    // nothing is left to move. Inferred name: calcMemOptimization (DrCalcTexStreamMan's twin); placeholder. The
    // first argument is unused.
    bool fn_710087DD40(unsigned int, bool useMax);
    // 2.0.0 has cntMemUpdate (0x7100996EF4), calcPieceMem(bool) (0x7100997148) and memTempCopy (0x71009970CC) out of
    // line with no callers; Switch 2 only inlines them into fn_710087DD40.
    // clears the copied flag of the cached blocks at the first step, the copies back into the free memory at the next
    void cntMemUpdate() {
        if (m_optStep == 0) {
            for (int i = 0; i < m_cacheNum; i++) {
                if (m_cache[i] != nullptr) {
                    m_cache[i]->m_flags &= ~2;
                }
            }
        }
        if (m_optStep++ < 1) {
            return;
        }
        for (int i = 0; i < m_cacheNum; i++) {
            if (m_tempObjs[i] != nullptr) {
                clearMemObj(m_tempObjs[i], m_memList);
                m_tempObjs[i] = nullptr;
            }
        }
        m_optStep = 0;
        m_cacheNum = 0;
        m_flags &= ~2;
    }
    // the free blocks that follow a used one (2.0.0 compares the count with 19 inside; Switch 2's caller compares it
    // signed, so the count is returned as an int)
    int calcPieceMem(bool) {
        unsigned int pieceNum = 0;
        bool prevUsed = false;
        for (DrResMdoSeamMemObj* obj = m_memList.m_head; obj != nullptr; obj = obj->m_next) {
            bool used = obj->m_flags & 1;
            pieceNum += prevUsed & !used;
            prevUsed = used;
        }
        return pieceNum;
    }
    // copies each cached block forward into m_tempObjs; true when none could be copied
    bool memTempCopy() {
        bool failed = true;
        for (int i = 0; i < m_cacheNum; i++) {
            m_tempObjs[i] = copyTempBuff(m_cache[i]);
            if (m_tempObjs[i] != nullptr) {
                failed = false;
                m_flags |= 2;
            }
        }
        return failed;
    }
    void clearMemObj(DrResMdoSeamMemObj* obj, DrResChankList<DrResMdoSeamMemObj>& list);
    // moves src's data into a free block of the memory list (the first from the front, else one from the back through
    // copyMemObj) and marks src with 2 (SW2 0x710087E6C0; 2.0.0 names it)
    DrResMdoSeamMemObj* copyTempBuff(DrResMdoSeamMemObj* src);
    // takes a block of src's size from the back of list and moves src's data into it (SW2 0x710087E820; 2.0.0 names it)
    DrResMdoSeamMemObj* copyMemObj(DrResMdoSeamMemObj* src, DrResChankList<DrResMdoSeamMemObj>& list);
    // copies src's data into dst, swaps their memory and their places in list (2.0.0 has it out of line,
    // 0x7100997B48; SW2 only inlines it)
    void changeListAndCopyMemObj(DrResMdoSeamMemObj* dst, DrResMdoSeamMemObj* src,
                                 DrResChankList<DrResMdoSeamMemObj>& list) {
        memcpy(dst->m_pData, src->m_pData, src->m_size);
        unsigned char* data = dst->m_pData;
        dst->m_pData = src->m_pData;
        src->m_pData = data;
        unsigned int size = dst->m_size;
        dst->m_size = src->m_size;
        src->m_size = size;
        list.changeList(dst, src);
    }

    DrResChankList<DrResMdoSeamMemObj> m_memList;  // 0x00
    // 0x10: the blocks releaseFreeObj was given (Switch 2: it inserts the block with a 32-bit zero instead of clearing
    // it; the constructor fn_710087D830 makes it over the product memory, releaseMem clears it, the destructor
    // destroys it through fn_71008986C0). The value counts the updates since the release: cntMemUpdate clears the
    // block at 4 (an unsigned compare, b.lo); the name is not the original's.
    mm::mtl::Map<DrResMdoSeamMemObj*, unsigned int> m_releasedObjs;
    DrResChankList<DrResMdoSeamMemObj> m_spareList;  // 0x30
    int m_memSize;                                   // 0x40: setupMem's size
    // 0x44, 0x48: setupMem's 4th and 5th arguments, zeroed by the constructor (DrMdoCtlSeam::setupSeamMapHead passes
    // 2 MB and 10 MB; the names are not the original's)
    unsigned int m_memLimit;
    unsigned int m_memLimitMax;
    unsigned int m_flags;                            // 0x4C: 2 = (Switch 1) releaseFreeObj cleared the block from m_cache
    unsigned int m_objNum;                           // 0x50
    DrResMdoSeamMemObj* m_objs;                      // 0x58
    // 0x60: the copies fn_710087DD40 made of m_cache[i] through copyTempBuff; it clears them back into the free
    // memory at its next step (2.0.0 memTempCopy/cntMemUpdate). setupMem clears it (the name is not the original's)
    DrResMdoSeamMemObj* m_tempObjs[0x40];
    DrResMdoSeamMemObj* m_cache[0x40];               // 0x260: m_cacheNum entries
    // 0x460: fn_710087DD40's step count since it copied m_cache (2.0.0 cntMemUpdate's counter); setupMem clears it
    // with m_cacheNum (one 8-byte store; the name is not the original's)
    int m_optStep;
    int m_cacheNum;                                  // 0x464
};
}  // namespace ml

#endif
