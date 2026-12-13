#ifndef UNIT_7100A70AE0_H
#define UNIT_7100A70AE0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100A70AE0 with no symbols, no RTTI. The names are not the original's.

class TUnk_A70410;
class TUnk_A72000;
class TUnk_E5DE88;
class TUnk_E5DFD8;
class TUnk_E5DF68;

// A per-game-object tracker of TUnk_E5DE88 objects (vtable lbl_7100E5E048, 0x110 bytes from pool 4, made on demand
// by TUnk_E5DFD8::fn_7100A70410 and TUnk_E5DF68::fn_7100A708C0 and kept in the game object's m_pTracker). It counts
// the objects whose slots 6..9 answer true (+0xD0..+0xDC) and keeps them in a list (+0xC8) and a table keyed by
// their TUnk_E5DFD8::fn_7100A70840 value (+0x20).
class TUnk_E5E048 {
public:
    TUnk_E5E048();                                   // fn_7100A71030
    virtual ~TUnk_E5E048();                          // fn_7100A710E0 (D0 fn_7100A71550)
    virtual AKRESULT fn_71009DA480(AkUInt64 in_id);  // inherited from the components' base: returns AK_Success

    // Adds / removes a TUnk_E5DFD8 (counts its slot 6..9 answers, links it).
    void fn_7100A71580(TUnk_E5DFD8* in_pObj);
    void fn_7100A71700(TUnk_E5DFD8* in_pObj);
    void fn_7100A71920(TUnk_E5DFD8* in_pObj);
    void fn_7100A72000(TUnk_A72000* in_pArg);
    // Adds / removes a TUnk_E5DF68.
    void fn_7100A71B90(TUnk_E5DF68* in_pObj);
    void fn_7100A71C00(TUnk_E5DF68* in_pObj);
    void fn_7100A73E00(TUnk_A72000* in_pArg, AkUInt32 in_uKey, AkReal32 in_fGain);
    // Whether the tracker holds an entry for a key (TUnk_9FA300::fn_71009FAC30's value).
    bool fn_7100A74440(AkUInt32 in_uKey);
    // Read by the spatial-audio component TUnk_E60678 (unit_7100B28E90) through its game object's m_pTracker.
    bool fn_7100A71D30();      // +0x5C > 0 and (+0xD0 > 0 or +0x58 != 0)
    bool fn_7100A71D70();      // +0xD4 > 0
    bool fn_7100A71D80();      // +0xD8 > 0
    AkReal32 fn_7100A71F20();
    void fn_7100A737C0();

    TUnk_A70410* m_pGameObj;  // +0x8
    AkUInt8 pad_10[0x100];
};

#endif
