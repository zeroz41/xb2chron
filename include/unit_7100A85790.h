#ifndef UNIT_7100A85790_H
#define UNIT_7100A85790_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "unit_7100ACC4D0.h"  // TUnk_BufferPosInfo, TUnk_AnalysisData
#include "unit_7100A867D0.h"  // TUnk_A867D0

// Wwise (Audiokinetic) code of unit_7100A85790 with no symbols, no RTTI. The names are not the original's.

// A table of 16-bit entries from pool 5 (0x18 bytes): the Opus decoders keep their frame sizes in it (TUnk_E56D98's
// +0x48, TUnk_AD1A60's +0xA8). Role name after its release function, not the original's.
class TUnk_A86360 {
public:
    // Copies in_uCount entries from in_pEntries into a block from pool 5 (AK_InsufficientMemory without one).
    AKRESULT fn_7100A862D0(AkUInt32 in_uCount, const AkUInt16* in_pEntries, AkUInt16 in_uFramesPerEntry);
    void fn_7100A86360();
    AkUInt16 fn_7100A863A0(AkUInt32 in_uIndex);  // the entry at in_uIndex
    // The sum of the first in_uCount entries, 0 for none (the Opus decoders' slot 10 turns a frame number into a byte
    // offset with it, role inferred).
    AkUInt32 fn_7100A863C0(AkUInt32 in_uCount);

    AkUInt32 m_uSize;    // the entries (the name is not the original's)
    AkUInt16* m_pData;   // +0x8 (the name is not the original's)
    // +0x10: the hardware Opus decoder passes 960 (an Opus frame's samples at 48 kHz; role inferred, the name is not
    // the original's).
    AkUInt16 m_uFramesPerEntry;
};

// The decode position of a TUnk_E5E160 source (its +0x24, 0x1C bytes; role name after its first function, not the
// original's). TUnk_E56D98's slot 12 reads the 16-bit value at +0x14 (a33 notes).
class TUnk_A86010 {
public:
    AkReal32 fn_7100A86010(AkUInt16 in_uLoopCount);  // the duration for a loop count (role unproven)
    TUnk_BufferPosInfo fn_7100A86070(AkReal32 in_fRate);  // the position information for a rate
    // Advances by in_uFrames: back to the loop start past the loop end (counting the loop down unless it is 0,
    // infinite), AK_NoMoreData at the end of the last loop, else AK_DataReady (AK_NoDataReady for no frames).
    AKRESULT fn_7100A86090(AkUInt32 in_uFrames, bool& out_bLooped);
    // The position and loop count left for a position in_uPos counted as if the loop were unrolled (called by
    // TUnk_E5E160::fn_7100A849A0 with m_uLoopStart / m_uLoopEnd; role unproven).
    static void fn_7100A86100(AkUInt32 in_uPos, AkUInt32 in_uLoopStart, AkUInt32 in_uLoopEnd, AkUInt16 in_uLoopCount,
                              AkUInt32* out_puPos, AkUInt16* out_puLoopCount);

    // Roles from fn_7100A86010 / fn_7100A86070 / fn_7100A86090; the names are not the original's.
    AkUInt32 m_uSampleRate;    // +0x0: the duration's divisor, TUnk_BufferPosInfo::m_uSampleRate
    AkUInt32 m_uCurSample;     // +0x4: the current sample
    AkUInt32 m_uTotalSamples;  // +0x8: the end of the data (TUnk_BufferPosInfo::m_uFileEnd)
    AkUInt32 m_uLoopStart;     // +0xC: where fn_7100A86090 goes back to
    AkUInt32 m_uLoopEnd;       // +0x10: the last sample of the loop
    // +0x14: the loops left (fn_7100A86090 counts it down, 1 is the last loop, 0 loops for ever); TUnk_E5E160 sets it
    // to 1 or 2 from the stream's bit 2 (its name there predates this reading; the name is not the original's).
    AkUInt16 m_uBlockCount;
    // 0x18 bytes: the source's constructor clears +0x24..+0x3B and the Opus decoder's +0x78..+0x8F, which keeps its
    // packet reader at +0x90.
    AkUInt8 pad_16[0x2];
};

// What TUnk_A86480::fn_7100A864B0 answers (x0: the result and the samples consumed, x1: the frames made; the names are
// not the original's).
struct TUnk_A864B0Result {
    AKRESULT m_eResult;     // AK_DataReady, AK_NoDataReady or AK_NoMoreData
    AkUInt32 m_uConsumed;   // samples m_position moved by (before loops)
    AkUInt32 m_uFrames;     // output frames
};

// A TUnk_E5E160 source's resampling cursor (its +0xA0, 0x10 bytes): a fractional position and the rate of source
// samples per output frame (named after its first function; the names are not the original's).
class TUnk_A86480 {
public:
    // Starts at in_pPos's current sample with the rate in_pPos->m_uSampleRate / in_uOutRate.
    void fn_7100A86480(const TUnk_A86010* in_pPos, AkUInt32 in_uOutRate);
    // Advances by in_uFrames output frames, moving in_pPos (and its loops; body not written).
    TUnk_A864B0Result fn_7100A864B0(AkUInt32 in_uFrames, TUnk_A86010* io_pPos);

    double m_dPos;   // +0x0
    double m_dRate;  // +0x8
};

// Interpolates a source's analysis data (TUnk_E5E160's +0x98, 8 bytes; role name after its function, not the
// original's).
class TUnk_A86180 {
public:
    AkReal32 fn_7100A86180(TUnk_AnalysisData* in_pData, AkUInt32 in_uSample);

    AkUInt8 pad_0[0x8];
};

// The codec a TUnk_E5E160 source decodes through (role name, not the original's; inferred SDK file codec
// interface): made by the factory the source's constructor gets (fn_7100AD4050 for Opus), deleted to pool 5.
// TUnk_E56D98 (unit_7100990A50.h, the Opus decoder) is one implementation: the slots are named after its bodies;
// it does not derive from this class yet because its slot signatures there lack the arguments seen here.
// The sample and file offset a codec's slot 10 finds for a sample (the ADPCM codec rounds down to its block; 0x10 bytes).
// Role names, not the original's.
struct TUnk_CodecSeekPos {
    AkUInt32 m_uSample;
    AkUInt32 m_uSkip;  // +0x4: the samples to drop after the seek (the hardware Opus codec's slot 10; role inferred)
    AkUInt64 m_uFileOffset;
};

// What a codec's slot 11 and the hardware Opus codec's decode steps answer: 8 bytes returned in x0 (that codec builds
// slot 11's with a 64-bit cinc, fn_7100AD3140 answers {AK_Fail, 0x42} when a dequeue fails; the Opus decoder's slot 11
// tail-calls fn_71009911F0, which answers the same pair). The source (fn_7100A84AC0) reads m_eResult only. Role names,
// not the original's.
struct SourceCodecResult {
    SourceCodecResult(AKRESULT in_eResult) : m_eResult(in_eResult), m_uDetail(0) {}
    SourceCodecResult(AKRESULT in_eResult, AkUInt32 in_uDetail) : m_eResult(in_eResult), m_uDetail(in_uDetail) {}

    AKRESULT m_eResult;
    AkUInt32 m_uDetail;  // (role unproven)
};

// What a codec's slot 6 decodes into: a stack object of the source's fn_7100A84D60 (no data, the voice's channel
// configuration, AK_DataNeeded, no frames), an AkAudioBuffer whose data, maximum and valid frames the codec sets,
// and at +0x18 a frame count the Opus decoders set with the valid frames (role unproven). The name is not the
// original's.
struct TUnk_A84D60Output : public AkAudioBuffer {
    // Hands out in_uValidFrames of in_pData (in_uMaxFrames decoded; the Opus decoder's fn_7100990F30).
    void SetFrames(void* in_pData, AkUInt16 in_uMaxFrames, AkUInt16 in_uValidFrames) {
        uMaxFrames = in_uMaxFrames;
        uValidFrames = in_uValidFrames;
        m_uFrames = in_uValidFrames;
        pData = in_pData;
    }

    AkUInt8 pad_14[0x4];
    AkUInt16 m_uFrames;  // +0x18 (role unproven)
};

// Return types: slots 5, 9, 10, 11 and 13 return 1 in the ADPCM codec (TUnk_E5F1C0); the source compares slot 9's
// answer with 1 (AK_Success; a bool would be tested by bit) and returns slot 13's as its own AKRESULT (fn_7100993BE0,
// which passes the other source's codec). Slot 5 keeps the Opus decoder's bool.
class SourceCodec {
public:
    virtual ~SourceCodec() {}
    virtual void fn_7100990AC0() = 0;
    virtual bool fn_7100991E50() = 0;
    virtual void fn_7100990E60() = 0;  // slot 4: run before the codec is deleted (inferred Term)
    virtual bool fn_7100991E60() = 0;
    // Slot 6: decodes into io_pOutput (the source's fn_7100A84D60 passes its stream, the frames it asks for and its
    // stack output; it compares the answer with AK_Fail).
    virtual SourceCodecResult fn_7100990EE0(TUnk_A867D0* io_pStream, AkUInt16 in_uMaxFrames, TUnk_A84D60Output* io_pOutput) = 0;
    virtual void fn_7100991E70(TUnk_A867D0* io_pStream) = 0;  // slot 7: the source's buffer release forwards to it
    virtual void fn_7100991E80() = 0;
    virtual AKRESULT fn_7100991F00() = 0;
    virtual AKRESULT fn_71009910C0(AkUInt32 in_uSample, TUnk_CodecSeekPos* out_pPos) = 0;
    // Slot 11: restarts decoding at a seek position (slot 10's answer) for in_uLength samples with in_uLoopCount loops
    // left (the source's fn_7100A84AC0 passes its stream, the position, the end minus the position's sample and its
    // loop count; the Opus decoders read the position and the loop count, the hardware one also the length).
    virtual SourceCodecResult fn_7100991170(TUnk_A867D0* io_pStream, TUnk_CodecSeekPos* in_pPos, AkUInt32 in_uLength,
                                            AkUInt16 in_uLoopCount) = 0;
    virtual void fn_71009912D0(TUnk_A86010* io_pPosition) = 0;  // slot 12: after the stream is ready
    virtual AKRESULT fn_7100991F10(SourceCodec* in_pOther) = 0;
};

// table lbl_7100E5E2A0: the PCM file codec (constructor fn_7100A85790, called by the codec factory fn_7100A0C9F0 that
// fn_7100A0CA30 gives the source constructor fn_7100A840E0); 0x28 bytes from pool 5. Slot 2 answers 0x60 for a format
// other than WAVE_FORMAT_EXTENSIBLE (0xFFFE). Its complete destructor fn_7100A85F70 is the empty copy TUnk_E5F1C0's
// table shares. The name is not the original's; role names below are not the original's either.
class TUnk_E5E2A0 : public SourceCodec {
public:
    TUnk_E5E2A0();
    bool fn_7100991E50() override;      // slot 3: true
    void fn_7100990E60() override;      // slot 4: gives both buffers back
    bool fn_7100991E60() override;      // slot 5: true
    void fn_7100991E70(TUnk_A867D0* io_pStream) override;  // slot 7: moves the stream past the bytes consumed
    void fn_7100991E80() override;      // slot 8: gives both buffers back
    AKRESULT fn_7100991F00() override;  // slot 9: AK_Success
    AKRESULT fn_71009910C0(AkUInt32 in_uSample, TUnk_CodecSeekPos* out_pPos) override;  // slot 10: sample * block align
    // slot 11: forgets the bytes consumed, gives both buffers back
    SourceCodecResult fn_7100991170(TUnk_A867D0* io_pStream, TUnk_CodecSeekPos* in_pPos, AkUInt32 in_uLength,
                                    AkUInt16 in_uLoopCount) override;
    void fn_71009912D0(TUnk_A86010* io_pPosition) override;  // slot 12: empty
    AKRESULT fn_7100991F10(SourceCodec* in_pOther) override;  // slot 13: AK_Success
    // Slot 2 (fn_7100A857B0: reads the format; the base's signature lacks its two arguments) and slot 6
    // (fn_7100A85920: decodes) are not written. Declared after slot 3 so that slot 3 stays the key function.
    void fn_7100990AC0() override;
    SourceCodecResult fn_7100990EE0(TUnk_A867D0* io_pStream, AkUInt16 in_uMaxFrames, TUnk_A84D60Output* io_pOutput) override;

private:
    // Gives both pool-5 buffers back (inline in slots 4, 8 and 11).
    void freeBuffers() {
        if (m_pWork) {
            fn_710096C3B0(5, m_pWork);
            m_pWork = 0;
        }
        if (m_pBuffer) {
            fn_710096C3B0(5, m_pBuffer);
            m_pBuffer = 0;
            m_uBufferSize = 0;
        }
    }

    AkUInt8* m_pWork;            // +0x8: a pool-5 buffer (role unproven)
    AkUInt8* m_pBuffer;          // +0x10: a pool-5 buffer, its size at +0x18 (role unproven)
    AkUInt32 m_uBufferSize;      // +0x18
    AkUInt32 m_uBytesConsumed;   // +0x1C: what slot 7 moves the stream's read cursor by
    AkUInt16 m_uBlockAlign;      // +0x20: the format's nBlockAlign (slot 2); slot 10's bytes a sample
    bool m_bInt16;               // +0x22: the format's wBitsPerSample is 16 (slot 2)
};

#endif
