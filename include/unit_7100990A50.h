#ifndef UNIT_7100990A50_H
#define UNIT_7100990A50_H

#include "unit_7100AA8E90.h"
#include "unit_7100A02D00.h"
#include "unit_7100A85790.h"

// Wwise (Audiokinetic) Opus decoder code of unit_7100990A50 (see AK/SoundEngine/unit_710098CF00.h: its .data sits
// between that unit's, so the two are likely one file). No symbols, no RTTI. The names are not the original's.

#include "opus/opusfile.h"  // OggOpusFile
#include "opus/opus.h"      // OpusMSDecoder

// The Opus streamed source (vtable lbl_7100E56E60, 0xC8 bytes from pool 5, built by fn_7100990860 over the voice
// context). It keeps a stream handle (+0xA0) whose read/tell/close callbacks (table lbl_7100E56E40: read, no seek,
// tell, close) read the base's streamed data.
class TUnk_E56E60 : public TUnk_E5F058 {
public:
    TUnk_E56E60(TUnk_E5BE80* in_pCtx);  // fn_7100992050
    virtual ~TUnk_E56E60();      // fn_71009920A0 (D0 fn_71009920F0)
    virtual void fn_7100AAE5A0() {}
    virtual void fn_7100AAE5B0(AkUInt32 in_eBehavior);  // fn_7100993210
    virtual AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset);  // fn_7100993280
    virtual AKRESULT fn_7100AAEAD0(AkUInt8* in_pBuffer, AkUInt32 in_uBufferSize);  // fn_7100992A90
    virtual void fn_7100AADEB0();  // fn_7100992A40: frees the handle and the buffer
    virtual void fn_7100992120(TUnk_ACD4B0State& io_state);
    AKRESULT fn_7100AAF6A0() override { return fn_7100AAF170(); }
    AKRESULT fn_7100AAE600(bool in_bEnd) override;  // fn_71009932C0
    virtual void fn_7100992F80();
    AKRESULT fn_7100993200(AkUInt32 in_uSourceOffset, AkUInt32& io_uOffset, AkUInt64& out_uStreamOffset) override {
        return AK_NotImplemented;
    }
    AKRESULT fn_7100AAEE20(AkUInt8* in_pBuffer, bool in_bPrefetch) override;  // fn_7100992F10
    AKRESULT fn_7100AAF4C0(AkUInt32 in_uSourceOffset, AkUInt32& out_uOffset) override;  // fn_71009933A0

    // The handle's read callback (lbl_7100E56E40's first entry): copies up to in_nBytes from the read cursor,
    // fetching the next stream buffer when the cursor is empty; OP_EREAD at the end or without data.
    static int fn_7100991F40(TUnk_E56E60* in_pStream, unsigned char* out_pData, int in_nBytes);
    // The handle's tell and close callbacks.
    static AkUInt64 fn_7100992030(TUnk_E56E60* in_pStream);
    static int fn_7100992040(TUnk_E56E60* in_pStream);
    // Opens the handle over the stream's data (with fn_7100992F60 as its seek when it opens) and moves to the voice's
    // source offset; slot 13's step between starting the stream and fn_7100992BB0 (not written).
    AKRESULT fn_7100992D40();
    // The handle's seek callback (fn_7100992D40 sets it as the handle's seek, marking the handle seekable): the
    // read offset for a zero move from the current position, else fn_71009934D0.
    static int fn_7100992F60(TUnk_E56E60* in_pStream, opus_int64 in_offset, int in_whence);
    // Moves the read position by in_offset from in_whence (SEEK_SET adds m_uDataStart; not written; only
    // fn_7100992F60 calls it).
    int fn_71009934D0(opus_int64 in_offset, int in_whence);

    // Runs the handle's pending seek (m_uPendingSeek), feeding it stream buffers while it answers OP_EREAD (inline in
    // slots 37 and 41; the name is not the original's).
    AKRESULT SeekPending() {
        AKRESULT eResult = AK_Success;
        for (;;) {
            int iResult = fn_71009B5820(m_pHandle, m_uPendingSeek);
            if (iResult != OP_EREAD) {
                eResult = AK_Fail;
                if (iResult == 0) {
                    m_uPendingSeek = -1;
                    eResult = AK_Success;
                }
                return eResult;
            }
            m_bEndReached = false;
            if (!m_bSkipRelease) {
                m_pStream->fn_7100B68DB0();
            } else {
                m_bSkipRelease = false;
            }
            AKRESULT eRead = fn_7100AAED30();
            if (eRead != AK_DataReady) {
                if (eRead != AK_NoDataReady) {
                    eResult = eRead;
                }
                return eResult;
            }
        }
    }

    OggOpusFile* m_pHandle;  // +0xA0 (the name is not the original's)
    // +0xA8: a position for fn_71009B5820 on the handle, -1 for none; set to the base's +0x40 when looping (the
    // name is not the original's).
    AkUInt32 m_uPendingSeek;
    AkUInt32 m_uDataStart;  // +0xAC: the base's +0x38, added to positions by fn_71009934D0 (the name is not the original's)
    bool m_bNotReady;        // +0xB0: set when the base's slot 6 answers other than AK_Success (the name is not the original's)
    AkUInt8* m_pBuffer;      // +0xB8: from pool 5 (the name is not the original's)
    AkUInt32 m_uBufferSize;  // +0xC0 (the name is not the original's)
};

// Opus WEM data's packet reader (+0x90 of TUnk_E56D98, 0x20 bytes): the next packet of m_uSize bytes from a stream,
// in place or copied into m_pData (from pool 5) when it spans the stream's buffers. Named after its function; role
// and member names are not the original's.
class TUnk_9912E0Packet {
public:
    // Points *out_ppData / *out_puSize at the next packet of m_uSize bytes: AK_DataReady, AK_NoMoreData at the end of
    // the stream, AK_InsufficientMemory without a copy buffer, else what the stream answers (not written).
    AKRESULT fn_71009912E0(TUnk_A867D0* io_pStream, AkUInt8** out_ppData, AkUInt32* out_puSize);
    // Gives the copy back (inline in slots 4 and 11 and fn_7100990F30).
    void Release() {
        if (m_bOwnsData == true && m_pData) {
            fn_710096C3B0(5, m_pData);
            m_bOwnsData = false;
        }
        m_pData = 0;
        m_uFill = 0;
        m_uCapacity = 0;
    }

    AkUInt16 m_uSize;      // +0x0: the packet's bytes (fn_7100990F30 sets it from TUnk_E56D98's frame sizes)
    AkUInt8* m_pData;      // +0x8: the copy, from pool 5 when m_bOwnsData
    AkUInt32 m_uFill;      // +0x10: the bytes copied so far
    AkUInt32 m_uCapacity;  // +0x14: m_pData's size
    bool m_bOwnsData;      // +0x18
};

// The Opus WEM decoder (vtable lbl_7100E56D98, 0xB8 bytes; constructor fn_7100990A50, also called by fn_7100AD4050
// and by the second codec's file codec slot fn_71009916A0). A SourceCodec: its slots are the ones TUnk_E60378 (the
// hardware Opus decoder) overrides. Slot 4 releases everything slot 8 does and the block at +0x48; the destructor
// runs slot 4.
class TUnk_E56D98 : public SourceCodec {
public:
    TUnk_E56D98();
    // The destructor runs slot 4 (inline: its D2 and D0 come with the table, after slot 4, the key function).
    virtual ~TUnk_E56D98() { fn_7100990E60(); }
    // Declared first so that slot 4 is the key function (an override keeps its base slot whatever its place here).
    void fn_7100990E60() override;
    // Slot 2 (fn_7100990AC0) takes arguments the base's signature lacks: not written.
    void fn_7100990AC0() override;
    bool fn_7100991E50() override { return true; }
    bool fn_7100991E60() override { return true; }
    // Slot 6: decodes packets until one gives frames (fn_7100990F30 answers AK_DataNeeded while the skip eats them).
    SourceCodecResult fn_7100990EE0(TUnk_A867D0* io_pStream, AkUInt16 in_uMaxFrames, TUnk_A84D60Output* io_pOutput) override;
    void fn_7100991E70(TUnk_A867D0* io_pStream) override {}
    void fn_7100991E80() override;
    AKRESULT fn_7100991F00() override { return fn_7100990D20(); }
    AKRESULT fn_71009910C0(AkUInt32 in_uSample, TUnk_CodecSeekPos* out_pPos) override;
    // Slot 11: drops the owned data, takes the loops left and the position's sample and skip, makes the decoder again.
    SourceCodecResult fn_7100991170(TUnk_A867D0* io_pStream, TUnk_CodecSeekPos* in_pPos, AkUInt32 in_uLength,
                                    AkUInt16 in_uLoopCount) override;
    void fn_71009912D0(TUnk_A86010* io_pPosition) override { m_position.m_uBlockCount = io_pPosition->m_uBlockCount; }  // slot 12
    AKRESULT fn_7100991F10(SourceCodec* in_pOther) override { return AK_Success; }

    // The multistream layout of a channel configuration (fn_7100993D60 fills the mapping family and the coupled
    // streams; one stack object in fn_7100990D20 and fn_71009911F0). The names are not the original's.
    struct StreamLayout {
        AkInt32 iStreams;
        AkUInt32 uCoupled;
        AkUInt32 uMappingFamily;
    };

    // Sizes m_buffer for one frame of m_channelConfig and makes the multistream decoder; slot 4 on failure
    // (AK_InsufficientMemory without the decoder's memory; inferred the decoder's init).
    AKRESULT fn_7100990D20();
    // Makes the multistream decoder again over its memory (slot 11's end, after a seek; role inferred).
    // Decodes the next packet into io_pOutput (slot 6's step): AK_DataNeeded while the skip eats its samples, AK_DataReady
    // with frames, {AK_Fail, 0x42} when the decoder fails.
    SourceCodecResult fn_7100990F30(TUnk_A867D0* io_pStream, TUnk_A84D60Output* io_pOutput);
    // Answers slot 11's pair (slot 11 tail-calls it).
    SourceCodecResult fn_71009911F0();

    // The names below are not the original's (roles from the constructor, slots 2, 4, 9, 11 and 12).
    AkUInt16 m_uSamplesPerFrame;  // +0x8: the format's +0x12, the frame length slot 2 divides by (role inferred)
    OpusMSDecoder* m_pDecoder;    // +0x10: from pool 5 (fn_7100990D20)
    TUnk_A04380 m_buffer;         // +0x18: one frame of m_channelConfig
    TUnk_A86360 m_block;          // +0x48: the frame sizes (slot 2 fills it)
    AkUInt32 m_uSampleRate;       // +0x60: the format's +0x4, the decoder's rate
    AkUInt16 m_uPreSkip;          // +0x64: the format's +0x20 (role inferred)
    AkChannelConfig m_channelConfig;  // +0x68: the format's +0x14
    AkUInt8 m_uMappingFamily;     // +0x6C: the format's +0x23; 1 picks s_vorbisMappings (role inferred)
    AkUInt32 m_uFrame;            // +0x70: the frame slot 2 starts from (role inferred)
    AkUInt32 m_uFrameSkip;        // +0x74: the samples into it (role inferred)
    // +0x78: the decode position fn_7100A85FE0 fills from the format (slot 11 sets the sample, slot 12 the loops left;
    // fn_7100990F30 moves it by the frames it makes).
    TUnk_A86010 m_position;
    TUnk_9912E0Packet m_packet;   // +0x90
    AkUInt32 m_uSkip;             // +0xB0: the samples to drop (slot 2: the pre-skip; slot 11: the seek position's)
    // +0xB4: the frame to decode next (slot 10 sets it, fn_7100990F30 reads its size from m_block and counts it up;
    // role inferred)
    AkUInt32 m_uCurFrame;
};

#endif
