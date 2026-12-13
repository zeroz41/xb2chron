#ifndef UNIT_7100AD1A60_H
#define UNIT_7100AD1A60_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "unit_7100A85790.h"  // SourceCodec, TUnk_A86360, TUnk_A86010, TUnk_CodecSeekPos
#include "nn/codec.h"
#include "nn/os.h"
#include "AkAudiolib/Common/AkHashTable.h"  // AkJobResult
#include "unit_7100ADA550.h"  // SpatialManager, g_pSpatialManager, g_spatialSettings

#include "AK/Tools/NX/AkPlatformFuncs.h"  // AkMemMove

// Wwise (Audiokinetic) hardware Opus decoding on Switch 2 (nn::codec's hardware Opus decoder), no symbols or RTTI:
// the codec class is known by its table only (TUnk_<table>), the other names are roles (none is the original's) and
// the functions stay fn_<addr>. The lower engine's "SendHWSourcesCommands" jobs drive it (fn_7100AD05E0 ->
// fn_7100AD2810).
// Split lead: the file ends at fn_7100AD42E0 (its in-class virtuals follow its destructors); fn_7100AD42F0 on is the
// spatial-audio file that unit_7100ADA550 ends (g_spatialSettings, g_pSpatialManager).

class TUnk_E60378;

// 128 decoder slots as two 64-bit words (role name, not the original's; inferred an SDK bit array): bit i of word
// i / 64.
struct HwOpusDecoderBits {
    void Set(AkUInt32 in_uIndex) {
        AkUInt64 uBit = (AkUInt64)1 << (in_uIndex & 63);
        m_words[in_uIndex >> 6] |= uBit;
    }

    AkUInt64 m_words[2];
};

// The codecs alive (pool 5; inferred the SDK's AkArray over the lower engine's pool; plain data: the pool has no
// static initializer). Role name, not the original's.
struct HwOpusCodecList {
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
    AKRESULT fn_7100991170() override;
    void fn_71009912D0(TUnk_A86010* io_pPosition) override { m_uLoopCount = io_pPosition->m_uBlockCount; }  // slot 12
    AKRESULT fn_7100991F10(SourceCodec* in_pOther) override { return AK_Success; }  // slot 13

    // Gives the decoders back (to be reset), forgets them and frees the buffers (slot 8's body).
    void fn_7100AD2D00();
    void fn_7100AD3360();  // (fn_7100AD3FE0 runs it on every codec)

    AkInt16 m_decoderIds[5];  // +0x8: -1 for none
    AkUInt8 pad_12[0x2];
    AkUInt32 m_uFrame;  // +0x14: the frame slot 10 starts from (role inferred)
    AkUInt8 pad_18[0xC];
    AkInt16 m_nextDecoderIds[5];  // +0x24: -1 for none (role unproven)
    AkUInt8 pad_2E[0x16];
    AkUInt32 m_uDecodeState[3];  // +0x44: cleared by slot 9 (role unproven)
    AkUInt8 pad_50[0x8];
    AkInt16* m_pPcm;        // +0x58: channels * m_iBufferedFrames frames of 960 16-bit samples (pool 5)
    void* m_pBuffer;        // +0x60: pool 5 (role unproven)
    AkReal32* m_pSamples;   // +0x68: channels * 960 floats (pool 5)
    AkUInt8 pad_70[0x14];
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

// The spatial-audio part (the file unit_7100ADA550 ends; see the split lead above). Unreferenced external functions
// over g_spatialSettings.m_fMaxAngleDegrees (roles inferred):
AkReal32 fn_7100AD42F0();  // the angle in radians
AkReal32 fn_7100AD4310();  // the angle as a fraction of 180 degrees
// A falloff for in_fAngle (same unit as fn_7100AD4310): 1 up to a start point, then 1 - t^2 over a range of at least
// 0.25 (role inferred).
AkReal32 fn_7100AD4330(AkReal32 in_fAngle);
// Runs fn_7100AD43A0 on the spatial manager (fn_7100AD6A60 and fn_7100AD6D00 take its address). Both answer an
// AkJobResult (x8 is passed through; fn_7100AD69B0, the same kind of function, builds one).
AkJobResult fn_7100AD4390();
AkJobResult fn_7100AD43A0(SpatialManager* in_pManager);

// The codec factory (fn_7100AD4050) is not written: its argument (a source whose +0x8 holds the format) is not typed
// yet.

#endif
