#ifndef UNIT_7100ACC4D0_H
#define UNIT_7100ACC4D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100ACAA40.h"
#include "unit_7100A02D00.h"  // TUnk_A04380
#include "unit_7100A5A300.h"  // TUnk_BufferPosInfo

class TUnk_E5BE80;  // the voice (unit_7100979E10.h)
class TUnk_9EB7D0;  // a loaded bank's slot (unit_71009CF7B0.h)

// TUnk_BufferPosInfo: unit_7100A5A300.h (the position repository keeps one per source).

// The data at TUnk_E5FD28::m_pAnalysis (the names are not the original's).
struct TUnk_AnalysisPoint {
    AkUInt32 m_uPosition;
    AkUInt16 m_uValue;
} __attribute__((packed));

struct TUnk_AnalysisData {
    // +0x0, +0x4: gains TUnk_E5F870::fn_7100ACA7C0 multiplies its make-up gain by: the first only when the voice's
    // m_bNormalizeLoudness is set, the second always (inferred the SDK's AnalysisData fLoudnessNormalizationGain and
    // fDownmixNormalizationGain; the names are not the original's).
    AkReal32 m_fLoudnessGain;
    AkReal32 m_fDownmixGain;
    AkUInt32 m_uNumPoints;
    AkReal32 m_fOffset;
    TUnk_AnalysisPoint m_aPoints[1];
};

// The pipeline state a source's slot 15 fills: a buffer whose uMaxFrames the caller sets, and a result at +0x2C
// (TUnk_E5FD28::fn_7100ACD4B0 builds one on its stack; inferred the SDK's AkVPLState). The names are not the
// original's.
struct TUnk_ACD4B0State : public TUnk_A04380 {
    TUnk_ACD4B0State() { Clear(); }
    AKRESULT result;  // +0x2C
};

// Every source node is a codec object: the codec factories (fn_7100A0D700's callbacks) answer IAkSoftwareCodec*,
// which TUnk_E5FD28::fn_7100ACD0F0 hands out as the node (no data, no slots of its own; inferred empty base).
class IAkSoftwareCodec {};

// Wwise (Audiokinetic) code of unit_7100ACC4D0 with no symbols, no RTTI. The names are not the original's.

// The root of the voice pipeline's source nodes (vtable lbl_7100E5FD28, constructor fn_7100ACD0C0 over the voice
// context it keeps at +0x18), a pipeline node (TUnk_ACADC0, whose slots 2, 9 and 10 it keeps). Every source class
// (tables lbl_7100E56E60, lbl_7100E5E160, lbl_7100E5EF18, lbl_7100E5F058, ...) shares its slots 19, 20, 21 and 32.
// A pure slot is named after its first overrider.
class TUnk_E5FD28 : public TUnk_ACADC0, public IAkSoftwareCodec {
public:
    TUnk_E5FD28(TUnk_E5BE80* in_pCtx);  // fn_7100ACD0C0
    // Makes the source node of in_pCtx: type 2 is the plug-in source TUnk_E5FE50 (0x110 bytes, pool 5); otherwise a
    // registered codec of in_uCodecKey (from 0x10000) builds it; null for type 0 (inferred the SDK's
    // CAkVPLSrcNode::Create; fn_7100AC9F80 calls it).
    static IAkSoftwareCodec* fn_7100ACD0F0(AkUInt32 in_eType, AkUInt32 in_uCodecKey, TUnk_E5BE80* in_pCtx);
    // Starts the voice for the source's duration (slot 17 once m_bIOReady, scaled by 2^(-pitch/1200)) and files it
    // with the playing-id registry and, when asked for, the position repository (inferred Start; not written).
    void fn_7100ACD1F0();
    // Stop / pause / resume: the voice's fn_7100A442B0 / A442D0 / A442F0, then the position repository's
    // fn_7100A5A720 / A5A560 (rate 0, in_fRate) when the voice registered for the play position (inferred
    // Stop / Pause / Resume).
    void fn_7100ACD340();
    void fn_7100ACD3A0();
    void fn_7100ACD400(AkReal32 in_fRate);
    // Once: an in-memory source (media kind 3) asks the bank manager for its media first, then slot 13 starts it on
    // the voice's data; m_bIOReady on AK_Success (inferred FetchStreamedData / PrefetchData).
    AKRESULT fn_7100ACD560();
    // Inline: TUnk_E5EF18's out-of-line destructor ends without calling it. D2 fn_7100ACADE0 (its one copy, in
    // unit_7100ACAA40), D0 fn_7100ACD600 (a trap: the class is abstract).
    virtual ~TUnk_E5FD28() {}
    // Slots 3, 5, 6, 24, 25 and 27 are inline: their one copy is in unit_7100AA8E90, which emits TUnk_E5EF18's
    // table (unit_7100990A50's TUnk_E56E60 overrides all six).
    void fn_7100AAE5A0() override {}
    virtual AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames);
    void fn_7100AAE5B0(AkUInt32 in_eBehavior) override {}
    AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) override { return AK_Success; }
    virtual AKRESULT fn_7100ACD470();
    virtual AkReal32 fn_7100993B60();  // reads a float at +0xA4 of the voice context
    virtual void fn_7100ACD490(TUnk_ACADC0* in_pInput);  // ignores it (a source has no input)
    // Slot 12: stops the source (slot 14), lets the frame ticker drop it and, unless in_eReason is 2, hands
    // in_eReason to the voice context's slot 18 and forgets the context (inferred the SDK's Term(AkCtxDestroyReason);
    // the grain codec passes 0).
    virtual void fn_7100ACD170(AkUInt32 in_eReason);
    // Slot 13: starts the source on in_pBuffer (in_uBufferSize bytes; the in-memory sources' media, the streamed
    // sources ignore both) and answers AK_Success when it can play (inferred the SDK's StartStream).
    virtual AKRESULT fn_7100AAEAD0(AkUInt8* in_pBuffer, AkUInt32 in_uBufferSize) = 0;
    virtual void fn_7100AADEB0() = 0;
    // Slot 15: fills io_state with up to io_state.uMaxFrames frames (inferred GetBuffer).
    virtual void fn_7100992120(TUnk_ACD4B0State& io_state) = 0;
    virtual AkUInt32 fn_7100ACD4A0();
    virtual AkReal32 fn_7100AAE050() = 0;  // slot 17
    virtual AKRESULT fn_7100AADEC0() = 0;  // slot 18
    // Slot 19: whether the source uses media of the loaded bank in_pSlot (TUnk_E5F870::fn_7100ACA400 asks both sources
    // after its effects' TUnk_E5EBB8::fn_7100AA0480 with the same slot); no source overrides it.
    virtual bool fn_7100993BB0(TUnk_9EB7D0* in_pSlot) { return false; }
    // Slot 20: whether the source uses in_pData (moving to it when in_bRelocate; TUnk_E5F870::fn_7100ACA500 asks both
    // sources after its effects' TUnk_E5EBB8::fn_7100AA0540 with the same arguments); no source overrides it.
    virtual bool fn_7100993BC0(const AkUInt8* in_pData, bool in_bRelocate) { return false; }
    virtual void fn_7100ACD5F0();
    virtual bool fn_7100993BD0() { return false; }
    // Slot 23: 4 when in_pOther's slot 22 answers true, else 1.
    virtual AkUInt32 fn_7100993BE0(TUnk_E5FD28* in_pOther) { return in_pOther->fn_7100993BD0() ? 4 : 1; }
    // Slot 24: TUnk_E5F058 answers true; slot 25 moves its read cursor by the distance between two media
    // addresses (inferred SupportMediaRelocation / RelocateMedia).
    virtual bool fn_7100AAE5D0() { return false; }
    virtual AKRESULT fn_7100AAE5E0(AkUInt8* in_pNewMedia, AkUInt8* in_pOldMedia) { return AK_NotImplemented; }
    virtual bool fn_7100993C10() { return false; }
    virtual bool fn_7100AAE5F0() { return m_pAnalysis != 0; }
    virtual AKRESULT fn_7100AAF6A0() = 0;  // slot 28
    // Slot 29: 0 here; TUnk_E5EF18's interpolates its analysis value in_uBackFrames before the current sample.
    virtual AkReal32 fn_7100ACD610(AkUInt32 in_uBackFrames);
    virtual AkUInt32 fn_7100993C20() { return 0; }
    virtual AkUInt32 fn_7100993C30() { return fn_7100993C20() == 1; }
    virtual AkUInt32 fn_7100993C60() { return 3; }
    // Slot 33: TUnk_E5F870::fn_7100ACA140 passes whether a next source is queued to the first source and false to
    // the second; TUnk_E5E160's override (fn_7100A84F50) hands the flag on (bit 0 of w1; role unproven).
    virtual void fn_7100993C70(bool in_bHasNext) {}
    // Slot 34 fills the position information (current sample, rate 1.0, total samples, sample rate).
    virtual void fn_7100AAE550(TUnk_BufferPosInfo& out_info) = 0;

    // +0x10: points with a count at +0x8, a float at +0xC and 6-byte (position, 16-bit value) entries from +0x10
    // (TUnk_E5EF18's fn_7100AAE0E0 interpolates them; inferred Wwise analysis data / envelope). The name is not the
    // original's.
    TUnk_AnalysisData* m_pAnalysis;
    // +0x18: the voice the node plays (the constructor's argument; the source plug-in node reads its playing id at
    // +0x270, loop count at +0x300 and priority at +0x308) (the name is not the original's)
    TUnk_E5BE80* m_pCtx;
    // +0x20 flags (the names are not the original's).
    // Bit 0: the source's data is ready (fn_7100ACD560 sets it once slot 13 answers AK_Success; inferred the SDK's
    // m_bIOReady; the name is not the original's).
    AkUInt8 m_bIOReady : 1;
    // Bit 1: wait for the stream's buffering before playing (the streamed sources copy the voice's
    // m_bWaitBuffering when they place their stream, fn_7100992BB0 tests it; role unproven).
    AkUInt8 m_bWaitBuffering : 1;
    // Bit 2: cleared with bits 0 and 1 by the constructor (role unproven; the name is not the original's).
    AkUInt8 m_bFlag2 : 1;
    AkUInt8 pad_20_3 : 5;
};

#endif
