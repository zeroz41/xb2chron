#ifndef UNIT_7100A90F00_H
#define UNIT_7100A90F00_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100A48490.h"  // AkNodeArray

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
    // The music context's fades build one this way (the arguments are read before any store).
    TUnk_A919A0Params(TUnk_E5C0D8* in_pUser, AkInt64 in_eTarget, AkReal32 in_fStartValue, AkReal32 in_fTargetValue,
                      AkInt32 in_iTime, AkUInt32 in_eCurve, AkUInt32 in_eKind, bool in_bFlagA, bool in_bFlagB,
                      bool in_bFlagC)
        : m_pUser(in_pUser), m_eTarget(in_eTarget), m_fStartValue(in_fStartValue), m_fTargetValue(in_fTargetValue),
          m_iTime(in_iTime), m_eCurve(in_eCurve), m_eKind(in_eKind), m_bFlagA(in_bFlagA), m_bFlagB(in_bFlagB),
          m_bFlagC(in_bFlagC) {}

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

// The value at in_fT (0 to 1) between in_fStart and in_fEnd along curve in_eCurve (0 to 8, the SDK's
// AkCurveInterpolation: log3, sine, log1, inverse S, linear, S, exp1, sine-recip, exp3; inferred
// AkInterpolation::InterpolateNoCheck). A transition's step calls it.
AkReal32 fn_7100A910D0(AkUInt32 in_eCurve, AkReal32 in_fT, AkReal32 in_fStart, AkReal32 in_fEnd);

// A running transition (0x50 bytes from pool 0; named after its member fn_7100A90F80). Its constructor fn_7100A90E90 and
// destructor fn_7100A90EC0 (gives the users' array back) are unit_7100A90C90's. The field names are role names, not the
// original's.
class TUnk_A90F80 {
public:
    TUnk_A90F80();   // fn_7100A90E90 (unit_7100A90C90): target 0x20000000, no users, state 0, flags clear
    ~TUnk_A90F80();  // fn_7100A90EC0 (unit_7100A90C90): m_users.term()

    bool fn_7100A90F80() const;  // its target (+0) is 0x2000000 or 0x4000000
    // Sets the decay factor of an exponential transition over in_iTime ms (expf(-frames / (0.0002 * time * rate))),
    // when in_iTime is not 0 and the transition decays.
    void fn_7100A90F00(AkInt32 in_iTime);
    // Computes the value at the buffer tick, stores it and hands it to the users (fn_7100A91380); true once the tick
    // reaches the end (inferred the SDK's CAkTransition::ComputeTransition).
    bool fn_7100A90FA0(AkUInt32 in_uBufferTick);
    // Calls every user's slot 0 with the target, in_fValue and in_bDone, from a copy of the users' array.
    void fn_7100A91380(AkReal32 in_fValue, bool in_bDone);
    // Sets the transition up from the parameters at the buffer tick and adds the parameters' user: AK_Fail when the
    // user cannot be added (inferred the SDK's CAkTransition::Reset).
    AKRESULT fn_7100A91420(const TUnk_A919A0Params& in_rParams, AkUInt32 in_uBufferTick);

    AkInt64 m_eTarget;              // +0x0: the target fn_7100A919A0 is given
    AkReal32 m_fStartValue;         // +0x8: in the interpolation's scale (linear when m_bInDecibels)
    AkReal32 m_fTargetValue;        // +0xC: in the interpolation's scale
    AkReal32 m_fCurrentValue;       // +0x10: the value last computed
    AkReal32 m_fFinalValue;         // +0x14: the value at the end
    // +0x18, +0x1C: the buffer tick it started at and its length in buffers (fn_7100A91420 sets them from the audio
    // manager's tick and the time in ms at g_uSampleRate / g_uNumSamplesPerFrame; the voice's fn_7100A434F0 skips its
    // pause behind a zero-length stop).
    AkUInt32 m_uStartTick;
    AkUInt32 m_uDuration;
    AkReal32 m_fProgress;           // +0x20: the last interpolation point, 0 to 1
    AkUInt32 m_uPauseTick;          // +0x24: the tick a pause took effect (fn_7100A923A0 shifts the start by it)
    AkNodeArray<TUnk_E5C0D8*> m_users;  // +0x28: the users fn_7100A91380 updates
    AkUInt32 m_eCurve;              // +0x38: fn_7100A910D0's curve
    AkUInt32 m_eState;              // +0x3C: 0 running, 1 to pause, 2 paused, 3 to resume
    bool m_bInDecibels : 1;                 // +0x40 bit 0: values in dB, interpolated as linear gains (the parameters' +0x24)
    bool m_bDecay : 1;              // +0x40 bit 1: exponential decay by m_fDecayFactor (the parameters' +0x26)
    AkReal32 m_fDecayFactor;        // +0x44
    AkUInt32 m_eKind;               // +0x48: the parameters' m_eKind
};

// The transition manager (named after its first function); one instance, lbl_71011CA638.
class TUnk_A90F00 {
public:
    // Ends every transition of both lists at its end tick, destroys them and empties the lists (inferred the SDK's
    // CAkTransitionManager::Term).
    void fn_7100A918A0();
    // Starts a transition (from pool 0, 0x50 bytes) in list in_eList (0 or 1); NULL when it could not.
    TUnk_A90F80* fn_7100A919A0(const TUnk_A919A0Params& in_rParams, AkUInt32 in_eList);
    // Pauses / resumes every transition of the second list (fn_7100A91F40 / fn_7100A91F70 on each; inferred the SDK's
    // PauseAllStateTransitions / ResumeAllStateTransitions).
    void fn_7100A91BC0();
    void fn_7100A91C20();
    // Gives a transition back: drops in_pUser from its users; AK_Fail when it is not one (inferred the SDK's
    // RemoveTransitionUser).
    AKRESULT fn_7100A91EC0(TUnk_A90F80* in_pTransition, TUnk_E5C0D8* in_pUser);
    // Adds in_pUser to a transition's users (grown by half from pool 0): AK_Success, or AK_Fail when it is already
    // there or the array cannot grow (inferred the SDK's AddTransitionUser).
    AKRESULT fn_7100A91CA0(TUnk_A90F80* in_pTransition, TUnk_E5C0D8* in_pUser);
    void fn_7100A91F40(TUnk_A90F80* in_pTransition);  // state 0 -> 1, 3 -> 2 (inferred Pause)
    void fn_7100A91F70(TUnk_A90F80* in_pTransition);  // state 2 -> 3, 1 -> 0 (inferred Resume)
    // Points a running transition at a new target, value, time and curve (inferred the SDK's ChangeParameter).
    void fn_7100A91FA0(TUnk_A90F80* in_pTransition, AkInt64 in_eTarget, AkReal32 in_fTargetValue, AkInt32 in_iTime,
                       AkUInt32 in_eCurve, AkUInt32 in_eMeaning);
    // Advances both transition lists (fn_7100A923A0) to the buffer tick; the audio manager's ProcessAllCommands job
    // calls it with the next tick (inferred ProcessTransitionsList).
    void fn_7100A92350(AkUInt32 in_uBufferTick);
    // Advances one list: pauses and resumes what was asked, computes the rest and destroys the ended ones.
    void fn_7100A923A0(AkUInt32 in_uBufferTick, AkNodeArray<TUnk_A90F80*>* io_pList);

    AkNodeArray<TUnk_A90F80*> m_transitions;       // +0x0: list 0 (role name, not the original's)
    AkNodeArray<TUnk_A90F80*> m_stateTransitions;  // +0x10: list 1, which fn_7100A91BC0 pauses (role name)
    // +0x20: set while fn_7100A92350 advances the lists (the voice's fn_7100A43230 gives a zero-time transition back
    // at once only when it is clear; role name, not the original's).
    bool m_bProcessingLists;
};

// lbl_71011CA638 (.bss of unit_71009CF7B0): the transition manager (proposed name).
extern TUnk_A90F00* g_pTransitionManager;

#endif
