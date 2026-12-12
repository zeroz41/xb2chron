#ifndef CLASSES_GF_GFCOMBEHAVIORWAVEENEMY_H
#define CLASSES_GF_GFCOMBEHAVIORWAVEENEMY_H

#include "classes/gf/unit_71005A7230.h"

namespace gf { class GfComWaveHit; }

namespace gf {
// Switch 2 only (Mercenaries Plus): the behavior component of a wave battle enemy (table lbl_7100E3EB98, m_rtti
// lbl_71011B2650 naming GfComBehavior's as its base, getRTTI fn_71005A6470; its IWaveHitListener at 0x80, slot
// thunks fn_71005A6460 / fn_71005A3E70..). GfComBehaviorWavePlayer's twin: its ai::Hfsm (0xF0) runs the enemy
// states (EnemyStateBattle, EnemyStateAttackUpdate, ...), which get it as their owner. Its code (0x71005A3CE0..
// 0x71005A6720) lies in GfComBehaviorMapLodAnim.cpp's split range and is not written: only the members the states
// call are declared here. GfObjFactory's enemy builders (fn_7100616700, fn_7100617E70) construct it. No symbol, RTTI
// or donor names it (the name is not the original's).
class GfComBehaviorWaveEnemy : public ::gf::GfComBehavior, public IWaveHitListener {
public:
    GfComBehaviorWaveEnemy();  // fn_71005A3CE0
    // removes its hit component (GFCOM_SLOT 5) when the enemy's GfBdatChrEnMP collider shape is 0..2, and forgets it
    // (the twin of GfComBehaviorWavePlayer::fn_71005A7DB0; EnemyStateBattle's onLeave, the dead and blade states)
    void fn_71005A4590();
    // makes its hit component for the enemy's collider shape (the twin of GfComBehaviorWavePlayer::fn_71005A7E20;
    // EnemyStateBattle's onEnter)
    void fn_71005A4620();
    // the current state's ID (m_hfsm.m_pState->m_stateID; the twin of GfComBehaviorWavePlayer::fn_71005A8080)
    unsigned int fn_71005A4CE0() const;
    // tells the gimmick bound to its object (gmk::getBindedGmkInst: a GmkEnemy, GmkRoutedEnemy or GmkSalvageLocator,
    // by its kind) that the enemy died (EnemyStateDeadEnd calls it)
    void fn_71005A4CF0();
    // plays the battle sound "btl_%s_%03d" (SePack row sePack's "tag", number) with volume, its attribute variable set
    // to attribute meanwhile (none for number 0 or sePack 0; the twin of GfComBehaviorWavePlayer::fn_71005A8090)
    void fn_71005A4D90(unsigned int number, unsigned char attribute, unsigned int sePack, float volume);

    // (the names below are not the original's)
    unsigned char pad_88[0x20];
    GfComWaveHit* m_hit;  // 0xA8: the hit component (GFCOM_SLOT 5)
};
}  // namespace gf

#endif
