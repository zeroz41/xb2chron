#ifndef NAVI_NVMSHACCUTIL_H
#define NAVI_NVMSHACCUTIL_H

namespace mm { class Vec3; }
namespace navi { class NvmshManager; }

namespace navi {
// queries on the navigation mesh, made on a stack object (fw::NaviUtil's functions)
class NvmshAccUtil {
public:
    NvmshAccUtil();  // takes NvmshManager's instance
    // The parameter names are not the original's: each query spans from up above to down below the point (its
    // bounds' y), and layer picks the layer's resources (NvmshManager's _NaviCalcResTbl array, NvmshColiResult::m_tbl).
    bool testNaviColi(mm::Vec3& out, const mm::Vec3& pos, float up, float down, int layer);
    // testNaviColi passes 0.01 for range (the query's radius; NvmshColiResult::m_radiusSq is its square)
    bool testNaviColiRange(mm::Vec3& out, const mm::Vec3& pos, float range, float up, float down, int layer);
    int testNaviStraightLine(mm::Vec3& out, const mm::Vec3& start, const mm::Vec3& end, float up, float down,
                             int layer);
    // queries start, then goal, then searches the seams between them (calcSeamAStar); each point has its own up,
    // down and two radii (range, kept squared at NvmshColiResult::m_radiusSq, and range2, kept squared after it)
    int checkNaviFindPos(const mm::Vec3& start, float startUp, float startDown, float startRange, float startRange2,
                         const mm::Vec3& goal, float goalUp, float goalDown, float goalRange, float goalRange2,
                         int layer);

    NvmshManager* m_manager;  // the constructor's (NvmshManager's instance; the name is not the original's)
    bool m_flag;  // cleared by the constructor (the name is not the original's)
    unsigned char pad_9[0x7];
};
}  // namespace navi

#endif
