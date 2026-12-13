#ifndef UNIT_7100ABA820_H
#define UNIT_7100ABA820_H

#include "unit_7100ACAA40.h"
#include "unit_7100AA8E90.h"
#include "unit_7100A02D00.h"

// Wwise (Audiokinetic) voice pipeline nodes that unit_7100ABA820 builds (their bodies are in unit_7100ACAA40). No
// symbols, no RTTI; the names are not the original's.

class TUnk_9FA300;  // the voice context (unit_71009F6DB0.h); inferred: the same object the sources keep at +0x18

// A pass-through node (vtable lbl_7100E5F988, 0x38 bytes; made by fn_7100AC52C0): forwards to its input, and resets
// its state before going virtual.
class TUnk_E5F988 : public TUnk_ACADC0 {
public:
    virtual ~TUnk_E5F988() {}  // fn_7100ACAEE0 (D0 fn_7100ACAF00)
    virtual void fn_7100993B50() override;  // fn_7100ACAE50: does nothing
    virtual void fn_7100AAE5A0() override;  // fn_7100ACAE60
    virtual AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) override;  // fn_7100ACAE80
    virtual void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;  // fn_7100ACAE90

    TUnk_AAF810 m_state;  // +0x10 (the name is not the original's)
};

// A resampling node (vtable lbl_7100E5F9F8, 0xF8 bytes; made by fn_7100AC7780; inferred SDK CAkVPLPitchNode): pulls
// its input's buffer into m_inputBuffer and resamples it into m_outputBuffer.
class TUnk_E5F9F8 : public TUnk_ACADC0 {
public:
    virtual ~TUnk_E5F9F8() {}  // fn_7100ACBA10 (D0 fn_7100ACBA30)
    virtual void fn_7100AAE5A0() override;  // fn_7100ACB4D0
    virtual AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) override;  // fn_7100ACB540
    virtual void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;  // fn_7100ACB710
    // fn_7100ACB7C0: behavior 1 drops the input buffer's frames; AK_Success once the input ended.
    virtual AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) override;
    virtual AKRESULT fn_7100ACD470() override;  // fn_7100ACB7F0
    virtual void fn_7100993B70(AkUInt32 in_uFrames) override;  // fn_7100ACB880

    // Init: keeps the voice context, then sets the resampler up for the format.
    AKRESULT fn_7100ACB8C0(const AkAudioFormat& in_format, TUnk_9FA300* in_pCtx, AkUInt32 in_uSampleRate);
    // Moves the input buffer's data pointer by the distance its memory moved (body: wip near miss).
    void fn_7100ACB930(AkUInt8* in_pNewBase, AkUInt8* in_pOldBase);
    // Takes the input's channel index function for the resampler's table.
    void fn_7100ACB9B0(const AkAudioFormat& in_format);

    TUnk_AA8F70 m_resampler;     // +0x10 (the name is not the original's)
    TUnk_A04380 m_inputBuffer;   // +0x80: the input's buffer (the name is not the original's)
    TUnk_A04380 m_outputBuffer;  // +0xB0: handed out, released by slot 3 (the name is not the original's)
    AkUInt8 pad_E0[8];
    TUnk_9FA300* m_pCtx;  // +0xE8: set by the init (the name is not the original's)
    // +0xF0: set when the input answered AK_NoMoreData; stops forwarding VirtualOff (the name is not the original's)
    bool m_bInputEnded;
    AkUInt8 pad_F1;
    bool m_bFirstRun;  // +0xF2: set by the init (role inferred; the name is not the original's)
};

// A node base of the effect-like nodes (vtable lbl_7100E5FA68; abstract: its deleting destructor fn_7100ACBC80 traps;
// built inline by fn_7100AC8F80 for lbl_7100E5FB18). Its members at +0x10 (table lbl_7100E5EBB8) and +0x38 (table
// lbl_7100E5AA88, unit_7100A02D00) are not declared yet. Slots 13..19 stay pure (named after lbl_7100E5FB18's).
class TUnk_E5FA68 : public TUnk_ACADC0 {
public:
    virtual ~TUnk_E5FA68();  // fn_7100ACBC00
    // fn_7100ACBA70: behavior 0 clears m_bEnded; otherwise nothing once ended.
    virtual void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;
    // fn_7100ACBAA0: AK_Success once ended.
    virtual AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) override;
    virtual void fn_7100ACBAD0();
    virtual void fn_7100ACC030() = 0;
    virtual void fn_7100ACC070() = 0;
    virtual void fn_7100ACC210() = 0;
    virtual void fn_7100ACBC90() = 0;
    virtual void fn_7100ACBCC0() = 0;
    virtual void fn_7100ACC220() = 0;
    virtual void fn_7100ACC170() = 0;

    AkUInt8 pad_10[0xC8];
    bool m_bEnded;  // +0xD8: the effect ran out of data (the name is not the original's)
    AkUInt8 pad_D9[7];
};

#endif
