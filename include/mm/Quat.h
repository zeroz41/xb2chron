#ifndef MM_QUAT_H
#define MM_QUAT_H

#include <math.h>
#include "mm/MMStdBase.h"
#include "mm/Vec3.h"
#include <arm_neon.h>

// mm_lib's mm_math/mm_quat_impl_nx.h, as the including file's include path named it (see mm/Math.h)
#ifdef MM_LIB_FROM_LIBS
#define MM_QUAT_IMPL_PATH "../../../mcl/mm_lib/source\\mm_math/mm_quat_impl_nx.h"
#else
#define MM_QUAT_IMPL_PATH \
    "D:/Monolithsoft/BF2/prog/application/BF2//../../libs/mcl/mm_lib/source\\mm_math/mm_quat_impl_nx.h"
#endif

namespace mm {

// a rotation as a quaternion: four floats in 16 bytes (Quat::zero is 0x10 long). The operations are inline, so
// their names are not the original's (none survives in a symbol).
class Quat {
public:
    // trivial: GfObjPropertyDriver's and GfObjPropertyBlade's constructors (gf_obj_property) copy the identity into
    // their target info's Quats off the object's register, which a user-provided empty constructor's early member
    // address prevents
    Quat() = default;
    Quat(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    // each component within 1e-6 of zero's
    bool isZero() const {
        return ::fabsf(zero.x - x) <= 1e-6f && ::fabsf(zero.y - y) <= 1e-6f && ::fabsf(zero.z - z) <= 1e-6f &&
               ::fabsf(zero.w - w) <= 1e-6f;
    }

    // v turned by this rotation: this * v * this's conjugate, v a quaternion with no real part
    Vec3 rotate(const Vec3& v) const {
        float tx = (y * v.z - z * v.y) + w * v.x;
        float ty = (z * v.x - x * v.z) + w * v.y;
        float tz = (x * v.y - y * v.x) + w * v.z;
        float tw = -x * v.x - y * v.y - z * v.z;
        // the second product's terms in the original's order (GfComPropertyEvent::procMsgObjectGetVelocity), each
        // product's factors t-first (Switch 2: GfComBehaviorNpc::moveToGoal's fmsub/fmadd operand order)
        return Vec3((-(ty * z) + tz * y - tw * x) + tx * w, (-(tz * x) + tx * z - tw * y) + ty * w,
                    (-(tx * y) + ty * x - tw * z) + tz * w);
    }

    // rotate(v) written into out a component at a time: fw::WindForceCalculator::calcForce's node positions store
    // x alone, then y and z, and schedule the products so (the name is not the original's: every mm::Quat member is
    // inlined)
    void rotate(Vec3& out, const Vec3& v) const {
        float tx = (y * v.z - z * v.y) + w * v.x;
        float ty = (z * v.x - x * v.z) + w * v.y;
        float tz = (x * v.y - y * v.x) + w * v.z;
        float tw = -x * v.x - y * v.y - z * v.z;
        out.x = (-(z * ty) + y * tz - x * tw) + w * tx;
        out.y = (-(x * tz) + z * tx - y * tw) + w * ty;
        out.z = (-(y * tx) + x * ty - z * tw) + w * tz;
    }

    explicit Quat(float32x4_t v) { *reinterpret_cast<float32x4_t*>(this) = v; }
    float32x4_t vec() const { return *reinterpret_cast<const float32x4_t*>(this); }

    // the opposite rotation: qa's conjugate over its squared length (mm_quat_impl_nx.h asserts `!qa.isZero()`).
    // Switch 2's is on all four lanes: the conjugate as qa times (-1, -1, -1, 1), the squared length by ext, fadd
    // and faddp, its reciprocal by the estimate and two Newton steps (frecpe, frecps), the conjugate alone where
    // the length is 0 (fcmeq, bsl: fw::SphericalCoordinatesIkSolver::setupLimit's inlined resetLimit)
    static __attribute__((always_inline)) Quat inverse(const Quat& qa) {
#line 86 MM_QUAT_IMPL_PATH
        MM_ASSERT(!qa.isZero());
        float32x4_t q = qa.vec();
        float32x4_t conj = vmulq_f32(q, (float32x4_t){-1.0f, -1.0f, -1.0f, 1.0f});
        float32x4_t sq = vmulq_f32(q, q);
        float32x2_t half = vadd_f32(vget_high_f32(sq), vget_low_f32(sq));
        float32x2_t len = vpadd_f32(half, half);
        float32x4_t lenSq = vcombine_f32(len, len);
        float32x4_t recip = vrecpeq_f32(lenSq);
        recip = vmulq_f32(recip, vrecpsq_f32(recip, lenSq));
        recip = vmulq_f32(recip, vrecpsq_f32(recip, lenSq));
        return Quat(vbslq_f32(vceqzq_f32(lenSq), conj, vmulq_f32(conj, recip)));
    }

    // every component a number: none infinite or NaN, none the 0xCCCCCCCC of uninitialized memory
    bool isValid() const { return isValid(x) && isValid(y) && isValid(z) && isValid(w); }
    static bool isValid(float f) {
        union {
            float f;
            unsigned int bits;
        } value;
        value.f = f;
        return value.bits != 0xCCCCCCCC && (value.bits & 0x7F800000) != 0x7F800000;
    }

    // qb's rotation, then qa's (BlowRotateIkSolver::calcIK, DynamicsUpdater::update inline it). Switch 2 has no
    // MMStdBase::mmPrint, so Switch 1's invalid-operand prints are gone; the product is on all four lanes:
    // a * b.wwww + sign * (b.xyzx * a.wwwx) + sign * (b.yzxy * a.zxyy) - a.yzxz * b.zxyz, sign (1, 1, 1, -1)
    // (lbl_7100C2E3E0), each swizzle two tbl halves. The locals' order is the one closest to the originals'
    // schedule (DynamicsUpdater::update), not proven
    friend __attribute__((always_inline)) Quat operator*(const Quat& qa, const Quat& qb) {
        float32x4_t a = qa.vec();
        float32x4_t b = qb.vec();
        float32x4_t sign = {1.0f, 1.0f, 1.0f, -1.0f};
        float32x4_t bw = swizzle(b, 3, 3, 3, 3);
        float32x4_t bxyzx = swizzle(b, 0, 1, 2, 0);
        float32x4_t azxyy = swizzle(a, 2, 0, 1, 1);
        float32x4_t awwwx = swizzle(a, 3, 3, 3, 0);
        float32x4_t r = vmulq_f32(a, bw);
        r = vfmaq_f32(r, sign, vmulq_f32(bxyzx, awwwx));
        float32x4_t byzxy = swizzle(b, 1, 2, 0, 1);
        r = vfmaq_f32(r, sign, vmulq_f32(byzxy, azxyy));
        float32x4_t bzxyz = swizzle(b, 2, 0, 1, 2);
        float32x4_t ayzxz = swizzle(a, 1, 2, 0, 2);
        r = vfmsq_f32(r, bzxyz, ayzxz);
        return Quat(r);
    }
    // lanes i0..i3 of v (the name is not the original's): each half one byte table lookup (vqtbl1_u8, an 8-byte
    // mask from .rodata.cst8: lbl_7100C2EBD8 (3,3), EB40 (2,0), EB08 (3,0), EB20 (1,2), EB50 (0,2)); a half within
    // v's low 8 bytes, (1,1) or (0,1), the optimizer turns into a dup or nothing, as in the originals
    static __attribute__((always_inline)) float32x4_t swizzle(float32x4_t v, int i0, int i1, int i2, int i3) {
        uint8x16_t t = vreinterpretq_u8_f32(v);
        uint8x8_t lo = {(uint8_t)(i0 * 4), (uint8_t)(i0 * 4 + 1), (uint8_t)(i0 * 4 + 2), (uint8_t)(i0 * 4 + 3),
                        (uint8_t)(i1 * 4), (uint8_t)(i1 * 4 + 1), (uint8_t)(i1 * 4 + 2), (uint8_t)(i1 * 4 + 3)};
        uint8x8_t hi = {(uint8_t)(i2 * 4), (uint8_t)(i2 * 4 + 1), (uint8_t)(i2 * 4 + 2), (uint8_t)(i2 * 4 + 3),
                        (uint8_t)(i3 * 4), (uint8_t)(i3 * 4 + 1), (uint8_t)(i3 * 4 + 2), (uint8_t)(i3 * 4 + 3)};
        return vreinterpretq_f32_u8(vcombine_u8(vqtbl1_u8(t, lo), vqtbl1_u8(t, hi)));
    }

    // anm::BlendUtil's blends: each component scaled, and summed (not rotations)
    Quat operator+(const Quat& q) const { return Quat(x + q.x, y + q.y, z + q.z, w + q.w); }
    Quat operator*(float s) const { return Quat(x * s, y * s, z * s, w * s); }
    friend Quat operator*(float s, const Quat& q) { return Quat(s * q.x, s * q.y, s * q.z, s * q.w); }

    // x..w share a union with a vector: the class is no homogeneous float aggregate, so an inline operator*
    // result reaches its temporary as one `str q` (DynamicsUpdater::update), not `ext` + `stp d, d`
    // (the member name v is not the original's)
    union {
        struct {
            float x;
            float y;
            float z;
            float w;
        };
        float32x4_t v;
    };

    static const Quat zero;
    static const Quat identity;
} __attribute__((aligned(16)));

}  // namespace mm

#endif
