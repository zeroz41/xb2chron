#ifndef CLASSES_WND_WINDWORLD_H
#define CLASSES_WND_WINDWORLD_H

#include "classes/mm/mtl/ReferenceObject.h"
#include "classes/wnd/AreaWind.h"
#include "classes/wnd/BroadPhazeInterface.h"
#include "classes/wnd/Dispatcher.h"
#include "classes/wnd/GlobalWindManager.h"
#include "classes/wnd/LocalWind.h"
#include "classes/wnd/WindProbe.h"
#include "mm/mtl/IntrusiveList.h"
#include "wnd/Array.h"
#include "wnd/OverlappingCache.h"
#include <new>

namespace mm { namespace mtl { class IAllocator; }}
namespace wnd { class ResConpoundWind; }

namespace wnd {
// Switch 2: WindWorld's overlapping caches, 512 in place, and the free list of those no probe holds (WindWorld's
// constructor links them all in before it constructs the members after it). The class and member names are not
// the original's.
class OverlappingCachePool {
public:
    OverlappingCachePool() {
        for (int i = 0; i < 512; i++) {
            m_freeList.push_back(&m_caches[i]);
        }
    }
    // a free cache, constructed afresh; none once all are lent
    OverlappingCache* allocate() {
        OverlappingCache* pCache = nullptr;
        if (!m_freeList.empty()) {
            pCache = m_freeList.pop_front();
            new (pCache) OverlappingCache();
        }
        return pCache;
    }
    void deallocate(OverlappingCache* pCache) { m_freeList.push_back(pCache); }

    OverlappingCache m_caches[512];
    mm::mtl::IntrusiveList<OverlappingCache> m_freeList;
};

// table 0x7100B818A0; 0x441D0 bytes on Switch 2 (the deleting destructor's size); counted (the constructor clears the count at 8). Its winds and probes, the broad phase that
// finds which touch, and the objects it lets go of. The field names other than m_pBroadPhaze (wnd_world.cpp asserts
// it) are not the original's.
class WindWorld : public mm::mtl::ReferenceObject {
public:
    WindWorld(Dispatcher* pDispatcher, BroadPhazeInterface* pBroadPhaze, const Array<const ResConpoundWind*>& resWind,
              mm::mtl::IAllocator* allocator);
    virtual ~WindWorld();  // slot 0
    // the area wind out of the broad phase and the world, released on the next update (1.0.0's; 3.0.1 has only the
    // destructor's inlined copy)
    void removeAreaWind(AreaWind& wind);
    void removeProbe(WindProbe& probe);
    // what removeProbe and removeAreaWind let go of, released (1.0.0's; 3.0.1 has only update's and the
    // destructor's inlined copies)
    void delayErace();
    void update(float deltaTime);
    bool addAreaWind(AreaWind& wind);
    bool addProbe(WindProbe& probe);

    float m_time;  // update adds each step to it
    GlobalWindManager m_globalWindManager;  // the constructor sets it up with its resources
    // the constructor's, referenced; the destructor releases them
    BroadPhazeInterface* m_pBroadPhaze;
    Dispatcher* m_pDispatcher;
    mm::mtl::IntrusiveList<WindProbe> m_probes;  // addProbe's
    mm::mtl::IntrusiveList<mm::mtl::IntrusiveListNode<AreaWind> > m_areaWinds;  // addAreaWind's
    mm::mtl::IntrusiveList<mm::mtl::IntrusiveListNode<LocalWind> > m_localWinds;  // the local winds'
    OverlappingCachePool m_cachePool;  // Switch 2: addProbe lends each probe one, removeProbe takes it back
    // what removeProbe and removeAreaWind let go of, through each object's m_releaseNode
    mm::mtl::IntrusiveList<mm::mtl::IntrusiveListNode<WindObject> > m_releaseList;
    bool m_debugMode;  // update hands it on in its UpdateInfo's debugMode
};
}  // namespace wnd

#endif
