// The wave battle's hit shapes: a box, a capsule and a sphere (Switch 2 only). No symbol, RTTI or donor names
// them: the names are not the original's.
#include "classes/gf/unit_71005439D0.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005A7230.h"

namespace gf {

// (the count list's tail: its other functions are unit_7100540740's)
void GfWaveBattleCountList::fn_7100540B20() {
    for (Entry*& entry : m_entries) {
        if (entry != nullptr) {
            delete entry;
            entry = nullptr;
        }
    }
    m_entries.clear();
}

void GfWaveBattleCountList::fn_7100540BA0(int id, int count) {
    for (Entry* entry : m_entries) {
        if (entry->m_id == id) {
            entry->m_count += count;
        }
    }
}

bool GfWaveBattleCountList::fn_7100540BE0() const {
    return m_entries.size() != 0;
}

int GfWaveBattleCountList::fn_7100540C80(unsigned short id) const {
    for (auto it = m_entries.begin(); it != m_entries.end(); ++it) {
        if ((*it)->m_id == id) {
            return (*it)->m_count;
        }
    }
    return -1;
}

void GfWaveBattleHitShape::fn_7100540CF0() {
    m_near = false;
    m_hit = false;
    fn_7100540EC0();
    fn_7100541220(m_bounds);
}

void GfWaveBattleHitShape::fn_7100540D40(GfWaveBattleHitShape* shape, GfWaveBattleHitShape* other) {
    if (m_user != nullptr) {
        static_cast<IWaveHitListener*>(m_user)->fn_71005A8D00(shape, other);
    }
}

GfWaveBattleHitBox::~GfWaveBattleHitBox() {
    m_owned = false;
}

void GfWaveBattleHitBox::fn_7100541220(mm::Aabb& bounds) {
    fn_7100542B00(m_transform, bounds);
}

int GfWaveBattleHitBox::fn_7100541230() const {
    return 0;
}

void GfWaveBattleHitBox::fn_7100541240(const mm::Vec3& position, const mm::Quat& rotation) {
    m_param.m_position = position;
    m_param.m_rotation = rotation;
}

void GfWaveBattleHitShape::fn_7100541300(const GfWaveBattleHitBoxParam& param) {}

void GfWaveBattleHitShape::fn_71005412C0(const GfWaveBattleHitCapsuleParam& param) {}

void GfWaveBattleHitShape::fn_71005412D0(const GfWaveBattleHitSphereParam& param) {}

GfWaveBattleHitShape::~GfWaveBattleHitShape() {}

GfWaveBattleHitCapsule::~GfWaveBattleHitCapsule() {
    m_owned = false;
}

void GfWaveBattleHitCapsule::fn_7100541220(mm::Aabb& bounds) {
    fn_71005435C0(m_segment, bounds);
}

int GfWaveBattleHitCapsule::fn_7100541230() const {
    return 1;
}

void GfWaveBattleHitCapsule::fn_7100541240(const mm::Vec3& position, const mm::Quat& rotation) {
    m_param.m_position = position;
    m_param.m_rotation = rotation;
}

GfWaveBattleHitSphere::GfWaveBattleHitSphere() : m_transform(mm::Mat44::identity), m_param{mm::Vec3::zero, 0.5f} {
    m_owned = true;
}

GfWaveBattleHitSphere::~GfWaveBattleHitSphere() {
    m_owned = false;
}

void GfWaveBattleHitSphere::fn_7100541220(mm::Aabb& bounds) {
    fn_71005439D0(m_param, bounds);
}

int GfWaveBattleHitSphere::fn_7100541230() const {
    return 2;
}

// the sphere has no rotation
void GfWaveBattleHitSphere::fn_7100541240(const mm::Vec3& position, const mm::Quat& rotation) {
    m_param.m_center = position;
}

}  // namespace gf
