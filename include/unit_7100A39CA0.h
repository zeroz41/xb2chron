#ifndef UNIT_7100A39CA0_H
#define UNIT_7100A39CA0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// What TUnk_A39CA0::m_pShared points at: a counted object (count at +0x28) with a list of entries (+0x0) whose
// objects the destructor resets before the last owner frees it (fn_7100A39210, then pool 0). Not mapped; the name is
// not the original's.
struct TUnk_A39CA0Shared {
    // fn_7100A39560 (unit_7100A35800): hands in_iDelta to fn_7100A32D40 for the object of each entry of the list
    // (TUnk_9FA300::fn_71009FA520 passes 0; role unproven).
    void fn_7100A39560(AkInt32 in_iDelta);
    // fn_7100A395A0 / fn_7100A39600 (unit_7100A35800): count a pause up / down (+0xD8) on the object of each entry
    // of the list; the voice's pause (fn_7100A434F0) and resume (fn_7100A435C0) call them (roles from those callers).
    void fn_7100A395A0();
    void fn_7100A39600();
};

// A 0x10-byte member with an out-of-line constructor (fn_7100A39CA0: no shared object, id -1) and destructor
// (fn_7100A39CC0: drops its count on the shared object). The size: TUnk_9FA300's constructor zeroes its own field at
// the member's +0x10, and neither TUnk_E56BF8's constructor nor fn_7100A24880 writes there. Held by TUnk_E56BF8 (+0x90), TUnk_9FA300 and the owner of
// fn_7100A24880; the track context passes it to the track's slot 46. No table; the name is not the original's.
class TUnk_A39CA0 {
public:
    TUnk_A39CA0();   // fn_7100A39CA0
    ~TUnk_A39CA0();  // fn_7100A39CC0

    TUnk_A39CA0Shared* m_pShared;  // +0x0 (role unproven)
    AkInt32 m_iId;                 // +0x8: -1 when built (role unproven)

private:
    AkUInt8 pad_C[0x4];
};

#endif
