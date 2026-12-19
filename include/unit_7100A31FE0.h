#ifndef UNIT_7100A31FE0_H
#define UNIT_7100A31FE0_H

#include <math.h>  // fmodf

#include "AK/SoundEngine/Common/AkIndexable.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A13620.h"
#include "unit_7100A2B760.h"  // TUnk_E5B5A0List
#include "unit_71009F6DB0.h"  // TUnk_A6B620

// Wwise (Audiokinetic) 2024.1 switch watchers of unit_7100A31FE0 with no symbols or RTTI: known by their tables only
// (lbl_7100E5B720 and its three derived tables, all made by the factory fn_7100A322C0 from a kind 0, 1 or 2). The
// names are not the original's.

struct TUnk_E5B780Params;  // unit_7100A35800.h
class TUnk_E5BE80;         // the voice (unit_7100979E10.h)
class TUnk_9CD6A0;         // a note's voices (unit_71009CCCF0.h)
struct TUnk_9FA500Record;  // the trigger (unit_71009F6DB0.h)

// The value part of a TUnk_E5B720Point (8 bytes, value-initialized as one block by the point's constructor; the names
// are not the original's).
struct TUnk_E5B720Value {
    AkReal32 m_fValue;  // +0x0
    // +0x4: 0 when built; the runners set it (kind 2: the larger of it and the value; kind 0: the depth ramp's end)
    // and TUnk_A39CA0Shared::fn_7100A39A80 reads it in place of the context's m_fOutput (role name)
    AkReal32 m_fOutput;
};

// What +0xA8 points to: an output item of TUnk_A35840's job nodes (0x18 bytes; built in place by their output arrays,
// fn_7100A37780 and fn_7100A37D20; the names are not the original's).
struct TUnk_E5B720Point {
    TUnk_E5B720Point() : m_pBuffer(0), m_iValue(-1), m_value() {}

    // +0x0: tested for null and handed out with the context's m_uFrames by TUnk_A39CA0Shared::fn_7100A39640 and
    // fn_7100A39760 (inferred: a buffer of per-frame values; role unproven)
    AkReal32* m_pBuffer;
    AkInt32 m_iValue;          // +0x8: -1 for none
    TUnk_E5B720Value m_value;  // +0xC
};

// What slots 6 and 7 hand out (+0xE0, 0x18 bytes up to the derived classes' fields; not recovered).
// The modulator's slot 7 (fn_7100A2D160 and its overriders) fills it from the bank properties.
struct TUnk_E5B720Target {
private:
    AkUInt8 pad_0[0x8];

public:
    // +0x8: 0x7FFFFFFF from the time modulator's slot 7; fn_7100A32AA0 copies it into the context's m_uReleaseStart
    // (role name)
    AkUInt32 m_uReleaseStart;

private:
    AkUInt8 pad_C[0xC];
};

// table lbl_7100E5B720 (constructor fn_7100A323E0, D2 fn_7100A33F70, D0 fn_7100A32540 a trap: abstract): a switch
// watcher over a reference-counted node (+0x68, kept from the constructor's second argument). Slots 4 and 6..9 are
// pure; a pure slot is named after its first overrider (lbl_7100E5B780's).
class TUnk_E5B720 : public TUnk_E5ACA8 {
public:
    // Watches in_pNode (a reference) from scope in_eState: the key widened to that scope (fn_7100A2C8D0) becomes its
    // own unless it already watches groups, then it takes an entry for each of the modulator's m_rtpcs and registers
    // the group of each new one.
    TUnk_E5B720(TUnk_A1F340* in_pNode, AkInt32 in_eState, const TUnk_SwitchRtpcKey& in_key);
    // Inline: the derived classes' deleting destructors (fn_7100A33DA0, fn_7100A33EB0, fn_7100A34010) have the body
    // inlined; its one copy (fn_7100A33F70) is slot 2 of all four tables.
    virtual ~TUnk_E5B720() {
        m_pNode->Release();
        m_entries.term();
    }
    // Slot 1: fn_7100A32F00 (not written; the key function: it emits lbl_7100E5B720 and the D0 trap fn_7100A32540).
    // For each m_entries entry of in_arg's group it converts *in_pValue (a float) through the item's +0x18 curve (a
    // TUnk_9DA4A0::Curve, fn_71009779E0) with a two-value cache at +0x30/+0x38 and hands the result to slot 4 with the
    // item's m_uValue; TUnk_A6AAE0Item is 0x40 bytes (fn_7100A6AF80 allocates it) but its header comes before Curve's.
    void fn_710097F0E0(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey* in_pKey, const AkUInt32* in_pOldValue,
                       const AkUInt32* in_pValue) override;
    // Slot 4: sets the parameter in_paramID to in_fValue; whether it is one of the class's (types unproven).
    virtual bool fn_7100A33230(AkUInt32 in_paramID, AkReal32 in_fValue) = 0;
    // Slot 5: in state 3 or below the end, takes the point's values and counts in_uFrames (fn_7100A33E40; inline: its
    // one copy follows the deleting destructors).
    virtual void fn_7100A33E40(AkUInt32 in_uFrames) {
        if (IsRunning()) {
            if (m_pPoint) {
                if (m_pPoint->m_iValue != -1) {
                    m_iPointValue = m_pPoint->m_iValue;
                }
                m_fOutput = m_pPoint->m_value.m_fValue;
            }
            m_uElapsed += in_uFrames;
        }
    }
    virtual TUnk_E5B720Target* fn_7100A33E90() = 0;  // slot 6: &m_target in all three
    virtual TUnk_E5B720Target* fn_7100A33EA0() = 0;  // slot 7: &m_target in all three
    virtual void fn_7100A33370() = 0;                 // slot 8: sets m_uFrames
    virtual void fn_7100A33610() = 0;                 // slot 9

    // Unless the state at +0xC0 is 3 or 4, and only while m_uReleaseStart is unset (0x7FFFFFFF): sets it to
    // m_uElapsed + in_iDelta and the state to 2 (0x38 bytes, not written; TUnk_A39CA0Shared::fn_7100A39560 calls it
    // for each context; role unproven).
    void fn_7100A32D40(AkInt32 in_iDelta);
    // Called on each context TUnk_A35840::fn_7100A36B00 takes out of its list, before dropping its reference (0xF0
    // bytes, not written; inferred a term; role unproven).
    void fn_7100A32560();
    // Sets the state at +0xC0 to 3, unregisters its switch groups (fn_7100A16EE0) and clears +0x98; TUnk_A35840's
    // fn_7100A35500 calls it on each context it drops before fn_7100A32560 (0x30 bytes, not written; role unproven).
    void fn_7100A330A0();
    // Called on every listed context at the end of TUnk_A35840::fn_7100A35840: unless finished, tells the subscribers
    // and the modulator's listeners (fn_7100A2C380) that m_fValue moves to the point's value, then takes it (role
    // unproven).
    void fn_7100A330E0();
    // Takes its parameters from the modulator (its slot 7 fills slot 7's target), the release start from them, then
    // runs slots 8 and 9 (fn_7100A2C4C0 calls it; role unproven).
    void fn_7100A32AA0();
    // In state 3 and while the modulator applies (fn_7100A2CC60): by m_eState, stops its own voice (0, with
    // m_bStopVoice), runs fn_7100A32D80 (1) or stops every voice of m_voices (2) (fn_7100A42E70 with kind 4; role
    // unproven).
    void fn_7100A32660();
    // (Re)starts it for in_rec: a context following another note first stops (state 3, fn_7100A32660) and drops its
    // nodes and note; then state 1, the elapsed count from 0, m_uIdle from the trigger's seek position, and
    // fn_7100A32830 (fn_7100A2C9B0 calls it; role unproven).
    AKRESULT fn_7100A32740(const TUnk_9FA500Record& in_rec, TUnk_A4BE10* in_pNode);
    // Takes what m_eState follows from the trigger: the node (0), the node and the note (1), the voice (2); other
    // states give m_voices' block back (role unproven).
    void fn_7100A32830(const TUnk_9FA500Record& in_rec, TUnk_A4BE10* in_pNode);
    // Adds in_pNode to m_nodes once, with a reference (role unproven).
    void fn_7100A32B20(TUnk_A4BE10* in_pNode);
    // State 1 of fn_7100A32660: with a note, stops its voices that follow this context and runs the audio manager's
    // fn_71009E24C0 (kind 3) on its actions for each node; without one, stops each node's pending actions and the
    // node for the key's game object and playing id (role unproven).
    void fn_7100A32D80();
    // Drops the reference on each node from the last one (the SDK's CAkIndexable::Release role; inline in
    // fn_7100A32560 and fn_7100A32740; role name).
    void ReleaseNodes() {
        while (m_nodes.m_length != 0) {
            TUnk_A4BE10* pNode = m_nodes.Last();
            m_nodes.m_length--;
            pNode->Release();
        }
        m_nodes.m_length = 0;
    }
    // Drops the note (inline in fn_7100A32560 and fn_7100A32740; role name).
    void ReleaseNote();
    // Its node as the modulator it is (inline; role name).
    TUnk_E5B5A0* GetModulator() const { return static_cast<TUnk_E5B5A0*>(m_pNode); }

    // In state 3 or 4 at +0xC0, or with m_eState at most 1 and m_iEnd 0 (TUnk_A35840 drops such contexts from its
    // list; inline; role name).
    bool IsFinished() const { return m_iPointValue == 3 || m_iPointValue == 4 || (m_eState <= 1 && m_iEnd == 0); }
    // In state 3 or below the end (slot 5's test; TUnk_A35840 gives such contexts a job; inline; role name).
    bool IsRunning() const { return m_eState == 3 || m_iCurrent < m_iEnd; }
    // Its modulator's kind (0, 1 or 2: the factory's; inline; role name).
    AkUInt32 GetKind() const { return GetModulator()->m_eKind; }

    // +0x48: the switch-aware subscribers of its key (the modulator's fn_7100A2BF40 adds them; when the context goes
    // fn_7100A2CDE0 moves them up; role unproven)
    TUnk_E5B5A0List<TUnk_SwitchAware> m_subscribers;

    // +0x60: the next context of the list fn_7100A35800 adds it to (TUnk_A35840; inferred the SDK's AkListBare next
    // item; role name)
    TUnk_E5B720* m_pNextItem;
    TUnk_A1F340* m_pNode;  // +0x68: the node it watches for (reference counted; its class not recovered)

    // +0x70: the voices fn_7100A32660 stops in state 2 (fn_7100A32830 adds the trigger's voice; role unproven)
    AkNodeGrowArray<TUnk_E5BE80*> m_voices;

    // +0x80: nodes it holds a reference on (fn_7100A32B20 adds the trigger's node once; role unproven)
    AkNodeGrowArray<TUnk_A4BE10*> m_nodes;

public:
    // +0x90: an entry per modulator item it registered a group for (the constructor's fn_7100A6B5C0; role unproven)
    TUnk_A6B620 m_entries;

    // +0xA0: the note whose voices it follows (counted: fn_71009CD910 / fn_71009CD930; fn_7100A32830 takes the
    // trigger's; role unproven)
    TUnk_9CD6A0* m_pNote;
    // The point's buffer while it has a point and frames, else null (TUnk_A39CA0Shared::fn_7100A39640 and
    // fn_7100A39760 test both before the buffer; inline, role name).
    AkReal32* GetBuffer() const { return (m_pPoint && m_uFrames) ? m_pPoint->m_pBuffer : 0; }
    // Its point's output while it has a point, else its own (inline in TUnk_A39CA0Shared::fn_7100A39A80; role name).
    AkReal32 GetOutput() const { return m_pPoint ? m_pPoint->m_value.m_fOutput : m_fOutput; }

    TUnk_E5B720Point* m_pPoint;  // +0xA8: slot 5 takes its values while set (role unproven)
    AkUInt32 m_uIdle;            // +0xB0: TUnk_E5B7E0's slot 9 clears it at a non-zero level (role unproven)
    // +0xB4: the constructor sets 0x7FFFFFFF; TUnk_E5B7E0's parameter 14 sets attack + decay + its samples there
    // (inferred: the frame the release starts at; role unproven)
    AkUInt32 m_uReleaseStart;
    AkUInt32 m_uElapsed;  // +0xB8: slot 5 adds the frames (role unproven)

    AkInt32 m_iRefCount;  // +0xBC: the modulator's fn_7100A2CDE0 drops one and deletes it at 0 (role unproven)
    AkInt32 m_iPointValue;  // +0xC0: slot 5 copies the point's unless it is -1 (role unproven)
    AkInt32 m_eState;       // +0xC4: the constructor's third argument; slot 5 runs in state 3 (role unproven)
    AkReal32 m_fOutput;     // +0xC8: the output (slot 5 copies the point's; TUnk_E5B780's slot 9 produces it)
    AkReal32 m_fValue;      // +0xCC: what the modulator's fn_7100A2C460 answers for the context (role unproven)
    AkInt32 m_iEnd;      // +0xD0: slot 5 runs while m_iCurrent is below it (role unproven)
    AkUInt32 m_uFrames;  // +0xD4: slot 8 sets it (a frame count; role unproven)
    AkInt32 m_iCurrent;  // +0xD8 (role unproven)

public:
    AkInt16 m_sCount;  // +0xDC: slot 8 tests it for > 0 (role unproven)
    // +0xDE: with it at 1 fn_7100A32660 stops the key's voice in state 0 (role unproven)
    AkUInt8 m_bStopVoice;

private:
    AkUInt8 pad_DF[0x1];

public:
    TUnk_E5B720Target m_target;  // +0xE0
};

// The oscillator's one-pole smoothing (12 bytes, moved as one block: 8 + 4 bytes in fn_7100A37350 and fn_7100A36500;
// inferred: the SDK LFO's output filter; the names are not the original's).
struct TUnk_E5B780Smoother {
    AkReal32 m_fSmoothed;  // +0x0 (role unproven)
    AkReal32 m_fCoefA;     // +0x4: 1, or 1 plus the smoothing coefficient (fn_7100A37350; role unproven)
    AkReal32 m_fCoefB;     // +0x8: 0, or the smoothing coefficient (fn_7100A37350; role unproven)
};

// The oscillator state TUnk_E5B780 keeps at +0x118 (0x20 bytes, zeroed by the factory; inferred: the SDK's LFO; the
// names are not the original's).
struct TUnk_E5B780Osc {
    // Produces in_uFrames values into out_pBuffer, the amplitude going from in_fFrom to in_fTo (pulse width
    // in_fPWM); out_pFlag's role is unproven.
    void fn_7100A33660(AkReal32* out_pBuffer, AkUInt32 in_uFrames, bool* out_pFlag, AkReal32 in_fFrom, AkReal32 in_fTo,
                       AkReal32 in_fPWM);

    // Brings the phase back into one cycle: 2 pi for waveform 0, 1 for the others but 5 (inline in
    // TUnk_E5B780::fn_7100A37350 and TUnk_A35840::fn_7100A36500; role name).
    void WrapPhase() {
        if (m_eWaveform == 0) {
            m_fPhase = fmodf(m_fPhase, 6.2831855f);
        } else if (m_eWaveform != 5) {
            m_fPhase = fmodf(m_fPhase, 1.0f);
        }
    }

    // Takes in_rOther's state member by member (the 8 + 4, 4, 4, 4, 8 byte moves of fn_7100A37350 and fn_7100A36500,
    // where a whole copy is one 0x20 block; inline; role name).
    void SetState(TUnk_E5B780Osc in_rOther) {
        m_smoother = in_rOther.m_smoother;
        m_fPhase = in_rOther.m_fPhase;
        m_fFrequency = in_rOther.m_fFrequency;
        m_eWaveform = in_rOther.m_eWaveform;
        m_uState = in_rOther.m_uState;
    }

    TUnk_E5B780Smoother m_smoother;  // +0x0
    AkReal32 m_fPhase;      // +0xC (role unproven)
    AkReal32 m_fFrequency;  // +0x10: per sample (times 2 pi for waveform 0; fn_7100A37350; role unproven)
    AkUInt32 m_eWaveform;   // +0x14 (role unproven)
    // +0x18: moved as 8 bytes by TUnk_E5B780::fn_7100A37350 and TUnk_A35840::fn_7100A36500 (it makes the state 8-byte
    // aligned: TUnk_E5B780Point places it at +0x18; role unproven)
    AkUInt64 m_uState;
};

// table lbl_7100E5B780 (kind 0 of fn_7100A322C0, 0x140 bytes, pool 0, D0 fn_7100A33DA0): a watcher with parameters 2
// to 7 (inferred: the SDK's LFO modulator context; the names are not the original's).
class TUnk_E5B780 : public TUnk_E5B720 {
public:
    // Inline (in the factory fn_7100A322C0): the oscillator state and m_bDirty cleared.
    TUnk_E5B780(TUnk_A1F340* in_pNode, AkInt32 in_eState, const TUnk_SwitchRtpcKey& in_key)
        : TUnk_E5B720(in_pNode, in_eState, in_key), m_osc(), m_bDirty(false) {}
    // Fills its job item out_pParams for TUnk_A35840::fn_7100A35C90 (0x24C bytes in unit_7100A35800, not written).
    void fn_7100A37350(TUnk_E5B780Params* out_pParams);
    // Declared first: the key function while slots 4 and 8 are not written (they differ in instruction order only).
    void fn_7100A33610() override;
    bool fn_7100A33230(AkUInt32 in_paramID, AkReal32 in_fValue) override;
    TUnk_E5B720Target* fn_7100A33E90() override { return &m_target; }
    TUnk_E5B720Target* fn_7100A33EA0() override { return &m_target; }
    void fn_7100A33370() override;

    AkReal32 m_fDepth;    // +0xF8: parameter 2 (a percentage; role unproven)
    AkUInt32 m_uAttack;   // +0xFC: parameter 3 in samples (role unproven)

    // +0x100: no parameter of slot 4 sets it; fn_7100A37350 copies it into the job item (inferred: the SDK LFO's initial
    // phase; role unproven)
    AkReal32 m_fPhaseOffset;
    AkUInt32 m_eWaveform;   // +0x104: parameter 5 (role unproven)
    AkReal32 m_fFrequency;  // +0x108: parameter 4 (role unproven)
    AkReal32 m_fSmoothing;  // +0x10C: parameter 6 (a percentage; role unproven)
    AkReal32 m_fPWM;        // +0x110: parameter 7 (a percentage; role unproven)

private:
    AkUInt8 pad_114[0x4];

public:
    TUnk_E5B780Osc m_osc;  // +0x118
    bool m_bDirty;         // +0x138: parameters 4..7 set it (role unproven)
};

// table lbl_7100E5B7E0 (kind 1 of fn_7100A322C0, 0x110 bytes, pool 0, D0 fn_7100A33EB0): a watcher with parameters
// 10 to 15 (inferred: the SDK's envelope modulator context; the names are not the original's).
class TUnk_E5B7E0 : public TUnk_E5B720 {
public:
    // Inline (in the factory fn_7100A322C0).
    TUnk_E5B7E0(TUnk_A1F340* in_pNode, AkInt32 in_eState, const TUnk_SwitchRtpcKey& in_key)
        : TUnk_E5B720(in_pNode, in_eState, in_key) {}
    // Declared first: the key function while slots 4 and 8 are not written.
    void fn_7100A33610() override;                                         // fn_7100A33D60
    bool fn_7100A33230(AkUInt32 in_paramID, AkReal32 in_fValue) override;  // fn_7100A333C0
    TUnk_E5B720Target* fn_7100A33E90() override { return &m_target; }      // fn_7100A33F50
    TUnk_E5B720Target* fn_7100A33EA0() override { return &m_target; }      // fn_7100A33F60
    void fn_7100A33370() override;                                         // fn_7100A335A0

    AkReal32 m_fLevel;        // +0xF8: slot 9 starts it at 1 or at the sustain level (role unproven)
    AkUInt32 m_uAttack;       // +0xFC: parameter 10 in samples (role unproven)
    AkReal32 m_fAttackCurve;  // +0x100: parameter 11 (a percentage; role unproven)
    AkReal32 m_fSustain;      // +0x104: parameter 13 (a percentage; role unproven)
    AkUInt32 m_uDecay;        // +0x108: parameter 12 in samples (role unproven)
    AkUInt32 m_uRelease;      // +0x10C: parameter 15 in samples (role unproven)
};

// table lbl_7100E5B840 (kind 2 of fn_7100A322C0, 0x110 bytes, pool 0): a watcher with one parameter (0x13) of its
// own.
class TUnk_E5B840 : public TUnk_E5B720 {
public:
    // Inline (in the factory fn_7100A322C0): m_bFlag cleared.
    TUnk_E5B840(TUnk_A1F340* in_pNode, AkInt32 in_eState, const TUnk_SwitchRtpcKey& in_key)
        : TUnk_E5B720(in_pNode, in_eState, in_key), m_bFlag(false) {}
    bool fn_7100A33230(AkUInt32 in_paramID, AkReal32 in_fValue) override;  // fn_7100A335E0
    // Slot 5 (fn_7100A340B0; inline: its one copy follows the deleting destructor): while m_iDelay runs down, the
    // base counts no frames; then in_uFrames scaled by m_fValue (rounded), none on the first call (m_bFlag).
    void fn_7100A33E40(AkUInt32 in_uFrames) override {
        AkUInt32 uFrames = 0;
        if (m_iDelay > 0 && (m_iDelay -= in_uFrames) > 0) {
        } else if (!m_bFlag) {
            m_bFlag = true;
        } else {
            uFrames = (AkUInt32)(m_fValue * (AkReal32)in_uFrames + 0.5f);
        }
        TUnk_E5B720::fn_7100A33E40(uFrames);
    }
    TUnk_E5B720Target* fn_7100A33E90() override { return &m_target; }      // fn_7100A34180
    TUnk_E5B720Target* fn_7100A33EA0() override { return &m_target; }      // fn_7100A34190
    void fn_7100A33370() override;                                         // fn_7100A33D40
    void fn_7100A33610() override {}                                       // fn_7100A341A0

    // +0xF8 and +0xFC: copied into its job item by TUnk_A35840::fn_7100A35FE0 (inferred the SDK's time modulator's
    // parameters; roles unproven)
    AkUInt32 m_uDuration;
    AkUInt32 m_uLoops;
    AkReal32 m_fValue;  // +0x100: parameter 0x13 (role unproven)
    // +0x104: slot 5 counts it down by the frames and counts none while it stays above 0 (role unproven)
    AkInt32 m_iDelay;
    bool m_bFlag;  // +0x108: the factory clears it (role unproven)
};

// Makes the context of kind in_eKind (0 TUnk_E5B780, 1 TUnk_E5B7E0, 2 TUnk_E5B840, from pool 0; null for another kind
// or without memory) for in_pNode (TUnk_E5B5A0::fn_7100A2C9B0 calls it with its m_eKind; role unproven).
TUnk_E5B720* fn_7100A322C0(AkUInt32 in_eKind, TUnk_A1F340* in_pNode, AkInt32 in_eState, const TUnk_SwitchRtpcKey& in_key);

#endif
