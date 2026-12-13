#ifndef UNIT_7100B6D5C0_H
#define UNIT_7100B6D5C0_H

#include "unit_7100AA8E90.h"

// Wwise (Audiokinetic) 2024.1 Vorbis decoder classes of unit_7100B6D5C0 (codec id 4, see
// AK/SoundEngine/unit_7100B6A800.h), no symbols or RTTI: known by their tables only. The names are not the original's.

// What TUnk_E618D8 keeps from +0x60 to +0x120 (value-initialized by its constructor: its zero stores end at +0x12C,
// not at the 8-byte aligned end; the extent and the roles are unproven, the names are not the original's). The table lbl_71011CEA20 removes its entry by its +0x90 value.
struct TUnk_E618D8State {
    AkUInt32 m_uPending;  // +0x0 (TUnk_E618D8 +0x60): slot 3 (inferred ReleaseBuffer) clears it (role unproven)
    AkUInt8 pad_4[0x24];
    // +0x28 (+0x88): set when the entry is in the table lbl_71011CEA20 (the destructor removes it then; role unproven)
    void* m_pEntry;
    AkUInt8 pad_30[0x24];
    AkUInt32 m_uLoopCountCopy;  // +0x54 (+0xB4): slot 18 copies m_uLoopCountInit into it (role unproven)
    AkUInt8 pad_58[0x2E];
    AkUInt16 m_uLoopCountInit;  // +0x86 (+0xE6) (role unproven)
    AkUInt8 pad_88[0x28];
    // +0xB0/+0xB8 (+0x110/+0x118): two positions in the media (slot 25 moves both with it; roles unproven)
    AkUInt8* m_pMediaPos;
    AkUInt8* m_pMediaCursor;
};

class TUnk_E618D8;

// lbl_71011CEA20 (.bss, 0x38 bytes): a table of the Vorbis sources' entries behind a lock at +0x18 (role unproven;
// the name is not the original's).
class TUnk_1CEA20 {
public:
    // Removes in_pState's entry (looked up by its +0x90 value) under the lock (unit_7100B6BF80; role unproven).
    void fn_7100B6D020(TUnk_E618D8State* in_pState);

private:
    AkUInt8 pad_0[0x38];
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
    void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;                                 // 5: fn_7100B6E290
    AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) override;  // 6: fn_7100B6E2E0
    void fn_7100AAEAD0() override;                                                      // 13: fn_7100B6DC70
    void fn_7100AADEB0() override;                                                      // 14: fn_7100B6E210
    void fn_7100992120() override;                                                      // 15: fn_7100B6DBA0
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

struct TUnk_B6E860Arg;  // what fn_7100B6E860 takes (0x14 bytes read; type not recovered)

// table lbl_7100E61A18 (constructor fn_7100B6E7A0, D2 fn_7100B6EAA0, D0 fn_7100B6EAC0): the Vorbis grain codec
// (0x138 bytes, made by fn_7100B6BEA0): a TUnk_E618D8 without a voice at +0x8. Its interface (the SDK's
// IAkGrainCodec, declared only) is not written: slots 2..6 are its own here, their roles and return types unproven.
class TUnk_E61A18 {
public:
    TUnk_E61A18();
    // Inline: its D0 (fn_7100B6EAC0) has the body inlined; D2 fn_7100B6EAA0. Both come with the table, whose key
    // function is slot 2 (not written yet).
    virtual ~TUnk_E61A18() {}
    virtual AKRESULT fn_7100B6E7C0();                          // 2: runs m_source's slot 13 (not written)
    virtual AKRESULT fn_7100B6E860(TUnk_B6E860Arg* in_pArg);  // 3 (not written)
    virtual void fn_7100B6E960();                              // 4: m_source's slot 3
    virtual AKRESULT fn_7100B6E980(AkUInt32 in_uArg);          // 5 (not written)
    // 6: m_source's slot 12 (fn_7100ACD170) with 0 (not written: TUnk_E5FD28's declaration lacks the argument).
    virtual void fn_7100B6EA90();

    TUnk_E618D8 m_source;  // +0x8
};

#endif
