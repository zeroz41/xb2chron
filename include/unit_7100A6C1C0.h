#ifndef UNIT_7100A6C1C0_H
#define UNIT_7100A6C1C0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A6C1C0 with no symbols or RTTI; the names are not the original's.

class TUnk_A0B2C0;
class TUnk_A4BE10;

// The object TUnk_A6C5A0 keeps at +8 (handed out by fn_7100A6C680); its layout is in unit_7100A02D00.h, next to the
// entry list it holds.
struct TUnk_A6C680;
struct TUnk_A0B8D0Entry;
// What TUnk_A6C5A0::fn_7100A6D000 hands out (a member at +0x20 or +0x8 of the objects it looks at; fn_7100ABD600 reads
// a count at its +0x8). Not recovered; named after the function, not the original's.
class TUnk_A6D000Item;

// A member that follows a TUnk_A0B2C0 (0x18 bytes: the TUnk_A0B2C0 it serves at +0, an object of its own at +8). A
// member of TUnk_E5A830 (unit_7100A02D00) at +0xB0 and of the node root TUnk_A4BE10 (unit_7100A48490) at +0xB0; both
// destructors call fn_7100A6C5A0 out of line. Named after its destructor; the name is not the original's.
class TUnk_A6C5A0 {
public:
    TUnk_A6C5A0(TUnk_A0B2C0* in_pOwner) : m_pOwner(in_pOwner), m_pTarget(0), m_pAux(0) {}
    ~TUnk_A6C5A0();  // fn_7100A6C5A0
    // The object at +8, made when in_bCreate (keys compared by address; TUnk_E5A830 passes null for both).
    TUnk_A6C680* fn_7100A6C680(const void* in_pKey1, const void* in_pKey2, bool in_bCreate);
    // Sets entry in_index of the object at +8; true on a change.
    bool fn_7100A6D120(AkUInt8 in_index, AkUInt32 in_id, bool in_bFlag);
    // Entry in_index of the object at +8 (TUnk_E5A830 passes null as the key), or null.
    TUnk_A0B8D0Entry* fn_7100A6D080(AkUInt8 in_index, const void* in_pKey);
    // What the node root's slot 65 answers for in_pKey (the item kept for the key at +0x10, else +0x8's, else the
    // owner's; not written).
    TUnk_A6D000Item* fn_7100A6D000(const void* in_pKey);
    // Entry in_index's value for in_pNode (its own property list or override first, then the entries for in_pKey;
    // a float converted, or a byte); not written. TUnk_A4BE10::fn_7100A51290 forwards to it.
    AkInt32 fn_7100A6CE60(AkUInt8 in_index, const void* in_pKey, TUnk_A4BE10* in_pNode);
    // Called by the node root's fn_7100A4EF80 with the node (0x134 bytes; not written).
    AkUInt32 fn_7100A6CD20(const void* in_pKey, TUnk_A4BE10* in_pNode);

    TUnk_A0B2C0* m_pOwner;   // +0x0
    TUnk_A6C680* m_pTarget;  // +0x8 (the name is not the original's)
    void* m_pAux;            // +0x10 (role unproven; the name is not the original's)
};

// Sets the sound engine's buffer settings: g_uSampleRate, g_uNumSamplesPerFrame, the buffer tick and its quarter
// g_uQuarterBufferTickMs and two derived counts (inferred AkAudioLibSettings::SetAudioBufferSettings; not written).
void fn_7100A6D590(AkUInt32 in_uSampleRate, AkUInt32 in_uNumSamplesPerFrame);

#endif
