#ifndef UNIT_7100A64F90_H
#define UNIT_7100A64F90_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100A70AE0.h"
#include "unit_710096A780.h"
#include "unit_7100A48490.h"
#include "unit_7100A61E00.h"
#include "unit_71009743E0.h"

// Wwise (Audiokinetic) 2024.1 per-game-object components of unit_7100A64F90, no symbols or RTTI. The class names are
// placeholders (TUnk_<table>) and the member names roles: none is the original's.

// The two listed bases are SpatialListedComponent instances (unit_7100A70AE0.h): table 0x7100E5D438 (D2 fn_7100A66CE0,
// D0 fn_7100A66D50, list lbl_71011CAAD0) is SpatialListedComponent<TUnk_E5D3C8>, table 0x7100E5D460 (D2 fn_7100A66DC0,
// D0 fn_7100A66E30, list lbl_71011CAA40) is SpatialListedComponent<TUnk_E5D3F0>. Evidence: the constructors drop the
// base table store only when the list is defined in the TU (a class template's static member); the lists sit in
// unit_71009CF7B0's .bss because the link kept the first unit's comdat copy. fn_71009D4360, unit_7100A66EA0's
// fn_7100A685E0 / fn_7100A69B20 and fn_71009E6880..fn_71009E8280 walk the lists.

// TUnk_E5D3C8's keyed list at +0x20 (0x28 bytes; role names, not the original's): entries chained from m_pFirst (an
// entry's key at +8 is looked up with fn_7100978260), spare entries in m_pFree, a pool-0 block of 0x10-byte entries
// (m_uBlockCount of them) that the term does not free one by one.
// An entry of TUnk_A659C0 (role names, not the original's).
struct TUnk_A659C0Node {
    TUnk_A659C0Node* m_pNext;  // +0x0
    AkNodeObjectKey m_key;     // +0x8
};
struct TUnk_A659C0 {
    TUnk_A659C0() : m_pFirst(NULL), m_pLast(NULL), m_pFree(NULL), m_pBlock(NULL), m_uBlockCount(0), m_uCount(0) {}
    // Frees the entries and the block, empties it (also called by unit_7100A66EA0's fn_7100A67220).
    void fn_7100A659C0();
    // A new entry at the end (a spare one, else one from pool 0, kept on the spare chain first); null when out of
    // memory (as AkStatePoolList::AddLast; fn_7100A65B00 inlines it).
    AkNodeObjectKey* AddLast() {
        TUnk_A659C0Node* pNode = m_pFree;
        if (!pNode) {
            pNode = static_cast<TUnk_A659C0Node*>(fn_710096C370(0, sizeof(TUnk_A659C0Node)));
            if (!pNode) {
                return NULL;
            }
            pNode->m_pNext = m_pFree;
            m_pFree = pNode;
        }
        if (m_pLast) {
            m_pLast->m_pNext = pNode;
        } else {
            m_pFirst = pNode;
        }
        m_pLast = pNode;
        m_pFree = pNode->m_pNext;
        pNode->m_pNext = NULL;
        ++m_uCount;
        return &m_pLast->m_key;
    }
    // Whether in_pNode is one of the block's entries (the term's test: block start first).
    bool InPool(TUnk_A659C0Node* in_pNode) const {
        return m_pBlock <= in_pNode && m_pBlock + m_uBlockCount > in_pNode;
    }
    // Takes the block of in_uBlockCount entries (pool 0) and chains them as the spare entries: AK_Success, or
    // AK_InsufficientMemory (inlined into the registry's fn_7100A66F80 with 8; inferred the SDK's CAkList2::Init).
    AKRESULT Init(AkUInt32 in_uBlockCount) {
        m_pBlock = static_cast<TUnk_A659C0Node*>(fn_710096C370(0, in_uBlockCount * sizeof(TUnk_A659C0Node)));
        if (!m_pBlock) {
            return AK_InsufficientMemory;
        }
        m_pFree = m_pBlock;
        m_uBlockCount = in_uBlockCount;
        TUnk_A659C0Node* pNode = m_pFree;
        TUnk_A659C0Node* pLast;
        for (AkUInt32 i = 0; i < m_uBlockCount; ++i) {
            pLast = pNode;
            pNode->m_pNext = pNode + 1;
            ++pNode;
        }
        pLast->m_pNext = NULL;
        return AK_Success;
    }

    TUnk_A659C0Node* m_pFirst;  // +0x0
    TUnk_A659C0Node* m_pLast;   // +0x8
    TUnk_A659C0Node* m_pFree;   // +0x10
    TUnk_A659C0Node* m_pBlock;  // +0x18
    AkUInt32 m_uBlockCount;      // +0x20
    AkUInt32 m_uCount;           // +0x24
};

// table 0x7100E5D3C8 (constructor fn_7100A65870, D2 fn_7100A658C0, D0 fn_7100A65AD0; 0x48 bytes from the deleting
// destructor): a component with a keyed list; the destructor calls slot 10 of every entry's object with the game
// object before terming it. Made by unit_7100A66EA0 / the game object code (fn_7100A6C680 calls the constructor).
class TUnk_E5D3C8 : public SpatialListedComponent<TUnk_E5D3C8> {
public:
    TUnk_E5D3C8();
    virtual ~TUnk_E5D3C8();

    // Adds in_pNode's key (its id, and whether it is a bus: slot 2 answering 4) unless the list has it: AK_Success,
    // AK_Fail when out of memory (fn_7100A65B00; TUnk_A6C5A0::fn_7100A6C680 calls it after slot 2 of a new one).
    AKRESULT fn_7100A65B00(TUnk_A4BE10* in_pNode);

    TUnk_A659C0 m_entries;  // +0x20
};

// An item of TUnk_A66440's m_items (0x18 bytes): a key and its own pool-0 array (role names, not the original's).
struct TUnk_A66440Item {
    AkUInt64 m_uKey;                  // +0x0 (role unproven)
    AkNodeArray<AkUInt64> m_values;   // +0x8 (item type unproven)
};

// A listener's two values per position (8 bytes: fn_7100A66440 copies in_uNumPairs of them into the listener's
// item; TUnk_E5D3F0::fn_7100A66240 takes one pair as two floats). Role names, not the original's.
struct TUnk_A66440Pair {
    AkReal32 m_fValue0;  // +0x0
    AkReal32 m_fValue1;  // +0x4
};

// TUnk_E5D3F0's set at +0x20 (0x1B bytes used): the game object's positions, a pool-5 block holding m_uNumPositions
// entries (TUnk_9FA300::fn_71009FAD10 copies one out, the listener component follows the first), an array of keyed
// items, the multi-position kind in three bits (role names, not the original's).
struct TUnk_A66440 {
    TUnk_A66440() : m_pEmitters(NULL), m_uNumPositions(0) {}
    ~TUnk_A66440() {
        if (m_pEmitters) {
            m_uNumPositions = 0;
            fn_710096C3B0(5, m_pEmitters);
            m_pEmitters = NULL;
        }
        for (AkNodeGrowArray<TUnk_A66440Item>::Iterator it = m_items.Begin(); it != m_items.End(); ++it) {
            (*it).m_values.term();
        }
        m_items.term();
    }
    // Copies in_uNumPositions positions in, after a new zeroed pool-5 block when the count changes (stops when that
    // fails; inline in TUnk_E5D3F0::fn_7100A65E20; role name, not the original's).
    void SetPositions(const TUnk_A70410PositionEntry* in_pPositions, AkUInt32 in_uNumPositions) {
        if (m_uNumPositions != in_uNumPositions) {
            if (m_pEmitters) {
                m_uNumPositions = 0;
                fn_710096C3B0(5, m_pEmitters);
                m_pEmitters = NULL;
            }
            if (in_uNumPositions) {
                size_t uSize = in_uNumPositions * sizeof(TUnk_A70410PositionEntry);
                TUnk_A70410PositionEntry* pEmitters = static_cast<TUnk_A70410PositionEntry*>(fn_710096C370(5, uSize));
                if (!pEmitters) {
                    return;
                }
                memset(pEmitters, 0, uSize);
                m_pEmitters = pEmitters;
                m_uNumPositions = in_uNumPositions;
            }
        }
        // field by field: the original copies the transform (0x30 bytes), then reloads the block for the channels
        for (AkUInt32 i = 0; i < m_uNumPositions; i++) {
            m_pEmitters[i].m_transform = in_pPositions[i].m_transform;
            m_pEmitters[i].m_uInputChannels = in_pPositions[i].m_uInputChannels;
        }
    }
    // Rebuilds the set (AK_Success; fn_7100A66440; also reached from fn_7100A66240 with fn_7100A66820 / fn_7100A66AE0).
    // Drops the items whose key in_listeners does not hold (each item's array given back, the later items moved
    // down; fn_7100A68480 in unit_7100A66EA0, not written; callers the registry's listener setters; role unproven).
    void fn_7100A68480(const TUnk_A65590& in_listeners);
    // Its arguments: the listener id (the key of the item fn_7100A66820 finds), the pairs and their count.
    AKRESULT fn_7100A66440(AkUInt64 in_listenerId, const TUnk_A66440Pair* in_pPairs, AkUInt32 in_uNumPairs);

    TUnk_A70410PositionEntry* m_pEmitters;     // +0x0
    AkNodeGrowArray<TUnk_A66440Item> m_items;  // +0x8
    AkUInt16 m_uNumPositions;                  // +0x18
    AkUInt8 m_eMultiPositionType : 3;          // +0x1A (the source plug-in node's +0x30 slot reads it)
};

// An array with room for N bytes of items inside it; a bigger block comes from pool 4 (role name, not the original's).
template <typename T, AkUInt32 N>
struct AkNodePool4HybridArray {
    // Aligned to 16: a local array sits at the bottom of the frame (fn_71009D9A60) and the items follow at +0x10.
    AkUInt8 m_buffer[N] __attribute__((aligned(16)));
    T* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;

    AkNodePool4HybridArray() : m_items(0), m_length(0), m_reserved(0) {}

    // The item equal to in_key, found by binary search (out_bExists true), else a new one inserted in order (false;
    // null when it cannot grow). Instance for AkUInt64: fn_71009DA1E0 (unit_71009D4A80; inferred: the SDK's
    // AkSortedKeyArray::Set).
    T* fn_71009DA1E0(T in_key, bool& out_bExists);
    // A new item at in_key's place by the search (also when the key is there already; out_bExists says so), null
    // without memory; the caller stores the key (fn_71009D9E80, unit_71009D4A80; inferred: the SDK's
    // AkSortedKeyArray::AddNoSetKey).
    T* fn_71009D9E80(T in_key, bool& out_bExists);
    // The search as fn_71009D9E80 runs it: the item pointer is formed from m_items after out_bFound is written.
    T* BinarySearchAdd(T in_key, bool& out_bFound) const {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            T pivotKey = m_items[iPivot];
            if (pivotKey == in_key) {
                out_bFound = true;
                return m_items + iPivot;
            }
            if (pivotKey < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return m_items + iBase;
    }
    // The block for in_uSize bytes: m_buffer while the request is below N bytes, else pool 4 (alignment 16). A request
    // of N bytes already goes to the pool (the original compares the item count with N / sizeof(T)); it reads like the
    // SDK's AkHybridAllocator with a smaller buffer aligned to 16 (inferred).
    void* Alloc(size_t in_uSize) {
        if (in_uSize < N) {
            return m_buffer;
        }
        return fn_710096C380(4, in_uSize, 16);
    }
    // in_pCurrent resized to in_uNewSize bytes: m_buffer, a reallocated block, or a new block with the buffer's items
    // copied over (the SDK's AkHybridAllocator::ReAlloc role, inferred).
    void* ReAlloc(void* in_pCurrent, size_t in_uOldSize, size_t in_uNewSize) {
        if (in_uNewSize < N) {
            return m_buffer;
        }
        if (in_pCurrent != m_buffer) {
            return fn_710096C3A0(4, in_pCurrent, in_uNewSize, 16);
        }
        void* pAddress = fn_710096C380(4, in_uNewSize, 16);
        if (!pAddress) {
            return 0;
        }
        AKPLATFORM::AkMemCpy(pAddress, m_buffer, (AkUInt32)in_uOldSize);
        return pAddress;
    }
    // Gives a block back unless it is m_buffer (the SDK's AkHybridAllocator::Free role, inferred).
    void Free(void* in_pAddress) {
        if (in_pAddress != m_buffer) {
            fn_710096C3B0(4, in_pAddress);
        }
    }
    // Grows the reserve by in_uGrowBy items (out of line: fn_71009DA000, unit_71009D4A80; the SDK's AkArray::GrowArray
    // over the hybrid allocator, inferred).
    bool GrowArray(AkUInt32 in_uGrowBy);
    // By half the reserve, at least one item.
    bool GrowArray() { return GrowArray(m_reserved == 0 ? 1 : m_reserved + (m_reserved >> 1)); }
    // A new item at the end, null without memory (the SDK's AkArray::AddLast role).
    T* AddLast() {
        AkUInt32 cItems = m_length;
        if (cItems >= m_reserved && !GrowArray()) {
            return 0;
        }
        if (cItems < m_reserved) {
            T* pEnd = m_items + m_length++;
            AkPlacementNew(pEnd) T;
            return pEnd;
        }
        return 0;
    }
    // A new item at in_uIndex, the following ones moved up by one; null without memory (the SDK's AkArray::Insert role).
    T* Insert(AkUInt32 in_uIndex) {
        AkUInt32 cItems = m_length;
        if (cItems >= m_reserved && !GrowArray()) {
            return 0;
        }
        if (cItems < m_reserved) {
            if (in_uIndex < m_length) {
                AKPLATFORM::AkMemMove(m_items + in_uIndex + 1, m_items + in_uIndex, (m_length - in_uIndex) * sizeof(T));
            }
            ++m_length;
            return m_items + in_uIndex;
        }
        return 0;
    }
    // The item equal to in_key (out_bFound true), else where it would go (as AkPoolSortedKeyArray::BinarySearch).
    T* BinarySearch(T in_key, bool& out_bFound) const {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            T* pPivot = m_items + iPivot;
            T pivotKey = *pPivot;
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
        return m_items + iBase;
    }
    // Removes in_key when it is there (true), moving the following items down (inferred: the SDK's
    // AkSortedKeyArray::Unset; fn_7100A66760 inlines it).
    bool Unset(T in_key) {
        bool bFound;
        T* pItem = BinarySearch(in_key, bFound);
        if (bFound) {
            T* pItemLast = m_items + (m_length - 1);
            if (pItem < pItemLast) {
                AKPLATFORM::AkMemMove(pItem, pItem + 1, (AkUInt32)(pItemLast - pItem) * sizeof(T));
            }
            --m_length;
        }
        return bFound;
    }
    // No destructor, as the SDK's AkArray: its users call Term() (fn_7100A3F880 returns without one when the new array
    // cannot grow, fn_7100A3F260 leaves its empty local to fn_7100A3EA80).
    // Empties it and gives a block back (the SDK's AkArray::Term role).
    void Term() {
        if (m_items) {
            m_length = 0;
            if (static_cast<void*>(m_items) != m_buffer) {
                fn_710096C3B0(4, m_items);
            }
            m_items = 0;
            m_reserved = 0;
        }
    }
    // Takes in_src's items (copying its buffer when they are there) and leaves in_src empty (the SDK's
    // AkArray::Transfer over the hybrid allocator, inferred; fn_7100A3F880 inlines it). The buffer holds one item
    // (Alloc hands it out below N bytes), so one item is copied.
    void Transfer(AkNodePool4HybridArray& in_src) {
        Term();
        if (static_cast<void*>(in_src.m_items) == in_src.m_buffer) {
            AKPLATFORM::AkMemCpy(m_buffer, in_src.m_buffer, sizeof(T));
            m_items = reinterpret_cast<T*>(m_buffer);
        } else {
            m_items = in_src.m_items;
        }
        m_length = in_src.m_length;
        m_reserved = in_src.m_reserved;
        in_src.m_items = 0;
        in_src.m_length = 0;
        in_src.m_reserved = 0;
    }
};

// The array above emptied by its destructor, for locals (inferred: the SDK's AkAutoTermListenerSet over its listener
// set; TUnk_E58128::fn_71009D9A60 / fn_71009D9B00 give the block back on every return). Role name, not the original's.
template <typename T, AkUInt32 N>
struct AkNodePool4HybridArrayAutoTerm : public AkNodePool4HybridArray<T, N> {
    ~AkNodePool4HybridArrayAutoTerm() { this->Term(); }
};

// Adds the ids of in_ids to g_listenerChangedIDs (a sorted union through a new block: fn_71009DA000 sizes it; called
// by TUnk_E5D3F0::fn_7100A65E20 with its m_ids; role unproven).
void fn_7100A65F60(const AkNodePool4HybridArray<AkUInt64, 0x10>& in_ids);

// table 0x7100E5D3F0 (constructor fn_7100A65C00, D2 fn_7100A65C80, D0 fn_7100A65DE0; 0x80 bytes): the game object's
// positions component (TUnk_A70410::m_pPositions: the listener component calls fn_7100A66710 / fn_7100A66760 on it,
// TUnk_9FA300 and the source plug-in node read m_set and m_fScaling through it): the positions at +0x20, a pool-0 array,
// a sorted id array (the listeners following it) and the scaling 1.0 (role names, not the original's).
class TUnk_E5D3F0 : public SpatialListedComponent<TUnk_E5D3F0> {
public:
    TUnk_E5D3F0();
    virtual ~TUnk_E5D3F0();

    // Sets the positions and the multi-position kind, adds m_ids to g_listenerChangedIDs when it has any, and marks
    // the set dirty (fn_7100A65E20; callers the registry's fn_7100A67860 / fn_7100A67E00; inferred: the SDK's
    // SetPosition role).
    void fn_7100A65E20(const TUnk_A70410PositionEntry* in_pPositions, AkUInt32 in_uNumPositions,
                       AkUInt8 in_eMultiPositionType);
    // Takes a listener's two values (fn_7100A66240, body unwritten: reaches m_set's fn_7100A66820 / fn_7100A66AE0;
    // caller the registry's fn_7100A69380; role unproven).
    AKRESULT fn_7100A66240(AkUInt64 in_listenerId, AkReal32 in_fValue0, AkReal32 in_fValue1);
    // Marks the set dirty and rebuilds it (fn_7100A666F0, called by unit_7100A66EA0's fn_7100A695A0).
    AKRESULT fn_7100A666F0(AkUInt64 in_listenerId, const TUnk_A66440Pair* in_pPairs, AkUInt32 in_uNumPairs);
    // Adds in_id to m_ids (sorted, no duplicates): AK_Success, or AK_Fail when it cannot grow (fn_7100A66710).
    AKRESULT fn_7100A66710(AkUInt64 in_id);
    // Removes in_id from m_ids: AK_Success, or AK_Fail when it is not there (fn_7100A66760).
    AKRESULT fn_7100A66760(AkUInt64 in_id);
    // When dirty: refreshes the game object's linked component (made first when missing, TUnk_A70410::CreateComponent)
    // and clears m_bFlag (fn_7100A66110; caller the registry's fn_7100A69DC0; role unproven).
    void fn_7100A66110();

    TUnk_A66440 m_set;                                   // +0x20
    AkNodeArray<AkUInt64> m_aux;                         // +0x40 (role and item type unproven)
    AkNodePool4HybridArray<AkUInt64, 0x10> m_ids;        // +0x50: the ids of the listeners following the object
    // +0x70: the next one in g_objectSet's bucket (the registry's fn_7100A67C20 links it there; the name is not the
    // original's).
    TUnk_E5D3F0* m_pNextItem;
    AkReal32 m_fScaling;                                 // +0x78: 1.0 from the constructor
    AkUInt8 m_bFlag : 1;                                 // +0x7C (role unproven)
};

// The game object's modified-node keys (an AkNodeArray of AkNodeObjectKey; the voice's +0x220 array is handed to the
// same function). fn_7100A1EBE0 (unit_7100A17480) hands every key to the switch manager's fn_7100A15EA0 with
// in_key, the kinds 2 and 4 first, then the others, and empties it. Inferred: the SDK's
// CAkRegisteredObj::m_ModifiedNodes / FreeModifiedNodes roles; the names are not the original's.
struct TUnk_A1EBE0List : public AkNodeArray<AkNodeObjectKey> {
    void fn_7100A1EBE0(const TUnk_SwitchRtpcKey& in_key);
};

// table 0x7100E5D418 (D2 fn_7100A65420, D0 fn_7100A654A0; 0x78 bytes from the registry's pool-4 allocation): the game
// object the registry makes (unit_7100A66EA0's fn_7100A67860 builds it inline over TUnk_A70410's constructor and
// clears +0x68). Its destructor hands the keys over under the object's own key, terms them, then runs the base's.
// final: the destructor stores no table (clang skips it for a final class).
// Named after its table; the name is not the original's.
class TUnk_E5D418 final : public TUnk_A70410 {
public:
    explicit TUnk_E5D418(AkUInt64 in_id) : TUnk_A70410(in_id) {}
    virtual ~TUnk_E5D418();

    TUnk_A1EBE0List m_modifiedNodes;  // +0x68
};

#endif
