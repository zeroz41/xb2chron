#ifndef CLASSES_GF_UNIT_71005B1FF0_H
#define CLASSES_GF_UNIT_71005B1FF0_H

#include <new>

#include "classes/gf/unit_71005B1670.h"
#include "classes/gf/unit_710054C580.h"

namespace ai { class State; }
namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfComAsm; }
namespace gf { class GfComBehaviorWavePlayer; }
namespace gf { class GfComEffectCaster; }
namespace gf { class TUnk_E3FD40; }

namespace gf {
// Switch 2 only (Mercenaries Plus): more wave battle player states (their getName answers these class names; the
// field and placeholder member names are not the original's). The wave player behavior (unit_71005A7230) registers
// their create functions; the owner the slots get is that behavior.

// table lbl_7100E3F570 (0x30 bytes): down for the battle value table's "Value" row 42, then state 16
class PlayerStateDown : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateDown; }
    PlayerStateDown();
    virtual ~PlayerStateDown();
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5
    TUnk_E3FD40* m_property;        // 0x18: the object's wave property while the state runs
    GfWaveBattleStateData m_timer;  // 0x20: the time down
};

// table lbl_7100E3F5C8 (0x40 bytes): the fever time direction (its slots hand over to the members, not written)
class PlayerStateFeverTimeDirection : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateFeverTimeDirection; }
    PlayerStateFeverTimeDirection();
    virtual ~PlayerStateFeverTimeDirection();
    // the entry: finds the components, sets the property's bits, reads the animation's time range (not written)
    void fn_71005B2260(GfComBehaviorWavePlayer* owner, ai::State* prev);
    // the exit: sets the property's bits back and forgets the components (not written)
    void fn_71005B2440(GfComBehaviorWavePlayer* owner, ai::State* next);
    // the step: runs m_time through the range, then state 4 (not written)
    void fn_71005B2500(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info);
    virtual const char* getName() const;
    virtual void onEnter(void* owner, ai::State* prev);  // fn_71005B2260
    virtual void onLeave(void* owner, ai::State* next);  // fn_71005B2440
    virtual void onStep(void* owner, const void* arg);   // fn_71005B2500
    GfComAsm* m_asm;                  // 0x18
    GfComEffectCaster* m_effectCaster;  // 0x20
    TUnk_E3FD40* m_property;          // 0x28
    float m_time;                     // 0x30
    float m_start;                    // 0x34: the animation range's start (frames / 30)
    float m_end;                      // 0x38: its end
    float m_middle;                   // 0x3C: half of the range
};

// table lbl_7100E3F620 (0x18 bytes): in the field until the wave battle's state is 5, then state 3
class PlayerStateField : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateField; }
    PlayerStateField();
    virtual ~PlayerStateField();
    virtual const char* getName() const;
    virtual void onEnter(void* owner, ai::State* prev);
    virtual void onLeave(void* owner, ai::State* next);
    virtual void onStep(void* owner, const void* arg);
};

// table lbl_7100E3F678 (0x40 bytes): working a field gimmick ("C_btidle"), its object destroyed after the time, then
// state 4
class PlayerStateFieldGimmick : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateFieldGimmick; }
    PlayerStateFieldGimmick();
    virtual ~PlayerStateFieldGimmick();
    // the entry (not written)
    void fn_71005B2800(GfComBehaviorWavePlayer* owner, ai::State* prev);
    // the step (not written)
    void fn_71005B2950(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info);
    virtual const char* getName() const;
    virtual void onEnter(void* owner, ai::State* prev);  // fn_71005B2800
    virtual void onLeave(void* owner, ai::State* next);
    virtual void onStep(void* owner, const void* arg);   // fn_71005B2950
    GfComAsm* m_asm;           // 0x18
    TUnk_E3FD40* m_property;   // 0x20
    GF_OBJ_HANDLE* m_gimmick;  // 0x28: the gimmick's object (-1: none)
    float m_time;              // 0x30
    float m_duration;          // 0x34
    bool m_done;               // 0x38
};
}  // namespace gf

#endif
