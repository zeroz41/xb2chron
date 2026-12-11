#ifndef CLASSES_GF_UNIT_71005B2AE0_H
#define CLASSES_GF_UNIT_71005B2AE0_H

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

// table lbl_7100E3F6D0 (0x30 bytes): guarding ("C_guard_00_00") while the pad holds guard, then the guard's end
// ("C_guard_00_02") and state 4 when it ends
class PlayerStateGuard : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateGuard; }
    PlayerStateGuard();
    virtual ~PlayerStateGuard();
    // the entry: finds the components, makes the property's guard effect, sets its bits, plays the guard
    void fn_71005B2B60(GfComBehaviorWavePlayer* owner, ai::State* prev);
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005B2B60
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5
    GfComAsm* m_asm;          // 0x18
    TUnk_E3FD40* m_property;  // 0x20
    bool m_ending;            // 0x28: the guard's end plays
};

// table lbl_7100E3F728 (0x28 bytes): standing ("C_btidle"); its step picks the next state from the pad's actions
class PlayerStateIdle : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateIdle; }
    PlayerStateIdle();
    virtual ~PlayerStateIdle();
    // the step: the next state for the pad's actions (14, 9 a gimmick, 8 the fever time, 12 special arts, 10 role
    // arts, 7 guard, 6 attack, 5 move; not written)
    void fn_71005B2DE0(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info);
    virtual const char* getName() const;
    virtual void onEnter(void* owner, ai::State* prev);
    virtual void onLeave(void* owner, ai::State* next);
    virtual void onStep(void* owner, const void* arg);  // fn_71005B2DE0
    GfComAsm* m_asm;          // 0x18
    TUnk_E3FD40* m_property;  // 0x20
};

// table lbl_7100E3F780 (0x28 bytes): moving ("C_btmoveF"); its step picks the next state as the idle one does and
// moves the member while the pad moves it, else state 4
class PlayerStateMove : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateMove; }
    PlayerStateMove();
    virtual ~PlayerStateMove();
    // the entry: finds the components, sets the property's bits, plays the move (or keeps its state)
    void fn_71005B3180(GfComBehaviorWavePlayer* owner, ai::State* prev);
    // the step (not written)
    void fn_71005B32B0(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info);
    // moves the member along the property's direction (not written)
    void fn_71005B3520(const fw::UpdateInfo& info);
    virtual const char* getName() const;
    virtual void onEnter(void* owner, ai::State* prev);  // fn_71005B3180
    virtual void onLeave(void* owner, ai::State* next);
    virtual void onStep(void* owner, const void* arg);   // fn_71005B32B0
    GfComAsm* m_asm;          // 0x18
    TUnk_E3FD40* m_property;  // 0x20
};
}  // namespace gf

#endif
