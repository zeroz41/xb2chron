#ifndef MM_PLANE_H
#define MM_PLANE_H

#include "mm/Vec3.h"

namespace mm {

// a plane: its normal and its distance (mm::Cube::getPlanes fills a FixedArray<mm::Plane, 6>; a camera keeps six,
// 0x20 apart, ScnObjCam::getPlaneGbl). The field and constructor names are not the original's.
class Plane {
public:
    Plane() : normal(Vec3::zero), d(0.0f) {}
    // through pos, facing normal (made length 1 by the estimate; one too short becomes zero), GfInfo::initialize's
    // planes. Switch 2 normalizes with the NEON estimate where Switch 1 divided by the length (gf::EnviromentSensor's
    // constructor, its inlined ground and water planes)
    Plane(const Vec3& normal, const Vec3& pos) : normal(normal) {
        this->normal.normalizeEst();
        d = -this->normal.dot(pos);
    }

    // facing normal (made length 1 by the estimate; one too short becomes zero) at distance d (BlackBoardField's
    // wall plane). Switch 2 normalizes with the NEON estimate (frsqrte/frsqrts, facge/bic) where Switch 1 divided
    // by the length: AIAgentField::setup's inlined BlackBoardField constructor
    Plane(const Vec3& normal, float d) : normal(normal) {
        this->normal.normalizeEst();
        this->d = d;
    }

    Vec3 normal;
    float d;
};

}  // namespace mm

#endif
