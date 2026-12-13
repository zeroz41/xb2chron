#ifndef UNIT_7100A70AE0_H
#define UNIT_7100A70AE0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AkAudiolib/Common/TUnk_A28B20.h"
#include <string.h>
#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_710096A780.h"
#include "unit_7100ACC4D0.h"
#include "unit_7100A85790.h"
#include "unit_7100A867D0.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100A70AE0 with no symbols, no RTTI. The names are not the original's.
// The unit holds several library files (placement leads in the lane notes): the game-object tracker and its
// components (0x7100A70AE0..), DSP tables and bodies (0x7100A75E00..) and a codec-driven source node (0x7100A840E0..,
// table lbl_7100E5E160).

class TUnk_A70410;
class TUnk_A72000;
class TUnk_E5DE88;
class TUnk_E5DFD8;
class TUnk_E5DF68;

// The base of the per-game-object components (role name, not the original's): its table holds two destructors
// and fn_71009DA480 (unit_71009CF7B0, returns AK_Success), the slot every component table (E5E070, E5E098, E5E0C0,
// E60678, E606A0, E606C8, E606F0) and TUnk_E5E048's share; the game object is at +0x8 in all of them. Moved here
// from AK/SoundEngine/unit_7100B28E90.h (which includes this header): TUnk_E5E048 derives from it.
class SpatialComponentBase {
public:
    virtual ~SpatialComponentBase() {}
    virtual AKRESULT fn_71009DA480(AkUInt64 in_id);

    TUnk_A70410* m_pGameObj;
};

// A counted two-way list of components (count, first, last); the components link through m_pPrev / m_pNext.
// (role name, not the original's)
template <typename T>
struct SpatialComponentList {
    // The lists of SpatialListedComponent are built by guarded initializers of their own (fn_7100A747E0,
    // fn_7100A74820 in .init_array, guards lbl_71011CB758 / lbl_71011CB778): a class template's static member.
    SpatialComponentList() : m_uCount(0), m_pFirst(0), m_pLast(0) {}

    AkUInt32 m_uCount;
    T* m_pFirst;
    T* m_pLast;

    void Remove(T* in_pItem) {
        T* pNext = in_pItem->m_pNext;
        if (in_pItem->m_pPrev)
            in_pItem->m_pPrev->m_pNext = pNext;
        if (in_pItem == m_pLast)
            m_pLast = in_pItem->m_pPrev;
        else
            pNext->m_pPrev = in_pItem->m_pPrev;
        if (in_pItem == m_pFirst)
            m_pFirst = pNext;
        --m_uCount;
    }

    // Links a new component in front (the components' constructors, e.g. unit_7100A64F90's fn_7100A65C00).
    void AddFirst(T* in_pItem) {
        in_pItem->m_pNext = m_pFirst;
        if (m_pLast == NULL)
            m_pLast = in_pItem;
        else
            m_pFirst->m_pPrev = in_pItem;
        m_pFirst = in_pItem;
        ++m_uCount;
    }
};

// A component that keeps itself in its class's list (role name, not the original's). Instances: the tracker's base
// (table lbl_7100E5E098, list lbl_71011CB740; D2 fn_7100A74C20, D0 fn_7100A74C90) and TUnk_E5E070's base (table
// lbl_7100E5E0C0, list lbl_71011CB760, also walked by AkSink.cpp's unit and TUnk_E60558's; D2 fn_7100A75D20, D0
// fn_7100A75D90). The constructor (inline in the tracker's) pushes it at the front.
template <typename T>
class SpatialListedComponent : public SpatialComponentBase {
public:
    SpatialListedComponent() : m_pPrev(0) {
        m_pGameObj = 0;
        ++s_list.m_uCount;
        m_pNext = s_list.m_pFirst;
        s_list.m_pFirst = this;
        if (s_list.m_pLast)
            m_pNext->m_pPrev = this;
        else
            s_list.m_pLast = this;
    }
    virtual ~SpatialListedComponent() { s_list.Remove(this); }

    SpatialListedComponent* m_pPrev;  // +0x10
    SpatialListedComponent* m_pNext;  // +0x18

    static SpatialComponentList<SpatialListedComponent> s_list;
};

template <typename T>
SpatialComponentList<SpatialListedComponent<T> > SpatialListedComponent<T>::s_list;

// A growable array whose block comes from a pool (role name, not the original's; inferred: the SDK's AkArray over a
// pool allocator). Term() destroys the items, empties it and gives the block back to the pool; no destructor.
template <typename T, int TPool>
struct AkPoolArray {
    T* m_pItems;
    AkUInt32 m_uLength;
    AkUInt32 m_uReserved;

    AkPoolArray() : m_pItems(0), m_uLength(0), m_uReserved(0) {}

    void RemoveAll() {
        for (T *it = m_pItems, *end = m_pItems + m_uLength; it != end; ++it) {
            it->~T();
        }
        m_uLength = 0;
    }
    void Term() {
        if (m_pItems) {
            RemoveAll();
            fn_710096C3B0(TPool, m_pItems);
            m_pItems = 0;
            m_uReserved = 0;
        }
    }
};

// An AkPoolArray that terms itself when it goes (role name, not the original's): TUnk_A71420's members and their
// items are termed a second time by their destructors after the owner's own Term().
template <typename T, int TPool>
struct AkPoolArrayAutoTerm : public AkPoolArray<T, TPool> {
    ~AkPoolArrayAutoTerm() { this->Term(); }
};

// An AkPoolArray kept sorted by its items' GetKey() (role name, not the original's; inferred: the SDK's
// AkSortedKeyArray). The search halves an index range; Erase moves the following items down by one.
template <typename KEY, typename T, int TPool>
struct AkPoolSortedKeyArray : public AkPoolArray<T, TPool> {
    T* BinarySearch(KEY in_key, bool& out_bFound) const {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = this->m_uLength;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            T* pPivot = this->m_pItems + iPivot;
            KEY pivotKey = pPivot->GetKey();
            if (pivotKey == in_key) {
                out_bFound = true;
                return pPivot;
            }
            if (pivotKey < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return this->m_pItems + iBase;
    }
    T* Exists(KEY in_key) const {
        bool bFound;
        T* pItem = BinarySearch(in_key, bFound);
        return bFound ? pItem : 0;
    }
    void Erase(T* in_pItem) {
        T* pItemLast = this->m_pItems + (this->m_uLength - 1);
        in_pItem->~T();
        if (in_pItem < pItemLast) {
            AKPLATFORM::AkMemMove(in_pItem, in_pItem + 1, (AkUInt32)(pItemLast - in_pItem) * sizeof(T));
        }
        --this->m_uLength;
    }
    void Unset(KEY in_key) {
        bool bFound;
        T* pItem = BinarySearch(in_key, bFound);
        if (bFound) {
            Erase(pItem);
        }
    }
};

// The tracker's reference count per key (12 bytes, sorted by key; roles unproven, the names are not the original's).
struct TUnk_TrackerKeyRef {
    AkUInt32 GetKey() const { return m_uKey; }
    AkUInt32 m_uKey;
    AkUInt32 m_uRefCount;
    AkUInt32 m_uValue;
};

// An entry of the tracker's m_keyFlags (12 bytes, sorted by key; built as {0, 100, true}; roles unproven).
struct TUnk_TrackerKeyFlag {
    TUnk_TrackerKeyFlag() : m_uKey(0), m_uValue(100), m_bSet(true) {}
    AkUInt32 GetKey() const { return m_uKey; }
    AkUInt32 m_uKey;
    AkUInt32 m_uValue;
    bool m_bSet;
};

// An item of the tracker's m_groups (0x38 bytes from pool 9): its destructor terms the pool-0 array at +0x28.
struct TUnk_TrackerGroup {
    ~TUnk_TrackerGroup() { m_values.Term(); }
    AkUInt8 m_data[0x28];                 // +0x0 (layout not mapped)
    AkPoolArray<AkUInt32, 0> m_values;    // +0x28 (role and item type unproven)
};

// An entry of the tracker's m_pending (0x10 bytes, sorted by m_pKey; role names, not the original's).
struct TUnk_TrackerPending {
    const void* GetKey() const { return m_pKey; }
    const void* m_pKey;   // +0x0: compared as an address (type unproven)
    AkReal32 m_fGain;     // +0x8 (role unproven)
};

// Seven words the tracker keeps at +0x70 (built as -1, -1, -1, -1, 0, 0, 0; fn_7100A73480 copies one in).
struct TUnk_TrackerState {
    // The last two words are a value-initialized pair: the original zeroes them with one unaligned 8-byte store.
    TUnk_TrackerState() : m_uA(-1), m_uB(-1), m_uC(-1), m_uD(-1), m_uE(0), m_pair() {}
    AkUInt32 m_uA;
    AkUInt32 m_uB;
    AkUInt32 m_uC;
    AkUInt32 m_uD;
    AkUInt32 m_uE;
    struct Pair {
        AkUInt32 m_uFirst;
        AkUInt32 m_uSecond;
    } m_pair;
};

// An item of TUnk_A71420's m_items (0x48 bytes from pool 9); its destructor terms the array at +0x38.
struct TUnk_A71420Item {
    AkUInt8 m_data[0x38];                       // +0x0 (layout not mapped)
    AkPoolArrayAutoTerm<AkUInt32, 9> m_values;  // +0x38 (role and item type unproven)
};

// The tracker's member at +0x70 (0x40 bytes); named after its destructor, the name is not the original's.
struct TUnk_A71420 {
    ~TUnk_A71420();  // fn_7100A71420
    void Term() {
        m_items.Term();
        m_ids.Term();
    }

    TUnk_TrackerState m_state;                         // +0x0
    AkPoolArrayAutoTerm<AkUInt64, 9> m_ids;            // +0x20 (role and item type unproven)
    AkPoolArrayAutoTerm<TUnk_A71420Item, 9> m_items;   // +0x30 (role unproven)
};

// A per-game-object tracker of TUnk_E5DE88 objects (vtable lbl_7100E5E048, 0x110 bytes from pool 4, made on demand
// by TUnk_E5DFD8::fn_7100A70410 and TUnk_E5DF68::fn_7100A708C0 and kept in the game object's m_pTracker). It counts
// the objects whose slots 6..9 answer true (+0xD0..+0xDC) and keeps them in a list (+0xC8) and a table keyed by
// their TUnk_E5DFD8::fn_7100A70840 value (+0x20).
class TUnk_E5E048 : public SpatialListedComponent<TUnk_E5E048> {
public:
    TUnk_E5E048();                                   // fn_7100A71030
    virtual ~TUnk_E5E048();                          // fn_7100A710E0 (D0 fn_7100A71550)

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
    // Clears the flag of in_uKey's m_keyFlags entry (callers fn_7100B29E80, fn_7100B2A520).
    void fn_7100A743E0(AkUInt32 in_uKey);
    // The gain m_pending keeps for in_pKey, else 0 (callers fn_7100B02C20, fn_7100B03380).
    AkReal32 fn_7100A745C0(const void* in_pKey);
    // Removes in_pKey's m_pending entry (caller fn_7100B18B00).
    void fn_7100A74620(const void* in_pKey);
    // Read by the spatial-audio component TUnk_E60678 (unit_7100B28E90) through its game object's m_pTracker.
    bool fn_7100A71D30();      // +0x5C > 0 and (+0xD0 > 0 or +0x58 != 0)
    bool fn_7100A71D70();      // +0xD4 > 0
    bool fn_7100A71D80();      // +0xD8 > 0
    AkReal32 fn_7100A71F20();
    void fn_7100A737C0();
    // m_iCount9 > 0, else fn_7100A71DC0's answer (caller fn_7100B01140).
    bool fn_7100A71D90();
    bool fn_7100A71DC0();
    // Sets m_fLevel and m_bLevelChanged when the level changes (caller fn_7100AD83C0).
    void fn_7100A71400(AkReal32 in_fLevel);
    // Whether the pool-9 block at +0x100 holds items (callers fn_7100B02C20, fn_7100B03380).
    bool fn_7100A746C0();

    // Switches m_uExtraActive to in_uKey, counting references in m_keyRefs (fn_7100A74D00 adds an entry).
    void fn_7100A71280(AkUInt32 in_uKey);

    // +0x20: reference counts per key, sorted by key (fn_7100A71280; roles unproven)
    AkPoolSortedKeyArray<AkUInt32, TUnk_TrackerKeyRef, 0> m_keyRefs;
    // +0x30: entries sorted by key, 100 and set by fn_7100A74380, cleared by fn_7100A743E0 (roles unproven)
    AkPoolSortedKeyArray<AkUInt32, TUnk_TrackerKeyFlag, 0> m_keyFlags;
    AkPoolArray<AkUInt32, 0> m_extra;    // +0x40 (role and item type unproven)
    AkUInt64 m_uLastId;                  // +0x50: -1 from the constructor (role unproven)
    AkUInt32 m_uExtraActive;  // +0x58: the key fn_7100A71280 switches to; fn_7100A71D30 tests it (role unproven)
    AkReal32 m_fLevel;        // +0x5C: 1.0 from the constructor (role unproven)
    AkPoolArray<TUnk_TrackerGroup, 9> m_groups;  // +0x60 (role unproven)
    TUnk_A71420 m_stateBlock;                    // +0x70 (role unproven)
    AkReal32 m_fGainA;                           // +0xB0: 1.0 from the constructor (role unproven)
    AkReal32 m_fGainB;                           // +0xB4: 1.0 from the constructor (role unproven)
    AkPoolArray<AkUInt64, 9> m_ids;              // +0xB8 (role and item type unproven)
    TUnk_E5DFD8* m_pFirstObj;                    // +0xC8: the tracked objects' list (role unproven)
    // +0xD0..+0xDC: how many tracked objects answer true to their slots 6, 7, 8 and 9 (roles unproven)
    AkInt32 m_iCount6;
    AkInt32 m_iCount7;
    AkInt32 m_iCount8;
    AkInt32 m_iCount9;
    AkUInt64 m_uAuxA;      // +0xE0: 0 from the constructor (role unproven)
    AkUInt64 m_uAuxB;      // +0xE8: 0 from the constructor (role unproven)
    AkUInt32 m_uAuxC;      // +0xF0: 0 from the constructor (role unproven)
    bool m_bLevelChanged;     // +0xF4: 1 from the constructor (role unproven)
    bool m_bDirty;            // +0xF5: 1 from the constructor (role unproven)
    bool m_bFlagA;           // +0xF6..+0xF9: 0 from the constructor (roles unproven)
    bool m_bFlagB;
    bool m_bFlagC;
    bool m_bFlagD;
    // +0x100: entries from pool 9 sorted by object (fn_7100A745C0 reads a gain, fn_7100A74620 removes one)
    AkPoolSortedKeyArray<const void*, TUnk_TrackerPending, 9> m_pending;
};

// A component (vtable lbl_7100E5E070, 0x30 bytes, built by fn_7100AFFB40) that publishes its game object through a
// pointer it was given and clears it when it goes. The name is not the original's.
class TUnk_E5E070 : public SpatialListedComponent<TUnk_E5E070> {
public:
    virtual ~TUnk_E5E070();  // fn_7100A74700 (D0 fn_7100A747B0)
    // Stores the game object through in_ppOut (or clears the pointer it had) and keeps in_ppOut.
    void fn_7100A74780(TUnk_A70410** in_ppOut);

    TUnk_A70410** m_ppOut;  // +0x20 (the name is not the original's)
    AkUInt64 m_uUnused28;   // +0x28: no reader known (role unproven)
};

class TUnk_E5E160;

// The codec a TUnk_E5E160 source decodes through (role name, not the original's; inferred SDK file codec
// interface): made by the factory the source's constructor gets (fn_7100AD4050 for Opus), deleted to pool 5.
// TUnk_E56D98 (unit_7100990A50.h, the Opus decoder) is one implementation: the slots are named after its bodies;
// it does not derive from this class yet because its slot signatures there lack the arguments seen here.
// The sample and file offset a codec's slot 10 finds for a sample (the ADPCM codec rounds down to its block; 0x10 bytes).
// Role names, not the original's.
struct TUnk_CodecSeekPos {
    AkUInt32 m_uSample;
    AkUInt64 m_uFileOffset;
};

// Return types: slots 5, 9, 10, 11 and 13 return 1 in the ADPCM codec (TUnk_E5F1C0); the source compares slot 9's
// answer with 1 (AK_Success; a bool would be tested by bit) and returns slot 13's as its own AKRESULT (fn_7100993BE0,
// which passes the other source's codec). Slot 5 keeps the Opus decoder's bool.
class SourceCodec {
public:
    virtual ~SourceCodec() {}
    virtual void fn_7100990AC0() = 0;
    virtual bool fn_7100991E50() = 0;
    virtual void fn_7100990E60() = 0;  // slot 4: run before the codec is deleted (inferred Term)
    virtual bool fn_7100991E60() = 0;
    virtual void fn_7100990EE0() = 0;
    virtual void fn_7100991E70(TUnk_A867D0* io_pStream) = 0;  // slot 7: the source's buffer release forwards to it
    virtual void fn_7100991E80() = 0;
    virtual AKRESULT fn_7100991F00() = 0;
    virtual AKRESULT fn_71009910C0(AkUInt32 in_uSample, TUnk_CodecSeekPos* out_pPos) = 0;
    virtual AKRESULT fn_7100991170() = 0;
    virtual void fn_71009912D0(TUnk_A86010* io_pPosition) = 0;  // slot 12: after the stream is ready
    virtual AKRESULT fn_7100991F10(SourceCodec* in_pOther) = 0;
};

// The factory a TUnk_E5E160 makes its codec with (fn_7100AD4050 for Opus; role name, not the original's).
typedef SourceCodec* (*SourceCodecFactory)();

// A source node that decodes its media through a SourceCodec (vtable lbl_7100E5E160, 0xF8 bytes from pool 5; built by
// fn_71009908E0, fn_7100A0CA30, fn_7100AB7390 and fn_7100B6BE10 with constructor fn_7100A840E0, whose third argument
// is the codec factory). The name is not the original's.
class TUnk_E5E160 final : public TUnk_E5FD28 {
public:
    // In the class: the deleting destructor fn_7100A856A0 repeats its body (the markers' destructor).
    virtual ~TUnk_E5E160() {}
    void fn_7100AAE5A0() override;                    // fn_7100A84F30
    AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) override;  // fn_7100A85010
    void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;     // fn_7100A850C0
    AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) override;  // fn_7100A851A0
    AKRESULT fn_7100ACD470() override;                // fn_7100A85410
    AkReal32 fn_7100993B60() override;                // fn_7100A854D0
    void fn_7100AAEAD0() override;                    // fn_7100A84180
    void fn_7100AADEB0() override;                    // fn_7100A84CC0
    void fn_7100992120() override;                    // fn_7100A84D60
    AkReal32 fn_7100AAE050() override;                // fn_7100A85390
    AKRESULT fn_7100AADEC0() override;                // fn_7100A853A0
    TUnk_ChannelIndexFunc fn_7100993B90() override;   // fn_7100A85530
    bool fn_7100993BD0() override;                    // fn_7100A85670
    AkUInt32 fn_7100993BE0(TUnk_E5FD28* in_pOther) override;  // fn_7100A85590
    bool fn_7100AAE5D0() override { return true; }    // fn_7100A856E0
    AKRESULT fn_7100AAE5E0(AkUInt8* in_pNewMedia, AkUInt8* in_pOldMedia) override;  // fn_7100A85520
    bool fn_7100993C10() override;                    // fn_7100A856F0
    bool fn_7100AAE5F0() override;                    // fn_7100A85710
    AKRESULT fn_7100AAF6A0() override;                // fn_7100A85490
    AkReal32 fn_7100ACD610(AkUInt32 in_uBackFrames) override;  // fn_7100A85500
    AkUInt32 fn_7100993C20() override;                // fn_7100A85730
    bool fn_7100993C30() override;                    // fn_7100A85760
    void fn_7100993C70() override;                    // fn_7100A84F50
    void fn_7100AAE550(TUnk_BufferPosInfo& out_info) override;  // fn_7100A85560

    // Read the media header into a position and a count / set them (slot 28's helpers).
    void fn_7100A849A0(AkUInt32* out_puPos, AkUInt16* out_puCount);
    AKRESULT fn_7100A84AC0(AkUInt32 in_uPos, AkUInt16 in_uCount);

    TUnk_A86010 m_position;        // +0x24: the decode position (the name is not the original's)
    TUnk_A867D0 m_stream;          // +0x40: the media stream (the name is not the original's)
    TUnk_A86180 m_analysisCursor;  // +0x98: reads m_pAnalysis (the name is not the original's)
    AkUInt8 pad_A0[0x10];
    TUnk_A28B20 m_markers;         // +0xB0
    SourceCodecFactory m_pfnCreateCodec;  // +0xC0 (the name is not the original's)
    SourceCodec* m_pCodec;         // +0xC8 (the name is not the original's)
    AkUInt32 m_uDataSize;          // +0xD0: cleared with m_pData (the name is not the original's)
    AkUInt8* m_pData;              // +0xD8: from pool 5 (the name is not the original's)
    AkUInt8 pad_E0[0x8];
    // +0xE8 (the names are not the original's; roles unproven)
    AkUInt16 m_bLooping : 1;       // bit 0: slots 30 and 31
    AkUInt16 m_bRelocatable : 1;   // bit 1: slot 26
    AkUInt16 m_bRateLocked : 1;    // bit 2: slots 8 and 22
    AkUInt16 m_bPrefetch : 1;      // bit 3: slot 22 with bit 2
    AkUInt16 m_bLoopEnd : 1;       // bit 4: slots 30 and 31
    AkUInt16 pad_E8_5 : 11;
    AkUInt8 pad_EA[0x6];
    // +0xF0 (the names are not the original's; roles unproven)
    AkUInt8 m_eChannelMap : 3;        // bits 0..2: 1..3 pick fn_7100A04430 / fn_7100A04440 / fn_7100A044A0
    AkUInt8 m_bAnalysisNotOwned : 1;  // bit 3: slot 14 does not free m_pAnalysis
    AkUInt8 m_bSameMedia : 1;         // bit 4: slot 23
    AkUInt8 m_bRateFree : 1;          // bit 5: slot 8
    AkUInt8 pad_F0_6 : 1;
    AkUInt8 m_bPendingStart : 1;      // bit 7: cleared by slot 33, slot 31 needs it clear
    AkUInt8 pad_F1[0x7];
};

#endif
