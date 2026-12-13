#ifndef ML_DRRESMDOSEAMMEMMAN_H
#define ML_DRRESMDOSEAMMEMMAN_H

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
    void clearMemObj(DrResMdoSeamMemObj* obj, DrResChankList<DrResMdoSeamMemObj>& list);

    DrResChankList<DrResMdoSeamMemObj> m_memList;  // 0x00
    // 0x10: the blocks releaseFreeObj was given (Switch 2: it inserts the block with a 32-bit zero instead of clearing
    // it; the constructor fn_710087D830 makes it over the product memory, releaseMem clears it, the destructor
    // destroys it through fn_71008986C0). The value type is only known to be 32 bits wide; the name is not the
    // original's.
    mm::mtl::Map<DrResMdoSeamMemObj*, int> m_releasedObjs;
    DrResChankList<DrResMdoSeamMemObj> m_spareList;  // 0x30
    int m_memSize;                                   // 0x40: setupMem's size
    // 0x44, 0x48: setupMem's 4th and 5th arguments, zeroed by the constructor (DrMdoCtlSeam::setupSeamMapHead passes
    // 2 MB and 10 MB; the names are not the original's)
    unsigned int m_memLimit;
    unsigned int m_memLimitMax;
    unsigned int m_flags;                            // 0x4C: 2 = (Switch 1) releaseFreeObj cleared the block from m_cache
    unsigned int m_objNum;                           // 0x50
    DrResMdoSeamMemObj* m_objs;                      // 0x58
    unsigned char m_work[0x200];                     // 0x60: setupMem clears it (the name is not the original's)
    DrResMdoSeamMemObj* m_cache[0x40];               // 0x260: m_cacheNum entries
    // 0x460: setupMem clears it with m_cacheNum (one 8-byte store; the name is not the original's)
    int m_workNum;
    int m_cacheNum;                                  // 0x464
};
}  // namespace ml

#endif
