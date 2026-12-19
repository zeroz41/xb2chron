#ifndef UNIT_7100ABA820_H
#define UNIT_7100ABA820_H

#include "unit_7100ACAA40.h"
#include "unit_7100AA8E90.h"
#include "unit_7100A02D00.h"
#include "unit_7100AB7B20.h"
#include "AkAudiolib/Common/AkHashTable.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A66EA0.h"
#include "unit_7100A9FDC0.h"  // TUnk_AA0020 (that header includes this one at its end)
#include "unit_7100A0C9D0.h"  // TUnk_E5AA88
#include "unit_7100A227E0.h"  // TUnk_A22960

// Wwise (Audiokinetic) voice pipeline nodes that unit_7100ABA820 builds (their bodies are in unit_7100ACAA40). No
// symbols, no RTTI; the names are not the original's.

class TUnk_E5F870;  // below
struct TUnk_A4AA70Result;  // unit_7100A48490.h: the effect description slot 12 reads

// A pass-through node (vtable lbl_7100E5F988, 0x38 bytes; made by fn_7100AC52C0): forwards to its input, and resets
// its state before going virtual.
class TUnk_E5F988 : public TUnk_ACADC0 {
public:
    virtual ~TUnk_E5F988() {}  // fn_7100ACAEE0 (D0 fn_7100ACAF00)
    virtual void fn_7100993B50(TUnk_ACD4B0State& io_state) override;  // fn_7100ACAE50: does nothing
    virtual void fn_7100AAE5A0() override;  // fn_7100ACAE60
    virtual AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) override;  // fn_7100ACAE80
    virtual void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;  // fn_7100ACAE90

    TUnk_AAF810 m_state;  // +0x10 (the name is not the original's)
};

// A resampling node (vtable lbl_7100E5F9F8, 0xF8 bytes; made by fn_7100AC7780; inferred SDK CAkVPLPitchNode): pulls
// its input's buffer into m_inputBuffer and resamples it into m_outputBuffer.
class TUnk_E5F9F8 : public TUnk_ACADC0 {
public:
    virtual ~TUnk_E5F9F8() {}  // fn_7100ACBA10 (D0 fn_7100ACBA30)
    virtual void fn_7100AAE5A0() override;  // fn_7100ACB4D0
    virtual AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) override;  // fn_7100ACB540
    virtual void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;  // fn_7100ACB710
    // fn_7100ACB7C0: behavior 1 drops the input buffer's frames; AK_Success once the input ended.
    virtual AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) override;
    virtual AKRESULT fn_7100ACD470() override;  // fn_7100ACB7F0
    virtual void fn_7100993B70(AkUInt32 in_uFrames) override;  // fn_7100ACB880

    // Init: keeps the voice context, then sets the resampler up for the format.
    // (fn_7100AC7780 passes its source node's voice, TUnk_E5FD28::m_pCtx.)
    AKRESULT fn_7100ACB8C0(const AkAudioFormat& in_format, TUnk_E5BE80* in_pCtx, AkUInt32 in_uSampleRate);
    // Hands out the resampled buffer: keeps io_state's frames wanted, sets the pitch from the input's rate, then
    // resamples (fn_7100ACAFE0) when input frames are pending, else answers AK_NoMoreData once the input ended
    // (fn_7100AC7AC0 calls it; role inferred the SDK's GetBuffer).
    void fn_7100ACAF40(TUnk_ACD4B0State& io_state);
    // Resamples m_inputBuffer into the output (not written; 0x4F0).
    void fn_7100ACAFE0(TUnk_ACD4B0State& io_state);
    // Gives both buffers and the resampler's tables back and forgets the voice (fn_7100AC91A0 calls it; inferred
    // Term).
    void fn_7100ACB8E0();
    // Moves the input buffer's data pointer by the distance its memory moved (body: wip near miss).
    void fn_7100ACB930(AkUInt8* in_pNewBase, AkUInt8* in_pOldBase);
    // Takes the input's channel index function for the resampler's table.
    void fn_7100ACB9B0(const AkAudioFormat& in_format);
    // Connects to the source node in_pInput and takes its voice; sets the resampler up from the voice's media format
    // at the input's rate (fn_7100AC86E0 calls it with its +0xD8 source node; role inferred).
    void fn_7100ACB950(TUnk_E5FD28* in_pInput);

    TUnk_AA8F70 m_resampler;     // +0x10 (the name is not the original's)
    TUnk_A04380 m_inputBuffer;   // +0x80: the input's buffer (the name is not the original's)
    TUnk_A04380 m_outputBuffer;  // +0xB0: handed out, released by slot 3 (the name is not the original's)
    AkUInt8 pad_E0[8];
    TUnk_E5BE80* m_pCtx;  // +0xE8: the voice, set by the init (the name is not the original's)
    // +0xF0: set when the input answered AK_NoMoreData; stops forwarding VirtualOff (the name is not the original's)
    bool m_bInputEnded;
    // +0xF1: cleared by fn_7100ACAF40 each time it hands a buffer out (role unproven; the name is not the original's)
    bool m_bBufferStarted;
    bool m_bFirstRun;  // +0xF2: set by the init (role inferred; the name is not the original's)
};

// The plug-in context the effect-like nodes keep at +0x38 (table lbl_7100E5F930+0x10, 0xA0 bytes: D0 fn_7100ACA9C0 frees
// 0xA0; its own destructor is empty, so slot 0 is TUnk_E5AA88's fn_7100A12A50; every other slot is TUnk_E5AA88's).
// Built inline by fn_7100AC8F80, which sets m_uID to -1. The name is not the original's.
class TUnk_E5F930 : public TUnk_E5AA88 {
public:
    TUnk_E5F930() : m_uID(-1) {}

    AkUInt32 m_uID;  // +0x98: -1 when built (role unproven; the name is not the original's)

private:
    AkUInt8 pad_9C[4];
};

// A node base of the effect-like nodes (vtable lbl_7100E5FA68; abstract: its deleting destructor fn_7100ACBC80 traps;
// built inline by fn_7100AC8F80 for lbl_7100E5FB18). Its destructor (fn_7100ACBC00) runs the +0x38 context's
// (TUnk_E5AA88's, inline) and then TUnk_E5EBB8's D2 on +0x10. Slots 13..19 stay pure (named after lbl_7100E5FB18's).
// Lead (inferred, not applied): the SDK's CAkVPLFilterNodeBase; slots 16/17 follow its GetBuffer / ConsumeBuffer.
class TUnk_E5FA68 : public TUnk_ACADC0 {
public:
    // Inline: TUnk_E5FC78's deleting destructor fn_7100ACD020 holds its whole body. D2 fn_7100ACBC00 (one copy,
    // unit_7100ACAA40, with the table).
    virtual ~TUnk_E5FA68() {}
    // fn_7100ACBA70: behavior 0 clears m_bEnded; otherwise nothing once ended.
    virtual void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;
    // fn_7100ACBAA0: AK_Success once ended.
    virtual AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) override;
    // Slot 12: sets the node up for in_pPlugin (the subclasses keep it at +0xE0) from the effect description
    // in_fxDesc (its object's +0x30 is kept in m_fx.m_uID), the index in_uFXIndex, the voice node in_pCbx and the
    // format (inferred the SDK's Init(IAkPlugin*, const AkFXDesc&, AkUInt32, CAkVPLSrcCbxNode*, AkAudioFormat&)).
    virtual AKRESULT fn_7100ACBAD0(AK::IAkPlugin* in_pPlugin, const TUnk_A4AA70Result& in_fxDesc,
                                   AkUInt32 in_uFXIndex, TUnk_E5F870* in_pCbx, AkAudioFormat& io_format);
    virtual void fn_7100ACC030() = 0;
    virtual void fn_7100ACC070() = 0;
    // Slot 15: AK_Success (both subclasses; TUnk_E5FC78's releases its input's buffer first).
    virtual AKRESULT fn_7100ACC210() = 0;
    // Slots 16 and 17: fill io_state (TUnk_E5FC78's slot 16 keeps io_state.uMaxFrames, answers AK_NoMoreData once
    // ended; both hand io_state on to slot 17).
    virtual void fn_7100ACBC90(TUnk_ACD4B0State& io_state) = 0;
    virtual void fn_7100ACBCC0(TUnk_ACD4B0State& io_state) = 0;
    virtual AK::IAkPlugin* fn_7100ACC220() = 0;    // slot 18: the plug-in (+0xE0 in both subclasses)
    virtual AkChannelConfig fn_7100ACC170() = 0;   // slot 19: the output's channel configuration
    // fn_7100ACBBA0: once, fills m_ctx's media from m_fx's parameters object; m_bMediaReady on AK_Success (slot 12's
    // tail).
    AKRESULT fn_7100ACBBA0();
    // fn_7100ACBBF0: m_fx's fn_7100A126C0 (the subclasses' slot 13 calls it after their plug-in's term).
    void fn_7100ACBBF0();

    TUnk_E5EC78 m_ctx;  // +0x10: its plug-in context (fn_7100AC8F80 builds it; the name is not the original's)
    TUnk_E5F930 m_fx;   // +0x38: its plug-in and parameters (the name is not the original's)
    bool m_bEnded;  // +0xD8: the effect ran out of data (the name is not the original's)
    AkUInt8 pad_D9;
    // +0xDA: tested as 16 bits with the voice's m_uSourceFlag: when either is set, TUnk_E5FC78's slot 4 skips the
    // plug-in (cleared by slot 12; role unproven, inferred bypass; the name is not the original's).
    AkUInt16 m_uBypass;
    // +0xDC: cleared with m_uBypass and m_bMediaReady by slot 12 (role unproven; the name is not the original's)
    bool m_bBypassChanged;
    bool m_bMediaReady;  // +0xDD: fn_7100ACBBA0 filled the media (the name is not the original's)
    AkUInt8 pad_DE[2];
};

// table lbl_7100E5FB18+0x10 (0xF8 bytes, D0 fn_7100ACC180; its own destructor is empty, so slot 0 is TUnk_E5FA68's
// fn_7100ACBC00): the effect-like node fn_7100AC89C0 makes (constructor inline: fn_7100AC8F80). Its slots and key
// function are in unit_7100ACBCC0 (slots 4 and 17 not written). The name is not the original's.
class TUnk_E5FB18 : public TUnk_E5FA68 {
public:
    TUnk_E5FB18();  // fn_7100AC8F80 (out of line; fn_7100AC89C0 calls it)
    void fn_7100AAE5A0() override;                          // slot 3: fn_7100ACBE90
    AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) override;  // slot 4: fn_7100ACC0D0
    void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;     // slot 5: fn_7100ACBF40
    AKRESULT fn_7100ACD470() override;                      // slot 7: fn_7100ACBEF0
    // slot 12: fn_7100ACBFA0
    AKRESULT fn_7100ACBAD0(AK::IAkPlugin* in_pPlugin, const TUnk_A4AA70Result& in_fxDesc, AkUInt32 in_uFXIndex,
                           TUnk_E5F870* in_pCbx, AkAudioFormat& io_format) override;
    void fn_7100ACC030() override;
    void fn_7100ACC070() override;
    AKRESULT fn_7100ACC210() override;
    void fn_7100ACBC90(TUnk_ACD4B0State& io_state) override;
    void fn_7100ACBCC0(TUnk_ACD4B0State& io_state) override;
    AK::IAkPlugin* fn_7100ACC220() override;
    AkChannelConfig fn_7100ACC170() override;

    // +0xE0: the plug-in slot 12 keeps (slots 3/5/7/17 call its Reset, Init and Execute; slot 4 its slot after
    // Execute, inferred TimeSkip). The name is not the original's.
    AK::IAkInPlaceEffectPlugin* m_pEffect;
    // +0xE8: the data slot 17 takes from pool 5 when the state has none (slots 3 and 14 give it back; the name is not
    // the original's).
    void* m_pData;
    // +0xF0: the format's channel configuration slot 12 keeps (slot 19 returns it; cleared when built by
    // AkChannelConfig's constructor; the name is not the original's).
    AkChannelConfig m_channelConfig;

private:
    AkUInt8 pad_F4[4];
};

// table lbl_7100E5FBC8+0x10 (with TUnk_E5FB18's in unit_7100ACBCC0's data; D0 fn_7100ACC440; its own destructor is
// empty, so slot 0 is TUnk_E5FA68's fn_7100ACBC00): the third effect-like node fn_7100AC89C0 makes. Every slot but 1,
// 4 and 17 is TUnk_E5FB18's, and its constructor sets no field of its own. The name is not the original's.
class TUnk_E5FBC8 : public TUnk_E5FB18 {
public:
    TUnk_E5FBC8();  // fn_7100AC9020 (out of line; fn_7100AC89C0 calls it)
    AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) override;    // slot 4: fn_7100ACC420 (unit_7100ACBCC0)
    void fn_7100ACBCC0(TUnk_ACD4B0State& io_state) override;  // slot 17: fn_7100ACC230 (unit_7100ACBCC0, not written)
};

class TUnk_E5BE80;  // the voice (unit_7100979E10.h)

// fn_7100ACBF90 (unit_7100ACBCC0): an empty body; TUnk_E5FC78's slot 12 calls it with the voice, the failed result
// and the plug-in id when its plug-in does not start (inferred a compiled-out error report).
void fn_7100ACBF90(TUnk_E5BE80* in_pVoice, AKRESULT in_eResult, AkUInt32 in_uPluginID);

// table lbl_7100E5FC78+0x10 (0x168 bytes: D0 fn_7100ACD020 frees 0x168; its own destructor is empty, so slot 0 is
// TUnk_E5FA68's fn_7100ACBC00): the effect node over an out-of-place plug-in (constructor inline: fn_7100AC90C0).
// Its slots and table are in unit_7100ACC4D0. Lead (inferred, not applied): the SDK's CAkVPLFilterNodeOutOfPlace.
// The name is not the original's.
class TUnk_E5FC78 : public TUnk_E5FA68 {
public:
    // fn_7100AC90C0 (out of line in unit_7100ABA820; fn_7100AC89C0 calls it): both buffers cleared (not written: a
    // store-order near miss)
    TUnk_E5FC78();
    // Slot 3 is declared first: it is the key function (slot 2's body is not written), so this unit emits the table.
    void fn_7100AAE5A0() override;                          // slot 3: frees the output buffer (pool 5)
    // Slot 2: after the plug-in ran, hands the output buffer on in io_state once it is ready (and the input's
    // position, rescaled by the averaged frame ratio, when the voice asked for the play position); releases the
    // input's buffer once consumed (not written: fn_7100A294C0 and the voice node's +0xF0 are untyped).
    void fn_7100993B50(TUnk_ACD4B0State& io_state) override;
    AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) override;  // slot 4: the plug-in's TimeSkip, then the input's
    void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;     // slot 5: resets the plug-in unless in_eBehavior is 2
    AKRESULT fn_7100ACD470() override;                      // slot 7: resets the plug-in and the input buffer
    void fn_7100993B70(AkUInt32 in_uFrames) override;       // slot 9
    AKRESULT fn_7100ACBAD0(AK::IAkPlugin* in_pPlugin, const TUnk_A4AA70Result& in_fxDesc, AkUInt32 in_uFXIndex,
                           TUnk_E5F870* in_pCbx, AkAudioFormat& io_format) override;  // slot 12
    void fn_7100ACC030() override;   // slot 13: terms the plug-in (slot 14) and the context, frees the output
    void fn_7100ACC070() override;   // slot 14: terms the plug-in (g_pool6PluginAlloc)
    AKRESULT fn_7100ACC210() override;
    void fn_7100ACBC90(TUnk_ACD4B0State& io_state) override;
    // Slot 17: runs the plug-in from the input's buffer into the output's (1160 bytes; not written).
    void fn_7100ACBCC0(TUnk_ACD4B0State& io_state) override;
    AK::IAkPlugin* fn_7100ACC220() override;
    AkChannelConfig fn_7100ACC170() override;

    AK::IAkOutOfPlaceEffectPlugin* m_pEffect;  // +0xE0 (the name is not the original's)
    AkUInt16 m_uRequestedFrames;  // +0xE8: io_state.uMaxFrames of the last slot 16 (the name is not the original's)
    AkUInt8 pad_EA[6];
    TUnk_A04380 m_bufferIn;   // +0xF0: the input's buffer (the name is not the original's)
    TUnk_A04380 m_bufferOut;  // +0x120: the plug-in's output, pool 5 data (the name is not the original's)
    // +0x150 / +0x154: frame counts slot 2 reads (role unproven; the names are not the original's)
    AkUInt32 m_uInOffset;
    AkUInt32 m_uInFrames;
    // +0x158 / +0x15C: running averages (7/8 old + 1/8 new) of the input frames consumed and the output frames
    // made per output buffer; 1.0f after slot 12 (role unproven; the names are not the original's)
    AkReal32 m_fAvgInFrames;
    AkReal32 m_fAvgOutFrames;
    AkUInt32 m_uConsumedFrames;  // +0x160: input frames consumed since the last output (the name is not the original's)
    AkUInt8 pad_164[4];
};

// What TUnk_A2AB10::fn_7100A3FA40 finds (an output in lbl_71011CB458's list; type not recovered): the effect
// contexts' slot 14 hands out its +0x50 value and the 14-byte record at +0x80. The names are not the original's.
class TUnk_E5F2D0;  // below

class TUnk_E5AB38;  // unit_7100A0C9D0.h
class TUnk_E5BCB0;  // unit_7100A3BD60.h
class TUnk_E5BE10;  // unit_7100A3BD60.h
class TUnk_E5BE48;  // unit_7100A3BD60.h

// An effect slot of an output device (0x20 bytes; the device's m_effects keeps them sorted by m_uKey): its effect
// context (a TUnk_E5AB38, pool 0) and the plug-in context it hands the effect's Init (a TUnk_E5BCB0, pool 0), both
// given back by the out-of-line destructor fn_7100A3D560. Built with key 0xFF and the rest zero (fn_7100A40980's
// copy loop). The names are not the original's.
struct TUnk_A3D560Item {
    TUnk_A3D560Item() : m_uKey(0xFF), m_pContext(0), m_pPluginContext(0), m_bEnabled(false), m_bFlag19(false),
                        m_uUsers(0) {}
    ~TUnk_A3D560Item();  // fn_7100A3D560 (unit_7100A3BD60)
    AkUInt8 GetKey() const { return m_uKey; }
    // Nothing left in the slot: fn_7100A3DCA0 drops it then (the name is not the original's).
    bool IsUnused() const { return !m_pContext && !m_pPluginContext && !m_bEnabled && !m_uUsers; }

    AkUInt8 m_uKey;                     // +0x0: the effect index (fn_7100A3DCA0 / fn_7100A3DDE0's argument)
    TUnk_E5AB38* m_pContext;            // +0x8: terminated (slot 3), then deleted (pool 0)
    TUnk_E5BCB0* m_pPluginContext;      // +0x10: deleted (pool 0)
    bool m_bEnabled;                    // +0x18: fn_7100A3DDE0's flag (role unproven)
    bool m_bFlag19;                     // +0x19 (role unproven)
    AkUInt32 m_uUsers;                  // +0x1C: fn_7100A3D840 answers 0xF while it is set (role unproven)
};

// An AkPoolSortedKeyArray whose Set appends the new item while the array has no block yet (fn_7100A407C0: the found
// place is null then, so it adds at the end; both paths grow through the out-of-line GrowArray fn_7100A40980). Role
// name, not the original's (inferred: the SDK's AkSortedKeyArray::Set of another AkArray version).
template <typename KEY, typename T, int TPool>
struct AkPoolSortedKeyArrayAppend : public AkPoolSortedKeyArray<KEY, T, TPool> {
    T* AddLast() {
        AkUInt32 cItems = this->m_uLength;
        if (cItems >= this->m_uReserved && !this->GrowArray()) {
            return 0;
        }
        if (cItems < this->m_uReserved) {
            T* pEnd = this->m_pItems + this->m_uLength++;
            AkPlacementNew(pEnd) T;
            return pEnd;
        }
        return 0;
    }
    T* Set(KEY in_key, bool& out_bExists);
    // Inline in fn_7100A3DCA0 (search and erase).
    AkForceInline void Unset(KEY in_key) {
        bool bFound;
        T* pItem = this->BinarySearch(in_key, bFound);
        if (bFound) {
            this->Erase(pItem);
        }
    }
};

// Out of line in the original (fn_7100A407C0, called from fn_7100A3DCA0 and fn_7100A3DDE0).
template <typename KEY, typename T, int TPool>
__attribute__((noinline)) T* AkPoolSortedKeyArrayAppend<KEY, T, TPool>::Set(KEY in_key, bool& out_bExists) {
    T* pItem = this->BinarySearchSet(in_key, out_bExists);
    if (!out_bExists) {
        pItem = pItem ? this->Insert((AkUInt32)(pItem - this->m_pItems)) : AddLast();
        if (pItem) {
            pItem->m_uKey = in_key;
        }
    }
    return pItem;
}

class TUnk_E5F5A8;  // below

// +0x270 of an output device (TUnk_A3FA40, 0x78 bytes): two pipeline buffers and two pool-5 blocks. The device's
// constructor (fn_7100A3AE90) clears both buffers inline; fn_7100A3B740 gives everything back (the device's
// destructor, fn_7100A3B7E0 and fn_7100A3CCA0 call it). Roles unproven; the names are not the original's.
struct TUnk_A3B740 {
    // Gives both buffers' data back and clears them, then frees both blocks to pool 5.
    void fn_7100A3B740();

    TUnk_A04380 m_firstBuffer;   // +0x0 (role unproven)
    TUnk_A04380 m_secondBuffer;  // +0x30 (role unproven)
    AkUInt8 pad_60[8];
    void* m_pFirstBlock;   // +0x68: pool 5 (role unproven)
    void* m_pSecondBlock;  // +0x70: pool 5 (role unproven)
};

// Polymorphic (table lbl_7100E5BDF0 holds only its destructors; 0x300 bytes, constructor fn_7100A3AE90 in
// unit_7100A3AE50, which also has its destructors).
struct TUnk_A3FA40 {
    virtual ~TUnk_A3FA40();  // fn_7100A3B040 (D0 fn_7100A3B2D0)

    // fn_7100A3CA30 (unit_7100A3BD60): its +0x20 as the device plug-in, its +0x1C (0 when the +0x2F7 flag is set)
    // as the output id; AK_Success.
    AKRESULT fn_7100A3CA30(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin);
    // fn_7100A3CA00 (unit_7100A3BD60): AK_Fail without a sink, else m_panner's speaker angles (lead: the SDK's
    // GetSpeakerAngles; the mixing nodes' mixer-context slot 16 forwards here).
    AKRESULT fn_7100A3CA00(AkReal32* io_pfSpeakerAngles, AkUInt32& io_uNumAngles, AkReal32& out_fHeightAngle);
    // fn_7100A3C9B0 (unit_7100A3BD60): AK_InvalidParameter for a zero height angle while m_uValue has bits of
    // 0xFF9C0000 set, else m_panner's fn_7100A82CC0 (lead: the SDK's SetSpeakerAngles; TUnk_1CA618::fn_71009DD060
    // calls it).
    AKRESULT fn_7100A3C9B0(const AkReal32* in_pfSpeakerAngles, AkUInt32 in_uNumAngles, AkReal32 in_fHeightAngle);
    // fn_7100A3C7A0 (unit_7100A3BD60, 0x208 bytes, not written): fn_7100A404E0 calls it on every device.
    void fn_7100A3C7A0();

    // fn_7100A3D320 (unit_7100A3BD60): when the device has a sink and its +0x2F9 flag is set, hands m_record to the
    // sink's slot 13 (role unproven). fn_7100A9DE40 calls it for every device each frame.
    void fn_7100A3D320();
    // fn_7100A3DCA0, fn_7100A3B730, fn_7100A3DDE0 (unit_7100A3BD60): what fn_7100A9A720, fn_7100A9A7A0 and
    // fn_7100A9A820 call on each matching device with their remaining arguments (roles unproven).
    AKRESULT fn_7100A3DCA0(AkUInt8 in_index);
    void fn_7100A3B730(bool in_bFlag);
    // fn_7100A3B7E0 (unit_7100A3AE50, 0x56C bytes, not written): fn_7100A40360 calls it on every device with false
    // and keeps the first result other than AK_Success (argument type and role unproven).
    AKRESULT fn_7100A3B7E0(bool in_bArg);
    // fn_7100A3CB80 (unit_7100A3BD60): starts the device (fn_7100A3B7E0(true) when rendering offline, else
    // fn_7100A3CCA0); on success reports it to g_pfnDeviceStatusCallback (event 0) and refreshes the audio manager's
    // tick, AK_Success; otherwise terminates every effect slot's context and stops the device (fn_7100A3B7E0 with
    // whether the result was 0x5A), AK_Fail (role unproven).
    AKRESULT fn_7100A3CB80();
    // fn_7100A3CCA0 (unit_7100A3BD60, 0x680 bytes, not written): fn_7100A3CB80's start when not rendering offline
    // (role unproven).
    AKRESULT fn_7100A3CCA0();
    // fn_7100A3B5A0 (unit_7100A3AE50): takes io_pEffectSet's reference into m_pEffectSet, copies its current list's
    // flag into m_bFlag, sets every listed effect slot (m_uKey from the entry's m_index, m_bEnabled from its m_value)
    // and rebuilds it through fn_7100A3D840, then drops the unused slots (fn_7100A3B7E0 and fn_7100A3CCA0 call it;
    // role inferred).
    void fn_7100A3B5A0(AkIndexablePtr<TUnk_E5A830>& io_pEffectSet);
    void fn_7100A3DDE0(AkUInt8 in_index, bool in_bValue);
    // fn_7100A3D840 (unit_7100A3BD60, 0x444 bytes, not written): (re)builds the effect of an m_effects slot
    // (AK_InsufficientMemory, 0xF, ...; role unproven).
    AKRESULT fn_7100A3D840(TUnk_A3D560Item* io_pItem);
    // fn_7100A3D760 (unit_7100A3BD60): sets the users of effect slot in_index (making the slot when in_uUsers is not
    // 0) and rebuilds it through fn_7100A3D840; AK_Success for a missing slot and no users (TUnk_1CA618::fn_71009DD060
    // calls it; role unproven).
    AKRESULT fn_7100A3D760(AkUInt8 in_index, AkUInt32 in_uUsers);
    // fn_7100A3BD60 (unit_7100A3BD60): with a file name, replaces m_pCapture by a new capture into that file (pool 5)
    // and appends it to the capture list (fn_7100A3E760 and fn_7100A3FD40 call it; role inferred: start capture).
    void fn_7100A3BD60(const char* in_pszFile);
    // fn_7100A3B590 (unit_7100A3AE50): drops m_pCaptureNode and clears m_bCaptureDone (fn_7100A99BA0, fn_7100A9B8A0,
    // fn_7100A9C300, fn_7100A9DA40 call it; roles unproven).
    void fn_7100A3B590();
    // fn_7100A3B4F0 (unit_7100A3AE50): destroys m_pCaptureNode (pool 5, through fn_7100A3B450's steps) and sets
    // m_bCaptureDone (fn_7100A9B8A0 calls it; role unproven).
    void fn_7100A3B4F0();
    // fn_7100A3B450 (unit_7100A3AE50): destroys a mixing node into pool in_poolId; a node without inputs on a
    // top-level output first clears the capture node of its device when that is the node or none (the steps
    // fn_7100A99BA0 has inline; fn_7100A3B300 calls it when its node fails to start; role inferred).
    static void fn_7100A3B450(int in_poolId, TUnk_E5F5A8* in_pNode);
    // The device of plug-in in_pluginID with key in_id (inlined in fn_7100A9A720, fn_7100A9A7A0, fn_7100A9A820: both
    // fields are loaded before the compares, as from a member; the name is not the original's).
    // The device's 64-bit output id: m_uOutputID above m_uDeviceKey (fn_7100A3FC40 compares it with one 64-bit load;
    // inferred the SDK's AkOutputDeviceID, device id << 32 | share set; the name is not the original's).
    AkUInt64 GetOutputDeviceID() const { return ((AkUInt64)m_uOutputID << 32) | m_uDeviceKey; }
    bool IsDevice(AkUInt32 in_pluginID, AkUInt32 in_id) const {
        AkUInt32 uKey = m_uDeviceKey;  // read first: the original gives the key the earlier register (w8 vs w9)
        return m_uDevicePluginID == in_pluginID && uKey == in_id;
    }

    bool m_bFlag;  // +0x8: fn_7100A3B730 sets it (fn_7100A9A7A0's flag for the matching devices; role unproven)
    AkUInt8 pad_9[7];
    // +0x10: the next device of the list g_outputDevices (inferred the SDK's AkListBareNextItem; the name is not the
    // original's)
    TUnk_A3FA40* m_pNextItem;
    // +0x18 / +0x20: what fn_7100A9A720, fn_7100A9A7A0 and fn_7100A9A820 look a device up by (their second and first
    // arguments); +0x1C: the output id fn_7100A3CA30 hands out (+0x20 there as the device plug-in). The names are not
    // the original's.
    AkUInt32 m_uDeviceKey;
    AkUInt32 m_uOutputID;
    AkUInt32 m_uDevicePluginID;
    AkUInt8 pad_24[0x2C];
    AkUInt32 m_uValue;  // +0x50 (role unproven)
    // +0x54: the settings the device was made with (its constructor fn_7100A3AE90 copies them; the status callback
    // gets their share set and device id; the name is not the original's)
    TUnk_A22960 m_settings;
    AkUInt8 pad_64[4];
    // +0x68: the device's output capture (fn_7100A3BD60 replaces it; fn_7100A400A0 writes a label into its file; the
    // name is not the original's)
    TUnk_E5BE48* m_pCapture;
    // +0x70 / +0x78: the device's capture list, last then first, linked through the captures' +0x8 (fn_7100A3BD60 adds
    // and removes, fn_7100A3C040 walks it from the first; inferred an AkListBare with a last policy; the names are not
    // the original's)
    TUnk_E5BE10* m_pCapturesLast;
    TUnk_E5BE10* m_pCapturesFirst;
    TUnk_ACE5D0Out m_record;  // +0x80 (role unproven)
    // By value: the mixing node's mixer-context slot 14 loads all 16 bytes as a pair and stores 14 (an inlined
    // getter's return in two registers; the name is not the original's).
    TUnk_ACE5D0Out GetRecord() const { return m_record; }
    AkUInt8 pad_90[0x78];
    // +0x108: the device's panner block (the constructor builds it with fn_7100A82990; its +0x30 byte is what the
    // device's panning rule calls were written against). The mixing nodes' mixer-context slots (TUnk_AA0A00 16..28)
    // pan through it. The name is not the original's.
    TUnk_A82990 m_panner;
    // +0x198: the device's effect slots, sorted by index (fn_7100A407C0 is its Set, fn_7100A40980 its GrowArray; the
    // name is not the original's)
    AkPoolSortedKeyArrayAppend<AkUInt8, TUnk_A3D560Item, 0> m_effects;
    AkUInt8 pad_1A8[0x18];
    // +0x1C0: the effect set fn_7100A3B5A0 takes over (released twice by the destructor; the name is not the
    // original's)
    AkIndexablePtr<TUnk_E5A830> m_pEffectSet;
    AkUInt8 pad_1C8[0x98];
    AK::IAkSinkPlugin* m_pSink;  // +0x260: the device's sink plug-in (null when none; the name is not the original's)
    AkUInt8 pad_268[8];
    TUnk_A3B740 m_buffers;  // +0x270 (role unproven; the name is not the original's)
    // +0x2E8: a mixing node of the device (unit_7100A3AE50's fn_7100A3B4F0 destroys it from pool 5; fn_7100A3B450
    // clears it when it destroys that node; role unproven, the name is not the original's).
    TUnk_E5F2D0* m_pCaptureNode;
    // +0x2F0: fn_7100A40400 sets 2 on every device not in state 2 and then wakes the audio manager (role unproven;
    // the name is not the original's)
    AkUInt32 m_eDeviceState;
    bool m_bCaptureDone;  // +0x2F4: fn_7100A3B4F0 sets it, fn_7100A3B590 clears it (role unproven)
    // +0x2F5: the sink context's slot 15 (fn_7100A3ADD0) hands it out; slot 16 (fn_7100A3ADE0) wakes the audio thread
    // only when it is set (inferred the SDK's IsPrimary flag; the name is not the original's)
    bool m_bPrimary;
    AkUInt8 pad_2F6[1];
    // +0x2F7: fn_7100A3CA30 hands out output id 0 while it is set (role unproven; the name is not the original's)
    bool m_bNoOutputID;
    // +0x2F8: the capture of fn_7100A3C430 takes its channel setup from m_record instead of m_uValue while it is set
    // (role unproven; the name is not the original's)
    bool m_bRecordConfig;
    // +0x2F9: fn_7100A3D320 has the sink fill m_record while it is set (role unproven; the name is not the original's)
    bool m_bSinkRecord;
};

// The state part of a lower-engine voice (TUnk_E5F870 +0x110, 0x30 bytes) that fn_7100AC7F40 and fn_7100ACA320 take;
// its +0x2C is the voice's state (the names are not the original's).
struct TUnk_E5F870State {
    // +0x0: tested non-null before the +0xB8 node's fn_7100ACEDB0 runs (role unproven; the name is not the original's)
    void* m_pData;
    AkChannelConfig m_channelConfig;  // +0x8
    // +0xC: 0x11 when the voice node stops its source (fn_7100AC5570, fn_7100AC5730, fn_7100AC57B0; role unproven, the
    // name is not the original's)
    AkUInt32 m_uStopCode;
    AkUInt16 m_uMaxFrames;    // +0x10
    AkUInt16 m_uValidFrames;  // +0x12
    // +0x14 / +0x18: the voice's markers to notify, m_markers' first index and count (TUnk_E5F870::fn_7100ACA220
    // notifies and drops them, then clears both; the names are not the original's).
    AkUInt32 m_uFirstMarker;
    AkUInt32 m_uNumMarkers;
    TUnk_BufferPosInfo m_posInfo;  // +0x1C (inferred AkBufferPosInformation)
    AkUInt32 m_eState;  // +0x2C / +0x13C of the voice: the voice-graph jobs process the voices in state 0x2B (role unproven)
};

// table lbl_7100E5F860+0x10 (D2 fn_7100AC53B0, D0 fn_7100AC5440; second base TUnk_E601B8 at +0x60, sub-table +0x98;
// 0x150 bytes): a voice of the lower engine's voice list (g_lengineVoices, lbl_71011CBB20): fn_7100A9B120 takes 0x150
// bytes from pool 5, builds it (fn_7100AC52C0, inline constructor) and adds it to that list. A mixing node over
// TUnk_E5F250 whose plug-in context is TUnk_E5EC78 (its owner). It overrides TUnk_E5F250's slots 12 and 13
// (fn_7100ACA8C0, fn_7100ACA8D0) and adds slots 14..16 (fn_7100ACA900..fn_7100ACA940). The voices (TUnk_E5BE80) keep
// it as m_pSourceNode (inferred: the SDK's CAkVPLSrcCbxNode, which both CAkLEngine's source list and CAkPBI::m_pCbx
// hold): fn_7100AC9420, which the voice's fn_7100A43E70 calls on it, reads m_pSource at +0xD0 as the list's voices
// do. The name is not the original's.
class TUnk_E5F870 : public TUnk_E5F250, public TUnk_E601B8 {
public:
    // An entry of m_outputs (16 bytes): sorted by the 8-bit key (the names are not the original's).
    struct OutputEntry {
        // Key 0xFF, no output (fn_7100ACAC20 / fn_7100ACAA40 build new entries so).
        OutputEntry() : m_key(0xFF), m_pOutput(0) {}

        AkUInt8 m_key;
        // +0x8: the effect node (fn_7100ACA500 calls its slot 18 for the plug-in and TUnk_E5EBB8::fn_7100AA0540 on
        // its +0x10 m_ctx; fn_7100AC9320 sets its +0xDA m_uBypass)
        TUnk_E5FA68* m_pOutput;
    };

    // Slot 0: fn_7100A228D0 runs it before giving the voice back to pool 5.
    virtual ~TUnk_E5F870();
    TUnk_E601B8* fn_7100ABA7F0() override;  // slot 12: fn_7100ACA8C0
    // slot 13: fn_7100ACA8D0 (m_pSource's slot 29 with m_pPitchNode's buffered input frames, else 0)
    AkReal32 fn_7100ABA800() override;
    // TUnk_E601B8's slots (fn_7100ACA900, fn_7100ACA920, fn_7100ACA940), answered from the voice.
    AkUInt32 fn_7100ACE9F0() override;
    AkInt32 fn_7100ACEA00() override;
    AkInt32 fn_7100ACEA10(AkReal32 in_fDistance) override;

    // What the voice's forwarders call (fn_7100A45820, fn_7100A43E50, fn_7100A43E70, fn_7100A45830; roles unproven):
    // fn_7100AC88A0 adds or removes the entry of in_uID (an id of -1 is ignored); fn_7100AC9320 sets in_uValue on
    // the entry of in_uID's output.
    void fn_7100AC88A0(AkUInt32 in_uID);
    // fn_7100AC89C0 (1464 bytes; not written): builds or rebuilds the effect node of output entry in_uIndex from
    // io_fxDesc (it makes TUnk_E5FB18 / TUnk_E5FBC8 / TUnk_E5FC78 nodes; role unproven).
    void fn_7100AC89C0(AkUInt32 in_uIndex, TUnk_A4AA70Result& io_fxDesc);
    void fn_7100AC9320(AkUInt32 in_uID, AkUInt16 in_uValue);
    // fn_7100AC93A0: adds in_uDelta to that value instead (no caller found; role unproven).
    void fn_7100AC93A0(AkUInt32 in_uID, AkUInt16 in_uDelta);
    void fn_7100AC9420();
    void fn_7100AC9B20();

    // Sends the hardware source's commands (the PostProcess job calls it for each voice whose source's slot 31
    // answers 1; role unproven).
    void fn_7100ACA140();

    // Hands in_uArg to both sources' slot 12, deletes the first (pool 5), runs fn_7100AC91A0, sets bit 0 of +0x58,
    // then does the same for the second (not written; role unproven).
    void fn_7100AC54B0(AkUInt32 in_uArg);
    // Makes the voice's resampling node (m_pPitchNode, TUnk_E5F9F8 from pool 5) and sets it up for its first source;
    // the lower engine's fn_7100A9AB20 wants AK_Success from it when m_bSourceEnded is set (not written; role
    // inferred).
    AKRESULT fn_7100AC7780();
    // Releases the voice's nodes: the resampling node (m_pPitchNode), the effect nodes of m_outputs (their slot 13,
    // then deleted), m_passThrough, ... (364 bytes; not written; role unproven).
    void fn_7100AC91A0();

    // fn_7100ACA320, fn_7100AC86C0, fn_7100AC86D0, fn_7100AC7F40: the "CAkLEngine::SoftwarePerformEpilogue" job's
    // clean-up calls them on every voice: the first in state 0x2E (it marks the voice context, in_pState unread), the
    // second (m_passThrough's slot 3, the buffer release) unless in state 0x2C or 0x2E, the third (the inputs'
    // reset, fn_7100AB8000) always (roles unproven).
    void fn_7100ACA320(TUnk_E5F870State* in_pState);
    void fn_7100AC86C0();
    void fn_7100AC86D0();
    void fn_7100AC7F40(TUnk_E5F870State* in_pState);

    // The voice manager's fn_7100A221E0 calls these (roles unproven; lead: the SDK's CAkVPLSrcCbxNode Start/Stop,
    // Pause and Resume): fn_7100AC5570 starts the source from state 0, else stops it; fn_7100AC5730 pauses a playing
    // source; fn_7100AC57B0 resumes a paused one. Any other state stops the source (code 0x11).
    void fn_7100AC5570();
    void fn_7100AC5730();
    void fn_7100AC57B0();
    void fn_7100AC76B0();
    void fn_7100AC7EA0(TUnk_E5F870State* io_pState);
    // Whether one of the two sources plays in_pVoice and answers true to fn_7100AAE5D0 (the voice's fn_7100A458A0 asks
    // it about its m_pSourceNode; role unproven).
    bool fn_7100ACA600(TUnk_E5BE80* in_pVoice);
    // The voice manager's fn_7100A221E0 calls it for in_pVoice: the first source of that voice is kept when its data
    // is ready and its slot 18 answers AK_Success, else stopped; the second is ended (slot 12 with 0) and deleted
    // (role unproven).
    void fn_7100ACA330(TUnk_E5BE80* in_pVoice);
    // Whether one of the effect nodes' plug-in contexts (TUnk_E5EBB8::fn_7100AA0540) or one of the two sources (slot
    // 20) uses in_pData, passing in_bRelocate on (the voice's fn_7100A459F0 calls it; role inferred).
    bool fn_7100ACA500(const AkUInt8* in_pData, bool in_bRelocate);
    // The same question for the loaded bank in_pSlot (TUnk_E5EBB8::fn_7100AA0480, source slot 19; the voice's
    // fn_7100A45840 calls it; role inferred).
    bool fn_7100ACA400(TUnk_9EB7D0* in_pSlot);
    // The voice's fn_7100A458A0 calls it when the media in_pVoice plays from moves (in_pOldMedia to in_pNewMedia): the
    // source that plays in_pVoice moves its read position (slot 25), the resampling node its input (when the source's
    // slot 26 answers true and the node serves in_pVoice) and the analysis data (slot 27). AK_InvalidParameter when
    // no source plays in_pVoice (lead: the SDK's CAkVPLSrcCbxNode::RelocateMedia).
    AKRESULT fn_7100ACA6A0(TUnk_E5BE80* in_pVoice, AkUInt8* in_pNewMedia, AkUInt8* in_pOldMedia);
    // The voice's make-up gain as a linear factor: the first source's voice's m_fValues[5] plus its m_fMakeUpGainDB
    // through FastdBToLin, times the source's analysis gains; cached in m_fLastMakeUpGainDB / m_fMakeUpGain (the
    // lower engine's fn_7100A9C720 calls it; role inferred: the SDK's CAkVPLSrcCbxNode make-up gain).
    AkReal32 fn_7100ACA7C0();
    // Notifies the markers io_pState points at (m_markers from m_uFirstMarker, m_uNumMarkers of them), tells
    // m_passThrough (slot 9) how many went, frees their owned labels and drops them from m_markers (the lower
    // engine's fn_7100A9DD20 calls it with the voice's m_state; role inferred).
    void fn_7100ACA220(TUnk_E5F870State* io_pState);
    // The lower engine's fn_7100A9DD20 calls it first on each voice in state 0x11 or 0x2D that holds data (820 bytes;
    // not written; role unproven).
    void fn_7100AC8380();
    // The lower engine's fn_7100A9B2C0 asks it whether the voice can start for in_pCtx: AK_FormatNotReady (63) while
    // its first source waits, 1 to start, else 2; a start before the voice's seek position reports it starved
    // (g_pPlayingIdRegistry's fn_7100A57760; role unproven).
    AKRESULT fn_7100AC55F0(TUnk_E5BE80* in_pCtx);
    // Hands the voice over to m_pNextSource (fn_7100AC7D00 calls it; inferred the SDK's
    // CAkVPLSrcCbxNode::SwitchToNextSrc).
    void fn_7100AC86E0();
    // What the voice does with io_state when its current source ended (fn_7100AC7AC0, TUnk_E5F9F8::fn_7100ACAFE0):
    // AK_NoMoreData until the next source can take over, then AK_DataReady / AK_DataNeeded (not written; role
    // unproven).
    AKRESULT fn_7100AC7D00(TUnk_ACD4B0State& io_state);

    // +0x68: the next voice of the list g_lengineVoicesNotConnected (inferred: the SDK's AkListBare item link
    // pNextItem; fn_7100A9B2C0 and fn_7100A22760 unlink through it).
    TUnk_E5F870* pNextItem;
    TUnk_E5F988 m_passThrough;  // +0x70: a pass-through node (the name is not the original's)
    LEngineKeyArray<OutputEntry, AkUInt8> m_outputs;  // +0xA8 (role unproven; the name is not the original's)
    TUnk_E60248 m_voiceNode;  // +0xB8: the node that keeps the voice (TUnk_E5BE80; the name is not the original's)
    // +0xD0 / +0xD8: the voice's sources (fn_7100ACA140 calls TUnk_E5FD28's slots 23, 30 and 33 on them; the second
    // may be null; inferred the SDK's CAkVPLSrcCbxNode sources; the names are not the original's).
    TUnk_E5FD28* m_pSource;
    TUnk_E5FD28* m_pNextSource;

    // +0xE0: the voice's resampling node (TUnk_E5F9F8: fn_7100AC57B0 resumes the source at its resampler's last
    // rate, slot 13 reads its +0x92; may be null; the name is not the original's)
    TUnk_E5F9F8* m_pPitchNode;
    // +0xE8: 0 before the start, 1 playing, 2 stopped (fn_7100AC5570 and siblings; the epilogue removes the voice in
    // 2), 3 paused (roles unproven)
    AkUInt32 m_eReleaseState;

private:
    AkUInt8 pad_EC[0x4];

public:
    // +0xF0: the markers the sources reached, notified through g_pPlayingIdRegistry (fn_7100ACA220); fn_7100AC91A0
    // frees the owned labels and the array (pool 5) (role inferred; the name is not the original's).
    LEngineArray<TUnk_A56450::MarkerNotification, 5> m_markers;

public:
    // +0x100 / +0x104: virtual queue and below-threshold behaviors from TUnk_E5BE80::fn_7100A44150 (roles inferred;
    // the names are not the original's).
    AkUInt32 m_eVirtualQueueBehavior;
    AkUInt32 m_eBelowThresholdBehavior;

public:
    // +0x108 bit 0: fn_7100AC55F0 sets it when it reports the voice starved (inferred; the name is not the
    // original's).
    AkUInt8 m_bStarved : 1;
    // +0x108 bit 1: fn_7100AC7780 sets it once it has built the voice's nodes, fn_7100AC91A0 clears it when it
    // releases them; fn_7100ACA140 sends nothing without it (role inferred; the name is not the original's).
    AkUInt8 m_bNodesBuilt : 1;

private:
    AkUInt8 pad_108_2 : 6;
    AkUInt8 pad_109[0x7];

public:
    TUnk_E5F870State m_state;  // +0x110

private:
    AkUInt8 pad_140[0x8];

public:
    // +0x148 / +0x14C: fn_7100ACA7C0's cache: the last make-up gain in dB and the linear gain it gave (the names are
    // not the original's).
    AkReal32 m_fLastMakeUpGainDB;
    AkReal32 m_fMakeUpGain;
};

// The voice's m_outputs Set has its one copy in unit_7100ACAA40 (fn_7100ACAA40, explicitly instantiated there);
// fn_7100AC88A0 calls it out of line.
extern template TUnk_E5F870::OutputEntry* LEngineKeyArray<TUnk_E5F870::OutputEntry, AkUInt8>::Set(AkUInt8 in_key,
                                                                                                    bool* out_pbExists);

// table lbl_7100E5F2C0+0x10 (abstract: slot 14 is pure; D2 fn_7100ABAEA0, D0 fn_7100ABAEE0): a mixing node over
// TUnk_E5F250 with an output handle at +0x68 (destroyed by fn_7100A2A770). The name is not the original's.
class TUnk_E5F2D0 : public TUnk_E5F250 {
public:
    virtual ~TUnk_E5F2D0();
    virtual AkChannelConfig fn_7100ABCFC0() = 0;  // slot 14 (named after TUnk_E5F358's overrider)

    // Answers the output id and device for the plug-in context's slot 4 (both -1 without an output).
    void fn_7100ABAEF0(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin);
    // The lower engine (unit_7100A987D0) calls these on the nodes of its node list (lbl_71011CBB10): the job to wait
    // for before the node is processed (handle -1 when none), and the node's own processing step (roles unproven).
    AkJobResult fn_7100AC0040();
    // fn_7100AC00E0 (not written): the node's job over in_uNumFeeds feeds (in_ppFeeds) with in_uNumEntries entries in
    // all (role unproven).
    AkJobResult fn_7100AC00E0(AkUInt32 in_uNumEntries, AkUInt32 in_uNumFeeds, TUnk_A29DC0** in_ppFeeds, bool in_bArg);
    void fn_7100AC1520();
    // The "CAkLEngine::ReleaseBuffersAndFeedback" job calls fn_7100ABFAE0 on every node (last first), then
    // fn_7100AC0640 when g_bLengineReleaseFeedback is set (roles unproven).
    void fn_7100ABFAE0();
    void fn_7100AC0640();

private:
    AkUInt8 pad_60[8];

public:
    TUnk_A2AB10 m_output;  // +0x68 (the name is not the original's)

private:
    AkUInt8 pad_80[0x10];

public:
    AkUInt16 pad_90_0 : 2;
    // +0x90 bits 2..6: what fn_7100AC3D40 (TUnk_E5F358, slot 26 of its TUnk_AA0A00 table) sets (role unproven; the
    // name is not the original's)
    AkUInt16 m_uMixerSetting : 5;
    AkUInt16 pad_90_7 : 9;

private:
    AkUInt8 pad_92[6];
};

class TUnk_A95170;     // AkAudiolib/Common/AkVBAP.h: the spherical VBAP map slots 20..22 make, use and destroy (the SDK
                       // passes it as void*)
struct TUnk_AA0A20Out;  // slot 18's out record of the mixer context (type not read here)
struct TUnk_AA0CC0Arg;  // the mixer context's slot 23 passes it (type not read here)

// The base TUnk_E5F358 keeps at +0x98 (sub-table lbl_7100E5F4B0+0x10, 29 slots; an interface: no table of its own
// is emitted, its destructor stores nothing): what the mixer context's slot 17 hands out. Slots 3..15 line up with
// TUnk_E5EBB8's (lead: the SDK's IAkPluginContextBase slots after GlobalContext; slots 16..28 a mixer plug-in
// context's). Slots are named after TUnk_E5F358's overriders. The name is not the original's.
class TUnk_AA0A00 : public AK::IAkPluginContextBase {
protected:
    virtual ~TUnk_AA0A00() {}

public:
    virtual TUnk_E60148* fn_7100AC3D30() = 0;                                                    // 3 (lead)
    virtual AKRESULT fn_7100ABD050(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) = 0;     // 4
    virtual void fn_7100ABD100(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) = 0;  // 5: media
    virtual void fn_7100ABD1F0(void*& out_rpData, AkUInt32& out_rDataSize) = 0;  // 6 (lead: custom game data)
    virtual AKRESULT fn_7100ABDF90(void* in_pData, AkUInt32 in_uDataSize) = 0;   // 7 (lead: monitor data)
    virtual bool fn_7100ABDFB0() = 0;                                            // 8
    virtual AKRESULT fn_7100ABDFD0(const char* in_pszError, AkUInt32 in_eErrorLevel) = 0;  // 9 (lead)
    virtual AkReal32 fn_7100ABDFF0() = 0;                                    // 10 (lead: downstream gain)
    virtual AKRESULT fn_7100ABE140(AkChannelConfig& out_channelConfig) = 0;  // 11 (lead: parent channel config)
    virtual TUnk_A6C1C0* fn_7100ABE340() = 0;                                // 12
    virtual AkUInt32 fn_7100AC3D10() = 0;                                    // 13
    virtual AKRESULT fn_7100ABE280(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) = 0;  // 14
    virtual AkUInt16 fn_7100ABE360() = 0;                                    // 15
    // Slots 16..28: the mixer plug-in context's (leads from the bodies and the SDK's IAkMixerPluginContext order:
    // GetSpeakerAngles, ComputeSpeakerVolumesDirect, ComputeSpeakerVolumesPanner, ComputePlanarVBAPGains,
    // InitSphericalVBAP, ComputeSphericalVBAPGains, TermSphericalVBAP, two Compute3DPositioning, ..., EnableMetering).
    virtual AKRESULT fn_7100ABE380(AkReal32* io_pfSpeakerAngles, AkUInt32& io_uNumAngles,
                                   AkReal32& out_fHeightAngle) = 0;  // 16
    virtual AKRESULT fn_7100ABE440(AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig,
                                   AkReal32 in_fCenterPerc, AkReal32* out_pVolumes) = 0;  // 17
    virtual AKRESULT fn_7100ABE5C0(AkUInt32 in_ePannerType, const AkReal32* in_pPosition, AkReal32 in_fCenterPerc,
                                   AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig,
                                   AkReal32* out_pVolumes) = 0;  // 18
    virtual AKRESULT fn_7100ABE7A0(AkReal32 in_fAngle, AkChannelConfig in_outputConfig, AkReal32 in_fCenterPerc,
                                   AkReal32* out_pVolumes) = 0;  // 19
    virtual AKRESULT fn_7100ABE880(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pPoints,
                                   AkUInt32 in_uNumPoints, TUnk_A95170*& out_pPannerData) = 0;  // 20
    virtual AKRESULT fn_7100ABEA00(TUnk_A95170* in_pPannerData, AkReal32 in_fAzimuth, AkReal32 in_fElevation,
                                   AkUInt32 in_uNumChannels, AkReal32* out_pVolumes) = 0;  // 21
    virtual AKRESULT fn_7100ABEA60(AK::IAkPluginMemAlloc* in_pAllocator, TUnk_A95170* in_pPannerData) = 0;  // 22
    virtual AKRESULT fn_7100ABEDE0(AkReal32 in_fAngle, AkReal32 in_fElevation, AkReal32 in_fSpread, AkReal32 in_fFocus,
                                   AkChannelConfig in_inputConfig, AkUInt32 in_uInputChanSel,
                                   AkChannelConfig in_outputConfig, AkReal32 in_fCenterPerc,
                                   AkReal32* out_pVolumes) = 0;  // 23 (body not written)
    virtual AKRESULT fn_7100ABF000(const void* in_pEmitter, const void* in_pListener, AkReal32 in_fCenterPerc,
                                   AkReal32 in_fSpread, AkReal32 in_fFocus, AkChannelConfig in_inputConfig,
                                   AkUInt32 in_uInputChanSel, AkChannelConfig in_outputConfig,
                                   AkReal32* out_pVolumes) = 0;  // 24 (body not written)
    virtual AKRESULT fn_7100ABF270(const void* in_pSource, AkChannelConfig in_inputConfig,
                                   AkChannelConfig in_outputConfig, AkReal32* out_pVolumes) = 0;  // 25
    virtual void fn_7100AC3D40(AkUInt32 in_uValue) = 0;                                          // 26
    virtual AKRESULT fn_7100ABEB00(AkUInt32 in_uKey, const void* in_pLayout) = 0;                 // 27
    virtual void fn_7100ABEBE0(AkUInt32 in_uKey) = 0;                                            // 28
};

class TUnk_E5F358;

// What a TUnk_ABBAA0Item owns at +0x18 (pool 5): two blocks of plug-in allocators, an array (+0x60..+0x74, lead: an
// AkArray with a plug-in allocator) and a buffer it may own (+0x78..+0x88). Its destructor (inline in
// fn_7100ABF600) gives them back. The 0xB0-byte values of TUnk_A40B70's tables have the same layout (fn_7100A40A90
// gives the same blocks back, after m_pScratch). The names are not the original's.
struct TUnk_ABF600Record {
    ~TUnk_ABF600Record() {
        TermItems();
        TermBuffer();
    }

    // Gives m_pScratch back and the rest as the destructor does (unit_7100A3BD60; TUnk_A40B70's fn_7100A40C20 and
    // fn_7100A40F40 call it on each value; role inferred).
    void fn_7100A40A90();
    // Gives m_pScratch back to pool 16 (unit_7100A3BD60; the plug-in services' jobs fn_7100A59B00 / fn_7100A59D20).
    void fn_7100A40B10();
    // Takes in_uSize bytes of pool 16 as m_pScratch (unit_7100A3BD60; the same jobs).
    void fn_7100A40B40(AkUInt32 in_uSize);

    // Gives the array's block back (inline in the destructor and fn_7100ABB440; lead: AkArray::Term).
    void TermItems() {
        if (m_pItems) {
            m_uLength = 0;
            m_pItemsAlloc->Free(m_pItems);
            m_pItems = 0;
            m_uReserved = 0;
        }
    }

    // Gives the buffer back when it owns it (inline in the destructor and fn_7100A40A90).
    void TermBuffer() {
        if (m_pBuffer && m_bOwnsBuffer) {
            m_pBufferAlloc->Free(m_pBuffer);
            m_bOwnsBuffer = false;
        }
        m_pBuffer = 0;
    }

private:
    AkUInt8 pad_0[0x50];

public:
    AkReal32 m_fGains[2];  // +0x50: fn_7100ABB440 resets both to 1.0f (role unproven; the name is not the original's)

private:
    AkUInt8 pad_58[8];

public:
    AK::IAkPluginMemAlloc* m_pItemsAlloc;   // +0x60
    void* m_pItems;                         // +0x68
    AkUInt32 m_uLength;                     // +0x70
    AkUInt32 m_uReserved;                   // +0x74
    AK::IAkPluginMemAlloc* m_pBufferAlloc;  // +0x78
    void* m_pBuffer;                        // +0x80
    bool m_bOwnsBuffer;                     // +0x88: the buffer is given back only while it is set

private:
    AkUInt8 pad_89[0x90 - 0x89];

public:
    // +0x90: the value's output buffer: TUnk_A40B70's fn_7100A40F40 keeps a value whose state is AK_DataReady and
    // empties it with AK_NoMoreData, else drops the value; fn_7100A40DE0 hands its address out (roles unproven; the
    // name is not the original's).
    AkAudioBuffer m_buffer;

public:
    void* m_pScratch;  // +0xA8: pool 16, fn_7100A40B40 / fn_7100A40B10 (role unproven; the name is not the original's)
};

// The 32-byte items of a TUnk_ABBAA0 (+0x10; fn_7100ABF600 releases the object an item owns at +0x18). The names are
// not the original's.
struct TUnk_ABBAA0Item {
    // fn_7100ABF600: destroys and frees (pool 5) the record the item holds. The lists of items call it on each one.
    // An empty buffer (pData null, AK_DataNeeded, no frames) and no record (inline in fn_7100AC5020).
    TUnk_ABBAA0Item() {
        m_buffer.Clear();
        m_pRecord = 0;
    }
    ~TUnk_ABBAA0Item();

    // Takes in_src's buffer and record; in_src keeps neither (inline in fn_7100AC4F00; inferred: the item's Transfer,
    // as the SDK's AkArray moves items with a transfer move policy).
    void Transfer(TUnk_ABBAA0Item& in_src) {
        m_buffer.AttachInterleavedData(in_src.m_buffer.GetInterleavedData(), in_src.m_buffer.MaxFrames(),
                                       in_src.m_buffer.uValidFrames, in_src.m_buffer.channelConfig);
        m_buffer.eState = in_src.m_buffer.eState;
        in_src.m_buffer.DetachInterleavedData();
        if (m_pRecord) {
            AkDelete(5, m_pRecord);
        }
        m_pRecord = in_src.m_pRecord;
        in_src.m_pRecord = 0;
    }

    // +0x0: the item's buffer (fn_7100ABB440 empties it with AK_NoMoreData); its channel config is what TUnk_E5F358's
    // slot 14 hands out when its last active effect has exactly one item (roles unproven)
    AkAudioBuffer m_buffer;
    TUnk_ABF600Record* m_pRecord;  // +0x18 (pool 5)
};

// The effect object of a TUnk_E5F358 entry (not polymorphic, made from pool 5): fn_7100ABBB40 makes a TUnk_E5ED38
// plug-in context for it, fn_7100ABB9C0 tears it down, fn_7100ABBAA0 is its destructor. The name is not the original's.
// The +0x10 items of a TUnk_ABBAA0 (pool 5; lead: an AkArray). The name is not the original's.
struct TUnk_ABBAA0ItemList {
    struct Iterator {
        TUnk_ABBAA0Item* pItem;
    };

    TUnk_ABBAA0Item& Last() { return *(m_pItems + m_uLength - 1); }

    // Moves the last item onto in_rIter's and destroys the last (fn_7100ABB500, TUnk_E5F2D0::fn_7100ABFAE0; lead:
    // AkArray::EraseSwap).
    Iterator fn_7100AC4F00(Iterator& in_rIter);
    // Makes room for in_uGrowBy more items in a new pool-5 block, moving them with Transfer (fn_7100ABB280,
    // fn_7100ABD7C0, fn_7100AC0D20; lead: AkArray::GrowArray): false without memory.
    bool fn_7100AC5020(AkUInt32 in_uGrowBy);

    // Destroys the items (inline in fn_7100ABB9C0; lead: AkArray::RemoveAll).
    void RemoveAll() {
        for (TUnk_ABBAA0Item *it = m_pItems, *end = m_pItems + m_uLength; it != end; ++it) {
            it->~TUnk_ABBAA0Item();
        }
        m_uLength = 0;
    }

    // Destroys the items and gives the block back (inline in fn_7100ABBAA0; lead: AkArray::Term).
    void Term() {
        if (m_pItems) {
            for (TUnk_ABBAA0Item *it = m_pItems, *end = m_pItems + m_uLength; it != end; ++it) {
                it->~TUnk_ABBAA0Item();
            }
            m_uLength = 0;
            fn_710096C3B0(5, m_pItems);
            m_pItems = 0;
            m_uReserved = 0;
        }
    }

    TUnk_ABBAA0Item* m_pItems;
    AkUInt32 m_uLength;
    AkUInt32 m_uReserved;
};

// table lbl_7100E5F808+0x10 (0xB0 bytes, built inline and taken from pool 5 by fn_7100ABBB40; D0 fn_7100AC3E70 frees
// 0xB0; its own destructor is empty, so slot 0 is TUnk_E5AA88's fn_7100A12A50; every other slot is TUnk_E5AA88's): the
// plug-in context of an effect's input (lead: the SDK's CAkFxContext-like holder). The name is not the original's.
class TUnk_E5F808 : public TUnk_E5AA88 {
public:
    // Terms the plug-in, deletes the context, then the parameters (inline in fn_7100ABB190; the name is not the
    // original's).
    void Release() {
        if (m_pPlugin) {
            m_pPlugin->Term(&g_pool6PluginAlloc);
            m_pPlugin = 0;
        }
        if (m_pContext) {
            AkDelete(5, m_pContext);
            m_pContext = 0;
        }
        fn_7100A126C0();
    }

private:
    AkUInt8 pad_98[8];  // +0x98: 0 when built

public:
    AK::IAkPlugin* m_pPlugin;  // +0xA0: the effect plug-in (pool 6 allocator; the name is not the original's)
    // +0xA8: its context (pool 5; fn_7100ABBB40 makes it; the name is not the original's)
    TUnk_E5ED38* m_pContext;
};

class TUnk_ABBAA0 {
public:
    ~TUnk_ABBAA0();  // fn_7100ABBAA0 (not written)
    // fn_7100ABB9C0: releases what the effect holds (its +0x0 list item by item through fn_7100ABB190, its items,
    // its hash table) and resets the plug-in fields; TUnk_E5F358's destructor calls it on every entry past the first.
    void fn_7100ABB9C0();
    // fn_7100ABB190 (not written): terms and frees input in_uIndex (its plug-in +0xA0, its context +0xA8, then the
    // input itself, pool 5) and moves the last input into its place; clears m_bCanProcessObjects.
    void fn_7100ABB190(AkUInt32 in_uIndex);
    // fn_7100ABC140: what TUnk_E5F358's fn_7100ABCC80 asks each effect of its unflagged entries with
    // the entry's index and the node; true when the node has to be marked (role unproven).
    bool fn_7100ABC140(AkUInt32 in_uIndex, TUnk_E5F358* in_pNode);
    // fn_7100ABC0D0: once, fills the first input's context media from its parameters object (m_bMediaReady on
    // AK_Success); AK_Success when already done or without inputs or context (fn_7100ABBB40 calls it).
    AKRESULT fn_7100ABC0D0();
    // fn_7100ABBB40 (not written): sets the effect up on in_pInput (the effect of entry in_uFXIndex of in_pNode) and
    // hands out its output item in out_pOutput; AK_Success when it runs (role unproven).
    AKRESULT fn_7100ABBB40(TUnk_ABBAA0Item* in_pInput, TUnk_ABBAA0Item*& out_pOutput, bool in_bObjectConfig,
                           AkUInt8 in_uFXIndex, TUnk_E5F358* in_pNode, bool in_bArg);
    // fn_7100ABB440: unless in place, empties every item's buffer (AK_NoMoreData), resets its record's gains to 1 and
    // gives back the record's array and a buffer it does not own (role unproven).
    void fn_7100ABB440();

    AkNodeArray<TUnk_E5F808*> m_inputs;  // +0x0 (fn_7100ABBB40 appends to it; role unproven)
    TUnk_ABBAA0ItemList m_items;               // +0x10
    AkHashTableBase<AkUInt64> m_table;         // +0x20 (given back to g_pool6PluginAlloc; role unproven)

    // +0x48: the effect's plug-in id (fn_7100ABBB40 copies it from the effect description's +0x30; fn_7100ABB9C0
    // resets it to AK_INVALID_PLUGINID). The name is not the original's.
    AkUInt32 m_fxID;
    // +0x4C / +0x4E / +0x4F: fn_7100ABBB40 copies the plug-in info's bCanProcessObjects, bUsesGainAttribute and
    // bIsInPlace here; fn_7100ABB9C0 resets them to AkPluginInfo's defaults (false, false, true). The names are
    // not the original's.
    bool m_bCanProcessObjects;
    // +0x4D: fn_7100ABBB40 sets it from its bool argument; slot 14 of TUnk_E5F358 answers an object config while it
    // is set (role unproven; the name is not the original's)
    bool m_bObjectConfig;
    bool m_bUsesGainAttribute;
    // An in-place effect keeps its input's channel config, so the node's entry walks skip it.
    bool m_bInPlace;

private:
public:
    // +0x50: makes fn_7100ABBB40 answer 2 at once; TUnk_E5F358::fn_7100ABCD40 clears it on the entries it rebuilds
    // (role unproven; the name is not the original's)
    bool m_bSetupFailed;
    bool m_bMediaReady;  // +0x51: fn_7100ABC0D0 filled the media (the name is not the original's)

private:
    AkUInt8 pad_52[2];

public:
    // +0x54: a nonzero value skips the effect in the node's entry walks; fn_7100ABCAC0 sets it (lead: the SDK's
    // effect bypass; role unproven, the name is not the original's)
    AkUInt16 m_uBypass;

private:
    AkUInt8 pad_56[2];
};

// The sort key of a TUnk_E5F358 entry (+0x10 of the entry): an effect index and a flag; flagged keys sort first.
// The names are not the original's.
struct TUnk_E5F358Key {
    AkUInt8 m_uIndex;
    bool m_bFlag;

    bool operator==(const TUnk_E5F358Key& in_other) const {
        return m_bFlag == in_other.m_bFlag && m_uIndex == in_other.m_uIndex;
    }
    bool operator<(const TUnk_E5F358Key& in_other) const {
        return m_bFlag != in_other.m_bFlag ? m_bFlag : m_uIndex < in_other.m_uIndex;
    }
};

// An entry of a TUnk_E5F358's effect list (0x18 bytes; the names are not the original's).
struct TUnk_E5F358Item {
    // No effect, key index 0xFF (inline in fn_7100AC51A0's moves).
    TUnk_E5F358Item() : m_pEffect(0) {
        m_key.m_uIndex = 0xFF;
        m_key.m_bFlag = false;
    }
    // Destroys and frees its effect (inline in TUnk_E5F358's destructor).
    ~TUnk_E5F358Item() {
        if (m_pEffect) {
            AkDelete(5, m_pEffect);
            m_pEffect = 0;
        }
    }

    AkUInt32 m_uIndex;      // +0x0: the destructor's walk and fn_7100ABCD40 store entry positions here (role unproven)
    TUnk_ABBAA0* m_pEffect;  // +0x8 (pool 5)
    TUnk_E5F358Key m_key;    // +0x10
};

// The effect list of a TUnk_E5F358 (+0xA0), sorted by key (lead: the SDK's AkSortedKeyArray; pool 5). The name is not
// the original's.
struct TUnk_E5F358List {
    // fn_7100ABC2E0 (not written): the entry of in_key, added in order when missing (lead: AkSortedKeyArray::Set).
    TUnk_E5F358Item* fn_7100ABC2E0(const TUnk_E5F358Key& in_key);
    // The entry of in_key: added when in_bAdd is set, else null when there is none (TUnk_E5ED38's
    // fn_7100AA11C0 and fn_7100AA1400 call it).
    TUnk_E5F358Item* fn_7100ABD340(const TUnk_E5F358Key& in_key, bool in_bAdd);
    // Makes room for in_uGrowBy more entries: the pool-5 block grows in place (fn_710096C390), a first block is
    // taken new (fn_7100ABD3E0, fn_7100ABD600; lead: AkArray::GrowArray with a trivial move): false without memory.
    bool fn_7100AC51A0(AkUInt32 in_uGrowBy);
    // The entry of in_key, null when there is none (inline in fn_7100ABD220; lead: AkSortedKeyArray::Exists).
    TUnk_E5F358Item* Exists(TUnk_E5F358Key in_key) {
        AkUInt32 uNumToSearch = m_uLength;
        AkInt32 iBase = 0;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            TUnk_E5F358Key pivotKey = m_pItems[iPivot].m_key;
            if (pivotKey == in_key) {
                return m_pItems + iPivot;
            }
            if (pivotKey < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        return 0;
    }

    // Destroys the entries and gives the block back (inline in TUnk_E5F358's destructor and fn_7100ABD600; lead:
    // AkArray::Term).
    ~TUnk_E5F358List() { Term(); }
    void Term() {
        if (m_pItems) {
            for (TUnk_E5F358Item *it = m_pItems, *end = m_pItems + m_uLength; it != end; ++it) {
                it->~TUnk_E5F358Item();
            }
            m_uLength = 0;
            fn_710096C3B0(5, m_pItems);
            m_pItems = 0;
            m_uReserved = 0;
        }
    }

    TUnk_E5F358Item* m_pItems;
    AkUInt32 m_uLength;
    AkUInt32 m_uReserved;
};

// What a TUnk_E5F358 owns at +0xF8 (pool 5): meter analysis buffers freed in fn_7100AC3DC0
// (roles inferred from fn_7100AC3F00; class/field names are not the original's).
class TUnk_AC3DC0 {
public:
    // Inline in TUnk_AC3DC0Item::fn_7100AC23E0 (0x50 bytes from pool 5): nothing allocated, no flags yet.
    TUnk_AC3DC0(AkChannelConfig in_channelConfig)
        : m_pfPeak(0), m_pfTruePeak(0), m_pfMaxPeak(0), m_fKPower(0), m_channelConfig(in_channelConfig),
          m_pTruePeakHistory(0), m_pfAmbisonicBuf(0), m_pKFilterState1(0), m_pKFilterState2(0), m_eMeteringFlags(0) {}
    ~TUnk_AC3DC0();  // fn_7100AC3DC0
    // fn_7100AC3F00 (1416 bytes; not written): allocates the buffers in_eMeteringFlags asks for at in_uSampleRate and
    // stores the flags at +0x48; AK_Success when all were allocated (role inferred).
    AKRESULT fn_7100AC3F00(AkUInt32 in_uSampleRate, AkUInt8 in_eMeteringFlags);
    AkReal32* m_pfPeak;            // +0x0
    AkReal32* m_pfTruePeak;        // +0x8
    AkReal32* m_pfMaxPeak;         // +0x10
    // +0x18: fn_7100AC44A0 stores the K-weighted power it measures here (role inferred; the name is not the
    // original's)
    AkReal32 m_fKPower;

private:
    AkUInt8 pad_1C[4];

public:
    // +0x20: the channel layout it meters (fn_7100AC3F00 sizes the buffers by its channel count; the name is not the
    // original's)
    AkChannelConfig m_channelConfig;

private:
    AkUInt8 pad_24[4];

public:
    void* m_pTruePeakHistory;      // +0x28
    AkReal32* m_pfAmbisonicBuf;    // +0x30
    void* m_pKFilterState1;        // +0x38
    void* m_pKFilterState2;        // +0x40
    // +0x48: what it meters (fn_7100AC3F00's flags: bit 0 peak, bit 2 ...; lead: the SDK's AkMeteringFlags; the name is
    // not the original's)
    AkUInt8 m_eMeteringFlags;

private:
    AkUInt8 pad_49[7];
};

// A 16-byte value of the meter table at +0x100 of the mixing node (made zeroed by fn_7100AC1520): what to meter and
// the meter made for it (lead: the SDK's bus metering context holder). The name is not the original's.
struct TUnk_AC3DC0Item {
    // fn_7100AC23E0: the meter for m_eMeteringFlags and m_channelConfig, made again (pool 5) when either changed;
    // null without flags or when the meter cannot allocate (fn_7100AC1520 calls it; role inferred).
    TUnk_AC3DC0* fn_7100AC23E0();

    AkUInt8 m_eMeteringFlags;         // +0x0
    AkChannelConfig m_channelConfig;  // +0x4
    TUnk_AC3DC0* m_pMeter;            // +0x8
};

// The owner of a TUnk_E5F358's TUnk_AC3DC0 (inline in its destructor). The name is not the original's.
struct TUnk_AC3DC0Owner {
    ~TUnk_AC3DC0Owner() {
        if (m_pObject) {
            AkDelete(5, m_pObject);
            m_pObject = 0;
        }
    }

    TUnk_AC3DC0* m_pObject;
};

// table lbl_7100E5F348+0x10 (D2 fn_7100ABAF60, D0 fn_7100ABB120; second base TUnk_AA0A00 at +0x98, sub-table +0x178;
// lbl_7100E5F5A8+0x10's class derives from it): the mixing node fn_7100ABBB40 makes a TUnk_E5ED38 plug-in context
// for (its owner). Slots 15..17 are what that context forwards its slots 11, 14 and 24 to. Its primary slots 15..42
// are TUnk_AA0A00's overriders in this order (slot 22 is its own), so declaration order matters. The name is not the
// original's.
class TUnk_E5F358 : public TUnk_E5F2D0, public TUnk_AA0A00 {
public:
    virtual ~TUnk_E5F358();
    // Empty (a bare return each): an input's constructor (fn_7100A29890) tail-calls fn_7100AC0010 with
    // itself when it starts feeding this node, its destructor (fn_7100A29C20) calls fn_7100AC0020 (roles inferred).
    void fn_7100AC0010(TUnk_A29DC0* in_pInput);
    void fn_7100AC0020(TUnk_A29DC0* in_pInput);
    // Slot 14: the channel config of the last entry past the first whose effect is not skipped (an object config
    // when that effect has m_bObjectConfig or not exactly one item); m_channelConfig when there is none or
    // m_uAllEntriesSwitch is set (role unproven).
    AkChannelConfig fn_7100ABCFC0() override;
    AKRESULT fn_7100ABE140(AkChannelConfig& out_channelConfig) override;                 // slot 15
    AKRESULT fn_7100ABE280(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) override;  // slot 16
    AKRESULT fn_7100ABE440(AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig, AkReal32 in_fCenterPerc,
                           AkReal32* out_pVolumes) override;  // slot 17 (not written: branch form differs)
    AKRESULT fn_7100ABEDE0(AkReal32 in_fAngle, AkReal32 in_fElevation, AkReal32 in_fSpread, AkReal32 in_fFocus,
                           AkChannelConfig in_inputConfig, AkUInt32 in_uInputChanSel, AkChannelConfig in_outputConfig,
                           AkReal32 in_fCenterPerc, AkReal32* out_pVolumes) override;  // slot 18 (not written)
    AKRESULT fn_7100ABF000(const void* in_pEmitter, const void* in_pListener, AkReal32 in_fCenterPerc,
                           AkReal32 in_fSpread, AkReal32 in_fFocus, AkChannelConfig in_inputConfig,
                           AkUInt32 in_uInputChanSel, AkChannelConfig in_outputConfig,
                           AkReal32* out_pVolumes) override;  // slot 19 (not written)
    AKRESULT fn_7100ABF270(const void* in_pSource, AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig,
                           AkReal32* out_pVolumes) override;  // slot 20
    AkUInt64 fn_7100ACEA20() override;  // slot 2 (TUnk_E60148's): fn_7100AC3CE0, the output's game object id
    AK::IAkGlobalPluginContext* GlobalContext() const override;  // slot 21: fn_7100AC3CF0
    virtual AkUInt32 fn_7100AC3D00();  // slot 22: g_uNumSamplesPerFrame (lead: GetMaxBufferLength)
    AKRESULT fn_7100ABD050(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) override;
    void fn_7100ABD100(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) override;
    void fn_7100ABD1F0(void*& out_rpData, AkUInt32& out_rDataSize) override;
    AKRESULT fn_7100ABDF90(void* in_pData, AkUInt32 in_uDataSize) override;
    bool fn_7100ABDFB0() override;
    AKRESULT fn_7100ABDFD0(const char* in_pszError, AkUInt32 in_eErrorLevel) override;
    AkReal32 fn_7100ABDFF0() override;
    TUnk_A6C1C0* fn_7100ABE340() override;
    AkUInt32 fn_7100AC3D10() override;
    AkUInt16 fn_7100ABE360() override;
    AKRESULT fn_7100ABE380(AkReal32* io_pfSpeakerAngles, AkUInt32& io_uNumAngles,
                           AkReal32& out_fHeightAngle) override;  // slot 33
    AKRESULT fn_7100ABE5C0(AkUInt32 in_ePannerType, const AkReal32* in_pPosition, AkReal32 in_fCenterPerc,
                           AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig,
                           AkReal32* out_pVolumes) override;  // slot 34 (not written: register swap)
    AKRESULT fn_7100ABE7A0(AkReal32 in_fAngle, AkChannelConfig in_outputConfig, AkReal32 in_fCenterPerc,
                           AkReal32* out_pVolumes) override;
    AKRESULT fn_7100ABE880(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pPoints, AkUInt32 in_uNumPoints,
                           TUnk_A95170*& out_pPannerData) override;
    AKRESULT fn_7100ABEA00(TUnk_A95170* in_pPannerData, AkReal32 in_fAzimuth, AkReal32 in_fElevation,
                           AkUInt32 in_uNumChannels, AkReal32* out_pVolumes) override;
    AKRESULT fn_7100ABEA60(AK::IAkPluginMemAlloc* in_pAllocator, TUnk_A95170* in_pPannerData) override;  // slot 38
    TUnk_E60148* fn_7100AC3D30() override;
    // fn_7100AC3D40: slot 26 of the TUnk_AA0A00 table (thunk fn_7100AC3DA0): keeps in_uValue in m_uMixerSetting.
    void fn_7100AC3D40(AkUInt32 in_uValue) override;
    AKRESULT fn_7100ABEB00(AkUInt32 in_uKey, const void* in_pLayout) override;  // slot 41
    void fn_7100ABEBE0(AkUInt32 in_uKey) override;                             // slot 42

    // What the mixer context's slots 6, 18, 19 and 23 forward to with its id (roles unproven).
    void fn_7100ABD220(AkUInt32 in_uID, void*& out_rpData, AkUInt32& out_rDataSize);
    AkUInt32 fn_7100ABD9C0(AkUInt32 in_uID, AkUInt32 in_uArg, TUnk_AA0A20Out* out_pRecord);
    void fn_7100ABDE80(AkUInt32 in_uID, TUnk_ABDE80Objects& io_objects);
    // Sets m_uAllEntriesSwitch from the lower engine's fn_7100A9A040; on a change it marks the node and sets the voice
    // context's m_fStoppedValue to 101.0f (role unproven).
    void fn_7100ABCA60(bool in_bValue);
    // Asks every unflagged entry's effect (fn_7100ABC140) and marks the node when one answers true (role unproven).
    void fn_7100ABCC80();
    // Adds the entry of effect in_uIndex (unflagged key) and hands the index to fn_7100ABC680 (lower engine's
    // fn_7100A9A5E0 calls it; role unproven).
    void fn_7100ABC280(AkUInt8 in_uIndex);
    void fn_7100ABC680(AkUInt8 in_uIndex, bool in_bFlag);  // not written
    // The lower engine's fn_7100A9A140 calls fn_7100ABCAB0 on its node list's nodes; it forwards to fn_7100ABCAC0
    // (not written), which sets the value of the entry of effect in_uIndex (role unproven).
    void fn_7100ABCAB0(AkUInt8 in_uIndex, bool in_bValue);
    // Fills the effect list: room for one entry per output effect slot and one more, the flagged 0xFF entry, then an
    // entry per index of the output's list (the caller fn_7100ABF370 builds the node). AK_InsufficientMemory (52)
    // when that fails; a failed room or first entry empties the list (role inferred).
    AKRESULT fn_7100ABD600();
    void fn_7100ABCAC0(AkUInt8 in_uIndex, AkUInt16 in_uValue);
    // Rebuilds the effect chain from entry in_uStart: each entry from there links to itself and its effect is torn
    // down, then every item of entry in_uPrev's effect (the node's m_items for entry 0) is set up again through
    // fn_7100ABCE80 (role unproven).
    void fn_7100ABCD40(AkUInt32 in_uStart, AkUInt32 in_uPrev);
    // Sets up the effects from entry in_uStart on in_pInput, linking each running, not in-place, not bypassed one to
    // the last (m_uIndex of entry in_uPrev); an effect that fails is torn down and, unless in place, rebuilds the rest
    // through fn_7100ABCD40 (role unproven).
    void fn_7100ABCE80(AkUInt32 in_uPrev, AkUInt32 in_uStart, bool in_bObjectConfig, TUnk_ABBAA0Item* in_pInput);
    void fn_7100ABEC80(AkUInt32 in_uArg1, AkUInt32 in_uArg2, AkUInt64 in_uArg3, TUnk_AA0CC0Arg* in_pArg4,
                       AkUInt64 in_uArg5);

public:
    TUnk_E5F358List m_entries;  // +0xA0: the effects (the name is not the original's)
    // +0xB0: what slot 11 (fn_7100ABE140) hands out when the node has no input (the name is not the original's)
    AkChannelConfig m_channelConfig;

private:
    AkUInt8 pad_B4[4];

public:
    // +0xB8: the node's own items (entry 0's input in fn_7100ABCD40; TUnk_E5F5A8's destructor terms them; the name is
    // not the original's)
    TUnk_ABBAA0ItemList m_items;

private:
    AkUInt8 pad_C8[0x30];

public:
    TUnk_AC3DC0Owner m_owned;  // +0xF8 (role unproven; the name is not the original's)

private:
    AkUInt8 pad_100[0x28];

public:
    TUnk_AA0020 m_media;  // +0x128: the plug-in media of the mixer's contexts (the name is not the original's)

public:
    // +0x138: the node-wide switch fn_7100ABCA60 sets from the lower engine's fn_7100A9A040 (bus id, bool, game
    // object); the destructor's entry loop tests it next to each entry's own value (lead: the SDK's "bypass all
    // effects" of a bus; role unproven, the name is not the original's).
    AkUInt16 m_uAllEntriesSwitch;

private:
    AkUInt8 pad_13A[2];

public:
    // +0x13C: bit 1 is set when that switch or an entry's value changes (fn_7100ABCA60, fn_7100ABCAC0); the
    // destructor clears bits 0..1 (roles unproven, the names are not the original's).
    AkUInt8 m_bFlag0 : 1;
    AkUInt8 m_bSwitchChanged : 1;

private:
    AkUInt8 pad_13D[3];
};

// table lbl_7100E5F5A8+0x10: the concrete mixing node over TUnk_E5F358. The lower engine's nodes (g_lengineNodes:
// fn_7100A99BA0) and a device's m_pCaptureNode (fn_7100A3B4F0) are destroyed as it: its destructor fn_7100ABF7A0 is
// called directly (no table load), then pool 5 frees them. Slots and fields not recovered; the name is not the
// original's.
class TUnk_E5F5A8 final : public TUnk_E5F358 {
public:
    ~TUnk_E5F5A8() override;  // fn_7100ABF7A0 (not written)
};

#endif
