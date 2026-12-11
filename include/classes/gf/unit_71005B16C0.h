#ifndef CLASSES_GF_UNIT_71005B16C0_H
#define CLASSES_GF_UNIT_71005B16C0_H

#include <new>

#include "classes/gf/unit_71005B1670.h"
#include "classes/gf/unit_710054C580.h"
#include "mm/Vec3.h"

namespace ai { class State; }
namespace fw { class UpdateInfo; }
namespace gf { class GfComAsm; }
namespace gf { class GfComBehaviorWavePlayer; }
namespace gf { class TUnk_E3FD40; }

namespace gf {
// Switch 2 only (Mercenaries Plus): wave battle player states (their getName answers these class names; the field
// and placeholder member names are not the original's). Each has its constructor and table here; the wave player
// behavior (unit_71005A7230) registers their create functions. The owner the slots get is that behavior.

// table lbl_7100E3F410 (0x20 bytes): the battle state
class PlayerStateBattle : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateBattle; }
    PlayerStateBattle();
    virtual ~PlayerStateBattle();
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5: fn_71005B1740
    // the step: shows its hate ring at the start position (GfWaveBattleEffectCtrl::fn_710055CD00), then asks for
    // state 17 once the party's shared HP is gone, or for state 1 when the battle's outcome (party fn_7100556C80) is
    // 1 or 2
    void fn_71005B1740(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info);
    TUnk_E3FD40* m_property;  // 0x18: the object's wave property while the state runs
};

// table lbl_7100E3F468 (0x60 bytes): knocked away ("C_knockback_00_00"), up and down under gravity for the property's
// time, then state 15
class PlayerStateBlowAway : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateBlowAway; }
    PlayerStateBlowAway();
    virtual ~PlayerStateBlowAway();
    virtual const char* getName() const;
    virtual void onEnter(void* owner, ai::State* prev);
    virtual void onLeave(void* owner, ai::State* next);
    virtual void onStep(void* owner, const void* arg);
    GfComAsm* m_asm;             // 0x18
    TUnk_E3FD40* m_property;     // 0x20
    GfWaveBattleStateData m_timer;  // 0x28
    mm::Vec3 m_velocity;         // 0x40
    mm::Vec3 m_gravity;          // 0x50
};

// table lbl_7100E3F4C0 (0x28 bytes): down ("C_dead") until the animation ends, then state 18
class PlayerStateDead : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateDead; }
    PlayerStateDead();
    virtual ~PlayerStateDead();
    virtual const char* getName() const;
    virtual void onEnter(void* owner, ai::State* prev);  // fn_71005B1C90
    virtual void onLeave(void* owner, ai::State* next);
    virtual void onStep(void* owner, const void* arg);
    // the entry: drops the hit component, plays "C_dead", fades the member's meshes (not written)
    void fn_71005B1C90(GfComBehaviorWavePlayer* owner, ai::State* prev);
    GfComAsm* m_asm;          // 0x18
    TUnk_E3FD40* m_property;  // 0x20
};

// table lbl_7100E3F518 (0x18 bytes): the end of a dead member: its blade is told and its object destroyed
class PlayerStateDeadEnd : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateDeadEnd; }
    PlayerStateDeadEnd();
    virtual ~PlayerStateDeadEnd();
    virtual const char* getName() const;
    virtual void onEnter(void* owner, ai::State* prev);
    virtual void onLeave(void* owner, ai::State* next);
    virtual void onStep(void* owner, const void* arg);
};
}  // namespace gf

#endif
