#ifndef UNIT_7100A66EA0_H
#define UNIT_7100A66EA0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew

// Wwise (Audiokinetic) code of unit_7100A66EA0 with no symbols, no RTTI. The names are not the original's.

// The object fn_7100A6C150 hands out: a function-local static (lbl_71011CB560, guard lbl_71011CB558) built by
// fn_7100A6C1C0 on first use; 0x18 bytes, never destroyed (no destructor: the static registers none). Its five
// slots (table lbl_7100E5D4D8) live in unit_7100A6C1C0: an empty one, one that deletes the object (sized delete of
// 0x18: no virtual destructor, so the static stays trivially destructible), a flag test and two getters.
class TUnk_A6C1C0 {
public:
    TUnk_A6C1C0();  // fn_7100A6C1C0
    virtual void fn_7100A6C220();  // empty
    virtual void fn_7100A6C210();  // deletes the object
    // Whether any of in_uMask's bits is set in m_uFlags.
    virtual bool fn_7100A6C1E0(AkUInt32 in_uMask) const;
    virtual AkUInt32 fn_7100A6C1F0() const;  // m_uFirstLimit
    virtual AkUInt32 fn_7100A6C200() const;  // m_uSecondLimit

    AkUInt32 m_uFlags;        // +0x8: 0 from the constructor (the name is not the original's)
    AkUInt32 m_uFirstLimit;   // +0xC: 0x400000 from the constructor (role unproven; the name is not the original's)
    AkUInt32 m_uSecondLimit;  // +0x10: 0x40 from the constructor (role unproven; the name is not the original's)
};

// Empty, unreferenced (the unit's first function; unit_7100A66EA0.cpp).
void fn_7100A66EA0();

// Hands out the TUnk_A6C1C0 singleton (the source plug-in node's +0x28 slot 10 returns it).
TUnk_A6C1C0* fn_7100A6C150();

// One owned entry of TUnk_A6AAE0 (0x30 bytes from pool 2 with a pool-0 block at +0x18). Only the fields
// TUnk_A6AAE0 resets are declared; the names are roles, not the original's.
struct TUnk_A6AAE0Item {
    // Gives the block back and resets the state (the owning array does it before giving the entry back).
    void reset() {
        if (m_pBlock) {
            fn_710096C3B0(0, m_pBlock);
        }
        m_pBlock = 0;
        m_uBlockSize = 0;
        m_bReady = false;
        m_uState = 1;
    }

    // The group it switches on (TUnk_E5BF98::fn_7100A47A80 rebuilds a TUnk_SwitchArg from +0x0 and +0xD, and
    // fn_7100A6B620 matches both with an entry's group; role names, unproven).
    AkUInt32 m_groupID;     // +0x0
    AkUInt32 m_id;          // +0x4: matched with TUnk_A6B620Item::m_itemID (role unproven)
    AkUInt32 m_uValue;      // +0x8: 0 and 5 are special for kind 4 (fn_7100A47A00, fn_7100A34BC0; role unproven)
    AkUInt8 pad_C[0x1];
    AkUInt8 m_eGroupType;   // +0xD: also the entry's kind (4: fn_7100A47A00, fn_7100A34BC0)
    AkUInt8 pad_E[0x2];
    AkUInt32 m_uUseCount;   // +0x10: TUnk_E5BF98::fn_7100A47680 drops the entries whose item has 0 (role unproven)
    AkUInt8 pad_14[0x4];
    void* m_pBlock;         // +0x18 (pool 0)
    AkUInt32 m_uBlockSize;  // +0x20
    bool m_bReady;          // +0x24
    AkUInt32 m_uState;      // +0x28 (1 after a reset)
    AkUInt8 pad_2C[0x4];
};

// An array of owned entries (items +0, length +8, reserved +0xC; the block from pool 0). Its destructor fn_7100A6AAE0
// and fn_7100A6ABC0 have one body: pop every entry (the last one moves into its place), reset it and give it back to
// pool 2, then give the block back. A member of TUnk_E5A620 (unit_7100A02D00) at +0x50 and of the node root
// TUnk_A4BE10 (unit_7100A48490); named after its destructor.
template <typename T>
struct AkNodeArray;  // unit_7100A48490.h

// What TUnk_A6AAE0::fn_7100A34BC0 appends (12 bytes): 0, 1.0 and the matching entry's value. Role names, not the
// original's.
struct TUnk_A34BC0Item {
    AkUInt32 m_uBase;   // +0x0: 0 (role unproven)
    AkReal32 m_fScale;  // +0x4: 1.0 (role unproven)
    AkUInt32 m_uValue;  // +0x8: the entry's +0x8 (role unproven)
};

class TUnk_A6AAE0 {
public:
    TUnk_A6AAE0() : m_items(0), m_length(0), m_reserved(0) {}
    ~TUnk_A6AAE0();       // fn_7100A6AAE0
    void fn_7100A6ABC0();  // empties it (the destructor's body)
    // Takes the entry with id in_id (its +4) out of the array (the later ones move down) into out_pItem; false when none
    // has it.
    bool fn_7100A6B120(AkUInt32 in_id, TUnk_A6AAE0Item*& out_pItem);
    // For each entry of kind 4 with id in_uID (and a value other than 0 and 5), evaluates its curve (fn_7100A34EB0) and
    // appends a TUnk_A34BC0Item to io_pOut (unit_7100A34280; the TUnk_E54410 slot of the node root and of TUnk_E5B138
    // forward to it).
    void fn_7100A34BC0(AkUInt32 in_uID, AkNodeArray<TUnk_A34BC0Item>* io_pOut);
    // The entry whose m_uValue is in_uValue, else the end (a halving search: the entries are ordered by m_uValue;
    // TUnk_A6C5A0::fn_7100A6CE60 compares the result with the end; not written).
    TUnk_A6AAE0Item** fn_7100A6B1E0(AkUInt32 in_uValue);
    // Grows the reserve to in_uReserve when it is smaller (the node root's fn_7100A515A0 inlines it; role names, not
    // the original's: they read like the SDK's AkArray::Reserve / GrowArray).
    AKRESULT Reserve(AkUInt32 in_uReserve) {
        if (in_uReserve > m_reserved) {
            if (!GrowArray(in_uReserve - m_reserved)) {
                return AK_InsufficientMemory;
            }
        }
        return AK_Success;
    }
    typedef TUnk_A6AAE0Item* Item;
    bool GrowArray(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = m_reserved + in_uGrowBy;
        size_t cbNewSize = sizeof(TUnk_A6AAE0Item*) * uNewReserve;
        TUnk_A6AAE0Item** pNewItems;
        if (m_items) {
            pNewItems = static_cast<TUnk_A6AAE0Item**>(fn_710096C390(0, m_items, cbNewSize));
            if (!pNewItems) {
                return false;
            }
        } else {
            AkUInt32 cItems = m_length;
            pNewItems = static_cast<TUnk_A6AAE0Item**>(fn_710096C370(0, cbNewSize));
            if (!pNewItems) {
                return false;
            }
            if (m_items && m_items != pNewItems) {
                for (AkUInt32 i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) Item;
                    pNewItems[i] = m_items[i];
                }
                fn_710096C3B0(0, m_items);
            }
        }
        m_items = pNewItems;
        m_reserved = uNewReserve;
        return true;
    }

    TUnk_A6AAE0Item** m_items;  // +0x0
    AkUInt32 m_length;          // +0x8
    AkUInt32 m_reserved;        // +0xC
};

struct TUnk_E5D488Value;  // classes/TUnk_E5D488.h

// The object registry behind lbl_71011CA628 (g_pObjectRegistry): classes/TUnk_1CA628.h (its members need
// unit_7100A48490.h, which includes this header).
class TUnk_1CA628;

#endif
