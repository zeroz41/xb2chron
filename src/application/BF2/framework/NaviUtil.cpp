#include "classes/fw/NaviManager.h"
#include "classes/navi/NvmshManager.h"
#include "navi/NvmshAccUtil.h"
#include "fw/NaviUtil.h"
#include "classes/ml/threadval.h"
#include "ml/AttrTransform.h"
#include "classes/ml/ScnObjCam.h"
#include "classes/ml/Scn.h"
#include "classes/fw/ComponentObject.h"
#include "classes/fw/UpdatableObject.h"
#include "classes/fw/Framework.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/mm/mtl/IAllocator.h"

namespace fw {

bool NaviUtil::testNaviColi(mm::Vec3& out, const mm::Vec3& pos, float up, float down) {
    navi::NvmshAccUtil util;
    return util.testNaviColi(out, pos, up, down, 0);
}

int NaviUtil::testNaviStraightLine(mm::Vec3& out, const mm::Vec3& start, const mm::Vec3& end, float up,
                                   float down) {
    navi::NvmshAccUtil util;
    return util.testNaviStraightLine(out, start, end, up, down, 0);
}

int NaviUtil::testNaviFindPos(const mm::Vec3& start, float startUp, float startDown, float startRange,
                              const mm::Vec3& goal, float goalUp, float goalDown, float goalRange, int) {
    navi::NvmshAccUtil util;
    return util.checkNaviFindPos(start, startUp, startDown, startRange, 0.0f, goal, goalUp, goalDown, goalRange, 0.0f,
                                 0);
}

unsigned int ComponentObject::getLayer() const {
    return m_owner->m_updateBit;
}

mm::mtl::RTTI ComponentObject::m_rtti("ComponentObject", nullptr, nullptr);

}  // namespace fw
