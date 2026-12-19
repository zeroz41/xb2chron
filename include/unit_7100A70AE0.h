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
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew
#include "AK/Tools/Common/AkLock.h"  // CAkLock (TUnk_A82990)
#include "AkAudiolib/Common/TUnk_A37780Vector.h"  // TUnk_A82990ListEntry::items
#include <arm_neon.h>  // float32x4_t (AKSIMD_V4F32)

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
        m_pNext = s_list.m_pFirst;
        s_list.m_pFirst = this;
        if (s_list.m_pLast)
            m_pNext->m_pPrev = this;
        else
            s_list.m_pLast = this;
        // counted last: fn_7100ADA8B0 loads the count after the links (fn_7100ADAA20 schedules alike either way)
        ++s_list.m_uCount;
    }
    virtual ~SpatialListedComponent() { s_list.Remove(this); }

    SpatialListedComponent* m_pPrev;  // +0x10
    SpatialListedComponent* m_pNext;  // +0x18

    static SpatialComponentList<SpatialListedComponent> s_list;
};

// Every user sees the definition: unit_7100B37200's destructors reach s_list directly and drop the table store only
// as a defined 0x18-byte object. Each user's guarded initializer is in the list's comdat group, and the link kept the
// first unit's (A70AE0, AD42F0), so the original unit_7100B37200 shows no .init_array.
template <typename T>
SpatialComponentList<SpatialListedComponent<T> > SpatialListedComponent<T>::s_list;

// Whether an AkPoolArray moves its items by reallocating the block (role name, not the original's; inferred: the SDK's
// AkArray move policy). Items with a non-trivial assignment specialize it to 0: their arrays build the items in a new
// block and assign them over (fn_7100B49BC0 / fn_7100B4A0C0 for SpatialQueueItem).
template <typename T>
struct AkPoolArrayReallocMove {
    enum { value = 1 };
};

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
    // Terms it and takes in_rSource's block, leaving in_rSource empty (the SDK's AkArray::Transfer role;
    // TUnk_B3D920's assignment, fn_7100B3DCE0).
    void Transfer(AkPoolArray& in_rSource) {
        Term();
        m_pItems = in_rSource.m_pItems;
        m_uLength = in_rSource.m_uLength;
        m_uReserved = in_rSource.m_uReserved;
        in_rSource.m_pItems = 0;
        in_rSource.m_uLength = 0;
        in_rSource.m_uReserved = 0;
    }

    // Grows the reserve by half (at least one item), through GrowArray(AkUInt32) (the SDK's AkArray::GrowArray with
    // the proportional policy; out of line with that body inlined: fn_7100A74EE0, fn_7100A755E0; inlined into the
    // AddLast of TUnk_TrackerPending's Set, fn_7100A757C0, and its out-of-line Insert, fn_7100A75AA0).
    bool GrowArray() { return GrowArray(m_uReserved == 0 ? 1 : m_uReserved + (m_uReserved >> 1)); }

    // Appends a default-built item (the SDK's AkArray::AddLast role; fn_7100A70F60 calls fn_7100A74A60 =
    // GrowArray(AkUInt32) through the inlined GrowArray()). Says inline: the hint (a larger inline budget) puts it
    // inline in TUnk_A836A0::fn_7100A836A0 and in the sorted Sets with its growth (fn_7100A757C0).
    inline T* AddLast() {
        AkUInt32 cItems = m_uLength;
        if (cItems >= m_uReserved && !GrowArray()) {
            return 0;
        }
        if (cItems < m_uReserved) {
            T* pEnd = m_pItems + m_uLength++;
            AkPlacementNew(pEnd) T;
            return pEnd;
        }
        return 0;
    }
    // Grows the reserve by in_uGrowBy items (the SDK's AkArray::GrowArray(AkUInt32) role; fn_7100A74A60).
    bool GrowArray(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = m_uReserved + in_uGrowBy;
        T* pNewItems;
        size_t cItems = m_uLength;
        if (m_pItems && AkPoolArrayReallocMove<T>::value) {
            pNewItems = static_cast<T*>(fn_710096C390(TPool, m_pItems, sizeof(T) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
        } else {
            pNewItems = static_cast<T*>(fn_710096C370(TPool, sizeof(T) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
            if (m_pItems && m_pItems != pNewItems) {
                for (size_t i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) T;
                    pNewItems[i] = m_pItems[i];
                    m_pItems[i].~T();
                }
                fn_710096C3B0(TPool, m_pItems);
            }
        }
        m_pItems = pNewItems;
        m_uReserved = uNewReserve;
        return true;
    }

    // Sets the length to in_uiSize, growing the reserve to exactly that and building the new items (the SDK's
    // AkArray::Resize role; fn_7100A74860).
    bool Resize(AkUInt32 in_uiSize) {
        AkUInt32 cItems = m_uLength;
        if (in_uiSize < cItems) {
            for (AkUInt32 i = in_uiSize; i < cItems; ++i) {
                m_pItems[i].~T();
            }
            m_uLength = in_uiSize;
            return true;
        }
        if (in_uiSize > m_uReserved) {
            if (!GrowArray(in_uiSize - m_uReserved)) {
                return false;
            }
        }
        for (size_t i = cItems; i < in_uiSize; ++i) {
            AkPlacementNew(m_pItems + i) T;
        }
        m_uLength = in_uiSize;
        return true;
    }
    // Empties the array and copies in_rSource's items in (the SDK's AkArray::Copy role).
    AKRESULT Copy(const AkPoolArray& in_rSource) {
        RemoveAll();
        if (Resize(in_rSource.m_uLength)) {
            for (AkUInt32 i = 0; i < in_rSource.m_uLength; ++i) {
                m_pItems[i] = in_rSource.m_pItems[i];
            }
            return AK_Success;
        }
        return AK_Fail;
    }

    // Inserts a default-built item at in_uIndex, moving the following ones up (the SDK's AkArray::Insert role).
    T* Insert(AkUInt32 in_uIndex) {
        AkUInt32 cItems = m_uLength;
        if (cItems >= m_uReserved && !GrowArray()) {
            return 0;
        }
        if (cItems < m_uReserved) {
            T* pItem = m_pItems + in_uIndex;
            if (in_uIndex < m_uLength) {
                AKPLATFORM::AkMemMove(pItem + 1, pItem, (AkUInt32)(m_uLength - in_uIndex) * sizeof(T));
            }
            AkPlacementNew(pItem) T;
            ++m_uLength;
            return m_pItems + in_uIndex;
        }
        return 0;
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
    // The search as Set runs it: the item pointer is formed from m_pItems after out_bFound is written.
    T* BinarySearchSet(KEY in_key, bool& out_bFound) const {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = this->m_uLength;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            KEY pivotKey = this->m_pItems[iPivot].GetKey();
            if (pivotKey == in_key) {
                out_bFound = true;
                return this->m_pItems + iPivot;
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
    // The item of in_key, inserted with that key when missing (the SDK's AkSortedKeyArray::Set role; fn_7100A74D00).
    T* Set(KEY in_key, bool& out_bExists);
    // The item with in_item's key, a copy of in_item inserted when missing (fn_7100A75400).
    T* Set(T in_item, bool& out_bExists);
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
    // By index (the SDK's AkArray::Erase(unsigned int) form: the device's fn_7100A3B5A0 drops unused slots so).
    void Erase(AkUInt32 in_uIndex) {
        T* pItem = this->m_pItems + in_uIndex;
        pItem->~T();
        if (in_uIndex + 1 < this->m_uLength) {
            AKPLATFORM::AkMemMove(pItem, pItem + 1, (this->m_uLength - in_uIndex - 1) * sizeof(T));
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

// The original calls both out of line (fn_7100A74D00 from four tracker members, fn_7100A75400 from fn_7100A74380);
// clang -O3 inlines them into every caller here: kept out of line. A missing item goes in at its place, or by AddLast
// when the array has no block (the SDK's AkSortedKeyArray::Set form: fn_7100A74D00 and fn_7100A757C0 test m_pItems).
template <typename KEY, typename T, int TPool>
__attribute__((noinline)) T* AkPoolSortedKeyArray<KEY, T, TPool>::Set(KEY in_key, bool& out_bExists) {
    T* pItem = BinarySearchSet(in_key, out_bExists);
    if (!out_bExists) {
        if (pItem) {
            pItem = this->Insert((AkUInt32)(pItem - this->m_pItems));
        } else {
            pItem = this->AddLast();
        }
        if (pItem) {
            pItem->m_uKey = in_key;
        }
    }
    return pItem;
}
template <typename KEY, typename T, int TPool>
__attribute__((noinline)) T* AkPoolSortedKeyArray<KEY, T, TPool>::Set(T in_item, bool& out_bExists) {
    T* pItem = BinarySearchSet(in_item.GetKey(), out_bExists);
    if (!out_bExists) {
        if (pItem) {
            pItem = this->Insert((AkUInt32)(pItem - this->m_pItems));
        } else {
            pItem = this->AddLast();
        }
        if (pItem) {
            *pItem = in_item;
        }
    }
    return pItem;
}

// A singly linked list of items that link through m_pNext (role name, not the original's; inferred SDK
// AkListBareLight): AddFirst pushes at the front, Remove finds the item with its predecessor and unlinks it.
template <typename T>
struct AkListBareLight {
    struct IteratorEx {
        T* pItem;
        T* pPrevItem;
    };

    AkListBareLight() : m_pFirst(NULL) {}

    void AddFirst(T* in_pItem) {
        if (m_pFirst == NULL) {
            m_pFirst = in_pItem;
            in_pItem->m_pNext = NULL;
        } else {
            in_pItem->m_pNext = m_pFirst;
            m_pFirst = in_pItem;
        }
    }
    IteratorEx FindEx(T* in_pItem) {
        IteratorEx it;
        it.pItem = m_pFirst;
        it.pPrevItem = NULL;
        while (it.pItem != NULL && it.pItem != in_pItem) {
            it.pPrevItem = it.pItem;
            it.pItem = it.pItem->m_pNext;
        }
        return it;
    }
    void RemoveItem(T* in_pItem, T* in_pPrevItem) {
        T* pNext = in_pItem->m_pNext;
        if (in_pItem == m_pFirst) {
            m_pFirst = pNext;
        } else {
            in_pPrevItem->m_pNext = pNext;
        }
    }
    void Remove(T* in_pItem) {
        IteratorEx it = FindEx(in_pItem);
        if (it.pItem != NULL) {
            RemoveItem(it.pItem, it.pPrevItem);
        }
    }

    T* m_pFirst;
};

// The tracker's reference count per key (12 bytes, sorted by key; roles unproven, the names are not the original's).
struct TUnk_TrackerKeyRef {
    TUnk_TrackerKeyRef() : m_uKey(0), m_uRefCount(0), m_bActive(false) {}
    AkUInt32 GetKey() const { return m_uKey; }
    AkUInt32 m_uKey;
    AkUInt32 m_uRefCount;
    bool m_bActive;  // +0x8: set when fn_7100A71280 takes a reference (role unproven)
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
// An item of TUnk_A70AE0::m_values: 8 bytes built as -1 (an id, inferred from AK_INVALID_GAME_OBJECT; named
// after its array's Resize, fn_7100A74860; the name is not the original's).
struct TUnk_A74860 {
    TUnk_A74860() : m_uId(-1) {}
    AkUInt64 m_uId;  // (role unproven)
};

// Built by AddLast (fn_7100A70F60) as {-1, -1, 0, 0, 1.0, 0, 0}; the field names are not the original's.
struct TUnk_A70AE0 {
    TUnk_A70AE0()
        : m_uKey(-1), m_uOtherKey(-1), m_uCount(0), m_fGain(0), m_fScale(1.0f), m_fBias(0), m_fPower(0) {}
    ~TUnk_A70AE0() { m_values.Term(); }
    // Copies the fields, then m_values by Copy (the tracker's GrowArray, fn_7100A74A60, moves the groups with it).
    TUnk_A70AE0& operator=(const TUnk_A70AE0& in_other) {
        m_uKey = in_other.m_uKey;
        m_uOtherKey = in_other.m_uOtherKey;
        m_uCount = in_other.m_uCount;
        m_fGain = in_other.m_fGain;
        m_fScale = in_other.m_fScale;
        m_fBias = in_other.m_fBias;
        m_fPower = in_other.m_fPower;
        m_values.Copy(in_other.m_values);
        return *this;
    }
    // Whether the group is heard: it has members and sqrt(m_fPower) * m_fGain passes g_fVolumeThreshold (caller
    // fn_7100B41900 walks the tracker's m_groups with it; roles unproven).
    bool fn_7100A70AE0();

    AkUInt64 m_uKey;                      // +0x0: fn_7100A70F60 finds a group by it (role unproven)
    AkUInt64 m_uOtherKey;                 // +0x8 (role unproven)
    AkUInt32 m_uCount;                    // +0x10 (role unproven)
    AkReal32 m_fGain;                     // +0x14 (role unproven)
    AkReal32 m_fScale;                    // +0x18 (role unproven)
    AkReal32 m_fBias;                     // +0x1C: copied as a float (role unproven)
    AkReal32 m_fPower;                    // +0x20: fn_7100A70AE0 takes its square root (role unproven)
    AkPoolArray<TUnk_A74860, 0> m_values; // +0x28 (role unproven)
};

// The tracker's m_groups (named after its first function; the name is not the original's).
struct TUnk_A70F60 : public AkPoolArray<TUnk_A70AE0, 9> {
    // The group keyed in_uKey, else a new one from AddLast (its key left -1 for the caller; callers fn_7100B01140,
    // fn_7100B01580).
    TUnk_A70AE0* fn_7100A70F60(AkUInt64 in_uKey);
};

// An entry of the tracker's m_pending (0x10 bytes, sorted by m_uKey; role names, not the original's).
struct TUnk_TrackerPending {
    // Built with no key (-1): m_pending's out-of-line Insert (fn_7100A75AA0) and Set (fn_7100A757C0) build items so.
    TUnk_TrackerPending() : m_uKey((AkUInt64)-1) {}
    AkUInt64 GetKey() const { return m_uKey; }
    AkUInt64 m_uKey;      // +0x0: the shape id message 7 hands fn_7100A744E0 (fn_7100AD7A10)
    AkReal32 m_fGain;     // +0x8: the message's value (role unproven)
};

// Seven words the tracker keeps at +0x70 (built as -1, -1, -1, -1, 0, 0, 0; fn_7100A73480 copies one in).
struct TUnk_TrackerState {
    // The last two words are a value-initialized pair: the original zeroes them with one unaligned 8-byte store.
    TUnk_TrackerState() : m_uOwnerKey(-1), m_uSecondKey(-1), m_uE(0), m_pair() {}
    // +0x0: the key of the game object's SpatialNodeOwner (the spatial tasks look it up with
    // SpatialManager::fn_7100B15380; the name is not the original's)
    AkUInt64 m_uOwnerKey;
    // +0x8: compared with an id as one 64-bit word (TUnk_A71420::fn_7100A72520; role unproven)
    AkUInt64 m_uSecondKey;
    AkUInt32 m_uE;  // +0x10: TUnk_A73140 groups its entries by it (fn_7100A73140; role unproven)
    // +0x14, +0x18: weighted by fn_7100A72840 / fn_7100A72B00 (roles unproven)
    struct Pair {
        AkReal32 m_fValueA;
        AkReal32 m_fValueB;
    } m_pair;
};

// An entry of TUnk_A73140 (0x50 bytes from pool 9): fn_7100A73140 sorts the entries by key, then priority (both
// descending) and shares 1.0 out over each priority's entries. The names are not the original's.
struct TUnk_A73140Item {
    // User-declared (body unseen here): fn_7100A73140 assigns items with 0x4D-byte copies, so the class is not a
    // layout POD (its tail padding is not copied).
    TUnk_A73140Item() {}
    // +0x0: its m_uOwnerKey is the entry's id, m_uSecondKey the sort key, m_uE the priority (fn_7100A73140)
    TUnk_TrackerState m_state;
    // +0x20: the state fn_7100A72720 / fn_7100A72840 read instead of m_state when m_bFull (role unproven)
    TUnk_TrackerState m_fullState;
    AkReal32 m_fWeight;          // +0x40 (role unproven)
    AkReal32 m_fShare;           // +0x44: written by fn_7100A73140 (role unproven)
    AkReal32 m_fCurve;           // +0x48: written by fn_7100A73140 (role unproven)
    bool m_bFull;                // +0x4C: takes the remainder instead of a share (role unproven)

    // The state the entry answers with (inline in fn_7100A72720, fn_7100A72840 and fn_7100A72B00; the name is not the
    // original's).
    const TUnk_TrackerState& GetState() const { return m_bFull ? m_fullState : m_state; }
    // The id the entry answers to (inline in fn_7100A72720; the name is not the original's).
    const AkUInt64& GetId() const { return GetState().m_uOwnerKey; }
};

// A list of TUnk_A73140Item (TUnk_A71420's m_ids and each item's m_values; named after its member).
struct TUnk_A73140 : public AkPoolArrayAutoTerm<TUnk_A73140Item, 9> {
    // Sorts the entries and computes their shares; returns the shares' total (TUnk_A72340's destructor).
    AkReal32 fn_7100A73140();
    // The weight of the entry answering to in_uId, else null (inline in fn_7100A72720, twice; the name is not the
    // original's).
    AkReal32* FindWeight(AkUInt64 in_uId) const {
        for (TUnk_A73140Item *p = m_pItems, *pEnd = m_pItems + m_uLength; p != pEnd; ++p) {
            if (p->GetId() == in_uId) {
                return &p->m_fWeight;
            }
        }
        return 0;
    }
    // Shares one priority's entries [in_pBegin, in_pEnd) (inline in fn_7100A73140, twice; the name is not the
    // original's): each entry gets its weight scaled to a total of at most 1, or the remainder when m_bFull is set.
    static void ShareGroup(TUnk_A73140Item* in_pBegin, TUnk_A73140Item* in_pEnd, AkReal32 in_fWeights,
                           AkReal32 in_fCurves, AkReal32& io_fTotal) {
        if (in_pBegin == in_pEnd || !in_pBegin || in_fWeights <= 0) {
            return;
        }
        AkReal32 fScale = 1.0f / in_fWeights;
        AkReal32 fRest = 1.0f - in_fWeights;
        fRest = fRest > 0 ? fRest : 0;
        fScale = fScale < 1.0f ? fScale : 1.0f;
        for (TUnk_A73140Item* p = in_pBegin; p != in_pEnd; ++p) {
            AkReal32 fShare = p->m_bFull ? fRest : p->m_fWeight * fScale;
            io_fTotal += fShare;
            p->m_fShare = fShare;
            p->m_fCurve = in_fCurves > 0 ? p->m_fCurve * p->m_fWeight * (1.0f / in_fCurves) : p->m_fWeight;
        }
    }
};

// An item of TUnk_A71420's m_items (0x48 bytes from pool 9; built by TUnk_A72340::fn_7100A734A0 and moved by
// fn_7100A750A0); its destructor terms the array at +0x38. The field names are not the original's.
struct TUnk_A71420Item {
    TUnk_A71420Item() : m_uKey(-1), m_fGain(0), m_fRemainder(1.0f) {}
    TUnk_TrackerState m_state;  // +0x0: fn_7100A734A0 finds an item by its owner key
    AkUInt64 m_uKey;            // +0x20 (role unproven)
    AkReal32 m_fGain;           // +0x28: the highest gain given for the owner (role unproven)
    AkReal32 m_fRemainder;      // +0x2C: 1 - m_values' total (role unproven)
    bool m_bFlag;               // +0x30 (role unproven)
    TUnk_A73140 m_values;       // +0x38 (role unproven)
};

// The tracker's member at +0x70 (0x48 bytes: fn_7100A72520 reads m_fGainA at +0x40); named after its destructor, the
// name is not the original's.
struct TUnk_A71420 {
    ~TUnk_A71420();  // fn_7100A71420
    // 1 - the gain kept for in_uId (an item's owner key or an entry of its values or of m_ids) through
    // out_pfValue, else 0 and false (callers fn_7100B04660, fn_7100B05720).
    bool fn_7100A72720(AkUInt64 in_uId, AkReal32* out_pfValue);
    // m_fGainA when the first item is flagged and in_uId is the state's m_uSecondKey; else 1 - the gains of the items
    // whose state has in_uId as m_uSecondKey, true when there was one (caller fn_7100B07560).
    bool fn_7100A72520(AkUInt64 in_uId, AkReal32* out_pfValue);
    // The states' m_pair.m_fValueA (fn_7100A72840) / m_fValueB (fn_7100A72B00) weighted by the gains: the block's by
    // m_fGainB * m_fGainA, each item's by its m_fGain, each m_ids entry's by its m_fShare * m_fGainA (callers
    // fn_7100B04A40; fn_7100AFA760, fn_7100B07560).
    AkReal32 fn_7100A72840();
    AkReal32 fn_7100A72B00();
    // The gain kept for in_uId, else null (inline in fn_7100A72720; the name is not the original's).
    AkReal32* FindGain(AkUInt64 in_uId) {
        for (TUnk_A71420Item *pItem = m_items.m_pItems, *pEnd = m_items.m_pItems + m_items.m_uLength;
             pItem != pEnd; ++pItem) {
            if (pItem->m_state.m_uOwnerKey == in_uId) {
                return &pItem->m_fGain;
            }
            if (AkReal32* pfWeight = pItem->m_values.FindWeight(in_uId)) {
                return pfWeight;
            }
        }
        return m_ids.FindWeight(in_uId);
    }
    // The first item's key, else -1 (inline in TUnk_A72340's constructor and destructor; the name is not the original's).
    AkUInt64 fn_FirstKey() const { return m_items.m_uLength ? m_items.m_pItems[0].m_uKey : (AkUInt64)-1; }
    void Term() {
        m_items.Term();
        m_ids.Term();
    }

    TUnk_TrackerState m_state;                         // +0x0
    TUnk_A73140 m_ids;                                 // +0x20 (role unproven)
    AkPoolArrayAutoTerm<TUnk_A71420Item, 9> m_items;   // +0x30 (role unproven)
    AkReal32 m_fGainA;  // +0x40: 1 - the items' gains, at least 0 (TUnk_A72340's destructor; role unproven)
    AkReal32 m_fGainB;  // +0x44: 1 - m_ids' shares (TUnk_A72340's destructor; role unproven)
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
    // The gain m_pending keeps for in_shapeID, else 0 (callers fn_7100B02C20, fn_7100B03380).
    AkReal32 fn_7100A745C0(AkUInt64 in_shapeID);
    // Removes in_shapeID's m_pending entry (caller fn_7100B18B00).
    void fn_7100A74620(AkUInt64 in_shapeID);
    // Read by the spatial-audio component TUnk_E60678 (unit_7100B28E90) through its game object's m_pTracker.
    bool fn_7100A71D30();      // +0x5C > 0 and (+0xD0 > 0 or +0x58 != 0)
    bool fn_7100A71D70();      // +0xD4 > 0
    bool fn_7100A71D80();      // +0xD8 > 0
    AkReal32 fn_7100A71F20();
    void fn_7100A737C0();
    // m_iCount9 > 0, else fn_7100A71DC0's answer (caller fn_7100B01140).
    bool fn_7100A71D90();
    bool fn_7100A71DC0();
    // Takes a shape id and a value (caller fn_7100AD7A10, message 7; role unproven).
    void fn_7100A744E0(AkUInt64 in_shapeID, AkReal32 in_fValue);
    // Sets m_fLevel and m_bLevelChanged when the level changes (caller fn_7100AD83C0).
    void fn_7100A71400(AkReal32 in_fLevel);
    // Whether the pool-9 block at +0x100 holds items (callers fn_7100B02C20, fn_7100B03380).
    bool fn_7100A746C0();
    // True unless only the registry holds the game object (count 0 or 1 with m_bInRegistry set), then
    // fn_7100A71DC0's answer (caller fn_7100AD43A0).
    bool fn_7100A746D0();

    // Switches m_uExtraActive to in_uKey, counting references in m_keyRefs (fn_7100A74D00 adds an entry).
    void fn_7100A71280(AkUInt32 in_uKey);
    // Sets in_uKey's m_keyFlags entry to {100, true}, adding it when missing.
    void fn_7100A74380(AkUInt32 in_uKey);

    // +0x20: reference counts per key, sorted by key (fn_7100A71280; roles unproven)
    AkPoolSortedKeyArray<AkUInt32, TUnk_TrackerKeyRef, 0> m_keyRefs;
    // +0x30: entries sorted by key, 100 and set by fn_7100A74380, cleared by fn_7100A743E0 (roles unproven)
    AkPoolSortedKeyArray<AkUInt32, TUnk_TrackerKeyFlag, 0> m_keyFlags;
    AkPoolArray<AkUInt32, 0> m_extra;    // +0x40 (role and item type unproven)
    AkUInt64 m_uLastId;                  // +0x50: -1 from the constructor (role unproven)
    AkUInt32 m_uExtraActive;  // +0x58: the key fn_7100A71280 switches to; fn_7100A71D30 tests it (role unproven)
    AkReal32 m_fLevel;        // +0x5C: 1.0 from the constructor (role unproven)
    TUnk_A70F60 m_groups;                        // +0x60 (role unproven)
    TUnk_A71420 m_stateBlock;  // +0x70 (role unproven); its m_fGainA / m_fGainB (+0xB0 / +0xB4) are 1.0 from the constructor
    AkPoolArray<AkUInt64, 9> m_ids;              // +0xB8 (role and item type unproven)
    AkListBareLight<TUnk_E5DFD8> m_objs;         // +0xC8: the tracked objects (fn_7100A71580 adds, fn_7100A71700 removes)
    // +0xD0..+0xDC: how many tracked objects answer true to their slots 6, 7, 8 and 9 (roles unproven)
    AkInt32 m_iCount6;
    AkInt32 m_iCount7;
    AkInt32 m_iCount8;
    AkInt32 m_iCount9;
    AkReal32 m_fMaxDistance;   // +0xE0: the largest fn_7100A70740 over m_objs (UpdateMaxDistance; role name)
    AkReal32 m_fPeakDistance;  // +0xE4: the largest m_fMaxDistance seen before it shrank (role unproven)
    AkUInt32 m_uAuxB;      // +0xE8: 0 from the constructor (role unproven)
    AkUInt32 m_uShrunk;    // +0xEC: set to 1 when m_fMaxDistance shrinks; fn_7100A71DC0 tests it (role unproven)
    AkUInt32 m_uAuxC;      // +0xF0: 0 from the constructor (role unproven)
    bool m_bLevelChanged;     // +0xF4: 1 from the constructor (role unproven)
    bool m_bDirty;            // +0xF5: 1 from the constructor (role unproven)
    bool m_bFlagA;           // +0xF6..+0xF9: 0 from the constructor (roles unproven)
    bool m_bFlagB;
    bool m_bFlagC;            // +0xF8: m_fMaxDistance is stale (fn_7100A71700 and fn_7100A71920 set it)
    bool m_bFlagD;
    // +0x100: entries from pool 9 sorted by object (fn_7100A745C0 reads a gain, fn_7100A74620 removes one)
    AkPoolSortedKeyArray<AkUInt64, TUnk_TrackerPending, 9> m_pending;
};

// A scope over a tracker's m_stateBlock (three words on fn_7100ADB320's stack): the constructor empties the block and
// remembers its owner key and first item key; fn_7100B01880 fills the block through fn_7100A73480 / fn_7100A734A0;
// the destructor recomputes the shares and marks the tracker when the keys changed. Named after its constructor.
class TUnk_A72340 {
public:
    TUnk_A72340(TUnk_E5E048* in_pTracker);  // fn_7100A72340
    ~TUnk_A72340();                         // fn_7100A72400
    // Copies in_state into the block's state.
    void fn_7100A73480(const TUnk_TrackerState& in_state);
    // Keeps the highest gain per owner key: adds an item for in_state's owner, or raises the item's gain.
    void fn_7100A734A0(AkReal32 in_fGain, const TUnk_TrackerState& in_state, AkUInt64 in_uKey, bool in_bFlag);

    TUnk_E5E048* m_pTracker;  // +0x0
    AkUInt64 m_uFirstKey;     // +0x8: the first item's m_uKey, else -1 (role unproven)
    AkUInt64 m_uOwnerKey;     // +0x10: the block state's owner key (role unproven)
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

// The DSP part (0x7100A75E00..; the .rodata string "...\AkVBAP.h" ties it to the SDK's VBAP panning).

// Per-channel scale tables by ambisonic order (1.0 then 1/sqrt(3) x3 for order 1, then 9, 16, 25, 36 entries: the
// N3D to SN3D factors, inferred). lbl_7100E5E0E8; the name is not the original's.
extern const AkReal32* const g_aN3DToSN3DTables[];
// The table of g_aN3DToSN3DTables at in_iIndex (caller TUnk_E57D28::fn_71009D0A20).
const AkReal32* fn_7100A769B0(AkInt32 in_iIndex);
// Default speaker angles 45, 90, 135 and height angle 45 in degrees; in_uConfig (the caller's +0x50 channel
// configuration, inferred) is unused (callers fn_7100A3E170, fn_7100A3E760).
void fn_7100A81700(AkUInt32 in_uConfig, AkReal32* out_pAngles, AkReal32* out_pHeightAngle);

class TUnk_E5E160;

// SourceCodec and TUnk_CodecSeekPos are declared in unit_7100A85790.h (its PCM codec is their first implementation).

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
    AKRESULT fn_7100AAEAD0(AkUInt8* in_pBuffer, AkUInt32 in_uBufferSize) override;  // fn_7100A84180
    void fn_7100AADEB0() override;                    // fn_7100A84CC0
    void fn_7100992120(TUnk_ACD4B0State& io_state) override;  // fn_7100A84D60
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
    AkUInt32 fn_7100993C30() override;                   // fn_7100A85760
    void fn_7100993C70(bool in_bHasNext) override;    // fn_7100A84F50
    void fn_7100AAE550(TUnk_BufferPosInfo& out_info) override;  // fn_7100A85560

    // Read the media header into a position and a count / set them (slot 28's helpers).
    void fn_7100A849A0(AkUInt32* out_puPos, AkUInt16* out_puCount);
    AKRESULT fn_7100A84AC0(AkUInt32 in_uPos, AkUInt16 in_uCount);
    // When the voice registered for buffering notifications (m_uRegisteredNotif bit 22), reports m_stream's buffering
    // status through the stream's slots 5, 10 and 11 (slot 10 ends with it; body not written).
    void fn_7100A84890();

    TUnk_A86010 m_position;        // +0x24: the decode position (the name is not the original's)
    TUnk_A867D0 m_stream;          // +0x40: the media stream (the name is not the original's)
    TUnk_A86180 m_analysisCursor;  // +0x98: reads m_pAnalysis (the name is not the original's)
    TUnk_A86480 m_resampler;       // +0xA0 (the name is not the original's)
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

// The output device's block at +0x108 (TUnk_A3FA40, unit_7100ABA820.h; 0x90 bytes): constructor fn_7100A82990 (the
// device's constructor calls it); the device's destructor calls fn_7100A82A10, then finalizes m_lockB and m_lockA
// inline (the block's destructor is implicit). Named after its constructor; the names are not the original's.
class TUnk_A95170;  // AkAudiolib/Common/AkVBAP.h: the VBAP map a TUnk_A82990PluginEntry holds
// The key of TUnk_A82990::m_plugins (8 bytes, passed by value): a channel configuration and a panner key
// (fn_7100A833C0 builds it from its in_uKey and in_uPannerKey; role names, not the original's).
struct TUnk_A82990PluginKey {
    bool operator==(const TUnk_A82990PluginKey& in_other) const {
        return config == in_other.config && uPannerKey == in_other.uPannerKey;
    }

    // A standard configuration with no speaker outside FL/FR/FC/LFE/BL/BR/SL/SR (mask bits 0xFF9C0 clear): its plug-in
    // came from pool 0 (fn_7100A83920 / fn_7100A833C0 free it so; role name, not the original's).
    bool IsPlanar() const { return config.eConfigType == 1 && (config.uChannelMask & 0xFF9C0) == 0; }

    AkChannelConfig config;  // +0x0
    AkUInt32 uPannerKey;     // +0x4
};
// An item of TUnk_A82990::m_plugins (0x10 bytes): a key and a plug-in fn_7100A82A60 destroys through
// g_pool2PluginAlloc (the SDK's AkKeyArray MapStruct role; role names, not the original's).
struct TUnk_A82990PluginEntry {
    TUnk_A82990PluginKey key;  // +0x0
    TUnk_A95170* pPlugin;      // +0x8
};
// TUnk_A82990::m_plugins (named after its first function; the name is not the original's).
struct TUnk_A836A0 : public AkPoolArray<TUnk_A82990PluginEntry, 0> {
    // The plug-in slot keyed in_key, else a new entry's from AddLast with that key; null when the array cannot grow
    // (the SDK's AkKeyArray::Set role; callers fn_7100A83140 and TUnk_A82990::fn_7100A833C0).
    TUnk_A95170** fn_7100A836A0(TUnk_A82990PluginKey in_key);

    // The entry keyed in_key, else End() (the SDK's AkKeyArray::FindEx role).
    TUnk_A82990PluginEntry* FindEx(TUnk_A82990PluginKey in_key) const {
        TUnk_A82990PluginEntry* it = m_pItems;
        for (TUnk_A82990PluginEntry* itEnd = m_pItems + m_uLength; it != itEnd; ++it) {
            if (it->key == in_key) {
                break;
            }
        }
        return it;
    }
    // Removes in_pItem, moving the following ones down (the SDK's AkArray::Erase role). By reference like the SDK's
    // iterator: by value the bounds compare the other way round (cmp last, item).
    void Erase(TUnk_A82990PluginEntry* const& in_pItem) {
        TUnk_A82990PluginEntry* pItemLast = m_pItems + (m_uLength - 1);
        if (in_pItem < pItemLast) {
            AKPLATFORM::AkMemMove(in_pItem, in_pItem + 1,
                                  (AkUInt32)(pItemLast - in_pItem) * sizeof(TUnk_A82990PluginEntry));
        }
        --m_uLength;
    }
    // The plug-in slot keyed in_key, else null (the SDK's AkKeyArray::Exists role).
    TUnk_A95170** Exists(TUnk_A82990PluginKey in_key) const {
        TUnk_A82990PluginEntry* it = FindEx(in_key);
        return it != m_pItems + m_uLength ? &it->pPlugin : 0;
    }
    // Removes the entry keyed in_key if there is one (the SDK's AkKeyArray::Unset role; fn_7100A83140).
    void Unset(TUnk_A82990PluginKey in_key) {
        TUnk_A82990PluginEntry* it = FindEx(in_key);
        if (it != m_pItems + m_uLength) {
            Erase(it);
        }
    }
};
// One NEON vector (the SDK's AkSimd.h name for float32x4_t, inferred): fn_7100A76820 (the items' Resize) moves
// them with q-register copies; fn_7100A76500 fills one per step with (-sin a, 0, cos a, 0).
typedef float32x4_t AKSIMD_V4F32;
// The key of TUnk_A82990::m_lists (32 bits, passed by value): a count in the low 31 bits (fn_7100A76500 divides pi by
// it) and a flag in bit 31 (fn_7100A76500 tests it). Role names, not the original's.
struct TUnk_A82990ListKey {
    bool operator==(const TUnk_A82990ListKey& in_other) const {
        return uCount == in_other.uCount && bFlag == in_other.bFlag;
    }

    AkUInt32 uCount : 31;
    AkUInt32 bFlag : 1;
};
// An item of TUnk_A82990::m_lists (0x18 bytes): a key and a 16-byte aligned pool-0 array fn_7100A76500 fills
// (fn_7100A76820 resizes it, fn_7100A82A60 gives it back). Role names, not the original's.
struct TUnk_A82990ListEntry {
    // Takes in_rSource's key and items, leaving its items empty (the SDK's transfer move: GrowArray moves the entries
    // to the new block with it, fn_7100A83A80, and Erase moves the following ones down, fn_7100A83280).
    void operator=(TUnk_A82990ListEntry& in_rSource) {
        key = in_rSource.key;
        items.Transfer(in_rSource.items);
    }

    TUnk_A82990ListKey key;                    // +0x0
    TUnk_A37780Vector<AKSIMD_V4F32> items;  // +0x8
};
// The entries own their items' block: the array moves them by assignment into a new block.
template <>
struct AkPoolArrayReallocMove<TUnk_A82990ListEntry> {
    enum { value = 0 };
};
// TUnk_A82990::m_lists (named after its Set, fn_7100A83A80; the name is not the original's).
struct TUnk_A83A80 : public AkPoolArray<TUnk_A82990ListEntry, 0> {
    // The items of the entry keyed in_key, else a new entry's from AddLast with that key; null when the array cannot
    // grow (the SDK's AkKeyArray::Set role).
    TUnk_A37780Vector<AKSIMD_V4F32>* fn_7100A83A80(TUnk_A82990ListKey in_key);

    // The entry keyed in_key, else End() (the SDK's AkKeyArray::FindEx role).
    TUnk_A82990ListEntry* FindEx(TUnk_A82990ListKey in_key) const {
        TUnk_A82990ListEntry* it = m_pItems;
        for (TUnk_A82990ListEntry* itEnd = m_pItems + m_uLength; it != itEnd; ++it) {
            if (it->key == in_key) {
                break;
            }
        }
        return it;
    }
    // The items keyed in_key, else null (the SDK's AkKeyArray::Exists role).
    TUnk_A37780Vector<AKSIMD_V4F32>* Exists(TUnk_A82990ListKey in_key) const {
        TUnk_A82990ListEntry* it = FindEx(in_key);
        return it != m_pItems + m_uLength ? &it->items : 0;
    }
    // Removes in_pItem, moving the following entries down by Transfer (the SDK's AkArray::Erase role). By reference
    // like the SDK's iterator: by value the bounds compare the other way round (cmp last, item).
    void Erase(TUnk_A82990ListEntry* const& in_pItem) {
        TUnk_A82990ListEntry* pItemLast = m_pItems + m_uLength - 1;
        for (TUnk_A82990ListEntry* pItem = in_pItem; pItem < pItemLast; ++pItem) {
            *pItem = pItem[1];
        }
        --m_uLength;
    }
    // Removes the entry keyed in_key if there is one (the SDK's AkKeyArray::Unset role).
    void Unset(TUnk_A82990ListKey in_key) {
        TUnk_A82990ListEntry* it = FindEx(in_key);
        if (it != m_pItems + m_uLength) {
            Erase(it);
        }
    }
};
// An item of TUnk_A82990::m_blocks (0x18 bytes): fn_7100A805C0 stores its first three arguments and a pool-0 block of
// speaker volumes it copies out again (fn_7100A82A60 gives the block back); built with the keys zeroed
// (fn_7100A83F40 grows the array). Role names, not the original's.
struct TUnk_A82990MemEntry {
    TUnk_A82990MemEntry() : m_uKeyA(0), m_uKeyB(0) {}

    AkUInt32 m_uKeyA;      // +0x0: fn_7100A805C0's first argument (role unproven)
    AkUInt32 m_uKeyB;      // +0x4: its second (role unproven)
    AkUInt32 m_uKeyC;      // +0x8: its third (role unproven)
    AkReal32* m_pVolumes;  // +0x10: the pool-0 block (role unproven)
};
class TUnk_A82990 {
public:
    TUnk_A82990();  // fn_7100A82990
    // Gives m_pBlock back to pool 0, then empties the arrays (fn_7100A82A60).
    void fn_7100A82A10();
    // Destroys m_plugins' plug-ins and gives the three arrays back (planar ones are pool-0 blocks).
    void fn_7100A82A60();
    // The mixing nodes' mixer-context slots (TUnk_E5F358, unit_7100ABA820) call these on their output device's block
    // (bodies not written; roles from the SDK's IAkMixerPluginContext slot order, leads only):
    // fn_7100A82C10: up to three speaker angles of m_pBlock in degrees, the count clamped to 3 (lead: GetSpeakerAngles).
    void fn_7100A82C10(AkReal32* io_pfSpeakerAngles, AkUInt32& io_uNumAngles, AkReal32& out_fHeightAngle);
    // fn_7100A82CC0: AK_InvalidParameter for a height angle beyond 90 degrees, else copies in_uNumAngles angles into a
    // pool-0 block (at least its +0x8C count) and rebuilds the panning (lead: SetSpeakerAngles; not written).
    AKRESULT fn_7100A82CC0(const AkReal32* in_pfSpeakerAngles, AkUInt32 in_uNumAngles, AkReal32 in_fHeightAngle);
    // fn_7100A81720: AK_Fail for a mask it does not pan (lead: ComputePlanarVBAPGains).
    AKRESULT fn_7100A81720(AkReal32 in_fAngle, AkChannelConfig in_outputConfig, AkReal32 in_fCenterPerc,
                           AkReal32* out_pVolumes);
    // fn_7100A833C0 / fn_7100A83920: under m_lockA, an entry of m_plugins keyed by in_uKey and in_uPannerKey made from
    // in_pLayout (a TUnk_A95170 VBAP map) / dropped (roles unproven).
    AKRESULT fn_7100A833C0(AkUInt8 in_uKey, const void* in_pLayout, AkUInt32 in_uPannerKey);
    void fn_7100A83920(AkUInt8 in_uKey, AkUInt32 in_uPannerKey);
    // fn_7100A81A00: readies the panning for in_outputConfig; TUnk_E5F358's 3D positioning slots pan only on
    // AK_Success (lead: the SDK's pan cache update): a standard configuration without its LFE, then also without its
    // center speaker.
    AKRESULT fn_7100A81A00(AkChannelConfig in_outputConfig);
    // fn_7100A7A1E0: under m_lockA, the plug-in of m_plugins keyed {in_config, in_uPannerKey}; else, for a configuration
    // with a type, fn_7100A83140's (caller fn_7100A77D40; roles unproven).
    TUnk_A95170* fn_7100A7A1E0(AkChannelConfig in_config, AkUInt32 in_uPannerKey);
    // fn_7100A83140: makes m_plugins' entry {in_config, 0} from m_pBlock (null without one) and returns its plug-in;
    // drops the entry when none was made (not written; roles unproven).
    TUnk_A95170* fn_7100A83140(AkChannelConfig in_config);
    // AK_Success when m_plugins has the entry {in_config, 0} or fn_7100A83140 makes one, else AK_Fail (inline in
    // fn_7100A81A00, twice; role name, not the original's).
    AKRESULT PreparePanning(AkChannelConfig in_config) {
        TUnk_A82990PluginKey key;
        key.config = in_config;
        key.uPannerKey = 0;
        if (m_plugins.Exists(key)) {
            return AK_Success;
        }
        return fn_7100A83140(in_config) ? AK_Success : AK_Fail;
    }
    // fn_7100A7AD40: under m_lockB, the items of m_lists keyed {in_uCount, in_bFlag}, else fn_7100A83280's (caller
    // fn_7100A77D40; roles unproven).
    TUnk_A37780Vector<AKSIMD_V4F32>* fn_7100A7AD40(AkUInt32 in_uCount, bool in_bFlag);
    // fn_7100A83280: m_lists' entry keyed in_key filled by fn_7100A76500 (with the +0x78 float); drops the entry and
    // returns null when that fails (not written; roles unproven).
    TUnk_A37780Vector<AKSIMD_V4F32>* fn_7100A83280(TUnk_A82990ListKey in_key);

    TUnk_A836A0 m_plugins;                             // +0x0 (role unproven)
    TUnk_A83A80 m_lists;                               // +0x10 (role unproven)
    AkPoolArray<TUnk_A82990MemEntry, 0> m_blocks;      // +0x20 (role unproven)
    // +0x30: a byte fn_7100A22920 stores unmasked (then it refreshes every listener); the sink context TUnk_E5BCB0's
    // slot 19 (fn_7100A3AE40) hands it out (the device's +0x138). Lead: the SDK's per-device panning rule (role
    // unproven; the name is not the original's).
    AkUInt8 m_ePanningRule;
    CAkLock m_lockA;                                   // +0x38 (role unproven)
    CAkLock m_lockB;                                   // +0x58 (role unproven)
    // +0x78: fn_7100A83280 hands it to fn_7100A76500, which scales its step count by it (role unproven).
    AkReal32 m_fStepScale;
    // +0x80: from pool 0: the speaker angles in radians (fn_7100A82C10 hands out up to three in degrees; role from
    // that reader).
    AkReal32* m_pBlock;
    AkReal32 m_fHeightAngle;                           // +0x88: radians (fn_7100A82C10 hands it out in degrees)
    AkUInt32 m_uNumAngles;                             // +0x8C: fn_7100A82CC0 keeps the block's count (role unproven)
};

// The lower engine's init (fn_7100A98850) and term (fn_7100A988F0) call them: fn_7100A769C0 clears the unit's
// per-order tables (s_apOrderTablesA..C), fn_7100A769F0 gives their blocks back to pool 0 (roles unproven).
void fn_7100A769C0();
void fn_7100A769F0();

// Speaker volume helpers of the DSP part the mixing nodes' mixer-context slots call (no this: free functions as far
// as the code shows; bodies not written, argument roles from the callers, the names are not the original's).
// fn_7100A7B0C0: in_pPanner is null for the direct path (fn_7100A7B080 passes 0 for the type, the key and the position).
void fn_7100A7B0C0(AkUInt32 in_ePannerType, AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig,
                   AkUInt32 in_uPannerKey, AkReal32* out_pVolumes, TUnk_A82990* in_pPanner, AkReal32 in_fX,
                   AkReal32 in_fY, AkReal32 in_fZ, AkReal32 in_fCenterPerc);
// fn_7100A7B080: fn_7100A7B0C0 without a panner and at the origin (lead: the direct speaker volumes).
void fn_7100A7B080(AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig, AkUInt32 in_uPannerKey,
                   AkReal32* out_pVolumes, AkReal32 in_fCenterPerc);
// fn_7100A7DAE0: equal-power gains of a position in the unit square over front left/right (share max(4/3 y - 1/3, 0)),
// then (after a silent center when in_uChannelMask has the front center speaker) the back pair (share
// max(1 - 4/3 y, 0)) and the side pair (the rest); the caller is fn_7100A7C300 (roles unproven).
void fn_7100A7DAE0(AkReal32* out_pVolumes, AkUInt32 in_uChannelMask, AkReal32 in_fX, AkReal32 in_fY);
// fn_7100A7DB90: equal-power gains of a position in the unit square over front left/right, then the back pair (after a
// silent center when in_uChannelMask has the front center speaker); the caller is fn_7100A7C300 (roles unproven).
void fn_7100A7DB90(AkReal32* out_pVolumes, AkUInt32 in_uChannelMask, AkReal32 in_fX, AkReal32 in_fY);
// fn_7100A7DBF0: equal-power gains of a position over front left/right (two thirds of the front share, split by x)
// and center (one third), the back pair (share max(1 - 10/7 y, 0)) and the side pair (the rest); the front share is
// max(8/7 y - 1/7, 0) (caller fn_7100A7C300; roles unproven; not written).
void fn_7100A7DBF0(AkReal32* out_pVolumes, AkReal32 in_fX, AkReal32 in_fY);
// fn_7100A7DCB0: equal-power gains of a position over front left/right/center (two thirds / one third of the front
// share) and the back pair; the back share is 1 - 1.2 y below y = 0.5, else 0.8 (1 - y) (caller fn_7100A7C300;
// roles unproven).
void fn_7100A7DCB0(AkReal32* out_pVolumes, AkReal32 in_fX, AkReal32 in_fY);
// What fn_7100A77D40 pans from: the front and top orientation vectors, then the position, all 32-bit floats (0x24
// bytes; TUnk_E5F358's slot 18 builds one at the origin's unit sphere from an angle and an elevation). Lead: the SDK's
// AkTransform. The names are not the original's.
struct TUnk_A77D40Transform {
    AkReal32 orientationFront[3];  // +0x0
    AkReal32 orientationTop[3];    // +0xC
    AkReal32 position[3];          // +0x18
};
// fn_7100A77D40 (0x2488 bytes, not written): the speaker volumes of in_emitter for in_inputConfig's channels selected
// by in_uInputChanSel over in_outputConfig through in_pPanner (TUnk_E5F358's slots 18 and 19 pass 0 for in_uArg;
// lead: the SDK's 3D speaker panning; roles from those callers).
void fn_7100A77D40(const TUnk_A77D40Transform& in_emitter, AkReal32 in_fCenterPerc, AkReal32 in_fSpread,
                   AkReal32 in_fFocus, AkReal32* out_pVolumes, AkChannelConfig in_inputConfig,
                   AkUInt32 in_uInputChanSel, AkChannelConfig in_outputConfig, AkUInt32 in_uArg,
                   TUnk_A82990* in_pPanner);
// fn_7100A76BC0: 31 for an objects output configuration (type 3); reads in_pSource's +0x44 / +0x45 bytes and its
// first 0x48 bytes (type not recovered). The sink context's slot 18 (fn_7100A40630) passes key 0.
// fn_7100A75E00 / fn_7100A76220: build *io_ppPlugin from the speaker angles in_pfAngles for in_config, a planar
// layout (fn_7100A75E00: a pool-0 block of 16 bytes per channel) or one with height speakers (fn_7100A76220, with the
// height angle); caller TUnk_A82990::fn_7100A83140 (not written; roles unproven).
void fn_7100A75E00(AkChannelConfig in_config, const AkReal32* in_pfAngles, TUnk_A95170** io_ppPlugin);
void fn_7100A76220(AkChannelConfig in_config, const AkReal32* in_pfAngles, TUnk_A95170** io_ppPlugin,
                   AkReal32 in_fHeightAngle);
// fn_7100A76500: fills io_pItems with (in_key.uCount-dependent) rotation steps, in_fStepScale scaling their number
// (fn_7100A76820 sizes the array); AK_Success when it could (caller TUnk_A82990::fn_7100A83280; roles unproven).
AKRESULT fn_7100A76500(TUnk_A82990ListKey in_key, TUnk_A37780Vector<AKSIMD_V4F32>* io_pItems,
                       AkReal32 in_fStepScale);
AKRESULT fn_7100A76BC0(const void* in_pSource, AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig,
                       AkUInt32 in_uPannerKey, TUnk_A82990* in_pPanner, AkReal32* out_pVolumes);

#endif
