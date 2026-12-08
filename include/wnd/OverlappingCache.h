#ifndef WND_OVERLAPPINGCACHE_H
#define WND_OVERLAPPINGCACHE_H

#include "mm/mtl/FixedQueue.h"
#include "mm/mtl/IntrusiveList.h"

namespace wnd { class WindObject; }

namespace wnd {
// a probe's candidates for a collision: wnd::detectAreaWind queues the area winds whose boxes its box touches
// (it prints a warning, not an assertion, once 64 are queued); 1.0.0's Dispatcher::dispatchAll tests each against
// the probe. Switch 2: WindWorld keeps 512 of them and lends one to each probe it adds (its free list links them
// through the node base)
class OverlappingCache : public mm::mtl::IntrusiveListNodeBase {
public:
    mm::mtl::FixedQueue<WindObject*, 64> m_objects;  // the name is not the original's
};
}  // namespace wnd

#endif
