#ifndef UNIT_7100B6D5C0_H
#define UNIT_7100B6D5C0_H

#include "unit_7100AA8E90.h"
#include "unit_7100B6EB00.h"
#include "AK/Tools/Common/AkLock.h"
#include "AK/SoundEngine/unit_710098CF00.h"  // IAkFileCodec, IAkGrainCodec

// Wwise (Audiokinetic) 2024.1 Vorbis decoder classes of unit_7100B6D5C0 (codec id 4, see
// AK/SoundEngine/unit_7100B6A800.h), no symbols or RTTI: known by their tables only. The names are not the original's.

// What TUnk_E618D8 keeps from +0x60 to +0x120 (value-initialized by its constructor: its zero stores end at +0x12C,
// not at the 8-byte aligned end; the extent and the roles are unproven, the names are not the original's). The table lbl_71011CEA20 removes its entry by its +0x90 value.
// One m_pSeekTable item (the file codec's slot 10 sums both down the table to find a sample's packet; the names are
// not the original's).
struct TUnk_VorbisSeekItem {
    AkUInt16 m_uFrames;  // the packet's sample frames
    AkUInt16 m_uBytes;   // the packet's size in the file
};

struct TUnk_E618D8State {
    AkUInt32 m_uPending;  // +0x0 (TUnk_E618D8 +0x60): slot 3 (inferred ReleaseBuffer) clears it (role unproven)
    AkUInt8 pad_4[0x4];
    // +0x8: how far the decoder got (the file codec TUnk_E61830 sets 1 after reading the format, 3 once the decoder
    // state is set up, and clears m_dsp on Term only from 3 on; role inferred, the name is not the original's)
    AkInt32 m_iDecoderStage;
    AkUInt8 pad_C[0x4];
    // +0x10 (+0x70): the decoder state (its m_pEntry is set when the entry is in the table lbl_71011CEA20, slot 18
    // copies m_uLoopCountInit into its m_uLoopCountCopy)
    TUnk_B6F070Vorbis m_dsp;
    AkUInt8 pad_60[0x1A];
    // The next three come from the format's Vorbis header (the file codec's slot 2); the names are not the original's.
    AkUInt16 m_uLoopEndExtra;    // +0x7A: m_dsp's restart value when more than one loop is left (role inferred)
    AkUInt32 m_uSeekTableSize;   // +0x7C: m_pSeekTable's size in bytes (the file codec's slot 10 walks size / 4 items)
    AkUInt32 m_uDataOffset;      // +0x80: the file offset of the first packet (the file codec's slot 10, sample 0)
    AkUInt8 pad_84[0x2];
    AkUInt16 m_uLoopCountInit;  // +0x86 (+0xE6) (role unproven)
    AkUInt8 pad_88[0x18];
    // +0xA0 (+0x100): pool 5 memory slot 14 frees; the grain codec's slot 5 walks it as (16-bit, 16-bit) pairs
    // (inferred: the seek table; role unproven)
    TUnk_VorbisSeekItem* m_pSeekTable;
    AkUInt8 pad_A8[0x8];
    // +0xB0/+0xB8 (+0x110/+0x118): two positions in the media (slot 25 moves both with it; roles unproven)
    AkUInt8* m_pMediaPos;
    AkUInt8* m_pMediaCursor;
};

class TUnk_E618D8;

// lbl_71011CEA20 (.bss, 0x38 bytes): a table of the Vorbis sources' entries behind a lock at +0x18 (role unproven;
// the name is not the original's).
// Constructed by unit_7100B6BF80's static initializer (fn_7100B6D570: constructor fn_7100B6CD60, the destructor
// fn_7100B6CD90 registered with __cxa_atexit). Its first 0x14 bytes are a bucket array (pointer, count, capacity)
// and an entry count (fn_7100B6D020 frees the array to pool 0 when the count drops to 0; lead: the SDK's AkHashList).
class TUnk_1CEA20 {
public:
    TUnk_1CEA20();  // fn_7100B6CD60 (not written: store order, see unit_7100B6BF80 notes)

    // Removes in_pState's entry (looked up by its +0x90 value) under the lock (unit_7100B6BF80; role unproven).
    void fn_7100B6D020(TUnk_E618D8State* in_pState);

private:
    // The names are not the original's.
    void* m_pBuckets;          // +0x0
    AkUInt32 m_uNumBuckets;    // +0x8
    AkUInt32 m_uReserved;      // +0xC
    AkUInt32 m_uCount;         // +0x10
    CAkLock m_lock;            // +0x18
};
extern TUnk_1CEA20 g_vorbisEntries;  // lbl_71011CEA20 (proposed name)

// table lbl_7100E618D8 (constructor fn_7100B6DAA0, D2 fn_7100B6DB10, D0 fn_7100B6DB70): a Vorbis source over
// in-memory media (0x130 bytes; lead, inferred: the SDK's CAkSrcBankVorbis). The overriders keep the names of the
// slots they override (the first overrider's, see unit_7100ACC4D0.h).
class TUnk_E618D8 : public TUnk_E5EF18 {
public:
    TUnk_E618D8(TUnk_E5BE80* in_pCtx);
    virtual ~TUnk_E618D8();

    void fn_7100AAE5A0() override;                                                      // 3: fn_7100B6DC60
    // 5: fn_7100B6E290: for in_eBehavior 0 or 1 frees the decoder state and the media.
    void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;
    AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) override;  // 6: fn_7100B6E2E0
    AKRESULT fn_7100AAEAD0(AkUInt8* in_pBuffer, AkUInt32 in_uBufferSize) override;     // 13: fn_7100B6DC70
    // 14: fn_7100B6E210: frees the decoder state, the seek table and the media, then runs TUnk_E5EF18's.
    void fn_7100AADEB0() override;
    void fn_7100992120(TUnk_ACD4B0State& io_state) override;  // 15: fn_7100B6DBA0
    AkUInt32 fn_7100ACD4A0() override;                                                  // 16: fn_7100B6E100
    AKRESULT fn_7100AADEC0() override;                                                  // 18: fn_7100B6E280
    bool fn_7100AAE5D0() override;                                                      // 24: fn_7100B6E0C0, true
    // 25: fn_7100B6E0D0: moves m_state's media positions with the media (AK_Success).
    AKRESULT fn_7100AAE5E0(AkUInt8* in_pNewMedia, AkUInt8* in_pOldMedia) override;
    AKRESULT fn_7100AAF6A0() override;                                                  // 28: fn_7100B6E5A0
    AKRESULT fn_7100AAE600(bool in_bEnd) override;                                      // 37: fn_7100B6E710

    TUnk_E618D8State m_state;  // +0x60
    // +0x120: the media the source decodes (the grain codec's slot 5 places m_state.m_pMediaCursor in it; role
    // unproven, the name is not the original's)
    AkUInt8* m_pMedia;
    AkUInt32 m_uMediaValue;  // +0x128 (role unproven; the name is not the original's)
};

// table lbl_7100E618B0 (8 bytes from pool 5, made by fn_7100B6BE60, the codec descriptor's file codec factory): the
// Vorbis codec's file codec; its complete destructor is IAkFileCodec's (fn_7100991F20, the slot both Opus file codecs'
// tables hold), its deleting destructor fn_7100B6DA90 and slot 2 fn_7100B6D5C0 are this unit's (not written). The
// name is not the original's.
class TUnk_E618B0 : public IAkFileCodec {
public:
    AKRESULT fn_7100993760(AkUInt8* io_pDst, AkUInt32 in_uDstSize, AkUInt8* in_pSrc, AkUInt32 in_uSrcSize,
                           AkUInt32& out_uSize) override;  // fn_7100B6D5C0
};

struct TUnk_B6E860Arg;  // what fn_7100B6E860 takes (0x14 bytes read; type not recovered)

// table lbl_7100E61A18 (constructor fn_7100B6E7A0, D2 fn_7100B6EAA0, D0 fn_7100B6EAC0): the Vorbis grain codec
// (0x138 bytes, made by fn_7100B6BEA0, the codec descriptor's grain codec factory): a TUnk_E618D8 without a voice at
// +0x8. Of its interface IAkGrainCodec only the destructor is known: slots 2..6 are its own here, their roles and
// return types unproven.
class TUnk_E61A18 : public IAkGrainCodec {
public:
    TUnk_E61A18();
    // Inline: its D0 (fn_7100B6EAC0) has the body inlined; D2 fn_7100B6EAA0. Both come with the table, whose key
    // function is slot 2.
    virtual ~TUnk_E61A18() {}
    // 2: starts m_source on in_pBuffer (its slot 13); on AK_Success clears its loop count, else stops it (slot 14).
    virtual AKRESULT fn_7100B6E7C0(AkUInt8* in_pBuffer, AkUInt32 in_uBufferSize);
    virtual AKRESULT fn_7100B6E860(TUnk_B6E860Arg* in_pArg);  // 3 (not written)
    virtual void fn_7100B6E960();                              // 4: m_source's slot 3
    virtual AKRESULT fn_7100B6E980(AkUInt32 in_uArg);          // 5 (not written)
    virtual void fn_7100B6EA90();  // 6: m_source's slot 12 (fn_7100ACD170) with 0

    TUnk_E618D8 m_source;  // +0x8
};

#endif
