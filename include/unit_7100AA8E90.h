#ifndef UNIT_7100AA8E90_H
#define UNIT_7100AA8E90_H

#include "unit_7100ACC4D0.h"
#include "AkAudiolib/Common/TUnk_A28B20.h"
#include "AK/SoundEngine/unit_7100B66060.h"
#include "unit_7100979E10.h"

// Wwise (Audiokinetic) code of unit_7100AA8E90 with no symbols, no RTTI. The names are not the original's.

// A source node base (vtable lbl_7100E5EF18, constructor fn_7100AADE10 over the voice context, D2 fn_7100AADE80, D0
// fn_7100AADEA0). Abstract: slots 13, 15 and 28 stay pure. It adds slots 35..37. Its slots match Wwise's
// CAkSrcBaseEx (inferred: TimeSkip, OnLoopComplete, GetDuration; the names stay placeholders). Its code ends at
// fn_7100AAE600 (one translation unit; TUnk_E5F058's starts at fn_7100AAE630).
class TUnk_E5EF18 : public TUnk_E5FD28 {
public:
    TUnk_E5EF18(TUnk_E5BE80* in_pCtx);
    virtual ~TUnk_E5EF18();
    AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) override;  // fn_7100AADEE0
    AKRESULT fn_7100ACD470() override;                     // fn_7100AADFD0
    // Frees the cues.
    void fn_7100AADEB0() override;
    AkUInt32 fn_7100ACD4A0() override;  // fn_7100AADED0: 0
    AkReal32 fn_7100AAE050() override;
    // Resets the loop count to 1.
    AKRESULT fn_7100AADEC0() override;
    AkReal32 fn_7100ACD610(AkUInt32 in_uBackFrames) override;  // fn_7100AAE0E0
    void fn_7100AAE550(TUnk_BufferPosInfo& out_info) override;
    virtual void fn_7100993C80() { m_uLoopCount = 0; }
    // Slot 36: the voice context's 32-bit value at +0x2A0 (a sample rate: slot 17 divides by it).
    virtual AkUInt32 fn_7100AAE040();
    // Slot 37: counts a loop down (to 1), answers AK_NoMoreData at the end, else AK_DataReady. Inline: its copy
    // follows the root's inline slots this unit emits.
    virtual AKRESULT fn_7100AAE600(bool in_bEnd) {
        if (m_uLoopCount > 1) {
            m_uLoopCount--;
        }
        return in_bEnd ? AK_NoMoreData : AK_DataReady;
    }

    AkUInt32 m_uTotalSamples;  // +0x24 (the name is not the original's)
    AkUInt32 m_uCurSample;     // +0x28 (the name is not the original's)
    // +0x30/+0x38: size and offset of the data (TUnk_E56E60 compares stream offsets with their sum; the names are
    // not the original's).
    AkUInt64 m_uDataSize;
    AkUInt64 m_uDataOffset;
    AkUInt32 m_uLoopStart;  // +0x40: sample slot 4 goes back to (the name is not the original's)
    AkUInt32 m_uLoopEnd;    // +0x44: last sample of the loop (the name is not the original's)
    TUnk_A28B20 m_cues;     // +0x48 (the name is not the original's)
    AkUInt32 m_uLastPoint;  // +0x58: the analysis point slot 29 found last (the name is not the original's)
    // +0x5C: the voice context's 16-bit value at +0x300, 1 without a context; slot 35 clears it. Inferred: the loop
    // count (the name is not the original's).
    AkUInt16 m_uLoopCount;
};

// A streamed source base (vtable lbl_7100E5F058, constructor fn_7100AAE630, D2 fn_7100AAE690, D0 fn_7100AAE700).
// Abstract: slots 15, 38 and 39 stay pure. It adds slots 38..42. Its streamed data is read through +0x68/+0x70.
class TUnk_E5F058 : public TUnk_E5EF18 {
public:
    TUnk_E5F058(TUnk_E5BE80* in_pCtx);
    virtual ~TUnk_E5F058();
    void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;                                 // fn_7100AAF200
    AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) override;  // fn_7100AAF350
    void fn_7100AAEAD0() override;
    // Destroys the stream, then runs TUnk_E5EF18's (frees the cues).
    void fn_7100AADEB0() override;      // fn_7100AAEBF0
    AKRESULT fn_7100AADEC0() override;  // fn_7100AAEC40
    bool fn_7100AAE5D0() override;      // fn_7100AAEB00: true
    AKRESULT fn_7100AAE5E0(AkUInt8* in_pNewMedia, AkUInt8* in_pOldMedia) override;  // fn_7100AAEB10
    bool fn_7100AAE5F0() override;  // fn_7100AAEB70: analysis data set and not owned
    AKRESULT fn_7100AAF6A0() override;
    virtual void fn_7100992F80() = 0;
    virtual bool fn_7100993200() = 0;
    virtual void fn_7100AAEE20();
    virtual void fn_7100AAF4C0();
    virtual void fn_7100AAEF60();

    AKRESULT fn_7100AAF170();

    TUnk_E61678* m_pStream;   // +0x60: an automatic stream (the name is not the original's)
    AkUInt8* m_pReadCursor;   // +0x68: advanced by what a read takes (the name is not the original's)
    AkUInt32 m_uBytesLeft;    // +0x70: bytes left at the cursor (the name is not the original's)
    AkUInt64 m_uReadOffset;   // +0x78: advanced by what a read takes (the name is not the original's)
    AkUInt64 m_uBlockOffset;  // +0x80: stream offset of the block (the name is not the original's)
    // +0x88/+0x90: the loop's start and end offsets in the stream (given to the stream's heuristics when looping;
    // the names are not the original's).
    AkUInt64 m_uLoopStartOffset;
    AkUInt64 m_uLoopEndOffset;
    AkUInt16 m_uStreamLoopCount;  // +0x98: the loop count when streaming started (the name is not the original's)
    // +0x9A flags (the constructor clears bits 0..6; the names are not the original's).
    AkUInt8 m_bEndReached : 1;    // bit 0: the data's end was read
    AkUInt8 m_bSkipRelease : 1;   // bit 1: the stream buffer is not released before a seek
    AkUInt8 m_bFlag2 : 1;         // bit 2
    AkUInt8 m_bPrefetch : 1;      // bit 3: the cursor reads prefetched media
    AkUInt8 m_bNotOwned : 1;      // bit 4: m_pAnalysis is not this object's
    AkUInt8 m_bMemoryStream : 1;  // bit 5: the stream manager relocates the stream with the media
    AkUInt8 m_bLooped : 1;        // bit 6
    AkUInt8 m_bFlag7 : 1;         // bit 7
};

// A 0x28-byte state the node lbl_7100E5F988 keeps at +0x10 (empty out-of-line destructor fn_7100AAF810). The name is
// not the original's.
class TUnk_AAF810 {
public:
    ~TUnk_AAF810();
    // Sets bit 1 of the bytes +0xD and +0x19 and clears the two tables of the object at +0x20 (16 bytes per count in
    // byte +0x0).
    void fn_7100AAFA60();

    AkUInt8 pad_0[0x28];
};

// A 0x70-byte resampler state the node lbl_7100E5F9F8 keeps at +0x10 (empty out-of-line destructor fn_7100AA8F70).
// The name is not the original's.
class TUnk_AA8F70 {
public:
    ~TUnk_AA8F70();
    // Sets up for a format: channel tables from pool 5 above 8 channels, the channel index function by the
    // configuration type; AK_Success, 2 (inferred AK_Fail) above 5 or 0x34 (inferred AK_InsufficientMemory).
    AKRESULT fn_7100AA9520(const AkAudioFormat& in_format, AkUInt32 in_uSampleRate);
    // Refills the channel index table with in_pfnIndex for each channel of in_config.
    void fn_7100AA9820(const AkChannelConfig& in_config, TUnk_ChannelIndexFunc in_pfnIndex);
    // Clears both frame offsets (inferred SDK CAkResampler::ResetOffsets); called by the resampling node when it
    // drops its input buffer.
    void fn_7100AA9960();

    AkUInt8 pad_0[0x28];
    // +0x28/+0x2C: the input and output frame offsets; the node clears the output one when it releases its output
    // buffer (inferred SDK uInFrameOffset/uOutFrameOffset; the names are not the original's).
    AkUInt32 m_uInFrameOffset;
    AkUInt32 m_uOutFrameOffset;
    AkUInt8 pad_30[0x40];
};

#endif
