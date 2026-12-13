#ifndef UNIT_7100A35800_H
#define UNIT_7100A35800_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) 2024.1 sound engine code of unit_7100A35800 (no source yet). No symbols or RTTI: the names are
// not the original's.

// A reference-counted record TUnk_A38D40 points at (a table; count at +0xBC, a second counter at +0xD0, an id at
// +0xC4). Not laid out yet.
class TUnk_A38D40Item;

// An array of records (items, count, reserved; pool 0) the play-and-continue action keeps at +0x120 (constructor
// zeroes it). Named after its member fn_7100A38D40; the name is not the original's.
class TUnk_A38D40 {
public:
    // Drops a reference on each record it holds (+0xD0 and +0xBC lowered; at zero the record's slot 2 runs and its
    // block goes back to pool 0), empties itself, then copies in_rOther's (fn_7100A38E00) and returns itself (lead,
    // inferred: a copy assignment).
    TUnk_A38D40& fn_7100A38D40(const TUnk_A38D40& in_rOther);
    // True when in_pItem is one of its records.
    bool fn_7100A391A0(TUnk_A38D40Item* in_pItem);

    TUnk_A38D40Item** m_pItems;  // +0x0
    AkUInt32 m_uLength;          // +0x8
    AkUInt32 m_ulReserved;       // +0xC
};

#endif
