#ifndef FW_NAVIUTIL_H
#define FW_NAVIUTIL_H

#include "mm/Vec3.h"

namespace fw {

// navigation mesh queries
class NaviUtil {
public:
    // navi::NvmshAccUtil::testNaviColi's answer on layer 0 (up and down as there; the names are not the original's)
    static bool testNaviColi(mm::Vec3& out, const mm::Vec3& pos, float up, float down);
    // tests the straight line from start to end on the navigation mesh, out the point it reaches; 2 when it
    // reaches end (GfGamePlayerFormation::updateImpl's test). Up and down as navi::NvmshAccUtil's.
    static int testNaviStraightLine(mm::Vec3& out, const mm::Vec3& start, const mm::Vec3& end, float up,
                                    float down);
    // navi::NvmshAccUtil::checkNaviFindPos's answer on layer 0, without the second radii; layer is not passed on
    static int testNaviFindPos(const mm::Vec3& start, float startUp, float startDown, float startRange,
                               const mm::Vec3& goal, float goalUp, float goalDown, float goalRange, int layer);
};

}  // namespace fw

#endif
