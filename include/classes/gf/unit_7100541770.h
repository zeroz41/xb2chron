#ifndef CLASSES_GF_UNIT_7100541770_H
#define CLASSES_GF_UNIT_7100541770_H

#include "mm/Aabb.h"
#include "mm/Mat44.h"
#include "mm/Quat.h"
#include "mm/Vec3.h"

namespace gf {

// Switch 2 only (Mercenaries Plus): the wave battle hit shapes' parameters and primitives and the tests between
// them (src/unit_7100541770.cpp). No symbol, RTTI or donor names any of them: the type, field and function
// names are not the original's.

// a box's parameters (the box's slot-4 setter fn_7100541270 copies them; its constructor sets zero, identity, unit)
struct GfWaveBattleHitBoxParam {
    mm::Vec3 m_position;
    mm::Quat m_rotation;
    mm::Vec3 m_size;
};

// a capsule's parameters (slot-5 setter fn_71005415B0; constructor: zero, identity, 2.0, 0.5)
struct GfWaveBattleHitCapsuleParam {
    mm::Vec3 m_position;
    mm::Quat m_rotation;
    float m_length;
    float m_radius;
};

// a sphere (slot-6 setter fn_7100541740; constructor: zero, 0.5); the sphere tests use it as it is
struct GfWaveBattleHitSphereParam {
    mm::Vec3 m_center;
    float m_radius;
};

// a box's oriented box
struct GfWaveBattleHitObb {
    // inline in the box's constructor: center zero, axes unitX/Y/Z, half extents 0.5
    GfWaveBattleHitObb()
        : m_center(mm::Vec3::zero), m_axes{mm::Vec3::unitX, mm::Vec3::unitY, mm::Vec3::unitZ},
          m_halfExtents(0.5f, 0.5f, 0.5f) {}
    // fn_7100541060 (unit_7100540B20): centered at the box's position, its axes turned by its rotation, half its
    // size; the box's slot 7 builds one in a temporary and assigns it
    explicit GfWaveBattleHitObb(const GfWaveBattleHitBoxParam& param);
    // the box's slot 7 compares the addresses before it copies
    GfWaveBattleHitObb& operator=(const GfWaveBattleHitObb& o) {
        if (this != &o) {
            m_center = o.m_center;
            m_axes[0] = o.m_axes[0];
            m_axes[1] = o.m_axes[1];
            m_axes[2] = o.m_axes[2];
            m_halfExtents = o.m_halfExtents;
        }
        return *this;
    }

    mm::Vec3 m_center;
    mm::Vec3 m_axes[3];
    mm::Vec3 m_halfExtents;
};

// a capsule's segment and radius (fn_71005435C0 bounds the radius around both ends)
struct GfWaveBattleHitSegment {
    mm::Vec3 m_start;
    mm::Vec3 m_end;
    float m_radius;
};

// whether two bounds overlap
bool fn_7100542230(const mm::Aabb& a, const mm::Aabb& b);
// whether two primitives overlap (fn_7100544940 picks one by the shapes' kinds)
bool fn_71005422D0(const GfWaveBattleHitObb& a, const GfWaveBattleHitObb& b);
bool fn_7100542790(const GfWaveBattleHitObb& a, const GfWaveBattleHitSegment& b);
bool fn_71005430D0(const GfWaveBattleHitObb& a, const GfWaveBattleHitSphereParam& b);
bool fn_71005431A0(const GfWaveBattleHitSegment& a, const GfWaveBattleHitObb& b);
bool fn_71005431B0(const GfWaveBattleHitSegment& a, const GfWaveBattleHitSegment& b);
bool fn_7100543370(const GfWaveBattleHitSegment& a, const GfWaveBattleHitSphereParam& b);
bool fn_7100543410(const GfWaveBattleHitSphereParam& a, const GfWaveBattleHitObb& b);
bool fn_71005434E0(const GfWaveBattleHitSphereParam& a, const GfWaveBattleHitSegment& b);
bool fn_7100543580(const GfWaveBattleHitSphereParam& a, const GfWaveBattleHitSphereParam& b);
// a box's bounds: its unit cube's corners placed by transform (the box's slot-8 fn_7100541220 calls it with its
// m_transform)
void fn_7100542B00(const mm::Mat44& transform, mm::Aabb& bounds);
// a capsule's bounds: the radius around both ends (the capsule's slot-8 fn_7100541560 calls it with its m_segment)
void fn_71005435C0(const GfWaveBattleHitSegment& segment, mm::Aabb& bounds);
// a sphere's bounds: center less and plus the radius (the sphere's slot-8 fn_7100541700 calls it; its code is the
// first of unit_71005439D0's range, after the capsule's fn_71005435C0: likely this TU's tail, a split lead)
void fn_71005439D0(const GfWaveBattleHitSphereParam& sphere, mm::Aabb& bounds);

}  // namespace gf

#endif
