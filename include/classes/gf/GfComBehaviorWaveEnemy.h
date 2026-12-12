#ifndef CLASSES_GF_GFCOMBEHAVIORWAVEENEMY_H
#define CLASSES_GF_GFCOMBEHAVIORWAVEENEMY_H

#include "ai/Hfsm.h"
#include "classes/gf/GfWaveFieldUndulator.h"
#include "classes/gf/unit_71005A7230.h"
#include "mm/Vec3.h"

namespace fw { class ColiObject; }
namespace fw { class UpdateInfo; }
namespace gf { class GfComAsm; }
namespace gf { class GfComPropertyWaveEnemy; }
namespace gf { class GfComSound; }
namespace gf { class GfComWaveHit; }
namespace gf { class GfMenuCallContext; }
namespace gf { class GfWaveBattleHitShape; }

namespace gf {
// Switch 2 only (Mercenaries Plus): the behavior component of a wave battle enemy (table lbl_7100E3EB98, m_rtti
// lbl_71011B2650 naming GfComBehavior's as its base; its IWaveHitListener at 0x80). GfComBehaviorWavePlayer's twin:
// its ai::Hfsm (0xF0) runs the enemy states (EnemyStateBattle, EnemyStateAttackUpdate, ...), which get it as their
// owner. Its unit is unit_71005A3CE0 (0x71005A3CE0..0x71005A6720). GfObjFactory's enemy builders (fn_7100616700,
// fn_7100617E70) construct it. No symbol, RTTI or donor names it (the name is not the original's).
class GfComBehaviorWaveEnemy : public ::gf::GfComBehavior, public IWaveHitListener {
public:
    GfComBehaviorWaveEnemy();  // fn_71005A3CE0
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0: fn_71005A6470
    virtual ~GfComBehaviorWaveEnemy();  // slot 1: fn_71005A3D80 (deleting: fn_71005A3E80)
    virtual void update(const fw::UpdateInfo& info);  // slot 5: fn_71005A4E60
    virtual unsigned int fn_71005A8CE0() const;  // slot 7 (IWaveHitListener slot 2): fn_71005A5B50
    // slot 8 (its slot 3): fn_71005A5B70, the damage an attack's hit (other) deals to this enemy
    virtual void fn_71005A8D00(GfWaveBattleHitShape* shape, GfWaveBattleHitShape* other);
    // sets up: finds its components, reads the battle's values, its menu context, the states (fn_71005A4230) and
    // the undulator (sized by the collision's bounds)
    void fn_71005A3EF0();
    // registers the twelve enemy states
    void fn_71005A4230();
    // cleans up: the undulator, the state machine, its menu context, its hit component, and forgets its components
    void fn_71005A44D0();
    // removes its hit component (GFCOM_SLOT 5) when the enemy's GfBdatChrEnMP collider shape is 0..2, and forgets it
    // (the twin of GfComBehaviorWavePlayer::fn_71005A7DB0; EnemyStateBattle's onLeave, the dead and blade states)
    void fn_71005A4590();
    // makes its hit component for the enemy's collider shape (the twin of GfComBehaviorWavePlayer::fn_71005A7E20;
    // EnemyStateBattle's onEnter)
    void fn_71005A4620();
    // marks the property (m_flags bit 0x4000) and enters state 1
    void fn_71005A4CC0();
    // the current state's ID (m_hfsm.m_pState->m_stateID; the twin of GfComBehaviorWavePlayer::fn_71005A8080)
    unsigned int fn_71005A4CE0() const;
    // tells the gimmick bound to its object (gmk::getBindedGmkInst: a GmkEnemy, GmkRoutedEnemy or GmkSalvageLocator,
    // by its kind) that the enemy died (EnemyStateDeadEnd calls it)
    void fn_71005A4CF0();
    // plays the battle sound "btl_%s_%03d" (SePack row sePack's "tag", number) with volume, its attribute variable set
    // to attribute meanwhile (none for number 0 or sePack 0; the twin of GfComBehaviorWavePlayer::fn_71005A8090)
    void fn_71005A4D90(unsigned int number, unsigned char attribute, unsigned int sePack, float volume);
    // one step of the enemy's frame (not written; update calls it)
    void fn_71005A5470(const fw::UpdateInfo& info);
    // moves its hit component to m_hitOffset in the property's world matrix
    void fn_71005A5A80();
    static mm::mtl::RTTI m_rtti;

    // (the names below are not the original's)
    GfComAsm* m_asm;                    // 0x88: the object's asm component
    GfComPropertyWaveEnemy* m_property;  // 0x90
    GfComSound* m_sound;                 // 0x98
    GfMenuCallContext* m_menuContext;    // 0xA0: the battle's menu contexts hand it back at cleanup
    GfComWaveHit* m_hit;                 // 0xA8: the hit component fn_71005A4620 makes (GFCOM_SLOT 5)
    fw::ColiObject* m_coliObject;        // 0xB0: the collider component's first collision object
    int m_coliPriority;                  // 0xB8: its priority at setup
    // 0xBC..0xD4: MP_Common "Value" rows 36, 40, 37, 38, 39, 26 and 25, in percent (the damage code reads them)
    float m_damageRate;        // 0xBC: row 36
    float m_weakRate;          // 0xC0: row 40, for a hit that broke an element
    float m_guardRate;         // 0xC4: row 37
    float m_gaugeRate;         // 0xC8: row 38, while the property's gauge A is up
    float m_gaugeWeakRate;     // 0xCC: row 39
    float m_seVolume;          // 0xD0: row 26, the hit sounds' volume
    float m_seVolumeStrong;    // 0xD4: row 25, the same for a strong hit
    mm::Vec3 m_hitOffset;      // 0xE0: CHR_En_MP's ColliderOffsetX/Y/Z
    ai::Hfsm m_hfsm;           // 0xF0: owner this, the enemy states
    GfWaveFieldUndulator m_undulator;  // 0x160
};
}  // namespace gf

#endif
