#ifndef CLASSES_WND_WINDNODE_H
#define CLASSES_WND_WINDNODE_H

#include "mm/Vec3.h"
#include "mm/mtl/FixedArray.h"

namespace wnd { class UpdateInfo; }

namespace wnd {
// table 0x7100B81818 (Switch 2: 0x7100E539C8)
class WindNode {
public:
    WindNode() { m_winds.assign(mm::Vec3::zero); }
    // slots 0 and 1 on Switch 2 (its table 0x7100E539C8: D1 a bare return, D0 a trap as the class is abstract)
    virtual ~WindNode() {}
    virtual void update(wnd::UpdateInfo const&) = 0;  // slot 2

    // twelve winds: ConpoundWind::update computes each, WindBlender::update blends two nodes' into its own
    mm::mtl::FixedArray<mm::Vec3, 12> m_winds;
};
}  // namespace wnd

#endif
