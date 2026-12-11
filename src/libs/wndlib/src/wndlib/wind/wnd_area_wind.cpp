#include "classes/wnd/AreaWind.h"
#include "mm/Vec3.h"
#include "wnd/Octree.h"
#include "wnd/UpdateInfo.h"

namespace wnd {

Octree::Octree() {
    m_box.min = mm::Vec3::zero;
    m_box.max = mm::Vec3::zero;
    m_depth = 0;
}

void Octree::setAABB(const AABB& aabb, unsigned int depth) {
    m_box = aabb;
    m_depth = depth;
}

// getBitFlag (0x7100946CF0) is not matched yet

AreaWind::AreaWind(const AreaWindCreateInfo& info)
    : WindObject(OBJECT_TYPE_AREA_WIND, info), m_blendTime(info.m_blendTime) {
    m_wind.m_pRes = info.m_pResWind;
    m_worldNode.m_pOwner = this;
}

void AreaWind::fn_71009470E0(const UpdateInfo& info) {
    m_wind.update(info);
}

}  // namespace wnd
