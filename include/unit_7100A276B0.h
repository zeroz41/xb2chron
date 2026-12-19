#ifndef UNIT_7100A276B0_H
#define UNIT_7100A276B0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/Common/AkIndexable.h"
#include "unit_710096A780.h"
#include "unit_7100A48490.h"   // TUnk_E54410, AkNodeArray
#include "unit_7100A66EA0.h"   // TUnk_A6AAE0
#include "unit_71009F6DB0.h"   // TUnk_9DA4A0::Curve
#include "unit_710097EF80.h"   // g_pSwitchMgr, TUnk_SwitchArg
#include "unit_7100A89490.h"   // AkStateMap
#include "unit_7100AA8E90.h"   // TUnk_AAF810
#include "unit_710096C4C0.h"   // TUnk_E53E80 (g_pluginServiceAllocA)
#include "AkAudiolib/Common/AkHashTable.h"      // AkHashTableBase, TUnk_A2A600
#include "AkAudiolib/Common/AkPluginServices.h" // AkRamp
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew

// Wwise (Audiokinetic) 2024.1 code with no symbols or RTTI; the names are placeholders and roles, not the original's.

// A value range of a TUnk_A28420 (8 bytes; fn_7100A283A0 tests min <= value <= max). Role names.
struct TUnk_A28420Range {
    AkReal32 m_fMin;
    AkReal32 m_fMax;
};

// One child's curve of TUnk_E5B138 (0x20 bytes from pool 16; constructor fn_7100A28420, destructor fn_7100A28440, given
// back with AkDelete). The curve is set from bank data by fn_7100984B20; on success fn_7100A284C0
// derives the value ranges. Named after its constructor; the names are not the original's.
struct TUnk_A28420 {
    TUnk_A28420();  // fn_7100A28420
    // fn_7100A28440: gives the ranges (their block to pool 0, the array to pool 2) and the curve's points back. A
    // destructor: TUnk_E5B138 calls it out of line (the complete-object symbol is an alias, which clang never inlines).
    ~TUnk_A28420();
    // Builds m_pRanges from the curve (not written).
    void fn_7100A284C0();
    // Whether the curve has ranges and in_fValue lies in none of them.
    bool fn_7100A283A0(AkReal32 in_fValue);

    TUnk_9DA4A0::Curve m_curve;                 // +0x0
    AkNodeArray<TUnk_A28420Range>* m_pRanges;  // +0x18 (pool 2)
};

// The container of table lbl_7100E5ACF8 (constructor fn_7100A24200; its destructor fn_7100A24260 clears its children's
// owner, fn_7100A24CC0 sets it). Not declared yet.
class TUnk_E5ACF8;

// table 0x7100E5B138 (constructor fn_7100A276B0, made from pool 2 by fn_7100A277F0; destructor fn_7100A27700, D0
// fn_7100A277C0); 0x50 bytes; an index-4 object of type 8. TUnk_E54410 at +0x18 (sub-table +0x58: thunk fn_7100A27860).
// It keeps a curve per child id and a switch group whose value picks the children whose ranges hold it (lead,
// inferred: the SDK's blend-track layer, CAkLayer). Named after its table; the names are not the original's.
class TUnk_E5B138 : public TUnk_E5AB90, public TUnk_E54410 {
public:
    TUnk_E5B138();
    ~TUnk_E5B138() override;
    static TUnk_E5B138* fn_7100A277F0();

    AkUInt32 fn_7100A083C0() override;  // fn_7100A286D0: 0
    AkUInt32 fn_7100A083D0() override;  // fn_7100A286E0: type 8
    void fn_7100A08420() override;      // fn_7100A286F0: index 4
    AKRESULT fn_7100A4CFA0(AkNodeArray<TUnk_A34BC0Item>* io_pOut, AkUInt32 in_uID) override;  // fn_7100A27830

    // Sets (or with no points removes) the curve of child in_childID from bank data; AK_InsufficientMemory when the
    // child's entry cannot be made.
    AKRESULT fn_7100A27DE0(AkUInt32 in_childID, TUnk_9DA4A0::Point* in_pPoints, AkUInt32 in_uNumPoints);
    void fn_7100A28200(TUnk_E5ACF8* in_pOwner);
    // Whether the group's value for in_pKey lies outside all of the child's ranges (false without a group, a curve or
    // ranges).
    // By value: the layer context's fn_7100A237C0 copies its key to the stack for every call.
    bool fn_7100A28220(AkUInt32 in_childID, TUnk_SwitchRtpcKey in_key);
    TUnk_A28420* fn_7100A28340(AkUInt32 in_childID);
    // The child id at in_uIndex; its curve entry in *out_ppEntry when given.
    AkUInt32 fn_7100A28400(AkUInt32 in_uIndex, TUnk_A28420** out_ppEntry);

    TUnk_A6AAE0 m_rtpcs;                              // +0x20 (role unproven)
    AkStateMap<AkUInt32, TUnk_A28420*> m_children;   // +0x30: curve per child id
    TUnk_E5ACF8* m_pOwner;                           // +0x40: the container holding it
    TUnk_SwitchArg m_group;                          // +0x48: kind 8 without one
};

// A 64-bit counter (lbl_71011CB228; proposed name, not the original's): fn_7100A29550 hands out its next value cut
// to 56 bits, the entry constructor fn_7100A29630 takes its id from it.
extern AkUInt64 g_uNextEntryID;

// The lower engine's init (fn_7100A98850) calls it last: clears g_uNextEntryID (a release store; role unproven).
void fn_7100A29540();
// The next id of g_uNextEntryID (atomic increment, low 56 bits; callers in the lower engine's mixing nodes).
AkUInt64 fn_7100A29550();

// The +0x80 array of a TUnk_A29570: items from a plug-in allocator (its slot 3 frees them). It reads like the SDK's
// AkArray over AkPluginArrayAllocator (allocator, items, length, reserved); the element type is not recovered. The
// names are not the original's.
struct TUnk_A29570Items {
    TUnk_A29570Items() : m_pAllocator(0), m_pItems(0), m_uLength(0), m_uReserved(0) {}

    // Empties it and gives the items back (the SDK's AkArray::Term role).
    void Term() {
        if (m_pItems) {
            m_uLength = 0;
            m_pAllocator->Free(m_pItems);
            m_pItems = 0;
            m_uReserved = 0;
        }
    }
    // Takes in_src's items and allocator and leaves in_src empty (the SDK's AkArray::Transfer role).
    void Transfer(TUnk_A29570Items& in_src) {
        Term();
        m_pItems = in_src.m_pItems;
        m_pAllocator = in_src.m_pAllocator;
        m_uLength = in_src.m_uLength;
        m_uReserved = in_src.m_uReserved;
        in_src.m_pItems = 0;
        in_src.m_uLength = 0;
        in_src.m_uReserved = 0;
    }

    AK::IAkPluginMemAlloc* m_pAllocator;  // +0x0
    AkUInt8* m_pItems;                    // +0x8 (element type not recovered)
    AkUInt32 m_uLength;                   // +0x10
    AkUInt32 m_uReserved;                 // +0x14
};

// The +0x98 block of a TUnk_A29570: given back to its allocator only when owned (TUnk_E5F250::fn_7100AB8000 drops a
// borrowed one). The names are not the original's.
struct TUnk_A29570Owned {
    TUnk_A29570Owned() : m_pAllocator(0), m_pData(0), m_bOwned(false) {}
    // Assignments take the other's block and allocator after giving their own back; the owned flag stays (the
    // entry's assignment in fn_7100A29980 copies no flag).
    TUnk_A29570Owned& operator=(const TUnk_A29570Owned& in_other) {
        Free();
        m_pData = in_other.m_pData;
        m_pAllocator = in_other.m_pAllocator;
        return *this;
    }

    void Free() {
        if (m_pData && m_bOwned) {
            m_pAllocator->Free(m_pData);
            m_bOwned = false;
        }
        m_pData = 0;
    }
    // Takes in_src's block, allocator and ownership (in_src is left without them).
    void Transfer(TUnk_A29570Owned& in_src) {
        Free();
        m_pData = in_src.m_pData;
        m_pAllocator = in_src.m_pAllocator;
        in_src.m_pData = 0;
        m_bOwned = in_src.m_bOwned;
        in_src.m_bOwned = false;
    }

    AK::IAkPluginMemAlloc* m_pAllocator;  // +0x0
    AkUInt8* m_pData;                     // +0x8 (type not recovered)
    bool m_bOwned;                        // +0x10
};

// The 0x40-byte value block of a TUnk_A29570 (+0x30), copied whole; set to these values by its constructors. Roles
// unproven; the names are not the original's.
struct TUnk_A29570Params {
    AkReal32 m_fValue0 = 1.0f;   // +0x0
    AkReal32 m_fValue1 = 0.0f;   // +0x4
    AkReal32 m_fValue2 = 1.0f;   // +0x8
    AkReal32 m_fValue3 = 0.0f;   // +0xC
    AkUInt64 m_uValue4 = 0;      // +0x10
    AkReal32 m_fValue6 = 0.0f;   // +0x18
    AkReal32 m_fValue7 = 1.0f;   // +0x1C
    AkReal32 m_fValue8 = 1.0f;   // +0x20
    AkUInt32 m_uMask = 0xFFFFFFFF;  // +0x24
    AkReal32 m_fValue9 = 1.0f;   // +0x28
    AkReal32 m_fValue10 = 0.0f;  // +0x2C
    AkUInt64 m_uValue11 = 0;     // +0x30
    AkReal32 m_fValue13 = 1.0f;  // +0x38
    AkUInt16 m_uCount = 0;       // +0x3C
    AkUInt8 m_bEnabled = 1;      // +0x3E

private:
    // Never set; copies move it with the block (they copy all 0x40 bytes, so it is no tail padding).
    AkUInt8 pad_3F;
};

// The first 0xB0 bytes of a TUnk_A29570: its key, id, values and memory. Copies take them in one run before the
// block's assignment, and its destructor terms the items before the block goes, after the entry's own members are
// gone (the entry's destructors in fn_7100A29980 / fn_7100A2A3C0 run in that order). The name is not the original's.
struct TUnk_A29570Head {
    TUnk_A29570Head() : m_key(0), m_uID(0), m_uKeyIndex(0) {}
    TUnk_A29570Head(AkUInt64 in_key, AkUInt32 in_uKeyIndex)
        : m_key(in_key), m_uID(fn_7100A29550()), m_uKeyIndex(in_uKeyIndex) {}
    ~TUnk_A29570Head() {
        m_items.Term();
        m_owned.Free();
    }

    AkUInt64 m_key;                 // +0x0: the lookup key (low 32 bits xored with m_uKeyIndex; role unproven)
    AkUInt64 m_uID;                 // +0x8: from g_uNextEntryID
    AkUInt32 m_uKeyIndex;           // +0x10 (role unproven)
    AkUInt8* m_pFrame = 0;          // +0x18: moved, never freed here; fn_7100AB8000 clears it (role unproven)
    AkUInt64 m_uStamp = -1;         // +0x20 (the constructors set 0 after -1; role unproven)
    AkUInt64 m_uCounter = 0;        // +0x28 (role unproven)
    TUnk_A29570Params m_params;     // +0x30
    AkRamp m_gain = {1.0f, 1.0f};   // +0x70: fn_7100AB8000 sets it back to 1.0f / 1.0f
    AkUInt32 m_uFlags = 0;          // +0x78 (role unproven)
    AkUInt8 m_uPriority = 50;       // +0x7C (role unproven)
    TUnk_A29570Items m_items;       // +0x80
    TUnk_A29570Owned m_owned;       // +0x98
};

// One entry of a TUnk_A29DC0 (0x108 bytes, in its hybrid array; constructors fn_7100A29570 and fn_7100A29630, move
// fn_7100A29700). Inferred: one routed connection of a mixer input, with its own gain ramp, LPF/HPF state
// (TUnk_AAF810) and volume matrices (TUnk_A2A600). Named after its constructor; the names are not the original's.
class TUnk_A29570 : public TUnk_A29570Head {
public:
    TUnk_A29570();
    // A new entry for in_key / in_uKeyIndex with the next id of g_uNextEntryID.
    TUnk_A29570(AkChannelConfig in_config, AkUInt64 in_key, AkUInt32 in_uKeyIndex);
    ~TUnk_A29570() {
        m_matrices.fn_7100A2A6A0();
        m_filter.fn_7100AAF8E0();
    }
    // Takes in_src's values and memory (in_src keeps its values, loses its memory): the SDK's move policy for
    // AkArray items calls such a Transfer (inferred).
    void fn_7100A29700(TUnk_A29570& io_src);

    AkChannelConfig m_config;       // +0xB0
    TUnk_AAF810 m_filter;           // +0xB8
    TUnk_A2A600 m_matrices;         // +0xE0
    AkUInt8 m_bActive = 0;          // +0x100 (role unproven)

private:
    AkUInt8 pad_101;  // neither set nor moved by the constructors and fn_7100A29700

public:
    AkUInt8 m_bPending = 0;         // +0x102 (role unproven)
    AkUInt32 m_uState = 0;          // +0x104 (role unproven)
};

// The entries of a TUnk_A29DC0 (+0x20): room for one inside, then pool-0 blocks growing by half; moves use
// TUnk_A29570::fn_7100A29700. The SDK's AkArray over AkHybridAllocator with a proportional growth and a transfer
// move policy reads like this (inferred). The names are not the original's.
class TUnk_A29CC0List {
public:
    struct Iterator {
        TUnk_A29570* pItem;
    };

    TUnk_A29CC0List() : m_pItems(0), m_uLength(0), m_uReserved(0) {}

    AkUInt32 Length() const { return m_uLength; }
    TUnk_A29570& operator[](AkUInt32 in_uIndex) const { return m_pItems[in_uIndex]; }
    TUnk_A29570& Last() { return *(m_pItems + m_uLength - 1); }
    Iterator Begin() const {
        Iterator it;
        it.pItem = m_pItems;
        return it;
    }
    Iterator End() const {
        Iterator it;
        it.pItem = m_pItems + m_uLength;
        return it;
    }

    // Destroys every entry and gives the block back unless it is the inside one (AkArray::Term role).
    void fn_7100A29CC0();
    // Moves the last entry onto in_rIter's and destroys the last (AkArray::EraseSwap role).
    Iterator fn_7100A2A3C0(Iterator& in_rIter);
    // Makes room for in_uGrowBy more entries (AkArray::GrowArray role): false without memory.
    bool fn_7100A2A4A0(AkUInt32 in_uGrowBy);

    // A new default entry at the end, null without room (AkArray::AddLast role).
    TUnk_A29570* AddLast() {
        AkUInt32 cItems = m_uLength;
        if (cItems >= m_uReserved) {
            AkUInt32 uGrowBy = m_uReserved == 0 ? 1 : m_uReserved + (m_uReserved >> 1);
            if (!fn_7100A2A4A0(uGrowBy)) {
                return 0;
            }
        }
        if (cItems < m_uReserved) {
            TUnk_A29570* pEnd = m_pItems + m_uLength++;
            return AkPlacementNew(pEnd) TUnk_A29570;
        }
        return 0;
    }
    void RemoveLast() {
        Last().~TUnk_A29570();
        m_uLength--;
    }

    AkUInt8 m_buffer[sizeof(TUnk_A29570)];  // +0x0
    TUnk_A29570* m_pItems;                  // +0x108
    AkUInt32 m_uLength;                     // +0x110
    AkUInt32 m_uReserved;                   // +0x114
};

// An input of a mixing node (TUnk_E5F250's m_pInputs list, 0x1B0 bytes from pool 5): the next one at +0x18, its
// entries per key (+0x20, indexed by the table at +0x158), the node it comes from (+0x138) and the node it feeds
// (+0x140). Named after its accessor; the names are not the original's.
class TUnk_A29DC0 {
public:
    // fn_7100A29890: registers with in_pTarget (fn_7100AC0010) after making its first entry (key 0).
    TUnk_A29DC0(TUnk_E5F250* in_pOwner, TUnk_E5F358* in_pTarget, AkUInt64 in_uArg, AkUInt32 in_uState, bool in_bFlag);
    // fn_7100A29C20: unregisters from m_pTarget (fn_7100AC0020), destroys the entries last first, gives the table back.
    ~TUnk_A29DC0();
    // A new input from pool 5, put first in *io_ppList (the node's m_pInputs); null without memory.
    static TUnk_A29DC0* fn_7100A2A2D0(TUnk_A29DC0** io_ppList, TUnk_E5F250* in_pOwner, TUnk_E5F358* in_pTarget,
                                      AkUInt64 in_uArg, AkUInt32 in_uState, bool in_bFlag);
    // A new entry for in_key / in_uKeyIndex, indexed by the table; null without memory.
    TUnk_A29570* fn_7100A29980(AkUInt64 in_key, AkUInt32 in_uKeyIndex);

    // The channel configuration of the node it feeds.
    AkChannelConfig fn_7100A29DC0();
    // Accessors the mixer-input context (unit_71009D4A80) calls:
    TUnk_A2AB10* fn_7100A2A380();  // m_pTarget's output handle (TUnk_E5F2D0::m_output)
    TUnk_E5F358* fn_7100A2A390();  // m_pTarget
    TUnk_E601B8* fn_7100A2A3A0();  // m_pOwner's slot 12 (the voice information)
    TUnk_E60148* fn_7100A2A3B0();  // m_pOwner (the game-object information)

    AkRamp m_rampA = {1.0f, 1.0f};  // +0x0 (role unproven)
    AkRamp m_rampB = {1.0f, 1.0f};  // +0x8 (role unproven)

    // +0x10: the next input in its target's feed list (TUnk_E5F250::m_pFirstFeed); fn_7100ABA3E0 clears it when it
    // appends the input there (role unproven; the name is not the original's)
    TUnk_A29DC0* m_pNextFeed;
    TUnk_A29DC0* m_pNext;          // +0x18
    TUnk_A29CC0List m_entries;     // +0x20
    // +0x138: the mixing node it comes from (its m_pCtx is the voice context; fn_7100A2A3A0 calls its slot 12; the
    // name is not the original's)
    TUnk_E5F250* m_pOwner;
    TUnk_E5F358* m_pTarget;        // +0x140: the node it feeds (the name is not the original's)
    AkUInt64 m_uArg;               // +0x148: the constructor's fourth argument (role unproven)
    // +0x150: what the mixer-input context's slots 3 / 4 get and set (role from that pair; the name is not the
    // original's)
    void* m_pUserData;
    AkHashTableBase<AkUInt32> m_entryIndex;  // +0x158: entry index per key (m_key ^ m_uKeyIndex)
    AkUInt64 m_gameObjID;          // +0x180: the target's output's game object, else the owner's (slot 2)
    AkUInt64 m_uValueA;            // +0x188 (role unproven)
    AkUInt64 m_uValueB;            // +0x190 (role unproven)
    AkReal32 m_fLevel;             // +0x198: 1.0f (role unproven)
    AkReal32 m_fMinA;              // +0x19C: -4096.0f (role unproven)
    AkReal32 m_fMinB;              // +0x1A0: -4096.0f (role unproven)
    AkUInt32 m_uState;             // +0x1A4 (role unproven; the name is not the original's)
    AkUInt8 m_bFlagA : 1;          // +0x1A8 bit 0: the constructor's flag (role unproven)
    AkUInt8 m_bFlagB : 1;          // bit 1: the same (role unproven)
    AkUInt8 m_bFlagC : 1;          // bit 2: cleared (role unproven)
};

#endif
