#ifndef CLASSES_GF_GFCOMSLOT_H
#define CLASSES_GF_GFCOMSLOT_H

namespace gf {
// the slots of an object's components (fw::UpdatableObject::m_components) by the component class each holds (the
// names are not the original's). SW2 has one more kind at 5: the slots from 5 on are one higher there
// (CharaWalkPos::term reads GfComEvtAnim's at 0x48 and GfComPropertyEvent's at 0x68, AttachUtil::setMount
// GfComEffectCaster's at 0x78, the gimmicks' GfComBehavior* at 0x70; WriteBackChrCollisionFlag GfComCollider's at 0x58;
// BattleCharacter::GetEnviromentSensor GfComPropertyEnemy's at 0x68, GfComEnvSensor's at 0x98; GfComDynamics::setup
// GfComWind's at 0x88; the array is still 16 slots at 0x38, UpdatableObject's constructor clears 0x38..0xB8)
enum GfComSlot : unsigned int {
    GFCOM_SLOT_TRANSFORM = 0,
    GFCOM_SLOT_MODEL = 1,
    GFCOM_SLOT_ANIM = 2,
    GFCOM_SLOT_IK = 3,
    GFCOM_SLOT_COLLIDER = 4,
#ifdef XC2_SW2
    GFCOM_SLOT_PROPERTY = 6,
    GFCOM_SLOT_BEHAVIOR = 7,
    GFCOM_SLOT_EFFECT_CASTER = 8,
    GFCOM_SLOT_DYNAMICS = 9,
    GFCOM_SLOT_WIND = 10,
    GFCOM_SLOT_SOUND = 11,
    GFCOM_SLOT_ENV_SENSOR = 12,
#else
    GFCOM_SLOT_PROPERTY = 5,
    GFCOM_SLOT_BEHAVIOR = 6,
    GFCOM_SLOT_EFFECT_CASTER = 7,
    GFCOM_SLOT_DYNAMICS = 8,
    GFCOM_SLOT_WIND = 9,
    GFCOM_SLOT_SOUND = 10,
    GFCOM_SLOT_ENV_SENSOR = 11,
#endif
};
}  // namespace gf

#endif
