#ifndef CLASSES_GF_UNIT_71005A7230_H
#define CLASSES_GF_UNIT_71005A7230_H

#include "ai/Hfsm.h"
#include "classes/gf/GfComBehavior.h"
#include "mm/Vec3.h"

namespace fw { class UpdateInfo; }
namespace fw { class ColiObject; }
namespace gf { class CallBackCache; }
namespace gf { class GfComAsm; }
namespace gf { class GfComDynamics; }
namespace gf { class GfComSound; }
namespace gf { class GfComWaveHit; }
namespace gf { class GfMenuCallContext; }
namespace gf { class GfWaveBattleHitShape; }
namespace gf { class TUnk_E3FD40; }

namespace gf {
// Switch 2 only (Mercenaries Plus): what a wave battle hit shape's m_user points at, the object its hits are told to
// (GfWaveBattleHitShape::fn_7100540D40 calls slot 3 with both shapes). The wave player behavior has it at 0x80. No
// symbol, RTTI or donor names it; its slots are named after the behavior's overrides (the name is not the
// original's).
class IWaveHitListener {
public:
    virtual ~IWaveHitListener() {}  // slots 0/1
    // slot 2: the id the other side of a hit is known by (the behavior answers 0)
    virtual unsigned int fn_71005A8CE0() const = 0;
    // slot 3: shape (its own) hit other
    virtual void fn_71005A8D00(GfWaveBattleHitShape* shape, GfWaveBattleHitShape* other) = 0;
};

// Switch 2 only (Mercenaries Plus): the behavior component (0x160 bytes, table lbl_7100E3ECA8, m_rtti lbl_71011B26D0
// naming GfComBehavior's as its base) that GfObjFactory's object builder (fn_7100614BE0) makes for a party member of
// the wave battle. Its ai::Hfsm runs the player states (PlayerStateBattle, PlayerStateBlowAway, ...: their getName
// answers the class name). No symbol, RTTI or donor names it (the name is not the original's).
class GfComBehaviorWavePlayer : public ::gf::GfComBehavior, public IWaveHitListener {
public:
    GfComBehaviorWavePlayer();
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual ~GfComBehaviorWavePlayer();  // slot 1
    virtual void update(const fw::UpdateInfo& info);  // slot 5: fn_71005A8140
    virtual void procAnimCallback(GfComAsm* com, const CallBackCache& cache);  // slot 6: fn_71005A9420
    virtual unsigned int fn_71005A8CE0() const;  // slot 7 (IWaveHitListener slot 2)
    virtual void fn_71005A8D00(GfWaveBattleHitShape* shape, GfWaveBattleHitShape* other);  // slot 8 (its slot 3)
    // sets up: finds its components, registers its "system" asm callback, sets the asm's weapon type, reads the
    // MP_Common values (rows 48, 47, 27, 43, 35), its menu context, the plugins (fn_71005A7730), the states
    // (fn_71005A7900) and enters the first state
    void fn_71005A7430();
    void fn_71005A7730();
    void fn_71005A7900();
    // cleans up: the state machine, the plugins, its menu context, its hit component, and forgets its components
    // (not written: GfComDynamics' 0x34/0xDC fields)
    void fn_71005A7D00();
    // removes its hit component (GFCOM_SLOT 5) when the member's CHR_Bl_MP "ColliderShape" is 0..2, and forgets it
    void fn_71005A7DB0();
    // makes its hit component for the member's collider shape (sphere, capsule or box; not written)
    void fn_71005A7E20();
    // the current state's ID
    unsigned int fn_71005A8080() const;
    // plays the battle sound "btl_sys_%03d" for id with volume, its attribute variable set to attribute meanwhile
    // (none for id 0)
    void fn_71005A8090(unsigned int id, unsigned char attribute, float volume);
    void fn_71005A8700();
    static mm::mtl::RTTI m_rtti;

    // (the names below are not the original's)
    GfComAsm* m_asm;            // 0x88: the object's asm component
    GfComDynamics* m_dynamics;  // 0x90
    TUnk_E3FD40* m_property;    // 0x98: the object's wave property
    GfComSound* m_sound;        // 0xA0
    GfMenuCallContext* m_menuContext;  // 0xA8: the battle's menu contexts hand it back at cleanup
    GfComWaveHit* m_hit;        // 0xB0: the hit component fn_71005A7E20 makes (GFCOM_SLOT 5)
    // 0xB8: the collider component's first collision object (fn_71005A7430; the name is not the original's)
    fw::ColiObject* m_coliObject;
    // 0xC0..0xD4: from the battle value table (MP_Common "Value" rows 47/48, 27, 43, 35 and ...)
    int m_value;
    float m_rate;
    float m_time;       // 0xC8: update steps it
    float m_paramA;     // 0xCC
    float m_paramB;     // 0xD0
    float m_paramC;     // 0xD4
    mm::Vec3 m_offset;  // 0xE0: CHR_Bl_MP values fn_71005A7E20 reads
    ai::Hfsm m_hfsm;    // 0xF0: owner this, the player states
};
}  // namespace gf

#endif
