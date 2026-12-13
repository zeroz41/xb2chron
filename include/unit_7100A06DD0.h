#ifndef UNIT_7100A06DD0_H
#define UNIT_7100A06DD0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_71009743E0.h"
#include "unit_7100A90F00.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100A06DD0, no symbols or RTTI: the names are not the original's.

class TUnk_E59980;

// table 0x7100E5A348 (one slot, fn_7100A084A0, over TUnk_E5C0D8's; 0x20 bytes): a fade of a bus (TUnk_E59980) that a
// transition drives. unit_71009F7060's fn_7100A006E0 makes one in the bus's lists at +0x138 / +0x160 and starts its
// transition (fn_7100A919A0); the bus's destructor stops every one (fn_7100A08430). Role names, not the original's.
class TUnk_E5A348 : public TUnk_E5C0D8 {
public:
    // fn_7100A084A0 (not written; stores the new value at m_fValue).
    void fn_7100A43E80(AkInt64 in_eTarget, AkReal32 in_fValue, bool in_bTerminated) override;
    // Gives the running transition back to the transition manager and clears it; AK_Success.
    AKRESULT fn_7100A08430();

    TUnk_E59980* m_pBus;          // +0x8 (role unproven)
    TUnk_A90F80* m_pTransition;   // +0x10
    AkReal32 m_fValue;            // +0x18: slot fn_7100A084A0 stores the new value (role unproven)
    bool m_bActive;               // +0x1C (role unproven)
};

// A reference-counted list of 0x28-byte items (no table; items at +0x0, count +0x8, capacity +0xC, count of references
// +0x10, not atomic). TUnk_E5A360 (the voice for kind-1 parameters) keeps one. Inferred the SDK's CAkContinuationList
// role; named after its release function, the name is not the original's.
class TUnk_A06E20 {
public:
    void fn_7100A06E10();  // adds a reference (not written)
    // Drops a reference; at 0 each item's two engine objects go to fn_7100A3A2C0, the items are destroyed
    // (fn_7100A06C30), the array and the list go back to pool 0 (not written).
    void fn_7100A06E20();

private:
    AkUInt8 pad_0[0x10];

public:
    AkInt32 m_iRefCount;  // +0x10 (the name is not the original's)
};

// A plug-in's data block (pointer and size) for a kind, game object and id, from the 0x28-byte entries of the table at
// lbl_71011CACD8; the entry of game object -1 answers when there is none for the object (callers: the source plug-in
// node's fn_7100ACE470, TUnk_E5F358::fn_7100ABD220, both with kind 0; not written, role unproven).
void fn_7100A071C0(AkUInt32 in_uKind, AkUInt64 in_gameObjID, AkUInt32 in_uID, void*& out_rpData,
                   AkUInt32& out_rDataSize);
// The lower engine's term (fn_7100A988F0) calls it: gives back the 0x28-byte entries of lbl_71011CACD8 and their
// table (not written; role unproven).
void fn_7100A072C0();

#endif
