#ifndef CLASSES_WND_GLOBALWINDMANAGER_H
#define CLASSES_WND_GLOBALWINDMANAGER_H

#include "classes/wnd/ConpoundWind.h"
#include "classes/wnd/GlobalWind.h"
#include "mm/mtl/Vector.h"
#include "wnd/Array.h"

namespace mm { namespace mtl { class IAllocator; }}
namespace wnd { class ResConpoundWind; }

namespace wnd {
// the global winds: a compound wind per resource, and the blender that goes from one to another (WindWorld keeps
// one at 0x10; 0x130 bytes on Switch 2)
class GlobalWindManager {
public:
    GlobalWindManager();
    void setup(const Array<const ResConpoundWind*>& resWind, mm::mtl::IAllocator* allocator);
    bool setCurrentWind(int index);  // false past the winds; -1 for none
    // the winds destroyed and their vector deleted (Switch 2: ~WindWorld calls it first, before its own clean-up;
    // name unknown)
    void fn_7100946680();

    // setup's, one per resource, in a vector setup takes from its allocator (Switch 2: the manager holds a pointer;
    // Switch 1 held the vector in place); the name is not the original's
    mm::mtl::Vector<ConpoundWind>* m_pWinds;
    const ResConpoundWind* const* m_ppResWinds;  // setup's resources; the name is not the original's
    unsigned int m_resWindNum;  // and their count; the name is not the original's
    GlobalWind m_globalWind;  // the name is not the original's
    int m_currentIndex;  // setCurrentWind's; the name is not the original's
    // 1.0.0's setDebugWind sets it (-1 when off), and setCurrentWind only blends while it is -1; the name is not
    // the original's
    int m_debugIndex;
};
}  // namespace wnd

#endif
