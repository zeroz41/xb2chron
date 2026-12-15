#ifndef UNIT_7100AD1A60_H
#define UNIT_7100AD1A60_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "unit_7100A85790.h"  // SourceCodec, TUnk_A86360, TUnk_A86010, TUnk_CodecSeekPos
#include "nn/codec.h"
#include "nn/os.h"
#include "AkAudiolib/Common/AkHashTable.h"  // AkJobResult

#include "AK/Tools/NX/AkPlatformFuncs.h"  // AkMemMove

// Wwise (Audiokinetic) hardware Opus decoding on Switch 2 (nn::codec's hardware Opus decoder), no symbols or RTTI:
// the codec class is known by its table only (TUnk_<table>), the other names are roles (none is the original's) and
// the functions stay fn_<addr>. The lower engine's "SendHWSourcesCommands" jobs drive it (fn_7100AD05E0 ->
// fn_7100AD2810).
// The file ends at fn_7100AD42E0 (its in-class virtuals follow its destructors); the spatial-audio file
// unit_7100AD42F0 follows.

class TUnk_E60378;

// What the codec's decode steps answer: 8 bytes returned in x0 (fn_7100AD3140 answers {AK_Fail, 0x42} when a dequeue
// fails, fn_7100AD3360 passes it on; inferred: SourceCodec's slot 11 answers the same pair, the codec building it with a
// 64-bit cinc). Role names, not the original's.
struct SourceCodecResult {
    SourceCodecResult(AKRESULT in_eResult) : m_eResult(in_eResult), m_uDetail(0) {}
    SourceCodecResult(AKRESULT in_eResult, AkUInt32 in_uDetail) : m_eResult(in_eResult), m_uDetail(in_uDetail) {}

    AKRESULT m_eResult;
    AkUInt32 m_uDetail;  // (role unproven)
};

// 128 decoder slots as two 64-bit words (role name, not the original's; inferred an SDK bit array): bit i of word
// i / 64.
struct HwOpusDecoderBits {
    void Set(AkUInt32 in_uIndex) {
        AkUInt64 uBit = (AkUInt64)1 << (in_uIndex & 63);
        m_words[in_uIndex >> 6] |= uBit;
    }
    void Unset(AkUInt32 in_uIndex) { m_words[in_uIndex >> 6] &= ~((AkUInt64)1 << (in_uIndex & 63)); }
    // The bits set (fn_7100AD1CE0 checks there are enough free decoders).
    AkUInt32 Count() const { return __builtin_popcountll(m_words[0]) + __builtin_popcountll(m_words[1]); }
    // The lowest bit set, ~0 when there is none.
    AkUInt32 First() const {
        for (AkUInt32 uWord = 0; uWord < 2; ++uWord) {
            if (m_words[uWord]) {
                return (uWord << 6) | __builtin_ctzll(m_words[uWord]);
            }
        }
        return ~0u;
    }

    // Walks the bits set at its start, lowest first (a copy of the words: the set may change meanwhile).
    struct Iterator {
        explicit Iterator(const HwOpusDecoderBits& in_rBits) : m_pBits(&in_rBits), m_uWord(0), m_uBits(in_rBits.m_words[0]) {}
        // The next index, false at the end.
        bool Next(AkUInt32& out_uIndex) {
            while (m_uBits == 0) {
                if (++m_uWord >= 2) {
                    return false;
                }
                m_uBits = m_pBits->m_words[m_uWord];
            }
            AkUInt32 uBit = __builtin_ctzll(m_uBits);
            m_uBits ^= (AkUInt64)1 << uBit;
            out_uIndex = (m_uWord << 6) | uBit;
            return true;
        }

        const HwOpusDecoderBits* m_pBits;
        AkUInt32 m_uWord;
        AkUInt64 m_uBits;
    };

    AkUInt64 m_words[2];
};

// The codecs alive (pool 5; inferred the SDK's AkArray over the lower engine's pool; plain data: the pool has no
// static initializer). Role name, not the original's.
struct HwOpusCodecList {
    typedef TUnk_E60378* Item;

    TUnk_E60378** m_pItems;
    AkUInt32 m_uLength;
    AkUInt32 m_uReserved;

    struct Iterator {
        TUnk_E60378** pItem;
    };
    Iterator End() {
        Iterator it;
        it.pItem = m_pItems + m_uLength;
        return it;
    }
    // The first item equal to in_item, End() when there is none (the SDK's AkArray::FindEx role).
    Iterator FindEx(TUnk_E60378* in_item) {
        Iterator it;
        it.pItem = m_pItems;
        for (TUnk_E60378** pEnd = m_pItems + m_uLength; it.pItem != pEnd; ++it.pItem) {
            if (*it.pItem == in_item) {
                break;
            }
        }
        return it;
    }
    // Removes the item, the later ones move down (the SDK's AkArray::Erase role: memmove).
    void Erase(Iterator& in_rIter) {
        TUnk_E60378** pItem = in_rIter.pItem;
        TUnk_E60378** pLastItem = m_pItems + (m_uLength - 1);
        if (pItem < pLastItem) {
            AKPLATFORM::AkMemMove(pItem, pItem + 1, (AkUInt32)(pLastItem - pItem) * sizeof(TUnk_E60378*));
        }
        m_uLength--;
    }
    // Removes the first item equal to in_item (the SDK's AkArray::Remove role).
    AKRESULT Remove(TUnk_E60378* in_item) {
        Iterator it = FindEx(in_item);
        if (it.pItem != End().pItem) {
            Erase(it);
            return AK_Success;
        }
        return AK_Fail;
    }
    // Grows the reserve by in_uGrowBy items (the SDK's AkArray::GrowArray role, as AkNodeArray's in unit_7100A48490.h,
    // on pool 5: reallocates a block it has, else allocates one and copies the items over).
    bool GrowArray(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = m_uReserved + in_uGrowBy;
        size_t cbNewSize = sizeof(Item) * uNewReserve;
        TUnk_E60378** pNewItems;
        if (m_pItems) {
            pNewItems = static_cast<TUnk_E60378**>(fn_710096C390(5, m_pItems, cbNewSize));
            if (!pNewItems) {
                return false;
            }
        } else {
            AkUInt32 cItems = m_uLength;
            pNewItems = static_cast<TUnk_E60378**>(fn_710096C370(5, cbNewSize));
            if (!pNewItems) {
                return false;
            }
            if (m_pItems && m_pItems != pNewItems) {
                for (size_t i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) Item;
                    pNewItems[i] = m_pItems[i];
                }
                fn_710096C3B0(5, m_pItems);
            }
        }
        m_pItems = pNewItems;
        m_uReserved = uNewReserve;
        return true;
    }
    // Reserves room for in_uReserve items once (AK_InvalidParameter when a reserve was made before; the SDK's
    // AkArray::Reserve role; fn_7100AD2160 reserves the pool's codec list with it).
    AKRESULT fn_7100AD2500(AkUInt32 in_uReserve);
    // Empties the list and gives its block back (the SDK's AkArray::Term role).
    void Term() {
        if (m_pItems) {
            m_uLength = 0;
            fn_710096C3B0(5, m_pItems);
            m_pItems = 0;
            m_uReserved = 0;
        }
    }
};

// The hardware decoder pool (lbl_71011CBFE0, the unit's whole .bss, 0x2690 bytes; proposed name g_hwOpusPool, the
// names are not the original's): a mono and a stereo decoder manager (48 kHz, 20 ms frames), 128 mono and 72 stereo
// decoders (ids 0..127 and 128..199), their free and to-reset bits, and the codecs alive.
struct HwOpusDecoderPool {
    // Both managers are initialized (their first word is set).
    bool IsInitialized() const { return m_managers[0]._handle && m_managers[1]._handle; }

    nn::codec::HardwareOpusDecoderManagerType m_managers[2];  // +0x0: mono, stereo
    nn::os::SystemEventType m_events[2];                      // +0x30: the managers' events
    void* m_pWorkBuffers[2];                                  // +0x90: the managers' work buffers (pool 5)
    nn::codec::HardwareOpusDecoderType m_decoders[200];       // +0xA0: 128 mono, then 72 stereo
    HwOpusDecoderBits m_freeMono;                             // +0x2620
    HwOpusDecoderBits m_freeStereo;                           // +0x2630 (bit i: decoder 128 + i)
    HwOpusDecoderBits m_resetMono;                            // +0x2640: released, reset by fn_7100AD1A80
    HwOpusDecoderBits m_resetStereo;                          // +0x2650
    HwOpusCodecList m_codecs;                                 // +0x2660
    AkUInt32 m_uFreeIoBuffers;  // +0x2670: the managers' free I/O buffers, a stereo one counting 2 (fn_7100AD2810)
    AkUInt32 m_uIoBudget;       // +0x2674: m_uIoRequests - the last m_uFreeIoBuffers + the new one (role unproven)
    AkUInt32 m_uIoRequests;     // +0x2678: cleared by fn_7100AD2810 (role unproven)
    bool m_bPostProcess;        // +0x267C: the platform settings' +0xEB flag (fn_7100AD2160)
    AkUInt32 m_uSampleRate;     // +0x2680 (role unproven)
    AkUInt32 m_uBufferedSamples;  // +0x2684 (role unproven)
    AkInt32 m_iBufferedFrames;    // +0x2688: m_uBufferedSamples / 960
};
extern HwOpusDecoderPool g_hwOpusPool;

// Marks the decoders in_pIds names (5 ids, -1 for none) to be reset (fn_7100AD1A80 resets them).
void fn_7100AD1FF0(const AkInt16* in_pIds);
// Takes decoders for a channel configuration: stereo ones for the channel pairs, mono ones for the rest; fills
// out_pIds (5 ids, -1 for none) and answers the stream count, 0 when there are not enough (role inferred).
AkInt32 fn_7100AD1CE0(AkChannelConfig in_config, AkInt16* out_pIds);
// Resets the decoders marked by fn_7100AD1FF0 once they are idle and frees them.
void fn_7100AD1A80();
// Runs the decoders (the "SendHWSourcesCommands" jobs): counts the free I/O buffers, executes both managers and
// resets the released decoders.
void fn_7100AD2810();
// Releases the pool: waits for the decoders, finalizes them and the managers and gives the buffers back.
void fn_7100AD26C0();
// Runs fn_7100AD3360 on every codec when the pool is initialized.
void fn_7100AD3FE0();
// Sets up the hardware Opus pool from the init and platform init settings (the platform settings' +0xEA flag; the
// last step of fn_7100AD0310): AK_Success, AK_Fail or AK_InsufficientMemory (role inferred; not written).
struct TUnk_1CA690;  // unit_71009CF7B0.h
struct TUnk_1CB120;  // unit_71009CF7B0.h
AKRESULT fn_7100AD2160(TUnk_1CA690* in_pSettings, TUnk_1CB120* in_pPlatformSettings);

// table 0x7100E60378 (no RTTI): the hardware Opus codec, 0xE0 bytes from pool 5 (fn_7100AD4050 makes it for standard
// channel configurations, TUnk_E56D98 otherwise). It keeps itself in g_hwOpusPool.m_codecs. Slot names follow
// SourceCodec's (unit_7100A85790.h); member names are roles, not the original's.
class TUnk_E60378 : public SourceCodec {
public:
    TUnk_E60378();
    // The destructor runs slot 4.
    virtual ~TUnk_E60378() { fn_7100990E60(); }
    // Declared first so that slot 4 is the key function (slots 2, 5, 6 and 11 are not written; an override keeps its
    // base slot whatever its place here).
    void fn_7100990E60() override;  // slot 4: leaves the list, releases everything slot 8 does and the block
    void fn_7100990AC0() override;
    bool fn_7100991E50() override { return true; }  // slot 3
    bool fn_7100991E60() override;
    void fn_7100990EE0() override;
    void fn_7100991E70(TUnk_A867D0* io_pStream) override {}  // slot 7
    void fn_7100991E80() override;                           // slot 8: fn_7100AD2D00
    AKRESULT fn_7100991F00() override;  // slot 9: the buffers and the decoders for the channel configuration
    // Slot 10: the frame to start decoding from (up to 4 frames of pre-roll before the sample) and its file offset.
    AKRESULT fn_71009910C0(AkUInt32 in_uSample, TUnk_CodecSeekPos* out_pPos) override;
    AKRESULT fn_7100991170() override;  // slot 11 (wip: its real arguments and 8-byte answer, see the lane notes)
    void fn_71009912D0(TUnk_A86010* io_pPosition) override { m_uLoopCount = io_pPosition->m_uBlockCount; }  // slot 12
    AKRESULT fn_7100991F10(SourceCodec* in_pOther) override { return AK_Success; }  // slot 13

    // Gives the decoders back (to be reset), forgets them and frees the buffers (slot 8's body).
    void fn_7100AD2D00();
    // Waits for the decoders (when the pool's m_bPostProcess or offline rendering asks for it) and dequeues what they
    // decoded into m_pPcm, then the second decode into m_pNextPcm (fn_7100AD3FE0 runs it on every codec).
    SourceCodecResult fn_7100AD3360();
    // Dequeues up to in_uNumFrames - *io_puFrame frames (what every decoder of in_pIds completed) into io_pPcm, the
    // stereo decoders first (two channels each), until the pool's m_iBufferedFrames are buffered; the frames inside the
    // skip are dropped. {AK_Fail, 0x42} when a dequeue fails (role inferred).
    SourceCodecResult fn_7100AD3140(const AkInt16* in_pIds, AkInt16* io_pPcm, AkInt32* io_piWriteFrame,
                                    AkInt32* io_piBufferedFrames, AkUInt32* io_puFrame, AkUInt32 in_uNumFrames,
                                    AkUInt32* io_puSkip);

    AkInt16 m_decoderIds[5];  // +0x8: -1 for none
    AkUInt8 pad_12[0x2];
    AkUInt32 m_uFrame;  // +0x14: the frame slot 10 starts from (role inferred)
    AkUInt32 m_uNumFrames;  // +0x18: the frames to decode from m_uFrame (slot 11; role inferred)
    AkUInt32 m_uDecodeFrame;  // +0x1C: m_uFrame when slot 11 restarts (role unproven)
    AkUInt32 m_uSkip;  // +0x20: the seek position's samples to drop (slot 11)
    AkInt16 m_nextDecoderIds[5];  // +0x24: -1 for none (role unproven)
    AkUInt8 pad_2E[0x2];
    // +0x30..+0x3C: the second decode's frame, count, decode frame and skip (fn_7100AD3360 passes +0x34 / +0x38 /
    // +0x3C as it passes +0x18 / +0x1C / +0x20 for the first; roles unproven)
    AkUInt32 m_uNextFrame;        // +0x30
    AkUInt32 m_uNextNumFrames;    // +0x34
    AkUInt32 m_uNextDecodeFrame;  // +0x38
    AkUInt32 m_uNextSkip;         // +0x3C
    AkUInt32 m_uPcmSample;  // +0x40: the start sample plus the skip and the pool's buffered samples (slot 11)
    AkUInt32 m_uDecodeState;  // +0x44: cleared by slots 9 and 11 (role unproven)
    // +0x48 / +0x4C: the frame of m_pPcm the next decoded frame goes to (it wraps at the pool's m_iBufferedFrames) and
    // the frames buffered there (fn_7100AD3140 advances both; roles inferred).
    AkInt32 m_iWriteFrame;
    AkInt32 m_iBufferedFrames;
    AkInt32 m_iNextWriteFrame;      // +0x50: the same for the second decode (m_pNextPcm); -1 when it is idle
    AkInt32 m_iNextBufferedFrames;  // +0x54
    AkInt16* m_pPcm;        // +0x58: channels * m_iBufferedFrames frames of 960 16-bit samples (pool 5)
    AkInt16* m_pNextPcm;    // +0x60: the second decode's frames (pool 5; fn_7100AD3360 decodes m_nextDecoderIds into it)
    AkReal32* m_pSamples;   // +0x68: channels * 960 floats (pool 5)
    AkUInt8 pad_70[0x4];
    AkUInt32 m_uStartSample;  // +0x74: the seek position's sample (slot 11)
    AkUInt8 pad_78[0xC];
    AkUInt16 m_uLoopCount;  // +0x84: the position's loop count (slot 12)
    AkUInt8 pad_86[0xA];
    AkUInt8* m_pData;        // +0x90: from pool 5 when m_bOwnsData
    AkUInt8* m_pDataCursor;  // +0x98: cleared with m_pData
    bool m_bOwnsData;        // +0xA0
    TUnk_A86360 m_block;     // +0xA8: the frame sizes
    AkUInt16 m_uState;       // +0xB8: cleared by the constructor (role unproven)
    AkUInt8 pad_BA[0x6];
    AkChannelConfig m_channelConfig;  // +0xC0
    AkUInt32 m_uNumStreams;  // +0xC4: the decoders taken (fn_7100AD1CE0's answer)
    AkUInt32 m_uNumCoupled;  // +0xC8: channels - streams
    AkUInt32 m_uPreSkip;     // +0xCC: added to the sample by slot 10 (role inferred)
    AkUInt8 pad_D0[0x10];
};

// The codec factory (fn_7100AD4050) is not written: its argument (a source whose +0x8 holds the format) is not typed
// yet.

#endif
