#ifndef UNIT_7100A66EA0_H
#define UNIT_7100A66EA0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A66EA0 with no symbols, no RTTI. The names are not the original's.

// The object fn_7100A6C150 hands out: a function-local static (lbl_71011CB560, guard lbl_71011CB558) built by
// fn_7100A6C1C0 on first use.
class TUnk_A6C1C0;

// Hands out the TUnk_A6C1C0 singleton (the source plug-in node's +0x28 slot 10 returns it).
TUnk_A6C1C0* fn_7100A6C150();

// One owned entry of TUnk_A6AAE0 (0x30 bytes from pool 2 with a pool-0 block at +0x18); declared when its users are.
struct TUnk_A6AAE0Item;

// An array of owned entries (items +0, length +8, reserved +0xC; the block from pool 0). Its destructor fn_7100A6AAE0
// and fn_7100A6ABC0 have one body: pop every entry (the last one moves into its place), reset it and give it back to
// pool 2, then give the block back. A member of TUnk_E5A620 (unit_7100A02D00) at +0x50 and of the node root
// TUnk_A4BE10 (unit_7100A48490); named after its destructor.
class TUnk_A6AAE0 {
public:
    TUnk_A6AAE0() : m_items(0), m_length(0), m_reserved(0) {}
    ~TUnk_A6AAE0();       // fn_7100A6AAE0
    void fn_7100A6ABC0();  // empties it (the destructor's body)

    TUnk_A6AAE0Item** m_items;  // +0x0
    AkUInt32 m_length;          // +0x8
    AkUInt32 m_reserved;        // +0xC
};

#endif
