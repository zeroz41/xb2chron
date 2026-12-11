#ifndef CLASSES_GF_UNIT_71005B3750_H
#define CLASSES_GF_UNIT_71005B3750_H

#include <new>

#include "classes/gf/unit_71005B1670.h"

namespace ai { class State; }
namespace fw { class UpdateInfo; }
namespace gf { class GfComAsm; }
namespace gf { class GfComBehaviorWavePlayer; }
namespace gf { class TUnk_E3FD40; }

namespace gf {
// Switch 2 only (Mercenaries Plus): more wave battle player states (their getName answers these class names; the
// field and placeholder member names are not the original's). The wave player behavior (unit_71005A7230) registers
// their create functions; the owner the slots get is that behavior.

// table lbl_7100E3F7D8 (0x20 bytes): putting the weapon away ("C_btend", else the state "S_btend")
class PlayerStatePutAwayWeapon : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStatePutAwayWeapon; }
    PlayerStatePutAwayWeapon();
    virtual ~PlayerStatePutAwayWeapon();
    // the entry: finds the asm component, plays the weapon's put-away
    void fn_71005B37D0(GfComBehaviorWavePlayer* owner, ai::State* prev);
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005B37D0
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5
    GfComAsm* m_asm;  // 0x18
};

// table lbl_7100E3F830 (0x20 bytes): readying the weapon ("C_btidle"), then state 4
class PlayerStateReadyWeapon : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateReadyWeapon; }
    PlayerStateReadyWeapon();
    virtual ~PlayerStateReadyWeapon();
    virtual const char* getName() const;
    virtual void onEnter(void* owner, ai::State* prev);
    virtual void onLeave(void* owner, ai::State* next);
    virtual void onStep(void* owner, const void* arg);
    GfComAsm* m_asm;  // 0x18
};

// table lbl_7100E3F888 (0x38 bytes): the role arts ("C_roleskill_00_00"): after m_duration the arts of the member's
// kind (1..3) run, state 4 when the animation ends
class PlayerStateRoleArts : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateRoleArts; }
    PlayerStateRoleArts();
    virtual ~PlayerStateRoleArts();
    // the entry: finds the components, stops the property's first sound trigger, plays the role arts
    void fn_71005B3A80(GfComBehaviorWavePlayer* owner, ai::State* prev);
    // the step
    void fn_71005B3B50(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info);
    // the arts of kind 1..3 (not written)
    void fn_71005B3C50(GfComBehaviorWavePlayer* owner, unsigned int kind);
    virtual const char* getName() const;
    virtual void onEnter(void* owner, ai::State* prev);  // fn_71005B3A80
    virtual void onLeave(void* owner, ai::State* next);
    virtual void onStep(void* owner, const void* arg);   // fn_71005B3B50
    GfComAsm* m_asm;          // 0x18
    TUnk_E3FD40* m_property;  // 0x20
    float m_time;             // 0x28
    float m_duration;         // 0x2C: 1 second
    bool m_done;              // 0x30: the arts ran
};
}  // namespace gf

#endif
