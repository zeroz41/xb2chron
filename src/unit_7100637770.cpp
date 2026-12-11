// Switch 2 only (Mercenaries Plus): the wave battle's attacks (GfWaveBattleAttack and its two kinds, see the
// header; the names are not the original's)
#include "classes/gf/unit_7100637770.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_710054ECC0.h"
#include "classes/gf/unit_71005439D0.h"

namespace gf {

// inline: the original's derived destructors call it rather than alias it, as they do a weak (inline) base destructor
inline GfWaveBattleAttack::~GfWaveBattleAttack() {
    GfWaveBattleHitShape* shape = m_shape;
    GfWaveBattleHitWorld* world = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_hitWorld;
    switch (shape->fn_7100541230()) {
    case 0: {
        GfWaveBattleHitBox* box = static_cast<GfWaveBattleHitBox*>(shape);
        world->fn_7100544110(box);
        break;
    }
    case 1: {
        GfWaveBattleHitCapsule* capsule = static_cast<GfWaveBattleHitCapsule*>(shape);
        world->fn_7100544160(capsule);
        break;
    }
    case 2: {
        GfWaveBattleHitSphere* sphere = static_cast<GfWaveBattleHitSphere*>(shape);
        world->fn_71005441B0(sphere);
        break;
    }
    }
    GfWaveBattleAttackTable* table = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_attackTable;
    table->fn_710054F880(m_id);
    table->fn_710054FA60(this);
}

void GfWaveBattleAttack::fn_7100637CF0(const mm::Vec3& position, const mm::Quat& rotation) {
    m_shape->fn_7100541240(position, rotation);
}

void GfWaveBattleAttack::fn_71005A8D00(GfWaveBattleHitShape* shape, GfWaveBattleHitShape* other) {
    if (m_listener != nullptr) {
        m_listener->fn_71005A8D00(shape, other);
    }
}

unsigned int GfWaveBattleAttack::fn_71005A8CE0() const {
    return m_id;
}

GfWaveBattleAttackRepeat::GfWaveBattleAttackRepeat(const GfWaveBattleAttackParam& param)
    : GfWaveBattleAttack(param), m_time(param.m_startTime), m_remaining(param.m_duration - param.m_interval),
      m_interval(param.m_interval), m_first(true) {}

GfWaveBattleAttackRepeat::~GfWaveBattleAttackRepeat() {}

void GfWaveBattleAttackRepeat::fn_7100637FF0(float dt) {
    if (m_remaining <= 0.0f) {
        return;
    }
    if (m_first == true) {
        m_first = false;
    } else {
        m_time += dt;
    }
    if (m_time >= m_interval) {
        m_time -= m_interval;
        m_remaining -= m_interval;
        fn_7100637D40();
    }
}

GfWaveBattleAttackOnce::GfWaveBattleAttackOnce(const GfWaveBattleAttackParam& param) : GfWaveBattleAttack(param) {}

GfWaveBattleAttackOnce::~GfWaveBattleAttackOnce() {}

void GfWaveBattleAttackOnce::fn_7100637FF0(float dt) {}

}  // namespace gf
