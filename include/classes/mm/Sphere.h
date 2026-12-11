#ifndef CLASSES_MM_SPHERE_H
#define CLASSES_MM_SPHERE_H

#include "classes/mm/PrimBase.h"
#include "mm/Aabb.h"
#include "mm/MMStdBase.h"
#include "mm/Obb.h"

// mm_lib's mm_math/mm_sphere.h as monolib_mm's include path names it (isCollide's assert cites it so)
#define MM_SPHERE_PATH \
    "D:/Monolithsoft/BF2/prog/libs/monolib_mm/proj/windows/../../../MCL/mm_lib/source\\mm_math/mm_sphere.h"

namespace mm {
// table 0x7100B77428. Its members are inline in mm_sphere.h; the table and the inline slots are emitted in
// th_dev_file_nx, so the destructor is defined there.
class Sphere : public ::mm::PrimBase {
public:
    // inline: its D2 becomes PrimBase's (table slot 0 is PrimBase::~PrimBase) and the D0 inlines it to a sized delete
    virtual ~Sphere() {}  // slot 0
    virtual void getOBB(mm::Obb&) const;  // slot 2
    // the box from getPos() - radius to getPos() + radius: Switch 2 adds and subtracts on all four lanes, the
    // radius splat into each (ld1r, fadd/fsub v.4s), and reads the radius again after the second getPos()
    virtual void getAABB(mm::Aabb& aabb) const {
        Vec3 max = getPos() + Vec3(getRadius(), getRadius(), getRadius());
        Vec3 min = getPos() - Vec3(getRadius(), getRadius(), getRadius());
        aabb.set(max, min);
    }
    // a sphere tests itself; the other kinds test against it
    virtual bool isCollide(const PrimBase& prim) const {  // slot 6
        switch (prim.getType()) {
        case PRIM_TYPE_0:
            return prim.isCollide(*this);
        case PRIM_TYPE_1:
            return prim.isCollide(*this);
        case PRIM_SPHERE:
            return isCollideSphere(*this);
        default:
            return false;
        }
    }

    float getRadius() const { return m_size.x; }

    // whether prim (a sphere) overlaps this one (isCollide passes itself; the name is not the original's)
    bool isCollideSphere(const PrimBase& prim) const {
#line 321 MM_SPHERE_PATH
        MM_ASSERT(prim.getType()==PRIM_SPHERE);
        const Sphere& sphere = static_cast<const Sphere&>(prim);
        Vec3 d = getPos() - sphere.getPos();
        float distSq = d.dot(d);
        float r = getRadius() + sphere.getRadius();
        return distSq < r * r;
    }
};
}  // namespace mm

#endif
