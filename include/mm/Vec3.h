#ifndef MM_VEC3_H
#define MM_VEC3_H

#include <math.h>
#include <arm_neon.h>

namespace mm {

// three floats in 16 bytes (Vec3::zero is 0x10 long), on a 16-byte boundary: a packet puts one after a float
// at the next multiple of 16 (GfMoveRunControler::Packet, GfMoveJumpBackControler::Packet). Its copies are
// its own (a Vec3 returns through x8, as a class that is not trivially copyable does) and copy x, y and z.
// By value it is passed indirectly too (btl::HateRingManager::UpdateRing(int, Vec3, Vec3) takes x2/x3 pointers).
// A copy whose loads come before its stores (a by-value argument's temporary, two fields of one object, a getter's
// value, a const global) reads x and y as ONE 64-bit load (`ldr x; lsr`: GVN widens the 16-aligned x load); the
// same copy from a float[3] or a 4-aligned pointer, or with a may-alias store in between, is three ldr w.
// The operations are inline, so their names are not the original's (none survives in a symbol).
class Vec3 {
public:
    Vec3() {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}
    Vec3(const Vec3& v) {
        x = v.x;
        y = v.y;
        z = v.z;
    }
    Vec3& operator=(const Vec3& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    // on all four lanes on Switch 2 (ldr q, fadd v.4s, str q: GfMenuObjFieldIcon::open, GfGameScene::
    // updateReserverFollowForIra, fw::VisibleObject::update). Switch 1's ConpoundWind::calcWind summed each
    // component in turn
    Vec3& operator+=(const Vec3& v) {
        *reinterpret_cast<float32x4_t*>(this) = vaddq_f32(vec(), v.vec());
        return *this;
    }
    // on all four lanes on Switch 2 (ldr q, fsub v.4s, str q: skd::CalcUtil::addForceSpring's spring term)
    Vec3& operator-=(const Vec3& v) {
        *reinterpret_cast<float32x4_t*>(this) = vsubq_f32(vec(), v.vec());
        return *this;
    }
    // Switch 2's operations work on all four lanes (ldr q, fsub v.4s, str q); a copy still takes x, y and z.
    // Some originals build a sum or difference from lanes 0..2 instead (idcoli::IDColiUtilColiSimple::
    // isCapsuleSphere, StateUtilField::isNearPlayer); taking lanes here loses five that store all four
    // (GfGameScene::updateReserverFollowForIra, DrCalcClipObj::clipcoli_notrot_box/_cylinder, isLineSphere)
    explicit Vec3(float32x4_t v) { *reinterpret_cast<float32x4_t*>(this) = v; }
    float32x4_t vec() const { return *reinterpret_cast<const float32x4_t*>(this); }
    Vec3 operator+(const Vec3& v) const { return Vec3(vaddq_f32(vec(), v.vec())); }
    Vec3 operator-(const Vec3& v) const { return Vec3(vsubq_f32(vec(), v.vec())); }
    // all four lanes times s, the result taken from lanes 0..2 (fmul v.4s by element, then str d + st1 {v.s}[2]
    // or mov v.s[3]: ml::DrShdLgtMan::renderDebugPnt, ml::DrCalcClipWorkCone::setConeWork, gf::pc::
    // StateFieldWallJumpMove::update)
    Vec3 operator*(float s) const {
        float32x4_t m = vmulq_n_f32(vec(), s);
        return Vec3(vgetq_lane_f32(m, 0), vgetq_lane_f32(m, 1), vgetq_lane_f32(m, 2));
    }
    friend Vec3 operator*(float s, const Vec3& v) { return v * s; }

    // this = -v (the name is not the original's)
    void setV(Vec3 v) { *this = v; }
    void setNeg(Vec3 v) {
        x = -v.x;
        y = -v.y;
        z = -v.z;
    }

    // Switch 2's: the lanes' products, (x + y) + z (faddp, ext, fadd v.2s)
    float dot(const Vec3& v) const { return vget_lane_f32(dot2(vec(), v.vec()), 0); }
    static float32x2_t dot2(float32x4_t a, float32x4_t b) {
        float32x4_t m = vmulq_f32(a, b);
        float32x2_t lo = vget_low_f32(m);
        return vadd_f32(vpadd_f32(lo, lo), vget_high_f32(m));
    }
    // x * x + z * z (the low and high halves of the squares added)
    float lengthSqXZ() const {
        float32x4_t m = vmulq_f32(vec(), vec());
        return vget_lane_f32(vadd_f32(vget_low_f32(m), vget_high_f32(m)), 0);
    }
    float lengthXZ() const { return ::sqrtf(lengthSqXZ()); }
    // this = v * s on all four lanes (ldr q, fmul v.4s, str q into the result: btl::BattleCharacter::
    // GetMoveDataPerSec); the name is not the original's
    void setSub(const Vec3& a, const Vec3& b) { *reinterpret_cast<float32x4_t*>(this) = vsubq_f32(a.vec(), b.vec()); }  // the name is not the original's
    void setMul(const Vec3& v, float s) { *reinterpret_cast<float32x4_t*>(this) = vmulq_n_f32(v.vec(), s); }
    // all four lanes times s (fmul v.4s by element, str q: btl::Misc::Normalize)
    Vec3& operator*=(float s) {
        *reinterpret_cast<float32x4_t*>(this) = vmulq_n_f32(vec(), s);
        return *this;
    }
    // to length 1 by the reciprocal square root estimate and two Newton steps, zero where the estimate is at
    // most 1e-6 (frsqrte, frsqrts, facge, bic: btl::Misc::Normalize's scaled-up case); the name is not the original's.
    // Forced inline, as Quat::inverse and operator* are: where the vector comes from another block the fmul after
    // frsqrte keeps the order the body arrives with, and only a body inlined before it is optimized keeps the
    // source's (d, e) (gf::GimmickCamera::getPitch, gf::GfFieldLookIk::isCondMatched, ml::DrCalcClipWorkCone::
    // clipTest); a plain inline one arrives as (e, d), as a function wrapping it does (btl::Misc::CalcDirection)
    __attribute__((always_inline)) void normalizeEst() {
        float32x4_t a = vec();
        float32x2_t d = dot2(a, a);
        float32x2_t e = vrsqrte_f32(d);
        float32x2_t r = vmul_f32(e, vrsqrts_f32(e, vmul_f32(d, e)));
        r = vmul_f32(r, vrsqrts_f32(r, vmul_f32(d, r)));
        float32x4_t n = vmulq_lane_f32(a, r, 0);
        uint32x4_t small = vcageq_f32(vdupq_n_f32(1e-6f), vdupq_lane_f32(e, 0));
        *reinterpret_cast<float32x4_t*>(this) = vreinterpretq_f32_u32(vbicq_u32(vreinterpretq_u32_f32(n), small));
    }
    // to length 1, or zero where it is at most 1e-6 long: Switch 1 divides by the length or takes Vec3::zero
    // (2.0.0 gf::npc::StateBattle<gf::GfComBehaviorNpc>::findGoalPos, 0x7100625CC0); Switch 2 tests the estimate
    // before the two Newton steps, so the facge follows the frsqrte (normalizeEst's callers test it after them:
    // btl::Misc::Normalize). The name is not the original's
    __attribute__((always_inline)) void normalizeOrZero() {
        float32x4_t a = vec();
        float32x2_t d = dot2(a, a);
        float32x2_t e = vrsqrte_f32(d);
        uint32x4_t small = vcageq_f32(vdupq_n_f32(1e-6f), vdupq_lane_f32(e, 0));
        float32x2_t r = vmul_f32(e, vrsqrts_f32(e, vmul_f32(d, e)));
        r = vmul_f32(r, vrsqrts_f32(r, vmul_f32(d, r)));
        float32x4_t n = vmulq_lane_f32(a, r, 0);
        *reinterpret_cast<float32x4_t*>(this) = vreinterpretq_f32_u32(vbicq_u32(vreinterpretq_u32_f32(n), small));
    }
    // on all four lanes on Switch 2: (y, z, x) and (z, x, y) by ext and a lane insert, then fmul v.4s and a fused
    // fmls v.4s, kept whole even where one lane is read (gf::GimmickCamera::getPitch's inlined getYaw). The four
    // ext come first, then the four lane inserts (ml::DrCalcClipWorkCone::clipTest's two products)
    Vec3 cross(const Vec3& v) const {
        float32x4_t a = vec();
        float32x4_t b = v.vec();
        float32x4_t ay = vextq_f32(a, a, 1);
        float32x4_t bz = vextq_f32(b, b, 3);
        float32x4_t az = vextq_f32(a, a, 3);
        float32x4_t by = vextq_f32(b, b, 1);
        ay = vsetq_lane_f32(vgetq_lane_f32(a, 0), ay, 2);
        bz = vsetq_lane_f32(vgetq_lane_f32(b, 2), bz, 0);
        az = vsetq_lane_f32(vgetq_lane_f32(a, 2), az, 0);
        by = vsetq_lane_f32(vgetq_lane_f32(b, 0), by, 2);
        return Vec3(vfmsq_f32(vmulq_f32(ay, bz), az, by));
    }
    float length() const { return ::sqrtf(dot(*this)); }
    // a component infinite or NaN, or the 0xCCCCCCCC of uninitialized memory (ptlib's "!outPos.isError()")
    bool isError() const { return !(isValid(x) && isValid(y) && isValid(z)); }
    static bool isValid(float f) {
        union {
            float f;
            unsigned int bits;
        } value;
        value.f = f;
        return value.bits != 0xCCCCCCCC && (value.bits & 0x7F800000) != 0x7F800000;
    }
    // each component within 1e-6 of other's (as Col3::isEqual; inline, so the name is not the original's)
    bool isEqual(const Vec3& other) const {
        return ::fabsf(other.x - x) <= 1e-6f && ::fabsf(other.y - y) <= 1e-6f && ::fabsf(other.z - z) <= 1e-6f;
    }
    bool isZero() const { return ::fabsf(x) <= 1e-6f && ::fabsf(y) <= 1e-6f && ::fabsf(z) <= 1e-6f; }
    // to length 1 unless already zero; Switch 2 by the estimate (fabs/fcmp tests, then frsqrte and two
    // frsqrts: gf::GfMoveBrakeControler::update); Switch 1 divided by the length. Forced inline as normalizeEst
    // (gf::GfComBehaviorGmk::update's tested normalize keeps (d, e))
    __attribute__((always_inline)) void normalize() {
        if (!isZero()) {
            normalizeEst();
        }
    }

    float x;
    float y;
    float z;

    static const Vec3 zero;
    static const Vec3 unit;  // (1, 1, 1)
    static const Vec3 unitX;
    static const Vec3 unitY;
    static const Vec3 unitZ;
} __attribute__((aligned(16)));

}  // namespace mm

#endif
