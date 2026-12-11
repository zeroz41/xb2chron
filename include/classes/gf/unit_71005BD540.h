#ifndef CLASSES_GF_UNIT_71005BD540_H
#define CLASSES_GF_UNIT_71005BD540_H

#include "classes/gf/GfComProperty.h"
#include "classes/gf/unit_71005BF9A0.h"

namespace gf {
// Switch 2 only: a property component (0x78 bytes, table lbl_7100E3FEB0, m_rtti lbl_7100E3FE98 naming GfComProperty's
// as its base) that GfObjFactory's builder fn_710061C860 registers; GfComBehaviorWavePlayer::update hands it the
// animation speed of each weapon GfMountManager::getGfWeapon finds for the player (an rtti test on the weapon object's
// property). Switch 2 keeps no class names (its m_rtti names ""), and no symbol or donor names it (the name is not the
// original's: a wave-battle weapon's property, as GfComPropertyWaveEnemy).
// Its m_rtti is not defined in unit_71005BD540.cpp: Switch 2 keeps it as initialized data ("", GfComProperty's, none)
// ahead of the table, while mm::mtl::RTTI's constructor makes it a dynamic initialization.
class GfComPropertyWaveWeapon : public ::gf::GfComProperty {
public:
    GfComPropertyWaveWeapon();  // fn_71005BD540
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0 fn_71005BD600
    virtual ~GfComPropertyWaveWeapon();  // slot 1 fn_71005BD590 (deleting fn_71005BD5D0)
    static mm::mtl::RTTI m_rtti;

    // (the names below are not the original's)
    float m_animSpeed;  // 0x38: GfComBehaviorWavePlayer::update stores the player's animation speed
    WaveWeaponFade m_fade;  // 0x40
};
}  // namespace gf

#endif
