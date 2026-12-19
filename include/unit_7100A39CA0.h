#ifndef UNIT_7100A39CA0_H
#define UNIT_7100A39CA0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AkAudiolib/Common/AkStatePoolList.h"
#include "unit_7100A48490.h"  // AkNodeArray

class TUnk_E5B720;  // unit_7100A31FE0.h
class TUnk_A38D40;  // unit_7100A35800.h
struct TUnk_9FA500Record;  // unit_71009F6DB0.h
struct TUnk_A34460Subscriber;  // unit_7100A34280.h

// What a point maps the context's output with (base + output * scale; role names, not the original's).
struct TUnk_A39CA0Scale {
    AkReal32 m_fBase;   // +0x0 (role unproven)
    AkReal32 m_fScale;  // +0x4 (role unproven)
};

// A value range fn_7100A39760 hands out for a context without a buffer: the point's mapping of the context's output
// and of its point's value (role names, not the original's).
struct TUnk_A39CA0Ramp {
    AkReal32 m_fStart;  // +0x0 (role unproven)
    AkReal32 m_fEnd;    // +0x4 (role unproven)
};

// One point an entry's context gives (0xC bytes; fn_7100A39640 and fn_7100A39760 test bit m_uBit of the caller's
// mask; role names, not the original's).
struct TUnk_A39CA0Point {
    TUnk_A39CA0Scale m_scale;  // +0x0
    AkUInt32 m_uBit;           // +0x8 (role unproven)
};

// One entry of TUnk_A39CA0Shared's list (0x20 bytes): a referenced context, the points fn_7100A393C0 has the
// caller's object fill in for it, and whether it counted itself in the context's m_sCount. Role names, not the
// original's.
struct TUnk_A39CA0Item {
    // The list's Init builds its pool items empty (fn_7100A39E40).
    TUnk_A39CA0Item() : m_pCtx(0), m_bCounted(false) {}

    TUnk_E5B720* m_pCtx;                     // +0x0
    AkNodeArray<TUnk_A39CA0Point> m_points;  // +0x8
    bool m_bCounted;                         // +0x18
};

// TUnk_A39CA0Shared's list: its destructor (fn_7100A39220) releases each item's context (and its counts) and points,
// then empties the list and frees its blocks. Out of line: TUnk_A39CA0Shared's destructor (fn_7100A39210) is a bare
// branch to it. The name is not the original's.
struct TUnk_A39CA0List : public AkKeepPoolList<TUnk_A39CA0Item> {
    ~TUnk_A39CA0List();
};

// What TUnk_A39CA0::m_pShared points at (0x30 bytes from pool 0, made by fn_7100A39E40): a list of entries, one per
// context, and an owner count the last owner's TUnk_A39CA0 destructor drops to 0 before it deletes it. Its members are
// in unit_7100A35800. Lead (inferred, not applied): the SDK's modulator data of a voice. The name is not the
// original's.
struct TUnk_A39CA0Shared {
    TUnk_A39CA0Shared();   // fn_7100A391F0
    ~TUnk_A39CA0Shared();  // fn_7100A39210: only its list's destructor (fn_7100A39220)
    // True when in_pCtx has an entry.
    bool fn_7100A39540(TUnk_E5B720* in_pCtx);
    // Hands in_iDelta to fn_7100A32D40 for the context of each entry (TUnk_9FA300::fn_71009FA520 passes 0; role
    // unproven).
    void fn_7100A39560(AkInt32 in_iDelta);
    // Registers in_pCtx for the trigger (unit_7100A35800, not written; TUnk_E5B5A0::fn_7100A2C4C0 calls it after it
    // made sure the shared object exists, and on AK_Success hands m_iId to fn_7100A39560).
    AKRESULT fn_7100A393C0(TUnk_E5B720* in_pCtx, const TUnk_9FA500Record& in_params,
                           const TUnk_A34460Subscriber& in_subscriber);
    // Counts a step on each entry's context (m_iCurrent); a context not in state 3 that has reached m_iEnd takes its
    // point's value as its output and drops the point (fn_7100A430F0 and the voice's pause fn_7100A434F0 call it; role unproven).
    void fn_7100A395A0();
    // Takes the step back (m_iCurrent) on each entry's context (the voice's resume fn_7100A435C0 calls it).
    void fn_7100A39600();
    // Counts the points whose bit is set in *in_pMask: in *out_puBuffered those whose context's point has a buffer
    // and frames, the others in *out_puScalar (TUnk_E60248::fn_7100ACEDD0 calls it; role names).
    void fn_7100A39640(const AkUInt64* in_pMask, AkUInt32* out_puBuffered, AkUInt32* out_puScalar);
    // For the points whose bit is set in *in_pMask: a context with a buffer gives the buffer and the point's scale
    // (out_ppBuffers / out_pScales, up to *io_puBuffered), any other the range of its output (out_pRamps, up to
    // *io_puScalar); both counts come back in the same places (TUnk_E60248::fn_7100ACEDD0; role names).
    void fn_7100A39760(const AkUInt64* in_pMask, TUnk_A39CA0Scale* out_pScales, TUnk_A39CA0Ramp* out_pRamps,
                       AkReal32** out_ppBuffers, AkUInt32* io_puBuffered, AkUInt32* io_puScalar);
    // The product, over the points whose bit is set in in_uMask, of m_fBase + the context's m_fOutput * m_fScale
    // (1 when none; TUnk_E60248::fn_7100ACEDD0 calls it; role unproven).
    AkReal32 fn_7100A398A0(const AkUInt64& in_uMask);
    // The same product over the context's current output (its point's when it has one, fn_7100AB81C0 calls it; role
    // unproven).
    AkReal32 fn_7100A39A80(const AkUInt64& in_uMask);
    // Empties each entry's points, taking back its count in the context's m_sCount (fn_7100A44490, fn_7100A445A0).
    void fn_7100A39700();
    // Adds each entry's context of state in_eState to io_pCtxs (fn_7100A38FC0).
    void fn_7100A39C40(AkInt32 in_eState, TUnk_A38D40* io_pCtxs);

    TUnk_A39CA0List m_entries;                  // +0x0
    AkInt32 m_iRefCount;                          // +0x28: 1 when built
};

// A 0x10-byte member with an out-of-line constructor (fn_7100A39CA0: no shared object, id -1) and destructor
// (fn_7100A39CC0: drops its count on the shared object). The size: TUnk_9FA300's constructor zeroes its own field at
// the member's +0x10, and neither TUnk_E56BF8's constructor nor fn_7100A24880 writes there. Held by TUnk_E56BF8 (+0x90), TUnk_9FA300 and the owner of
// fn_7100A24880; the track context passes it to the track's slot 46. No table; the name is not the original's.
class TUnk_A39CA0 {
public:
    TUnk_A39CA0();   // fn_7100A39CA0
    ~TUnk_A39CA0();  // fn_7100A39CC0

    // Makes the shared object (pool 0) with a list of 4 entries; AK_Fail when it cannot be allocated (callers
    // fn_7100A2C4C0; role unproven).
    AKRESULT fn_7100A39E40();
    // Drops this owner: empties each entry's context's voices (and its m_bStopVoice), deletes the shared object
    // with its last owner and forgets it (the destructor's body; fn_7100A22F00 calls it; role unproven).
    void fn_7100A39D80();

    TUnk_A39CA0Shared* m_pShared;  // +0x0 (role unproven)
    AkInt32 m_iId;                 // +0x8: -1 when built (role unproven)

private:
    AkUInt8 pad_C[0x4];
};

// Empty, with no references in code or data (4 bytes between fn_7100A3AC80 and TUnk_E5BCB0's constructor; role
// unknown).
void fn_7100A3AD80();

#endif
