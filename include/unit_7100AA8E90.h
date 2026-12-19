#ifndef UNIT_7100AA8E90_H
#define UNIT_7100AA8E90_H

#include "unit_7100ACC4D0.h"
#include "AkAudiolib/Common/TUnk_A28B20.h"
#include "AK/SoundEngine/unit_7100B66060.h"
#include "unit_7100979E10.h"
#include "unit_710096A780.h"
#include "unit_7100A70AE0.h"

#include <string.h>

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

    // The voice's source offset in samples of this source (from its frame offset or its time fraction, folded into
    // the loop when it lies past the loop's end; sets the loop count). Inferred SDK GetSourceOffset; called by the
    // streamed sources' seeks.
    AkUInt32 fn_7100AAE370();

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

// The analysis data a file parser finds in a source's media (inferred SDK AkFileParser::AnalysisDataChunk; the names
// are not the original's).
struct TUnk_AnalysisDataChunk {
    AkUInt32 m_uDataSize;
    TUnk_AnalysisData* m_pData;
};

// A streamed source base (vtable lbl_7100E5F058, constructor fn_7100AAE630, D2 fn_7100AAE690, D0 fn_7100AAE700).
// Abstract: slots 15, 38 and 39 stay pure. It adds slots 38..42. Its streamed data is read through +0x68/+0x70.
class TUnk_E5F058 : public TUnk_E5EF18 {
public:
    TUnk_E5F058(TUnk_E5BE80* in_pCtx);
    virtual ~TUnk_E5F058();
    void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;                                 // fn_7100AAF200
    AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) override;  // fn_7100AAF350
    AKRESULT fn_7100AAEAD0(AkUInt8* in_pBuffer, AkUInt32 in_uBufferSize) override;
    // Destroys the stream, then runs TUnk_E5EF18's (frees the cues).
    void fn_7100AADEB0() override;      // fn_7100AAEBF0
    AKRESULT fn_7100AADEC0() override;  // fn_7100AAEC40
    bool fn_7100AAE5D0() override;      // fn_7100AAEB00: true
    AKRESULT fn_7100AAE5E0(AkUInt8* in_pNewMedia, AkUInt8* in_pOldMedia) override;  // fn_7100AAEB10
    bool fn_7100AAE5F0() override;  // fn_7100AAEB70: analysis data set and not owned
    AKRESULT fn_7100AAF6A0() override;
    virtual void fn_7100992F80() = 0;
    // Slot 39: the stream offset of a source offset (out_uStreamOffset), adjusting io_uOffset to the sample it
    // lands on (fn_7100AAF4C0's seek).
    virtual AKRESULT fn_7100993200(AkUInt32 in_uSourceOffset, AkUInt32& io_uOffset, AkUInt64& out_uStreamOffset) = 0;
    // Slot 40: takes a stream buffer (in_bPrefetch: prefetched media): the cursor and offsets move to it, the bytes past
    // the data's or loop's end are dropped; at the loop's end the stream goes back to the loop start.
    virtual AKRESULT fn_7100AAEE20(AkUInt8* in_pBuffer, bool in_bPrefetch);
    // Slot 41: places the stream for a source offset (in samples); out_uOffset gets the sample the stream starts at
    // (TUnk_E56E60's: the smaller of the offset and the total).
    virtual AKRESULT fn_7100AAF4C0(AkUInt32 in_uSourceOffset, AkUInt32& out_uOffset);
    // Slot 42: run once the stream is set up and started (fn_7100AAE710).
    virtual AKRESULT fn_7100AAEF60();

    // Moves the stream to the voice's source offset (fn_7100AAE370 through slot 41), keeps what is left of the offset
    // in the voice and marks the voice's offsets as used; AK_Fail if slot 41 fails.
    AKRESULT fn_7100AAF170();
    // Sets up and starts the stream once (in_settings: buffer constraints), then slot 42 and fn_7100992BB0
    // (inferred SDK StartStream).
    AKRESULT fn_7100AAE710(const TUnk_AutoStmBufSettings& in_settings);
    // Creates the stream (from the voice's source, or over in-memory media when the source is one); in_bSyncOpen
    // unproven.
    AKRESULT fn_7100AAE800(const TUnk_AutoStmBufSettings& in_settings, bool in_bSyncOpen);
    // Takes the voice's prefetched media when there is one (out_bPrefetched set); AK_Success unless a slot fails.
    AKRESULT fn_7100AAE990(bool& out_bPrefetched);
    // Answers whether enough is buffered (AK_FormatNotReady while the stream is filling) and reports the
    // buffering. Its one copy is in unit_7100990A50 (a placeholder; called by fn_7100AAE710 and
    // TUnk_E56E60::fn_7100AAEAD0).
    AKRESULT fn_7100992BB0();
    // Keeps the media's analysis data: in place when the media is not this object's (bit 4 of +0x9A), else a pool-5
    // copy; AK_InsufficientMemory without memory.
    AKRESULT fn_7100AAF760(const TUnk_AnalysisDataChunk& in_chunk);
    // Gets the stream's next buffer (with the voice's priority set in its heuristics) and hands it to slot 40;
    // AK_DataReady, the stream's answer, or AK_Fail for an empty buffer.
    AKRESULT fn_7100AAED30();
    // Sets the stream's heuristics loop range for the voice's loop count, clears the end and looped flags and takes
    // the voice's buffering wait flag.
    void fn_7100AAF5D0();
    // Moves the stream to in_uOffset (from its start) and keeps it as the block offset; AK_Fail if the stream refuses.
    AKRESULT fn_7100AAEB90(AkUInt64 in_uOffset);
    // Fills the loop range of the stream's heuristics: the loop offsets when looping, else none.
    void fn_7100AAF680(bool in_bLooping, TUnk_AutoStmHeuristics& out_heuristics);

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

// One channel's memory of a TUnk_BiquadPair table (16 bytes; inferred: a biquad's two inputs and two outputs; the name
// is not the original's).
struct TUnk_BiquadMemories {
    AkReal32 m_fMem[4];  // role unproven
};

// The pool-6 block of a TUnk_AAF810 (0x38 bytes, then 32 bytes per channel): two coefficient sets, then the two
// per-channel memory tables that follow the block. Inferred: an LPF/HPF biquad pair (the name is not the original's).
struct TUnk_BiquadPair {
    // A cleared block from pool 6 (16-aligned) for in_uNumChannels channels with its two tables set up, or NULL.
    static TUnk_BiquadPair* Create(AkUInt32 in_uNumChannels) {
        size_t uTableSize = in_uNumChannels * sizeof(TUnk_BiquadMemories);
        size_t uSize = sizeof(TUnk_BiquadPair) + in_uNumChannels * 2 * sizeof(TUnk_BiquadMemories);
        TUnk_BiquadPair* pFilter = static_cast<TUnk_BiquadPair*>(fn_710096C380(6, uSize, 16));
        if (pFilter) {
            memset(pFilter, 0, uSize);
            pFilter->m_pMemoriesA = reinterpret_cast<TUnk_BiquadMemories*>(pFilter + 1);
            pFilter->m_pMemoriesB =
                reinterpret_cast<TUnk_BiquadMemories*>(reinterpret_cast<AkUInt8*>(pFilter->m_pMemoriesA) + uTableSize);
        }
        return pFilter;
    }

    AkReal32 m_fCoefs[10];                  // +0x0 (role unproven; the name is not the original's)
    TUnk_BiquadMemories* m_pMemoriesA;      // +0x28: the first table, right after the block (the name is not the original's)
    TUnk_BiquadMemories* m_pMemoriesB;      // +0x30: the second table (the name is not the original's)
};

// One filter's parameters of a TUnk_AAF810 (12 bytes; the names are not the original's, roles unproven).
struct TUnk_FilterParams {
    // Assignments copy 10 bytes (no tail padding): the type has a constructor (not a POD).
    TUnk_FilterParams() { Reset(); }
    void Reset() {
        m_fCurrent = 0;
        m_fTarget = 0;
        m_uSteps = 0;
        m_bBypass = true;
        m_bReset = true;
        m_bFlag2 = true;
        m_bFlag3 = true;
    }

    AkReal32 m_fCurrent;
    AkReal32 m_fTarget;
    AkUInt8 m_uSteps;
    AkUInt8 m_bBypass : 1;  // bits 0..3 set by the constructor and fn_7100AAF820
    AkUInt8 m_bReset : 1;   // bit 1: set by fn_7100AAFA60
    AkUInt8 m_bFlag2 : 1;
    AkUInt8 m_bFlag3 : 1;
};

// A 0x28-byte filter state the node lbl_7100E5F988 keeps at +0x10 (constructor fn_7100AAF7E0, called by node
// constructors on their members; empty out-of-line destructor fn_7100AAF810). Inferred: the SDK's LPF/HPF source
// filter state. The name is not the original's.
class TUnk_AAF810 {
public:
    TUnk_AAF810();
    ~TUnk_AAF810();
    // Sets up for a channel configuration: both parameter sets reset, a cleared block from pool 6 (16-aligned);
    // AK_Success, or AK_Fail without memory.
    AKRESULT fn_7100AAF820(AkChannelConfig in_config);
    // Gives the block back to pool 6.
    void fn_7100AAF8E0();
    // Takes over in_other's block and parameters (in_other loses its block).
    void fn_7100AAF910(TUnk_AAF810& in_other);
    // Gives the block back, then fn_7100AAF820.
    AKRESULT fn_7100AAF980(AkChannelConfig in_config);
    // Sets bit 1 of both parameter sets' flags and clears both memory tables.
    void fn_7100AAFA60();

    AkChannelConfig m_config;        // +0x0 (the name is not the original's)
    TUnk_FilterParams m_paramsA;     // +0x4 (the name is not the original's)
    TUnk_FilterParams m_paramsB;     // +0x10 (the name is not the original's)
    TUnk_BiquadPair* m_pFilter;      // +0x20: from pool 6 (the name is not the original's)
};

struct TUnk_E5F870State;  // unit_7100ABA820.h
// Processes in_uNumVoices voices' pass-through filter states (in_ppFilters, TUnk_E5F870::m_passThrough.m_state) with
// their voice states (in_ppStates; in_ppAltStates replaces them when not null): the lower engine's fn_7100A9DD20 (the
// "CAkLEngine::PostRunVpls" job's work) passes null there (role unproven).
void fn_7100AB46C0(AkUInt32 in_uNumVoices, TUnk_AAF810** in_ppFilters, TUnk_E5F870State** in_ppAltStates,
                   TUnk_E5F870State** in_ppStates);

// A 0x70-byte resampler state the node lbl_7100E5F9F8 keeps at +0x10 (constructor fn_7100AA8F40, called by the node's
// inline constructor on +0x10 right after the node's table; empty out-of-line destructor fn_7100AA8F70). Inferred SDK
// CAkResampler (the name is not the original's).
class TUnk_AA8F70;

// A pitch routine of the table s_pitchFuncs: input and output buffers, the frames wanted, the state (inferred SDK
// pitch DSP functions; the name is not the original's).
typedef AKRESULT (*TUnk_PitchFunc)(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                                   TUnk_AA8F70* io_pState);

class TUnk_AA8F70 {
public:
    TUnk_AA8F70();
    ~TUnk_AA8F70();
    // Fills the pitch routine table of unit_7100AA8E90.cpp (inferred SDK InitDSPFunctTable).
    static void fn_7100AA8E90();
    // The rate of the last pitch: the current frame skip (16.16) over the conversion ratio (inferred GetLastRate).
    AkReal32 fn_7100AA8F80();
    // Sets up for a format: channel tables from pool 5 above 8 channels, the channel index function by the
    // configuration type; AK_Success, AK_Fail for a format without a pitch routine, AK_InsufficientMemory.
    AKRESULT fn_7100AA9520(const AkAudioFormat& in_format, AkUInt32 in_uSampleRate);
    // Refills the channel index table with in_pfnIndex for each channel of in_config.
    void fn_7100AA9820(const AkChannelConfig& in_config, TUnk_ChannelIndexFunc in_pfnIndex);
    // Runs the pitch routine of the mode and format until the input is empty or the output has the frames wanted;
    // AK_NoMoreData without input (inferred Execute).
    AKRESULT fn_7100AA98A0(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut);
    // Clears both frame offsets (inferred SDK CAkResampler::ResetOffsets); called by the resampling node when it
    // drops its input buffer.
    void fn_7100AA9960();
    // Frees the channel tables it allocated, clears the offsets (inferred Term).
    void fn_7100AA9970();
    // Sets the pitch in cents: frame skip 2^(cents/1200) * conversion ratio in 16.16, no ramp (inferred SetPitch).
    void fn_7100AA99C0(AkReal32 in_fPitch);
    // Sets the pitch in cents for the format, interpolating from the last one when in_bInterpolate (the resampling
    // node's slot-16 role fn_7100ACAF40 passes its input's rate and the voice's !(+0x306 & 0x70); inferred the SDK's
    // SetPitch(AkReal32, bool)).
    void fn_7100AA9380(AkReal32 in_fPitch, bool in_bInterpolate);
    // Sets the pitch up from a format and rate (x2 is not read; fn_7100ACB950 passes its output buffer). Role unproven.
    void fn_7100AA8FA0(AkReal32 in_fPitch, const AkAudioFormat* in_pFormat, AkAudioBuffer* in_pBuffer,
                       AkUInt32 in_uSampleRate);

    // +0x0: the last input values of up to 8 channels (floats or 16-bit, by the format), used in place; above 8
    // channels m_pfLastValues points at a pool block instead (the names are not the original's).
    union {
        AkReal32 m_fLastValues[8];
        AkInt16 m_iLastValues[16];
    };
    union {
        AkReal32* m_pfLastValues;
        AkInt16* m_piLastValues;
    };
    // +0x28/+0x2C: the input and output frame offsets; the node clears the output one when it releases its output
    // buffer (inferred SDK uInFrameOffset/uOutFrameOffset; the names are not the original's).
    AkUInt32 m_uInFrameOffset;
    AkUInt32 m_uOutFrameOffset;
    // +0x30..+0x44 (16.16 fixed point; the names are not the original's): the position, the current and target frame
    // skips, the ramp count (1024 = no ramp), the ramp step (engine rate / source rate), the frames wanted.
    AkUInt32 m_uFloatIndex;
    AkUInt32 m_uCurrentFrameSkip;
    AkUInt32 m_uTargetFrameSkip;
    AkUInt32 m_uInterpolationRampCount;
    AkUInt32 m_uInterpolationRampInc;
    AkUInt32 m_uRequestedFrames;
    AkUInt8 m_channelMap[8];  // +0x48: the channel index table of up to 8 channels (the name is not the original's)
    AkUInt8* m_pChannelMap;   // +0x50: m_channelMap, or a pool block above 8 channels (the name is not the original's)
    bool m_bAllocated;        // +0x58: the tables are pool blocks (the name is not the original's)
    AkUInt8 pad_59[7];
    AkUInt32 m_ePitchMode;              // +0x60: row of s_pitchFuncs; 2 ramps to 1 (the name is not the original's)
    AkReal32 m_fSampleRateConvertRatio; // +0x64: source rate / output rate (the name is not the original's)
    AkReal32 m_fLastPitch;              // +0x68: cents (the name is not the original's)
    AkUInt8 m_uDSPIndex;                // +0x6C: column of s_pitchFuncs, 0xFF none (the name is not the original's)
    AkUInt8 m_uNumChannels;             // +0x6D (the name is not the original's)
    bool m_bFirstSetPitch;              // +0x6E: the next pitch is set even if unchanged (the name is not the original's)
};

// The pitch routines of TUnk_AA8F70::s_pitchFuncs ([mode, format] as fn_7100AA8E90 fills it; not written yet).
AKRESULT fn_7100AAA3C0(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [0, 0]
AKRESULT fn_7100AAA580(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [0, 1]
AKRESULT fn_7100AAA820(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [0, 2]
AKRESULT fn_7100AA9A80(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [0, 3..5]
AKRESULT fn_7100AAB040(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [1, 0]
AKRESULT fn_7100AAB4C0(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [1, 1]
AKRESULT fn_7100AAB900(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [1, 2]
AKRESULT fn_7100AAC3A0(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [1, 3]
AKRESULT fn_7100AAC6C0(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [1, 4]
AKRESULT fn_7100AACA80(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [1, 5]
AKRESULT fn_7100AAD5A0(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [2, 0]
AKRESULT fn_7100AAD7A0(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [2, 1]
AKRESULT fn_7100AA9CA0(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [2, 2]
AKRESULT fn_7100AADA20(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [2, 3]
AKRESULT fn_7100AADC00(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [2, 4]
AKRESULT fn_7100AAA040(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut, AkUInt32 in_uRequestedFrames,
                     TUnk_AA8F70* io_pState);  // [2, 5]

// table 0x7100E5F1C0: the ADPCM file codec (wFormatTag 2, 64 samples a block; constructor fn_7100AB73E0, called by the
// codec factory fn_7100AB7B20); 0x30 bytes from pool 5. Its complete destructor is a shared empty copy (fn_7100A85F70).
// The name is not the original's; role names below are not the original's either.
class TUnk_E5F1C0 : public SourceCodec {
public:
    TUnk_E5F1C0();
    bool fn_7100991E50() override;      // slot 3: true
    void fn_7100990E60() override;      // slot 4: gives both buffers back
    bool fn_7100991E60() override;      // slot 5: true
    void fn_7100991E70(TUnk_A867D0* io_pStream) override;  // slot 7: empty
    void fn_7100991E80() override;      // slot 8: gives both buffers back
    AKRESULT fn_7100991F00() override;  // slot 9: AK_Success
    AKRESULT fn_71009910C0(AkUInt32 in_uSample, TUnk_CodecSeekPos* out_pPos) override;  // slot 10: the block start
    // slot 11: gives the block buffer back
    SourceCodecResult fn_7100991170(TUnk_A867D0* io_pStream, TUnk_CodecSeekPos* in_pPos, AkUInt32 in_uLength,
                                    AkUInt16 in_uLoopCount) override;
    void fn_71009912D0(TUnk_A86010* io_pPosition) override;  // slot 12: empty
    AKRESULT fn_7100991F10(SourceCodec* in_pOther) override;  // slot 13: AK_Success
    // Slot 2 (fn_7100AB7400: reads the format, answers an AKRESULT; the base's signature lacks its two arguments)
    // and slot 6 (fn_7100AB7600: decodes) are not written. Declared after slot 3 so that slot 3 stays the key
    // function (the table and the deleting destructor are this unit's).
    void fn_7100990AC0() override;
    SourceCodecResult fn_7100990EE0(TUnk_A867D0* io_pStream, AkUInt16 in_uMaxFrames, TUnk_A84D60Output* io_pOutput) override;

    // Gives one pool-5 buffer back (inline in slots 4, 8 and 11).
    static void freeBuffer(AkUInt8*& io_pBuffer, AkUInt32& io_uSize) {
        if (io_pBuffer) {
            fn_710096C3B0(5, io_pBuffer);
            io_pBuffer = 0;
            io_uSize = 0;
        }
    }

private:
    AkUInt8* m_pBlock;          // +0x8: a block gathered across stream buffers (memcpy target in slot 6)
    AkUInt32 m_uBlockFill;      // +0x10: bytes gathered in m_pBlock
    AkUInt8* m_pDecoded;        // +0x18: decoded samples
    AkUInt32 m_uDecodedSize;    // +0x20
    AkUInt16 m_uBlockAlign;     // +0x24: bytes a block (from the format)
    AkUInt16 m_uBlockSamples;   // +0x26: samples a block (64)
    AkUInt16 m_uFormatTag;      // +0x28: 2 selects fn_7100AB7B60 / fn_7100AB7BA0
    AkUInt16 m_uLoopEndPad;     // +0x2A: set by slot 2 from the loop end (role unproven)
    AkUInt16 m_uLoopStartPad;   // +0x2C: set by slot 2 (role unproven)
    AkUInt16 m_uTrailSamples;   // +0x2E: block samples past the data's end (role unproven)
};

#endif
