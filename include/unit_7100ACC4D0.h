#ifndef UNIT_7100ACC4D0_H
#define UNIT_7100ACC4D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100ACAA40.h"

class TUnk_E5BE80;  // the voice (unit_7100979E10.h)

// Position information of a pipeline buffer (inferred Wwise AkBufferPosInformation; the names are not the
// original's).
struct TUnk_BufferPosInfo {
    AkUInt32 m_uStartPos;
    AkReal32 m_fLastRate;
    AkUInt32 m_uFileEnd;
    AkUInt32 m_uSampleRate;
};

// The data at TUnk_E5FD28::m_pAnalysis (the names are not the original's).
struct TUnk_AnalysisPoint {
    AkUInt32 m_uPosition;
    AkUInt16 m_uValue;
} __attribute__((packed));

struct TUnk_AnalysisData {
    AkUInt8 pad_0[0x8];
    AkUInt32 m_uNumPoints;
    AkReal32 m_fOffset;
    TUnk_AnalysisPoint m_aPoints[1];
};

// Wwise (Audiokinetic) code of unit_7100ACC4D0 with no symbols, no RTTI. The names are not the original's.

// The root of the voice pipeline's source nodes (vtable lbl_7100E5FD28, constructor fn_7100ACD0C0 over the voice
// context it keeps at +0x18), a pipeline node (TUnk_ACADC0, whose slots 2, 9 and 10 it keeps). Every source class
// (tables lbl_7100E56E60, lbl_7100E5E160, lbl_7100E5EF18, lbl_7100E5F058, ...) shares its slots 19, 20, 21 and 32.
// A pure slot is named after its first overrider.
class TUnk_E5FD28 : public TUnk_ACADC0 {
public:
    TUnk_E5FD28(TUnk_E5BE80* in_pCtx);  // fn_7100ACD0C0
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
    virtual void fn_7100992120() = 0;
    virtual AkUInt32 fn_7100ACD4A0();
    virtual AkReal32 fn_7100AAE050() = 0;  // slot 17
    virtual AKRESULT fn_7100AADEC0() = 0;  // slot 18
    virtual bool fn_7100993BB0() { return false; }
    virtual bool fn_7100993BC0() { return false; }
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
    virtual void fn_7100993C70() {}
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
    AkUInt8 pad_20_0 : 1;
    // Bit 1: wait for the stream's buffering before playing (the streamed sources copy the voice's
    // m_bWaitBuffering when they place their stream, fn_7100992BB0 tests it; role unproven).
    AkUInt8 m_bWaitBuffering : 1;
    AkUInt8 pad_20_2 : 6;
};

#endif
