#ifndef CLASSES_ML_DEVGRAPHQUE_H
#define CLASSES_ML_DEVGRAPHQUE_H

#include "mm/Rect.h"
#include "mm/mtl/FixedQueue.h"
#include "classes/ml/GraphQue.h"
#include "classes/ml/reslist.h"
#include "ml/MlMem.h"
#include "mtl/MemManager.h"

namespace ml {
// ml::DevGraph's rectangle queue (DevGraph holds one at 0x330, Switch 2 0x320, and forwards pushRect/popRect to it):
// the stacks of viewports, scissors and render rectangles pushRect/popRect keep, and the frame's queues
class DevGraphQue {
public:
    DevGraphQue();
    ~DevGraphQue();
    // makes a queue of size bytes per half and keeps it (DevGraph::wkStandbyLogin)
    GraphQue* createQue(unsigned int size);
    // frees que and drops it from the queues (DevGraph::wkStandbyLogout on Switch 2)
    bool removeQue(GraphQue* que);
    void flushViewport();
    void pushRect(const mm::Rect<int>& viewport, const mm::Rect<int>& scissor, const mm::Rect<int>& renderRect, bool set);
    void popRect();
    // turns to the other half and empties every queue (DevGraph::wkTail inlines it; 2.0.0 names it, 0x710082A8E8)
    void swap() {
        m_side = (m_side == 0);
        for (reslist<GraphQue*>::iterator it = m_ques.begin(); it != m_ques.end(); ++it) {
            (*it)->reset();
        }
    }

    unsigned int m_side;          // 0x0 which half the queues fill (the name is not the original's)
    reslist<GraphQue*> m_ques;    // 0x8 the queues createQue makes (the name is not the original's)
    // 0x48..0x57: the constructor sets them (false, 100, 0.1, 30) and nothing in Switch 2 or 2.0.0 reads them; the
    // floats are a far plane, a near plane and a field of view by their values (the names are not the original's)
    bool m_enable;
    float m_far;
    float m_near;
    float m_fovy;
    // pushRect pushes one rectangle on each and popRect pops them; their tops are the device's viewport, scissor
    // and render port (2.0.0's getViewport and getRenderRect return the first's and the last's back)
    mm::mtl::FixedQueue<mm::Rect<int>, 32> m_viewports;    // 0x58
    mm::mtl::FixedQueue<mm::Rect<int>, 32> m_scissors;     // 0x268
    mm::mtl::FixedQueue<mm::Rect<int>, 32> m_renderRects;  // 0x478; DevGraph::wkStandbyLogin allocates 0x688 bytes
};

inline GraphQue::GraphQue(DevGraphQue* owner, unsigned int size)
    : m_owner(owner), m_buf(), m_size(0), m_cur(nullptr), m_end(nullptr), pad_38(0), pad_40(0), pad_48(0) {
    m_buf[0] = static_cast<char*>(
        mtl::MemManager::allocate(MlMem::getProductMem(), size * 2, 0x20, "no name", 0));
    m_size = size;
    m_buf[1] = m_buf[0] + size;
    reset();
}

inline void GraphQue::reset() {
    char* buf = m_buf[m_owner->m_side];
    m_cur = buf;
    m_end = buf + m_size;
    pad_38 = 0;
    pad_40 = 0;
    pad_48 = 0;
}
}  // namespace ml

#endif
