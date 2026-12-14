#ifndef MM_VEC4_H
#define MM_VEC4_H

#include "mm/Vec3.h"

namespace mm {

// four floats in 16 bytes, on a 16-byte boundary. Its copies are its own: they copy x, y, z and w one by one
// (anm::QsTransform's copies do). The operations are inline, so their names are not the original's.
class Vec4 {
public:
    Vec4() {}
    Vec4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    // assigned in the body, not a member-init list: each component's source address comes before its destination's,
    // so a loop copying elements that hold Vec4s (mtl copy_construct_n in Vector<anm::QsTransform>'s expand and
    // extend) offsets the source pointer, as the original's does; the init-list form offsets the destination
    Vec4(const Vec4& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
    }
    Vec4& operator=(const Vec4& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
    }
    // anm::BlendUtil's blends: each component scaled, and summed
    Vec4 operator+(const Vec4& v) const { return Vec4(x + v.x, y + v.y, z + v.z, w + v.w); }
    friend Vec4 operator*(float s, const Vec4& v) { return Vec4(s * v.x, s * v.y, s * v.z, s * v.w); }
    // all four lanes times s (ldr q, fmul v.4s by element, str q: ml::DrCalcViewWork::unitoon_rim_lgt)
    Vec4& operator*=(float s) {
        *reinterpret_cast<float32x4_t*>(this) = vmulq_n_f32(*reinterpret_cast<const float32x4_t*>(this), s);
        return *this;
    }
    float32x4_t vec() const { return *reinterpret_cast<const float32x4_t*>(this); }
    // Switch 2's: the lanes' products, the low and high halves added, then their pair (fmul v.4s, ext, fadd v.2s,
    // faddp: skd::PlaneCollObj::detect's height)
    float dot(const Vec4& v) const {
        float32x4_t m = vmulq_f32(vec(), v.vec());
        float32x2_t s = vadd_f32(vget_high_f32(m), vget_low_f32(m));
        return vget_lane_f32(vpadd_f32(s, s), 0);
    }

    float x;
    float y;
    float z;
    float w;

    static const Vec4 zero;
    static const Vec4 unit;  // (1, 1, 1, 1): anm's samplers give a QsTransform it as its scale
    static const Vec4 unitY;  // (0, 1, 0, 0): skd::PlaneCollObj starts as it
} __attribute__((aligned(16)));

}  // namespace mm

#endif
