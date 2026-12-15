#ifndef UNIT_7100A90F00_H
#define UNIT_7100A90F00_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) 2024.1 sound engine: the transition (fader) manager of unit_7100A90F00 and its transitions.
// No symbols or RTTI: the names are not the original's. Lead (inferred, not applied): CAkTransitionManager /
// CAkTransition.

// table lbl_7100E5C0D8 (one slot, __cxa_pure_virtual; the voice's constructor stores it at its +0x10 base): what a
// transition drives. The transition manager keeps these as the users of a transition (fn_7100A91EC0 takes them;
// fn_7100A91380 calls slot 0 on each with the transition's target, the value and whether it ended). The voice
// (TUnk_E5BE80 at +0x10), the music context (TUnk_E53FC0 at +0x28; its +0x28 sub-table holds fn_71009738F0, a thunk of
// its slot 12 fn_71009737F0) and the bus fade TUnk_E5A348 (slot fn_7100A084A0) are users: one class (formerly also
// written TUnk_E56720 after the music context's sub-table). Inferred the SDK's ITransitionable / TransUpdateValue; the
// names are not the original's (the slot is named after the voice's override).
class TUnk_E5C0D8 {
public:
    virtual void fn_7100A43E80(AkInt64 in_eTarget, AkReal32 in_fValue, bool in_bTerminated) = 0;
};

// What fn_7100A919A0 starts a transition from (0x28 bytes; the voice's fn_7100A43230 fills one on its stack).
// Inferred the SDK's TransitionParameters; the names are not the original's.
struct TUnk_A919A0Params {
    TUnk_E5C0D8* m_pUser;     // +0x0
    AkInt64 m_eTarget;        // +0x8: a pointer-sized target (the SDK types it AkIntPtr)
    AkReal32 m_fStartValue;   // +0x10
    AkReal32 m_fTargetValue;  // +0x14
    AkInt32 m_iTime;          // +0x18: in milliseconds
    AkUInt32 m_eCurve;        // +0x1C
    AkUInt32 m_eKind;         // +0x20: 29 for play/stop, 30 for pause/resume (role unproven)
    bool m_bFlagA;            // +0x24: false at the voice's call (role unproven)
    bool m_bFlagB;            // +0x25: true at the voice's call (role unproven)
    bool m_bFlagC;            // +0x26: false at the voice's call (role unproven)
};

// A running transition (named after its member fn_7100A90F80).
class TUnk_A90F80 {
public:
    bool fn_7100A90F80() const;  // its target (+0) is 0x2000000 or 0x4000000

    AkInt64 m_eTarget;  // +0x0: the target fn_7100A919A0 is given (the name is not the original's)

private:
    AkUInt8 pad_8[0x10];

public:
    // +0x18, +0x1C: the buffer tick it started at and its length in buffers (fn_7100A91420 sets them from the audio
    // manager's tick and the time in ms at g_uSampleRate / g_uNumSamplesPerFrame; the voice's fn_7100A434F0 skips its
    // pause behind a zero-length stop). The names are not the original's.
    AkUInt32 m_uStartTick;
    AkUInt32 m_uDuration;
};

// The transition manager (named after its first function); one instance, lbl_71011CA638.
class TUnk_A90F00 {
public:
    // Starts a transition (from pool 0, 0x50 bytes) in list in_eList (0 or 1); NULL when it could not.
    TUnk_A90F80* fn_7100A919A0(const TUnk_A919A0Params& in_rParams, AkUInt32 in_eList);
    // Gives a transition back: drops in_pUser from its users (inferred the SDK's RemoveTransitionUser).
    void fn_7100A91EC0(TUnk_A90F80* in_pTransition, TUnk_E5C0D8* in_pUser);
    // Adds in_pUser to a transition's users (array at +0x28, count +0x30, capacity +0x34, grown by half from pool 0):
    // AK_Success, or AK_Fail when it is already there or the array cannot grow (inferred the SDK's
    // AddTransitionToList role; not written).
    AKRESULT fn_7100A91CA0(TUnk_A90F80* in_pTransition, TUnk_E5C0D8* in_pUser);
    void fn_7100A91F40(TUnk_A90F80* in_pTransition);  // state +0x3C: 0 -> 1, 3 -> 2
    void fn_7100A91F70(TUnk_A90F80* in_pTransition);
    // Points a running transition at a new target, value, time and curve (inferred the SDK's ChangeParameter).
    void fn_7100A91FA0(TUnk_A90F80* in_pTransition, AkInt64 in_eTarget, AkReal32 in_fTargetValue, AkInt32 in_iTime,
                       AkUInt32 in_eCurve, AkUInt32 in_eMeaning);
    // Advances both transition lists (at +0x0 and +0x10, fn_7100A923A0) to the buffer tick; the audio manager's
    // ProcessAllCommands job calls it with the next tick (inferred ProcessTransitionsList).
    void fn_7100A92350(AkUInt32 in_uBufferTick);

private:
    AkUInt8 pad_0[0x20];  // the two transition lists (+0x0 and +0x10: items, count, capacity; not written)

public:
    // +0x20: set while fn_7100A92350 advances the lists (the voice's fn_7100A43230 gives a zero-time transition back
    // at once only when it is clear; role name, not the original's).
    bool m_bProcessingLists;
};

// lbl_71011CA638 (.bss of unit_71009CF7B0): the transition manager (proposed name).
extern TUnk_A90F00* g_pTransitionManager;

#endif
