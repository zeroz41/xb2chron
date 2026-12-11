#ifndef MM_MAT44_H
#define MM_MAT44_H

#include <stddef.h>
#include <string.h>
#include "mm/MMStdBase.h"
#include "mm/Math.h"
#include "mm/Vec3.h"
#include <math.h>
#include <arm_neon.h>

// mm_lib's mm_math/mm_mat44.h, as the including file's include path named it (see mm/Math.h)
#ifdef MM_LIB_FROM_LIBS
#define MM_MAT44_PATH "../../../mcl/mm_lib/source\\mm_math/mm_mat44.h"
#elif defined(MM_LIB_FROM_MONOLIB_MM)
// monolib_mm's (CacheDraw::setMatrix's command copy cites it so)
#define MM_MAT44_PATH \
    "D:/Monolithsoft/BF2/prog/libs/monolib_mm/proj/windows/../../../MCL/mm_lib/source\\mm_math/mm_mat44.h"
#elif defined(MM_LIB_FROM_IDCOLI)
// idcoli's (IDColiPrimitive::calcBaseBoxSetup's matrix copy and inverse cite it so)
#define MM_MAT44_PATH "D:/Monolithsoft/BF2/prog/libs/idcoli/proj/windows/../../../mcl/mm_lib/source\\mm_math/mm_mat44.h"
#elif defined(MM_LIB_FROM_XBRD)
// xbrd's (ScnObjModelDrSysStandard::apply's matrix copy cites it so)
#define MM_MAT44_PATH "D:/Monolithsoft/BF2/prog/libs/xbrd/proj/windows/../../../mcl/mm_lib/source\\mm_math/mm_mat44.h"
#else
#define MM_MAT44_PATH "D:/Monolithsoft/BF2/prog/application/BF2//../../libs/mcl/mm_lib/source\\mm_math/mm_mat44.h"
#endif

// the alignment a matrix keeps (its copy asserts it of the source)
#define MM_MAT_ALIGN 16
// the smallest magnitude mm treats as nonzero (Switch 1's Mat44::inverse asserted the determinant above it; Switch 2's
// has no assertion)
#define MM_FLOAT_EPSILON 1e-6f

namespace mm {

// a 4x4 matrix: 0x40 bytes, copied whole (Obb::setMat copies one with a 0x40-byte memcpy). Its rows are
// laid out as Sphere::getOBB builds one on its stack, the translation in the last. A copy made by
// construction first asserts the source's alignment (mm_mat44.h line 195; ColiMoveObject::postUpdate).
class Mat44 {
public:
    Mat44() {}
    Mat44(const Mat44& ma) {
#line 195 MM_MAT44_PATH
        MM_ASSERT((reinterpret_cast<size_t>(&ma) & size_t(MM_MAT_ALIGN - 1)) == 0);
        // Switch 2 copies the rows in vector registers (ldp q, stp q; CacheDraw::setMatrix), which its
        // -mno-implicit-float keeps a memcpy from doing
        const float32x4_t* src = reinterpret_cast<const float32x4_t*>(&ma);
        float32x4_t* dst = reinterpret_cast<float32x4_t*>(this);
        float32x4_t r0 = src[0];
        float32x4_t r1 = src[1];
        float32x4_t r2 = src[2];
        float32x4_t r3 = src[3];
        dst[0] = r0;
        dst[1] = r1;
        dst[2] = r2;
        dst[3] = r3;
    }
    Mat44& operator=(const Mat44& ma) = default;

    // the rotation by euler angles r (radians): x first, then y, then z, rows as AGmkBase::getMatrix and
    // gmk::Xform::toMatrix store them (the name is not the original's); the rotation's nine first, then the
    // zero column (event::EffectCtrl::update stores m[2][2] before the zeros)
    void setRotXYZ(Vec3 r) {
        float sx = ::sinf(r.x);
        float cx = ::cosf(r.x);
        float sy = ::sinf(r.y);
        float cy = ::cosf(r.y);
        float sz = ::sinf(r.z);
        float cz = ::cosf(r.z);
        m[0][0] = cy * cz;
        m[0][1] = cy * sz;
        m[0][2] = -sy;
        m[1][0] = sx * sy * cz - cx * sz;
        m[1][1] = sx * sy * sz + cx * cz;
        m[1][2] = sx * cy;
        m[2][0] = cx * sy * cz + sx * sz;
        m[2][1] = cx * sy * sz - sx * cz;
        m[2][2] = cx * cy;
        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        m[3][3] = 1.0f;
    }
    // the rotation by angle about y (TGmkList::createGmk's placement; the name is not the original's)
    void setRotY(float angle) {
        float s = ::sinf(angle);
        float c = ::cosf(angle);
        m[0][0] = c;
        m[0][1] = 0.0f;
        m[0][2] = -s;
        m[0][3] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = 1.0f;
        m[1][2] = 0.0f;
        m[1][3] = 0.0f;
        m[2][0] = s;
        m[2][1] = 0.0f;
        m[2][2] = c;
        m[2][3] = 0.0f;
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        m[3][3] = 1.0f;
    }
    // the translation by v (the name is not the original's)
    void setTrans(Vec3 v) {
        m[0][0] = 1.0f;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][3] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = 1.0f;
        m[1][2] = 0.0f;
        m[1][3] = 0.0f;
        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = 1.0f;
        m[2][3] = 0.0f;
        m[3][0] = v.x;
        m[3][1] = v.y;
        m[3][2] = v.z;
        m[3][3] = 1.0f;
    }
    // the scale by v (the name is not the original's)
    void setScale(Vec3 v) {
        m[0][0] = v.x;
        m[0][1] = 0.0f;
        m[0][2] = 0.0f;
        m[0][3] = 0.0f;
        m[1][0] = 0.0f;
        m[1][1] = v.y;
        m[1][2] = 0.0f;
        m[1][3] = 0.0f;
        m[2][0] = 0.0f;
        m[2][1] = 0.0f;
        m[2][2] = v.z;
        m[2][3] = 0.0f;
        m[3][0] = 0.0f;
        m[3][1] = 0.0f;
        m[3][2] = 0.0f;
        m[3][3] = 1.0f;
    }
    // moves the translation by (x, y, z) (the name is not the original's)
    // the translation row becomes v, the rest is kept (the name is not the original's)
    void setTransRow(Vec3 v) {
        m[3][0] = v.x;
        m[3][1] = v.y;
        m[3][2] = v.z;
    }
    // the translation moved by v (the name is not the original's)
    void addTrans(Vec3 v) {
        m[3][0] += v.x;
        m[3][1] += v.y;
        m[3][2] += v.z;
    }
    // its translation row (the name is not the original's)
    Vec3 getTrans() const { return Vec3(m[3][0], m[3][1], m[3][2]); }
    // this matrix inverted in place (the name is not the original's). Switch 2's is on four lanes, no out-of-line
    // copy and no determinant assertion: the rows transposed into the columns c0..c3 (zip1/zip2), each column
    // swizzled to a(1,0,0,0), b(2,2,1,1) and c(3,3,3,2) (tbl masks lbl_7100C2EB78 (2,2), BD8 (3,3), C58 (3,2)),
    // the 2x2 minors of two columns combined into the cofactors of the other two with alternating signs, the
    // determinant c0 . row0 (ext, fadd, faddp), its reciprocal by the estimate and two Newton steps (frecpe,
    // frecps), a zero matrix where the determinant is 0 (fcmeq, bic). fw::CameraLayer::getMtx and
    // getCameraPosition inline it, as do event::PosAxis::calcOrigMatInv and about 25 more
    __attribute__((always_inline)) void inverse() {
        float32x4_t* rows = reinterpret_cast<float32x4_t*>(m);
        float32x4_t row0 = rows[0];
        float32x4_t row1 = rows[1];
        float32x4_t row2 = rows[2];
        float32x4_t row3 = rows[3];
        float32x4x2_t t02 = vzipq_f32(row0, row2);
        float32x4x2_t t13 = vzipq_f32(row1, row3);
        float32x4x2_t t01 = vzipq_f32(t02.val[0], t13.val[0]);
        float32x4x2_t t23 = vzipq_f32(t02.val[1], t13.val[1]);
        float32x4_t c0 = t01.val[0];
        float32x4_t c1 = t01.val[1];
        float32x4_t c2 = t23.val[0];
        float32x4_t c3 = t23.val[1];
        float32x4_t a0 = __builtin_shufflevector(c0, c0, 1, 0, 0, 0);
        float32x4_t b0 = swizzle(c0, 2, 2, 1, 1);
        float32x4_t d0 = swizzle(c0, 3, 3, 3, 2);
        float32x4_t a1 = __builtin_shufflevector(c1, c1, 1, 0, 0, 0);
        float32x4_t b1 = swizzle(c1, 2, 2, 1, 1);
        float32x4_t d1 = swizzle(c1, 3, 3, 3, 2);
        float32x4_t a2 = __builtin_shufflevector(c2, c2, 1, 0, 0, 0);
        float32x4_t b2 = swizzle(c2, 2, 2, 1, 1);
        float32x4_t d2 = swizzle(c2, 3, 3, 3, 2);
        float32x4_t a3 = __builtin_shufflevector(c3, c3, 1, 0, 0, 0);
        float32x4_t b3 = swizzle(c3, 2, 2, 1, 1);
        float32x4_t d3 = swizzle(c3, 3, 3, 3, 2);
        float32x4_t plus = {1.0f, -1.0f, 1.0f, -1.0f};
        float32x4_t minus = {-1.0f, 1.0f, -1.0f, 1.0f};
        // the minors of columns 2 and 3, then of columns 0 and 1
        float32x4_t bd23 = vsubq_f32(vmulq_f32(b2, d3), vmulq_f32(b3, d2));
        float32x4_t ad23 = vsubq_f32(vmulq_f32(a2, d3), vmulq_f32(a3, d2));
        float32x4_t ab23 = vsubq_f32(vmulq_f32(a2, b3), vmulq_f32(a3, b2));
        float32x4_t inv0 = vmulq_f32(vfmaq_f32(vfmsq_f32(vmulq_f32(a1, bd23), b1, ad23), d1, ab23), plus);
        float32x4_t inv1 = vmulq_f32(vfmaq_f32(vfmsq_f32(vmulq_f32(a0, bd23), b0, ad23), d0, ab23), minus);
        float32x4_t bd01 = vsubq_f32(vmulq_f32(b0, d1), vmulq_f32(b1, d0));
        float32x4_t ad01 = vsubq_f32(vmulq_f32(a0, d1), vmulq_f32(a1, d0));
        float32x4_t ab01 = vsubq_f32(vmulq_f32(a0, b1), vmulq_f32(b0, a1));
        float32x4_t inv2 = vmulq_f32(vfmaq_f32(vfmsq_f32(vmulq_f32(a3, bd01), b3, ad01), d3, ab01), plus);
        float32x4_t inv3 = vmulq_f32(vfmaq_f32(vfmsq_f32(vmulq_f32(a2, bd01), b2, ad01), d2, ab01), minus);
        float32x4_t dot = vmulq_f32(c0, inv0);
        float32x2_t half = vadd_f32(vget_high_f32(dot), vget_low_f32(dot));
        float32x2_t sum = vpadd_f32(half, half);
        float32x4_t det = vcombine_f32(sum, sum);
        float32x4_t recip = vrecpeq_f32(det);
        recip = vmulq_f32(recip, vrecpsq_f32(recip, det));
        recip = vmulq_f32(recip, vrecpsq_f32(recip, det));
        uint32x4_t singular = vceqzq_f32(det);
        rows[0] = vreinterpretq_f32_u32(vbicq_u32(vreinterpretq_u32_f32(vmulq_f32(recip, inv0)), singular));
        rows[1] = vreinterpretq_f32_u32(vbicq_u32(vreinterpretq_u32_f32(vmulq_f32(recip, inv1)), singular));
        rows[2] = vreinterpretq_f32_u32(vbicq_u32(vreinterpretq_u32_f32(vmulq_f32(inv2, recip)), singular));
        rows[3] = vreinterpretq_f32_u32(vbicq_u32(vreinterpretq_u32_f32(vmulq_f32(inv3, recip)), singular));
    }
    // lanes i0..i3 of v (the name is not the original's): each half one byte table lookup (vqtbl1_u8 with an
    // 8-byte mask from .rodata.cst8); a half within v's low 8 bytes the optimizer turns into a dup or a lane
    // move, as in the originals (Quat::swizzle's form)
    static __attribute__((always_inline)) float32x4_t swizzle(float32x4_t v, int i0, int i1, int i2, int i3) {
        uint8x16_t t = vreinterpretq_u8_f32(v);
        uint8x8_t lo = {(uint8_t)(i0 * 4), (uint8_t)(i0 * 4 + 1), (uint8_t)(i0 * 4 + 2), (uint8_t)(i0 * 4 + 3),
                        (uint8_t)(i1 * 4), (uint8_t)(i1 * 4 + 1), (uint8_t)(i1 * 4 + 2), (uint8_t)(i1 * 4 + 3)};
        uint8x8_t hi = {(uint8_t)(i2 * 4), (uint8_t)(i2 * 4 + 1), (uint8_t)(i2 * 4 + 2), (uint8_t)(i2 * 4 + 3),
                        (uint8_t)(i3 * 4), (uint8_t)(i3 * 4 + 1), (uint8_t)(i3 * 4 + 2), (uint8_t)(i3 * 4 + 3)};
        return vreinterpretq_f32_u8(vcombine_u8(vqtbl1_u8(t, lo), vqtbl1_u8(t, hi)));
    }
    // this = ma * mb (the name is not the original's)
    __attribute__((always_inline)) void mul(const Mat44& ma, const Mat44& mb) { *this = ma * mb; }
    void addTrans(float x, float y, float z) {
        m[3][0] += x;
        m[3][1] += y;
        m[3][2] += z;
    }
    // this times mb: Switch 2 multiplies in vector registers, each row of the product the rows of mb scaled by
    // the elements of that row of ma (fmul + three fmla by lane; getMtpMatGlobal, getEfpMatrix), every row of
    // both loaded before the first store, so the product may be stored over either operand
    friend __attribute__((always_inline)) Mat44 operator*(const Mat44& ma, const Mat44& mb) {
        const float32x4_t* a = reinterpret_cast<const float32x4_t*>(&ma);
        const float32x4_t* b = reinterpret_cast<const float32x4_t*>(&mb);
        float32x4_t a0 = a[0];
        float32x4_t a1 = a[1];
        float32x4_t a2 = a[2];
        float32x4_t a3 = a[3];
        float32x4_t b0 = b[0];
        float32x4_t b1 = b[1];
        float32x4_t b2 = b[2];
        float32x4_t b3 = b[3];
        Mat44 r;
        float32x4_t* d = reinterpret_cast<float32x4_t*>(&r);
        d[0] = vfmaq_laneq_f32(vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(b0, a0, 0), b1, a0, 1), b2, a0, 2), b3, a0, 3);
        d[1] = vfmaq_laneq_f32(vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(b0, a1, 0), b1, a1, 1), b2, a1, 2), b3, a1, 3);
        d[2] = vfmaq_laneq_f32(vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(b0, a2, 0), b1, a2, 1), b2, a2, 2), b3, a2, 3);
        d[3] = vfmaq_laneq_f32(vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(b0, a3, 0), b1, a3, 1), b2, a3, 2), b3, a3, 3);
        return r;
    }
    // this = ma * mb (the name is not the original's); Switch 2 tests no aliasing: the vector product reads both
    // operands whole before it stores (GfComEffectCaster::getEfpMatrix)
    __attribute__((always_inline)) void mulSafe(const Mat44& ma, const Mat44& mb) { *this = ma * mb; }
    // ma * mb as a new matrix, built by mulSafe (the name is not the original's)
    static __attribute__((always_inline)) Mat44 product(const Mat44& ma, const Mat44& mb) {
        Mat44 r;
        r.mulSafe(ma, mb);
        return r;
    }
    // this = ma * mb through a new matrix (the name is not the original's)
    __attribute__((always_inline)) void mulCopy(const Mat44& ma, const Mat44& mb) { *this = product(ma, mb); }
    // the euler angles of the rotation part, setRotXYZ's inverse up to their sign (the name is not the original's)
    __attribute__((always_inline)) void getRotXYZ(Vec3& r) const {
        r.y = mm::asin(m[0][2]);
        if (r.y < 1.57079637f) {
            if (r.y > -1.57079637f) {
                r.z = ::atan2f(-m[0][1], m[0][0]);
                r.x = ::atan2f(-m[1][2], m[2][2]);
            } else {
                r.z = -::atan2f(-m[1][0], m[2][0]);
                r.x = 0.0f;
            }
        } else {
            r.z = ::atan2f(m[1][0], -m[2][0]);
            r.x = 0.0f;
        }
    }

    float m[4][4];

    static const Mat44 identity;
} __attribute__((aligned(16)));

}  // namespace mm

#endif
