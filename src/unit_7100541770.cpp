// The wave battle's hit primitives and the tests between them (Switch 2 only). No symbol, RTTI or donor names any
// of them: the names are not the original's.
#include "classes/gf/unit_7100541770.h"

#include "mm/Math.h"

namespace gf {

namespace {

// the point of obb nearest to point (inline; the name is not the original's)
inline mm::Vec3 closestPoint(const GfWaveBattleHitObb& obb, const mm::Vec3& point) {
    mm::Vec3 d = point - obb.m_center;
    mm::Vec3 closest = obb.m_center;
    for (int i = 0; i < 3; i++) {
        float t = d.dot(obb.m_axes[i]);
        float h = (&obb.m_halfExtents.x)[i];  // the half extent along axis i
        closest += obb.m_axes[i] * mm::clamp(t, -h, h);
    }
    return closest;
}

// the squared distance from point to segment (inline; the name is not the original's)
inline float distanceSq(const GfWaveBattleHitSegment& segment, const mm::Vec3& point) {
    mm::Vec3 ab = segment.m_end - segment.m_start;
    mm::Vec3 ap = point - segment.m_start;
    float t = ab.dot(ap);
    if (t <= 0.0f) {
        return ap.dot(ap);
    }
    float lengthSq = ab.dot(ab);
    if (t >= lengthSq) {
        mm::Vec3 bp = point - segment.m_end;
        return bp.dot(bp);
    }
    return ap.dot(ap) - t * t / lengthSq;
}

}  // namespace

bool fn_7100542230(const mm::Aabb& a, const mm::Aabb& b) {
    if (a.m_max.x < b.m_min.x || b.m_max.x < a.m_min.x) {
        return false;
    }
    if (a.m_max.y < b.m_min.y || b.m_max.y < a.m_min.y) {
        return false;
    }
    if (a.m_max.z < b.m_min.z || b.m_max.z < a.m_min.z) {
        return false;
    }
    return true;
}

bool fn_71005430D0(const GfWaveBattleHitObb& a, const GfWaveBattleHitSphereParam& b) {
    mm::Vec3 d = closestPoint(a, b.m_center) - b.m_center;
    return d.dot(d) <= b.m_radius * b.m_radius;
}

bool fn_71005431A0(const GfWaveBattleHitSegment& a, const GfWaveBattleHitObb& b) {
    return fn_7100542790(b, a);
}

// the segments' nearest points (the closest-points-of-two-segments method of Ericson's Real-Time Collision
// Detection, 5.1.9), then their distance against the radii
bool fn_71005431B0(const GfWaveBattleHitSegment& a, const GfWaveBattleHitSegment& b) {
    mm::Vec3 p1 = a.m_start;
    mm::Vec3 q1 = a.m_end;
    mm::Vec3 p2 = b.m_start;
    mm::Vec3 q2 = b.m_end;
    mm::Vec3 d1 = q1 - p1;
    mm::Vec3 d2 = q2 - p2;
    float lengthSq1 = d1.dot(d1);
    float lengthSq2 = d2.dot(d2);
    float s;
    float t;
    if (lengthSq1 <= 1e-6f) {
        s = 0.0f;
        if (lengthSq2 <= 1e-6f) {
            t = 0.0f;
        } else {
            t = mm::clamp((p1 - p2).dot(d2) / lengthSq2, 0.0f, 1.0f);
        }
    } else {
        mm::Vec3 r = p1 - p2;
        float c = d1.dot(r);
        if (lengthSq2 <= 1e-6f) {
            t = 0.0f;
            s = mm::clamp(-c / lengthSq1, 0.0f, 1.0f);
        } else {
            float bd = d1.dot(d2);
            float f = r.dot(d2);
            float denom = lengthSq1 * lengthSq2 - bd * bd;
            if (denom != 0.0f) {
                s = mm::clamp((bd * f - c * lengthSq2) / denom, 0.0f, 1.0f);
            } else {
                s = 0.0f;
            }
            float tnom = bd * s + f;
            if (tnom < 0.0f) {
                t = 0.0f;
                s = mm::clamp(-c / lengthSq1, 0.0f, 1.0f);
            } else if (lengthSq2 < tnom) {
                t = 1.0f;
                s = mm::clamp((bd - c) / lengthSq1, 0.0f, 1.0f);
            } else {
                t = tnom / lengthSq2;
            }
        }
    }
    mm::Vec3 d = (p1 + d1 * s) - (p2 + d2 * t);
    float distanceSq = d.dot(d);
    float radius = a.m_radius + b.m_radius;
    return distanceSq < radius * radius;
}

bool fn_7100543370(const GfWaveBattleHitSegment& a, const GfWaveBattleHitSphereParam& b) {
    float d = distanceSq(a, b.m_center);
    float radius = a.m_radius + b.m_radius;
    return d < radius * radius;
}

bool fn_71005434E0(const GfWaveBattleHitSphereParam& a, const GfWaveBattleHitSegment& b) {
    return fn_7100543370(b, a);
}

bool fn_7100543580(const GfWaveBattleHitSphereParam& a, const GfWaveBattleHitSphereParam& b) {
    mm::Vec3 d = a.m_center - b.m_center;
    float distanceSq = d.dot(d);
    float radius = a.m_radius + b.m_radius;
    return distanceSq <= radius * radius;
}

}  // namespace gf
