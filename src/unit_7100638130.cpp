// Switch 2 only (Mercenaries Plus): the wave battle's attack functions (see the header) and the
// GfWaveBattleAttackParam constructor. No symbol, RTTI or donor names this unit. fn_7100638230 and fn_71006389A0 are
// not written yet (a near-miss of fn_7100638230 is kept with the lane's work).
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_7100638130.h"
#include "classes/gf/GfAllocator.h"

namespace gf {

GfWaveBattleAttack* fn_7100638130(const GfWaveBattleAttackParam& param) {
    switch (param.m_kind) {
    case 1:
        return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleAttackRepeat(param);
    case 0:
        return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleAttackOnce(param);
    }
    return nullptr;
}

void fn_71006381F0(GfWaveBattleAttack*& attack) {
    if (attack != nullptr) {
        delete attack;
        attack = nullptr;
    }
}


GfWaveBattleAttackParam::GfWaveBattleAttackParam()
    : m_cameraShake(mm::Vec3::zero), m_attacker(nullptr), m_hitEffect(0), m_skillId(0), m_arts(0), m_attackPower(0),
      m_downPower(0), m_feverGaugeValue(0), m_hatePower(0), m_roleSkillValue(0), m_spSkillValue(0),
      m_spSkillValueFever(0), m_effectRate(0.0f), m_hitStopDuration(0.0f), m_knockBackDistance(0.0f),
      m_knockBackDuration(0.0f), m_blowAwayDuration(0.0f), m_cameraShakeDuration(0.0f), m_cameraShakeInterval(0.0f),
      m_falloff(0.0f), m_side(0), m_attr(0), m_hitType(0), m_role(0), m_hitKind(0), m_artsKind(0), m_fromBullet(false),
      m_attachElementalBall(false), m_finalBlow(false), m_hasBullet(false), m_spSkill(false),
      m_useStrengthPower(false), m_kind(0), m_owner(1), m_shapeKind(0) {}

}  // namespace gf
