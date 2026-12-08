#ifndef GRLIB_CGLIBOBJLIST_H
#define GRLIB_CGLIBOBJLIST_H

namespace grlib {

// a null-ended list of objects linked through their own m_pPrev/m_pNext, with a count (SW2: the sampler table's and
// the memory pool share table's lists, 0x18 bytes; the name is not the original's)
template <class T>
struct CGLibObjList {
    CGLibObjList() : m_pHead(nullptr), m_pTail(nullptr), m_num(0) {}
    void clear() {
        m_pHead = nullptr;
        m_pTail = nullptr;
        m_num = 0;
    }
    void push_back(T* obj) {
        if (m_pTail != nullptr) {
            m_pTail->m_pNext = obj;
            obj->m_pPrev = m_pTail;
            m_pTail = obj;
        } else {
            m_pHead = obj;
            m_pTail = obj;
            obj->m_pPrev = nullptr;
        }
        obj->m_pNext = nullptr;
        m_num++;
    }
    void remove(T* obj) {
        T* prev = obj->m_pPrev;
        T* next = obj->m_pNext;
        if (prev == nullptr) {
            if (next == nullptr) {
                m_pHead = nullptr;
                m_pTail = nullptr;
            } else {
                m_pHead = next;
                next->m_pPrev = nullptr;
            }
        } else if (next == nullptr) {
            m_pTail = prev;
            prev->m_pNext = nullptr;
        } else {
            prev->m_pNext = next;
            next = obj->m_pNext;
            next->m_pPrev = obj->m_pPrev;
        }
        obj->m_pPrev = nullptr;
        obj->m_pNext = nullptr;
        m_num--;
    }

    T* m_pHead;  // 0x00
    T* m_pTail;  // 0x08
    int m_num;   // 0x10: the objects in the list
};

}  // namespace grlib

#endif
