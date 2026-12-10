#ifndef ML_DRSHDFETCHMAN_H
#define ML_DRSHDFETCHMAN_H

#include "ml/DrResFetch.h"

namespace ml {
class DrMan;
struct MdsMatVertexInfo;

// A model vertex fetch DrShdFetchMan shares between materials with the same attributes (1.0.0's
// DrShdFetchObj(unsigned int, unsigned int, unsigned int, int, MdsMatVertexInfo const*) and ~DrShdFetchObj; both
// inline in Switch 1 3.0.1, out of line on Switch 2). The field names are not the original's.
class DrShdFetchObj {
public:
    // Switch 2 has these out of line (0x71008A5450, 0x71008A54B0: DrShdDataList's unit)
    DrShdFetchObj(unsigned int attrBits0, unsigned int attrBits1, unsigned int strideSum, int num,
                  const MdsMatVertexInfo* info);
    ~DrShdFetchObj();

    DrShdFetchObj* m_pPrev;  // 0x0
    DrShdFetchObj* m_pNext;  // 0x8
    unsigned int m_attrBits[2];  // 0x10: a bit per attribute slot
    unsigned int m_strideSum;  // 0x18: the attributes' summed second halfword
    int m_refCount;  // 0x1C
    DrResFetch m_fetch;  // 0x20
};

// DrShdMan's list of model vertex fetches (0x20 bytes; constructor and destructor out of line in 1.0.0 and on
// Switch 2, inline in Switch 1 3.0.1). The field names are not the original's.
class DrShdFetchMan {
public:
    // Switch 2 has these out of line (0x71008A5190, 0x71008A51A0: DrShdDataList's unit)
    DrShdFetchMan(DrMan* drMan);
    ~DrShdFetchMan();
    DrShdFetchObj* createFetchObj(int num, const MdsMatVertexInfo* info);
    // drops a reference to obj; the last one unlinks and deletes it (1.0.0 out of line, inline in 3.0.1)
    void releaseFetchObj(DrShdFetchObj* obj) {
        if (--obj->m_refCount < 0) {
            obj->m_refCount = 0;
        }
        if (obj->m_refCount > 0) {
            return;
        }
        DrShdFetchObj* prev = obj->m_pPrev;
        DrShdFetchObj* next = obj->m_pNext;
        if (prev == nullptr) {
            if (next == nullptr) {
                m_pTop = nullptr;
                m_pEnd = nullptr;
            } else {
                m_pTop = next;
                next->m_pPrev = nullptr;
            }
        } else if (next == nullptr) {
            m_pEnd = prev;
            prev->m_pNext = nullptr;
        } else {
            prev->m_pNext = next;
            DrShdFetchObj* after = obj->m_pNext;
            after->m_pPrev = obj->m_pPrev;
        }
        obj->m_pPrev = nullptr;
        obj->m_pNext = nullptr;
        delete obj;
        m_num--;
    }

    DrShdFetchObj* m_pTop;  // 0x0
    DrShdFetchObj* m_pEnd;  // 0x8
    DrMan* m_pDrMan;  // 0x10
    int m_num;  // 0x18
};
}  // namespace ml

#endif
