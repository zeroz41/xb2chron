#ifndef UNIT_7100A48490_H
#define UNIT_7100A48490_H

#include "AK/SoundEngine/Common/AkIndexable.h"
#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/Common/AkBankReadHelpers.h"  // AK::ReadBankData (AkNodePropBlock::ReadBundle)
#include "unit_710096A780.h"

#include <new>
#include "AK/Tools/NX/AkPlatformFuncs.h"  // AkMemMove (AkNodeArray::Erase)
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew (AkNodeArray::AddLast)
#include "unit_7100A66EA0.h"
#include "unit_7100A6C1C0.h"
#include "unit_7100A867D0.h"  // TUnk_E5E320
#include "unit_7100A17480.h"  // TUnk_A1EDB0 (TUnk_A1EFB0's base)

// Wwise (Audiokinetic) 2024.1 sound-engine node classes, no symbols or RTTI: known by their tables only, the names are
// not the original's.

// Growable array of the sound engine (role name, not the original's): items from pool 0, m_length in use of
// m_reserved. term() destroys the items, empties it and gives the block back.
template <typename T>
struct AkNodeArray {
    T* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;

    AkNodeArray() : m_items(0), m_length(0), m_reserved(0) {}

    T& Last() { return *(m_items + m_length - 1); }
    T* Begin() { return m_items; }
    T* End() { return m_items + m_length; }

    // Grows the reserve by in_uGrowBy items (the SDK's AkArray::GrowArray role: reallocates a block it has, else
    // allocates one and moves the items over by assignment, destroying each old item); pool 0. The name is not the original's.
    bool GrowArray(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = m_reserved + in_uGrowBy;
        size_t cbNewSize = sizeof(T) * uNewReserve;
        T* pNewItems;
        if (m_items) {
            pNewItems = static_cast<T*>(fn_710096C390(0, m_items, cbNewSize));
            if (!pNewItems) {
                return false;
            }
        } else {
            AkUInt32 cItems = m_length;
            pNewItems = static_cast<T*>(fn_710096C370(0, cbNewSize));
            if (!pNewItems) {
                return false;
            }
            if (m_items && m_items != pNewItems) {
                for (size_t i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) T;
                    pNewItems[i] = m_items[i];
                    m_items[i].~T();
                }
                fn_710096C3B0(0, m_items);
            }
        }
        m_items = pNewItems;
        m_reserved = uNewReserve;
        return true;
    }
    // By half the reserve, at least one item (the SDK's AkArray::GrowArray() role with the proportional policy; out of
    // line for the modulator's subscriber lists: fn_7100A19700).
    bool GrowArray() { return GrowArray(m_reserved == 0 ? 1 : m_reserved + (m_reserved >> 1)); }
    // A default-built item at the end, null when the array cannot grow (the SDK's AkArray::AddLast role). Both AddLast
    // forms say inline: the hint (a larger inline budget, not a forced inline) puts them inline in
    // TUnk_E5B8A0Items::Set (fn_7100A3A720) and TUnk_A56450::fn_7100A57980 while the sorted arrays' Set copies of
    // unit_7100A17480 keep their GrowArray out of line, as the original has both.
    inline T* AddLast() {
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
    // A default-built item at in_uIndex, the later ones moved up (memmove); null when the array cannot grow (the
    // SDK's AkArray::Insert role, inferred: TUnk_A0B8D0::fn_7100A0C600 inlines it).
    T* Insert(AkUInt32 in_uIndex) {
        AkUInt32 cItems = m_length;
        if (cItems >= m_reserved && !GrowArray()) {
            return 0;
        }
        if (cItems < m_reserved) {
            T* pItem = m_items + in_uIndex;
            if (in_uIndex < m_length) {
                AKPLATFORM::AkMemMove(pItem + 1, pItem, (m_length - in_uIndex) * sizeof(T));
            }
            AkPlacementNew(pItem) T;
            ++m_length;
            return m_items + in_uIndex;
        }
        return 0;
    }
    // A copy of in_rItem at the end, null when the array cannot grow.
    inline T* AddLast(const T& in_rItem) {
        T* pItem = AddLast();
        if (pItem) {
            *pItem = in_rItem;
        }
        return pItem;
    }

    // A position in the array (the SDK's AkArray::Iterator role). Erase takes it by reference: with a T* by value the
    // destructor of TUnk_E59980 compares the bounds the other way round (cmp last, item).
    struct Iterator {
        T* pItem;

        // The SDK's AkArray::Iterator operators (inferred): a search through them compares the item with the end
        // (cmp item, end), a bare pointer compare the other way round.
        Iterator& operator++() {
            ++pItem;
            return *this;
        }
        T& operator*() { return *pItem; }
        bool operator==(const Iterator& in_rOp) const { return pItem == in_rOp.pItem; }
        bool operator!=(const Iterator& in_rOp) const { return pItem != in_rOp.pItem; }
    };
    Iterator BeginIt() const {
        Iterator it;
        it.pItem = m_items;
        return it;
    }
    Iterator EndIt() const {
        Iterator it;
        it.pItem = m_items + m_length;
        return it;
    }
    // Removes the item, the later ones move down (the SDK's AkArray::Erase role: memmove).
    Iterator Erase(Iterator& in_rIter) {
        T* pItem = in_rIter.pItem;
        T* pLastItem = m_items + (m_length - 1);
        if (pItem < pLastItem) {
            AKPLATFORM::AkMemMove(pItem, pItem + 1, (AkUInt32)(pLastItem - pItem) * sizeof(T));
        }
        m_length--;
        return in_rIter;
    }
    // By index: destroys the item, the later ones move down (the SDK's AkArray::Erase(unsigned int) form: the playlist
    // walker's fn_7100988FC0 drops its first block so; the length compare comes from the index, not the item pointer).
    void Erase(AkUInt32 in_uIndex) {
        T* pItem = m_items + in_uIndex;
        pItem->~T();
        if (in_uIndex + 1 < m_length) {
            AKPLATFORM::AkMemMove(pItem, pItem + 1, (m_length - in_uIndex - 1) * sizeof(T));
        }
        --m_length;
    }
    // Removes the item by moving the last one into its place (the SDK's AkArray::EraseSwap role); the iterator stays.
    Iterator EraseSwap(Iterator& in_rIter) {
        if (in_rIter.pItem < m_items + m_length - 1) {
            *in_rIter.pItem = Last();
        }
        --m_length;
        return in_rIter;
    }
    // The first item equal to in_item, else EndIt() (the SDK's AkArray::FindEx role).
    Iterator FindEx(const T& in_item) const {
        Iterator it = BeginIt();
        for (Iterator itEnd = EndIt(); it != itEnd; ++it) {
            if (*it == in_item) {
                break;
            }
        }
        return it;
    }
    // The item equal to in_item in an ascending array, else EndIt() (the SDK's AkArray::BinarySearch role, inferred:
    // TUnk_E56158::fn_7100985C60 compares the result with the end).
    Iterator BinarySearch(const T& in_item) const {
        AkUInt32 uNumToSearch = m_length;
        T* pBase = m_items;
        T* pPivot;
        while (uNumToSearch > 0) {
            pPivot = pBase + (uNumToSearch >> 1);
            if (in_item == *pPivot) {
                Iterator result;
                result.pItem = pPivot;
                return result;
            }
            if (in_item > *pPivot) {
                pBase = pPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        return EndIt();
    }
    // Removes the first item equal to in_item: AK_Fail when there is none (the SDK's AkArray::Remove role). The erase
    // sits in the search loop: TUnk_E59980's destructor goes from the match straight to the memmove.
    AKRESULT Remove(const T& in_item) {
        Iterator it;
        it.pItem = m_items;
        for (; it.pItem != m_items + m_length; ++it.pItem) {
            if (*it.pItem == in_item) {
                Erase(it);
                return AK_Success;
            }
        }
        return AK_Fail;
    }

    // Removes the first item equal to in_item, the last one moving into its place: AK_Fail when there is none (the
    // SDK's AkArray::RemoveSwap role, inferred).
    AKRESULT RemoveSwap(const T& in_item) {
        Iterator it = FindEx(in_item);
        if (it != EndIt()) {
            EraseSwap(it);
            return AK_Success;
        }
        return AK_Fail;
    }

    // Grows the reserve to in_uReserve when it is smaller (the SDK's AkArray::Reserve role, inferred:
    // TUnk_E5CE20::fn_7100A602E0 returns it).
    AKRESULT Reserve(AkUInt32 in_uReserve) {
        if (in_uReserve > m_reserved) {
            if (!GrowArray(in_uReserve - m_reserved)) {
                return AK_InsufficientMemory;
            }
        }
        return AK_Success;
    }
    // For an array used with the SDK's no-grow policy (the path manager's list): reserves once, a second, larger
    // reserve is refused (the SDK's AkArray::Reserve role with that policy).
    AKRESULT ReserveFixed(AkUInt32 in_uReserve) {
        if (in_uReserve <= m_reserved) {
            return AK_Success;
        }
        if (m_reserved) {
            return AK_InvalidParameter;
        }
        if (!GrowArray(in_uReserve - m_reserved)) {
            return AK_InsufficientMemory;
        }
        return AK_Success;
    }
    // Sets the length to in_uSize, growing the reserve to it when needed; the new items are left as they are (the
    // SDK's AkArray::Resize role: the new items are default-constructed): false when it cannot grow.
    bool Resize(AkUInt32 in_uSize) {
        AkUInt32 cItems = m_length;
        if (in_uSize < cItems) {
            m_length = in_uSize;
            return true;
        }
        if (in_uSize > m_reserved) {
            if (!GrowArray(in_uSize - m_reserved)) {
                return false;
            }
        }
        for (size_t i = cItems; i < in_uSize; i++) {
            AkPlacementNew(m_items + i) T;
        }
        m_length = in_uSize;
        return true;
    }
    // Makes this a copy of in_rSource (the SDK's AkArray::Copy role: empties, resizes, assigns each item).
    AKRESULT Copy(const AkNodeArray& in_rSource) {
        removeAll();
        if (Resize(in_rSource.m_length)) {
            for (AkUInt32 i = 0; i < in_rSource.m_length; ++i) {
                m_items[i] = in_rSource.m_items[i];
            }
            return AK_Success;
        }
        return AK_Fail;
    }
    // The first item equal to in_item, or null (the SDK's AkArray::Exists role).
    T* Exists(const T& in_item) const {
        Iterator it = FindEx(in_item);
        return (it != EndIt()) ? it.pItem : 0;
    }
    // Adds in_item at the end when the reserve has room, never growing; null when full (the SDK's AkArray::AddLast
    // role with the no-grow policy).
    T* AddLastFixed(const T& in_item) {
        if (m_length >= m_reserved) {
            return 0;
        }
        T* pItem = m_items + m_length++;
        if (!pItem) {
            return 0;
        }
        *pItem = in_item;
        return pItem;
    }

    void removeAll() {
        for (T *it = m_items, *end = m_items + m_length; it != end; ++it) {
            it->~T();
        }
        m_length = 0;
    }
    void term() {
        if (m_items) {
            removeAll();
            fn_710096C3B0(0, m_items);
            m_items = 0;
            m_reserved = 0;
        }
    }
};

// TUnk_A6C5A0's map: the object per key (inferred the SDK's AkKeyArray<key, object*>: key / object pairs searched in
// order). Role name, not the original's.
struct TUnk_A6C5A0Map : AkNodeArray<TUnk_A6C5A0Item> {
    // The item for in_pKey, else EndIt() (the SDK's AkKeyArray::FindEx role). A function of its own: its loop is
    // rotated before it is inlined, so Exists keeps the end compare on the found path (fn_7100A6D000).
    Iterator FindEx(const void* in_pKey) const {
        Iterator it = BeginIt();
        Iterator itEnd = EndIt();
        for (; it != itEnd; ++it) {
            if ((*it).m_pKey == in_pKey) {
                break;
            }
        }
        return it;
    }
    // The object kept for in_pKey, null when there is none (the SDK's AkKeyArray::Exists role).
    TUnk_A6C680** Exists(const void* in_pKey) const {
        Iterator it = FindEx(in_pKey);
        return (it != EndIt()) ? &(*it).m_pObject : 0;
    }
};

class TUnk_A4BE10;
class TUnk_E59980;  // the bus (unit_71009F7060.h)

// The interface of the node root (table lbl_7100E5CA98: destructors fn_7100A53EF0 / fn_7100A53F00, a pure slot and two
// empty ones, all inline: TUnk_A4BE10's constructor installs the table first). It is TUnk_E5A830's base at +0x98, whose
// sub-table holds the same two empty slots fn_7100977320 and fn_7100A12F10 (the linker kept one copy of each). The
// pure slot is named after TUnk_E5A830's overrider (unit_7100A02D00). Named after its table; the name is not the
// original's. Moved here from unit_7100A02D00.h: the node root derives from it.
class TUnk_A70410;  // unit_71009F6DB0.h
class TUnk_E5CA98 {
public:
    virtual ~TUnk_E5CA98() {}
    // The second argument is a game object, null for all of them: the bus's overrider hands it to the lower engine's
    // fn_7100A9A5E0, which compares its m_id with the nodes' (TUnk_E5DA90's compares its voices' game objects).
    // The index is 32-bit: fn_7100A0BDC0 widens its byte index for this call and fn_71009E8280 passes a 32-bit field.
    virtual void fn_7100A10380(AkUInt32 in_index, const TUnk_A70410* in_pGameObj) = 0;
    virtual void fn_7100977320() {}
    virtual void fn_7100A12F10() {}
};

// The block TUnk_A0B2C0 keeps at +8 (laid out in unit_7100A02D00.h).
struct TUnk_A0B320;

// One update of the node root's slot 63 (8 bytes): the id, index and flag it hands to the child index and the child
// list. Role names, not the original's.
// What the node root's slot 64 fills (0x10 bytes): an indexable object it holds a reference on (fn_7100A0B060's result
// for the entry; released when replaced or emptied) and the 16-bit value fn_7100A51290 gives for the entry. Lead
// (inferred, not applied): the SDK's AkFXDesc. Role names, not the original's.
struct TUnk_A4AA70Result {
    TUnk_A1F340* m_pObject;  // +0x0 (role unproven)
    AkUInt16 m_uValue;       // +0x8 (role unproven)
};

struct AkNodeIndexUpdate {
    AkUInt32 m_id;     // +0x0
    AkUInt8 m_index;   // +0x4
    bool m_bFlag;      // +0x5
};

// A member of TUnk_E5A830 at +0xA0 and of the node root TUnk_A4BE10 at +0xA0 (0x10 bytes: the object that holds it, a
// pool-2 block with a sorted entry list, read from a bank by fn_7100A0B320). Named after its destructor; the name is
// not the original's. Moved here from unit_7100A02D00.h: the node root holds one.
class TUnk_E5CD48Visitor;  // unit_7100A5D500.h: the walker slots 41 and 42 take

class TUnk_A0B2C0 {
public:
    TUnk_A0B2C0(TUnk_E5CA98* in_pOwner) : m_pOwner(in_pOwner), m_pBlock(0) {}
    ~TUnk_A0B2C0();  // fn_7100A0B2C0
    // Reads the entries from a bank stream (0x164 bytes; 52 when pool 2 runs out); not written.
    AKRESULT fn_7100A0B320(AkUInt8*& io_pData, AkUInt32& io_ulDataSize);
    AKRESULT fn_7100A0C220(TUnk_E5CD48Visitor* in_pWalker);  // the node root's slot 41 forwards to it (x1 kept, w0 returned)
    // m_pBlock's list flag, false without a block (fn_7100A0B7D0, unit_7100A099B0; not written).
    bool fn_7100A0B7D0() const;
    // Whether the entry for in_index has an id (TUnk_A6C5A0::fn_7100A6CE60 asks).
    bool fn_7100A0B800(AkUInt8 in_index);
    // Whether any entry has an id (role unproven).
    bool fn_7100A0B880();
    // AK_Success, or 0x47 when the entry for in_index is rendered (m_bRendered) (unit_7100A099B0).
    AKRESULT fn_7100A0BF40(AkUInt8 in_index);
    // Sets one entry (fn_7100A50270 forwards its arguments; unit_7100A099B0, not written).
    AKRESULT fn_7100A0B4A0(AkUInt8 in_index, AkUInt32 in_id, bool in_bFlag, AkInt32 in_iLevel);
    // Sets in_count entries (slot 63 forwards them with whether the child index changed; unit_7100A099B0, not written).
    AKRESULT fn_7100A0B9A0(AkUInt32 in_count, const AkNodeIndexUpdate* in_pEntries, AkInt32 in_iLevel,
                           bool in_bIndexChanged);
    // Marks the entry for in_index rendered or not (m_bRendered; made when rendered); a rendered entry loses
    // its id, and the owner hears of it (slots 4 and 2). AK_Success, or 52 when pool 2 runs out (fn_7100A4A540 passes
    // bit 2 of the bank's flag byte).
    AKRESULT fn_7100A0BDC0(AkUInt8 in_index, bool in_bRendered);
    // Sets the entry for in_index's m_value (made when in_bValue is set): 0x47 when the entry is rendered, 52 when pool
    // 2 runs out; *out_pbChanged tells whether it changed (fn_7100A4DF00).
    AKRESULT fn_7100A0BFE0(AkUInt8 in_index, bool in_bValue, bool* out_pbChanged);
    // Sets the block's list flag (made when in_bFlag is set); *out_pbChanged tells whether it changed (fn_7100A4DE60).
    AKRESULT fn_7100A0C160(bool in_bFlag, bool* out_pbChanged);

    TUnk_E5CA98* m_pOwner;  // +0x0
    TUnk_A0B320* m_pBlock;  // +0x8
};

// The node root's base at +8 (table lbl_7100E5CAD0: one pure slot, no destructor; sub-table lbl_7100E54410 of
// TUnk_E54108). The root's slot 47 overrides it: fn_7100A4CFD0 is that override's +8 thunk.
class TUnk_E54410 {
public:
    // Hands the RTPC entries for in_uID to TUnk_A6AAE0::fn_7100A34BC0 (both known overriders: the node root's member at
    // +0x40 (fn_7100A4CFA0), TUnk_E5B138's at +0x20 (fn_7100A27830)); AK_Success.
    virtual AKRESULT fn_7100A4CFA0(AkNodeArray<TUnk_A34BC0Item>* io_pOut, AkUInt32 in_uID) = 0;
};

class TUnk_E5BE80;

// What the +0x10 base's slot fn_7100A466E0 gets and hands to the voice it makes (types not recovered; the voice's
// constructor reads the parameters, from +0x8 up to +0x2F0, and copies 0x14 bytes of the priority). Role names, not
// the original's; the slot reads like the SDK's CreatePBI (sound, source, parameters, priority; inferred).
struct AkNodeVoiceSound;
class TUnk_A6F9E0;  // the source description (unit_7100A6FA10.h)
struct AkNodeVoicePriority;
struct AkNodeVoiceParams {
    AkUInt32 m_eKind;  // +0x0: the random/sequence container makes a TUnk_E5A360 for kind 1 (role unproven)
};

// The node root's base at +0x10 (table lbl_7100E5C0F0; sub-table lbl_7100E54428 of TUnk_E54108): an indexed object
// (TUnk_E5AB90, so TUnk_A1F340's next item, key and reference count) with its own destructor (out of line:
// fn_7100A466C0, a bare return, and fn_7100A466D0), the two type slots every node class answers (3 and its own type
// id), TUnk_E5AB90's slot 4 body, its own slot 5 (index 0) and a slot 6. The index's node lookups give the node back as
// a static_cast from TUnk_A1F340 (found - 0x10).
class TUnk_E54428 : public TUnk_E5AB90 {
public:
    virtual ~TUnk_E54428();  // fn_7100A466C0
    // TUnk_A1F340's slot 2 answers 3 in every class of the node unit, slot 3 the class's own type id; slot 4 is
    // TUnk_E5AB90's (the root's slot 6 overrides it, thunk fn_7100A4C430).
    void fn_7100A08420() override;  // fn_71009771D0: index 0
    // Slot 6: a voice (TUnk_E5BE80, pool 0) for the parameters; the random/sequence container overrides it.
    virtual TUnk_E5BE80* fn_7100A466E0(AkNodeVoiceSound* in_pSound, TUnk_A6F9E0* in_pSource,
                                       AkNodeVoiceParams& in_rParams, const AkNodeVoicePriority& in_rPriority);
};

// The block the node's base at +0x28 keeps at its +0x10 (0x20 bytes from pool 2, made by its slot 17 fn_7100A46840):
// the shared start, a mask, then the entries slots 9/10 give out. Role names, not the original's.
struct TUnk_NodeStateBlock : TUnk_TargetBlock {
    TUnk_NodeStateBlock() : m_uMask(0) {}

    AkUInt64 m_uMask;                         // +0x8 (role unproven)
    AkNodeArray<TUnk_A13410Entry> m_entries;  // +0x10
};

// The node's base at +0x28 (sub-table lbl_7100E54470 of TUnk_E54108; the root's own table lbl_7100E5C138): a
// TUnk_E5E320 (its constructor runs TUnk_E5E320's first, its destructor ends in TUnk_E5E320's, the slot 16 body
// fn_7100A469E0 calls TUnk_E5E320::fn_7100A87D00). Slots named after TUnk_E5E320's.
class TUnk_E5C258;

class TUnk_E54470 : public TUnk_E5E320 {
public:
    // Out of line: the node root's constructor and destructor call them.
    TUnk_E54470();           // fn_7100A46750
    virtual ~TUnk_E54470();  // fn_7100A46790, D0 fn_7100A46810
    bool fn_7100A12E00() override;  // slot 2: fn_7100A46A60
    void fn_7100A12E10() override;  // slot 3: fn_7100A46AC0
    bool fn_7100A87700(AkUInt32 in_id) override;          // slot 6: fn_7100A46900
    bool fn_7100A876F0(TUnk_StateKey in_key) override;  // slot 7: fn_7100A46940
    // slots 9/10 (fn_71009771E0, fn_7100977200 in unit_71009743E0): the block's entries, null without a block
    AkNodeArray<TUnk_A13410Entry>* fn_7100A12E20() override;
    AkNodeArray<TUnk_A13410Entry>* fn_7100A12E40() override;
    void fn_7100A135A0() override;  // slot 11: fn_7100A46C30
    void fn_7100A13520(AkUInt32 in_key, AkUInt32 in_keyHigh, AkUInt32 in_groupID, bool in_bEnded, AkReal32 in_fOld,
                       AkReal32 in_fNew) override;  // slot 12: fn_7100A46B00
    void fn_7100A135E0() override;  // slot 13: fn_7100A46C40
    void fn_7100A13480() override;  // slot 15: fn_7100A468A0
    AKRESULT fn_7100A87D00(AkUInt8*& io_pData) override;  // slot 16: fn_7100A469E0
    bool fn_7100A13410() override;  // slot 17: fn_7100A46840 (makes the block)
    // slots 18..20 (fn_7100977220..fn_7100977240 in unit_71009743E0): the block is set, the block
    bool fn_7100A12E60() override;
    TUnk_NodeStateBlock* fn_7100A12E70() override;
    TUnk_NodeStateBlock* fn_7100A12E80() override;

    // The node root this base is part of (several slots work on it; defined after TUnk_A4BE10).
    TUnk_A4BE10* GetNode();

protected:
    TUnk_NodeStateBlock* m_pBlock;  // +0x10 (node +0x38; the name is not the original's)
};

// A growable array with room for N bytes inside the object, used before the first allocation (role name, not the
// original's; it reads like the SDK's AkArray over AkHybridAllocator: the buffer first, then items, length, reserved).
// Blocks come from pool 0. term() empties it and gives a block back unless it is the inside buffer.
template <typename T, AkUInt32 N>
struct AkNodeHybridArray {
    AkUInt8 m_buffer[N];
    T* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;

    AkNodeHybridArray() : m_items(0), m_length(0), m_reserved(0) {}
    ~AkNodeHybridArray() { term(); }
    // The SDK's AkArray::operator[] (the index is worked out before the items are loaded: TUnk_E59980's slot 21).
    T& operator[](AkUInt32 in_uiIndex) const { return m_items[in_uiIndex]; }

    // For node pointers kept sorted by their objects' keys (TUnk_E59D90's children; the SDK's AkSortedKeyArray search,
    // inferred): halves an index range; the item of in_key, or where it would go.
    T* BinarySearch(AkUInt32 in_key, bool& out_bFound) const {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            T* pPivot = m_items + iPivot;
            AkUInt32 pivotKey = (*pPivot)->m_key;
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
    T* Exists(AkUInt32 in_key) const {
        bool bFound;
        T* pItem = BinarySearch(in_key, bFound);
        return bFound ? pItem : 0;
    }
    // The search as fn_71009780C0 runs it: the item pointer is formed from m_items after out_bFound is written.
    T* BinarySearchAdd(AkUInt32 in_key, bool& out_bFound) const {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            AkUInt32 pivotKey = m_items[iPivot]->m_key;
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
    void Unset(AkUInt32 in_key) {
        bool bFound;
        T* pItem = BinarySearch(in_key, bFound);
        if (bFound) {
            T* pItemLast = m_items + (m_length - 1);
            if (pItemLast > pItem) {
                AKPLATFORM::AkMemMove(pItem, pItem + 1, (AkUInt32)(pItemLast - pItem) * sizeof(T));
            }
            --m_length;
        }
    }
    // A new item at in_key's place by the search (also when the key is there already; out_bExists says so), null
    // without memory (fn_71009780C0, unit_71009743E0; inferred: the SDK's AkSortedKeyArray::AddNoSetKey).
    T* fn_71009780C0(AkUInt32 in_key, bool& out_bExists);
    // Grows the reserve by in_uGrowBy items (the SDK's AkArray::GrowArray over its hybrid allocator, inferred: up to
    // N bytes the items stay in m_buffer; blocks are pool 0, alignment 1). Out of line: fn_7100977480 (unit_71009743E0).
    bool GrowArray(AkUInt32 in_uGrowBy);
    // The block for in_uSize bytes: m_buffer up to N bytes, else pool 0 (alignment 1) (the SDK's
    // AkHybridAllocator::Alloc role, inferred).
    void* Alloc(size_t in_uSize) {
        if (in_uSize <= N) {
            return m_buffer;
        }
        return fn_710096C380(0, in_uSize, 1);
    }
    // in_pCurrent resized to in_uNewSize bytes: m_buffer up to N bytes, a reallocated block, or a new block with the
    // buffer's items copied over (the SDK's AkHybridAllocator::ReAlloc role, inferred).
    void* ReAlloc(void* in_pCurrent, size_t in_uOldSize, size_t in_uNewSize) {
        if (in_uNewSize <= N) {
            return m_buffer;
        }
        if (in_pCurrent != m_buffer) {
            return fn_710096C3A0(0, in_pCurrent, in_uNewSize, 1);
        }
        void* pAddress = fn_710096C380(0, in_uNewSize, 1);
        if (!pAddress) {
            return 0;
        }
        AKPLATFORM::AkMemCpy(pAddress, m_buffer, (AkUInt32)in_uOldSize);
        return pAddress;
    }
    // Gives a block back unless it is m_buffer (the SDK's AkHybridAllocator::Free role, inferred).
    void Free(void* in_pAddress) {
        if (in_pAddress != m_buffer) {
            fn_710096C3B0(0, in_pAddress);
        }
    }
    // By half the reserve, at least one item.
    bool GrowArray() { return GrowArray(m_reserved == 0 ? 1 : m_reserved + (m_reserved >> 1)); }
    // A new item at the end, null without memory (the SDK's AkArray::AddLast role; inline: the same hint as
    // AkNodeArray::AddLast).
    inline T* AddLast() {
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

    void term() {
        if (m_items) {
            m_length = 0;
            if (static_cast<void*>(m_items) != m_buffer) {
                fn_710096C3B0(0, m_items);
            }
            m_items = 0;
            m_reserved = 0;
        }
    }
};

// The node root's block at +0x88: data from pool 0 that the root's destructor gives back, a 64-bit mask (+0x90) and
// a count (+0x98) the property slots update (role names, not the original's).
struct AkNodePropBlock {
    AkUInt8* m_pData;
    AkUInt64 m_uMask;
    AkUInt32 m_uCount;

    AkNodePropBlock() : m_pData(0), m_uMask(0), m_uCount(0) {}

    // m_pData: a count byte, that many property ids, then (from the next 4-byte boundary) one 4-byte value per id.
    // The value of in_id, or null (it reads like the SDK's AkPropBundle::FindProp; inferred).
    template <class T>
    T* FindProp(AkUInt8 in_id) const {
        if (m_pData) {
            AkUInt8 cProps = m_pData[0];
            // The binary compares the first id even when the count is 0 (loop count max(count, 1)): a do-while.
            AkUInt32 i = 0;
            do {
                if (m_pData[i + 1] == in_id)
                    return (T*)(m_pData + ((cProps & ~3) + 4) + i * sizeof(T));
            } while (++i < cProps);
        }
        return 0;
    }
    // Adds a value place for in_id (the block grows by one id and one value, pool 0); null without memory (it reads like
    // the SDK's AkPropBundle::AddAkProp; inferred, role name).
    template <class T>
    T* AddProp(AkUInt8 in_id) {
        AkUInt32 cProps = m_pData ? m_pData[0] : 0;
        AkUInt32 cPropsNew = cProps + 1;
        AkUInt32 uValuesOffset = (cPropsNew & ~3) + 4;
        AkUInt32 uSize = uValuesOffset + cPropsNew * sizeof(T);
        AkUInt8* pProps = static_cast<AkUInt8*>(fn_710096C370(0, uSize));
        if (!pProps)
            return 0;
        if (m_pData) {
            // memcpy itself: the second size is a 64-bit product (AkMemCpy's AkUInt32 size would truncate it).
            memcpy(pProps + 1, m_pData + 1, cProps);
            memcpy(pProps + uValuesOffset, m_pData + ((cProps & ~3) + 4), cProps * sizeof(T));
            fn_710096C3B0(0, m_pData);
        }
        pProps[cPropsNew] = in_id;
        pProps[0] = cPropsNew;
        m_pData = pProps;
        return (T*)(pProps + uValuesOffset) + cProps;
    }
    // Sets in_id's value, adding it when missing; AK_Fail without memory (the SDK's AkPropBundle::SetAkProp role,
    // inferred).
    template <class T>
    AKRESULT SetProp(AkUInt8 in_id, T in_value) {
        T* pValue = FindProp<T>(in_id);
        if (!pValue)
            pValue = AddProp<T>(in_id);
        if (pValue) {
            *pValue = in_value;
            return AK_Success;
        }
        return AK_Fail;
    }
    // Replaces the bundle at io_pBundle (pool T_POOL; T-sized values) with the one read at io_pData: a count byte, the
    // ids, then the values (they start at the next 4-byte boundary); frees it for a count of 0. AK_Fail without memory
    // (it reads like the SDK's AkPropBundle::SetInitialParams; inferred). Static: TUnk_E5C258's range bundle is a bare
    // pointer.
    template <class T, int T_POOL>
    static AKRESULT ReadBundle(AkUInt8*& io_pBundle, AkUInt8*& io_pData) {
        AkUInt32 cProps = AK::ReadBankData<AkUInt8>(io_pData);
        if (cProps) {
            AkUInt32 uValuesOffset = (cProps & ~3) + 4;
            AkUInt32 uSize = uValuesOffset + cProps * sizeof(T);
            AkUInt8* pProps = static_cast<AkUInt8*>(fn_710096C390(T_POOL, io_pBundle, uSize));
            if (!pProps)
                return AK_Fail;
            pProps[0] = (AkUInt8)cProps;
            memcpy(pProps + 1, io_pData, cProps);
            io_pData += cProps;
            memcpy(pProps + uValuesOffset, io_pData, cProps * sizeof(T));
            io_pData += cProps * sizeof(T);
            io_pBundle = pProps;
        } else if (io_pBundle) {
            fn_710096C3B0(T_POOL, io_pBundle);
            io_pBundle = 0;
        }
        return AK_Success;
    }
    ~AkNodePropBlock() {
        if (m_pData) {
            fn_710096C3B0(0, m_pData);
        }
        m_pData = 0;
    }
};

// What fn_7100A4CE20 returns in x0/x1: the first node up the parent chain with an output bus, and that bus (role
// names, not the original's).
struct AkNodeAndBus {
    TUnk_A4BE10* m_pNode;
    TUnk_A4BE10* m_pBus;
};

// What fn_7100A4F7C0 returns in s0/s1: property 6 (default 50) plus its RTPC/state value, and property 0x39 (default
// -10) when the node's m_bPending bit is set, each replaced when it is not finite. The voice's m_fBasePriority /
// m_fDistanceOffset pair (unit_7100979E10.h); inferred the SDK's AkPriorityStruct. Role names, not the original's.
struct AkNodePriority {
    AkReal32 m_fPriority;
    AkReal32 m_fDistanceOffset;
};

// Whether in_fValue is finite (its exponent bits are not all set). Role name, not the original's.
inline bool AkNodeIsFinite(AkReal32 in_fValue) {
    union {
        AkReal32 f;
        AkUInt32 u;
    } value;
    value.f = in_fValue;
    return (value.u & 0x7F800000) != 0x7F800000;
}

// The game object an action targets: the same type as the voice context's game object (unit_71009F6DB0.h; the switch
// / RTPC actions store the action's game object into TUnk_SwitchRtpcKey::m_pGameObj).
class TUnk_A70410;
struct TUnk_97A5F0Params;  // slot 87's parameters (unit_71009743E0.h)

// A transition (8 bytes: time in milliseconds, curve kind 4 by default; lead, inferred: the SDK's TransParams): what
// fn_7100973EC0 stops a context with (it reads both words only; the chain item builds one on its stack), and the
// action parameters' +0x14 (the music node's slots 21 / 24 pass its address on). Role names, not the original's.
struct TUnk_CtxTransition {
    AkInt32 m_iTime;
    AkUInt32 m_eCurve;
};

// What slot 21 (fn_7100977330) runs: built on the stack by fn_7100A4CC90 / fn_7100A4CCE0 / fn_7100A4CD30, which differ
// only in the kind (0, 1, 2). It reads like the SDK's ActionParams (stop / pause / resume); inferred, role names.
struct AkNodeActionParams {
    AkUInt32 m_eType;               // +0x0
    TUnk_A70410* m_pGameObj;        // +0x8
    AkUInt32 m_playingID;           // +0x10
    TUnk_CtxTransition m_transParams;  // +0x14: time, fade curve
    // +0x1C..+0x20: five flags, false from all three (the SDK's ActionParams flags, inferred from the actions of
    // unit_71009E9980: +0x1D is set for an action with no game object, the stop / pause / resume actions' slot 12
    // fills +0x1E..+0x20 from their own flags). Role names, not the original's.
    bool m_bIsFromBus;                // +0x1C
    bool m_bIsMasterCall;             // +0x1D
    bool m_bIsMasterResume;           // +0x1E
    bool m_bApplyToStateTransitions;  // +0x1F
    bool m_bApplyToDynamicSequence;   // +0x20
    TUnk_A4BE10* m_pTargetNode;     // +0x28: null from all three
};

struct TUnk_A1EFB0;
struct TUnk_A1EFB0Ref;
class TUnk_E5BF98;
struct AkNodeParamTarget;
struct AkNodeAuxData;
struct AkNodeAuxList;
// The node's block at +0x68 (made by fn_7100A4D000 from lbl_71011CB4C0's pool; laid out only as far as read here).
// Role names, not the original's.
class TUnk_A44420;  // unit_71009F6DB0.h
// An item of AkNodeChildData::m_activeChildren (0x10 bytes). Role names, not the original's.
struct AkNodeActiveChild {
    // The array's grow (fn_7100A53F20) builds each new item zeroed before it copies the old one over.
    AkNodeActiveChild() : m_pNode(0), m_uCount(0) {}
    // Items are keyed by the node (fn_7100A52D80's search).
    bool operator==(const AkNodeActiveChild& in_rOther) const { return m_pNode == in_rOther.m_pNode; }

    TUnk_A4BE10* m_pNode;
    AkUInt32 m_uCount;  // +0x8: 0 for a released place (role unproven)
};

// What AkNodeChildData::m_objLimits points at per game object (laid out only as far as read here). Its +0x68 reads
// like a TUnk_1CBAC8 limiter (+0x78 is that limiter's m_uMaxInstances at +0x10); role names, not the original's.
struct AkNodeObjLimitRecord {
    AkUInt8 pad_0[0x78];
    AkUInt16 m_uMaxInstances;  // +0x78: slot 57's value (fn_7100A4AF80)
};
// An item of AkNodeChildData::m_objLimits (0x10 bytes): a game object and its record. Role names, not the original's.
struct AkNodeObjLimit {
    const void* m_pGameObj;
    AkNodeObjLimitRecord* m_pRecord;  // +0x8: may be null (slot 57 skips it)
};

struct AkNodeChildData {
    // +0x0: the per-game-object limits slots 37/38 count in when m_bGlobalLimit is clear (fn_7100A524C0 /
    // fn_7100A52BC0); slot 57 (fn_7100A4AF80) walks it. fn_7100A52470 keeps the block while it is not empty. Role name.
    AkNodeArray<AkNodeObjLimit> m_objLimits;
    // +0x10: same; the node's voices, linked through TUnk_9FA300::m_pNextVoice (unit_7100A6F280's node slots 2, 3,
    // 30, 32, 33 and 34 walk it; role unproven)
    TUnk_A44420* m_pPendingList;
    AkUInt8 pad_18[0x78];
    AkUInt16 m_uMaxInstances;    // +0x90: slot 57's value (the bus's fn_7100A00B90; role unproven)
    AkUInt8 pad_92[0x16];
    AkUInt16 m_uPendingA;        // +0xA8: same (role unproven)
    AkUInt16 m_uPendingB;        // +0xAA: same (role unproven)
    AkUInt8 pad_AC[0x4];
    // +0xB0: the children that are active under the node, with a use count each (0: a released place the walks skip);
    // the parents' slots 2, 3, 24, 26..28 and 30..34 walk it from the last item (TUnk_975C60). Role name.
    AkNodeArray<AkNodeActiveChild> m_activeChildren;
    AkInt16 m_iActiveCount;      // +0xC0: same while above 0 (role unproven)
    AkInt16 m_iActiveCount2;     // +0xC2: and the in_bBoth ones (fn_7100A52D80 / fn_7100A52EC0; role unproven)
    AkInt16 m_iUserCount;        // +0xC4: fn_7100A520F0 counts every user (role unproven)
    AkInt16 m_iUserCount2;       // +0xC6: and the in_bBoth ones (role unproven)
    // +0xC8: flags. Bit 1: fn_7100A4D340 sets it once the node is in the renderer's list; bit 2: set while a parent
    // walks m_activeChildren (role names, not the original's).
    // Bit 0: slots 37/38 count the node's voices globally (fn_7100A522A0 / fn_7100A52470) when set, per game object
    // (fn_7100A524C0 / fn_7100A52BC0) when clear (inferred the SDK's global limit flag; the name is not the original's).
    AkUInt8 m_bGlobalLimit : 1;
    AkUInt8 m_bInRendererList : 1;
    AkUInt8 m_bWalkingChildren : 1;

    bool IsInUse() const { return m_iActiveCount > 0 || m_iUserCount > 0; }
    // Whether in_pNode has an item in m_activeChildren: a search of its own that answers from the loop (slot 15 tests
    // with it, then the removal searches again; FindEx's form re-tests the end). Role name, not the original's.
    bool HasActiveChild(TUnk_A4BE10* in_pNode) const {
        for (AkNodeActiveChild* it = m_activeChildren.m_items; it != m_activeChildren.m_items + m_activeChildren.m_length;
             ++it) {
            if (it->m_pNode == in_pNode) {
                return true;
            }
        }
        return false;
    }
    bool IsIdle() const { return m_uPendingA == 0 && m_uPendingB == 0 && !m_pPendingList; }
};

// table 0x7100E5C6B8: the node hierarchy's root (constructor fn_7100A4BE10, destructor fn_7100A4BEE0, D1 thunks
// fn_7100A4BF70/fn_7100A4BF80; abstract: its deleting destructors fn_7100A4BF90/A0/B0 are traps); 0xD0 bytes. Its
// table holds slots 0..86 of every node class (sub-tables at +0x2D8, +0x2F0 and +0x338 for its bases at +8, +0x10 and
// +0x28). Slots are named after TUnk_E5C258's table entries; a pure slot is named after the first overrider seen
// (TUnk_E5C258's, else TUnk_E54528's, else TUnk_E58FB0's). It reads like the SDK's CAkParameterNodeBase (inferred).
struct AkNodeObjectKey;  // unit_71009743E0.h

// What the node root's slot 18 writes per child (12 bytes; role names, not the original's; lead, inferred: the SDK's
// AkObjectInfo {objID, parentID, iDepth}).
struct TUnk_A4CC80Info {
    AkUInt32 m_id;        // +0x0: the child's id (+0x20)
    AkUInt32 m_parentId;  // +0x4: its parent's id (slot 8)
    AkUInt32 m_iDepth;    // +0x8
};
struct TUnk_9FA500Record;  // unit_71009F6DB0.h
class TUnk_A39CA0;         // unit_7100A39CA0.h
struct TUnk_A43A80Arg;     // unit_7100979E10.h
struct TUnk_SwitchRtpcKey;  // unit_7100A13620.h

// What the node root's slot 24 hands down by reference (fn_71009FA540 reads all of it: the id and the value word into
// the target it builds, the flag, then the two floats; lead, inferred: the SDK's NotifParams). Named after the first
// node body that takes it; role names, not the original's.
struct TUnk_975C60Params {
    AkUInt32 m_eType;    // +0x0: the property id (slot 70 tests it; TUnk_E54108 stops at 1)
    AkUInt32 m_uValue;   // +0x4 (role unproven)
    bool m_bIsFromBus;   // +0x8: the parents skip children that have an output bus when it is set
    AkReal32 m_fValue;   // +0xC (role unproven)
    AkReal32 m_fDelta;   // +0x10 (role unproven)
};

// What the node root's slot 31 runs for each matching voice (lead, inferred: the SDK's AkForAllPBIFunc). The name is
// not the original's.
typedef void (*TUnk_976A80Func)(TUnk_E5BE80* in_pVoice, const TUnk_SwitchRtpcKey& in_key, void* in_pCookie);

// The second argument of the node root's slot 46 (8 bytes, by reference): each node hands its own copy on with its
// id and whether that id is the record's m_uTargetNodeID. Role names, not the original's.
struct TUnk_A4CE90Scope {
    // What TUnk_E56BF8's slots 7/14 pass (their stores: a word 0, then the halfword 1 over both flags).
    TUnk_A4CE90Scope() : m_uNodeID(0), m_bBusCheck(true), m_bIsTarget(false) {}

    AkUInt32 m_uNodeID;  // +0x0: the id of the node that hands it on (role unproven)
    bool m_bBusCheck;    // +0x4: slot 46 also runs on the output bus when set (cleared for both; role unproven)
    bool m_bIsTarget;    // +0x5 (role unproven)
};

class TUnk_1CBAC8;  // a limiter (defined below)
class TUnk_A6F9E0;  // a source description (unit_7100A6FA10.h)
struct TUnk_SwitchArg;  // unit_7100A13620.h

// The limiters a voice is in (TUnk_E5BE80::m_limiters at +0x368: one inline slot, then the array; GrowArray
// fn_7100A46060; inferred the SDK's AkArray over a hybrid allocator). Moved out of TUnk_E5BE80: the node root's slot
// 37 record points at one. Role names, not the original's.
struct TUnk_1CBAC8List {
    // Grows the reserve by in_uGrowBy items (the inline slot while it is enough; pool 0 otherwise; inferred the SDK's
    // AkArray::GrowArray; unit_7100A46060, not written).
    bool fn_7100A46060(AkUInt32 in_uGrowBy);
    // The proportional growth and AddLast of AkNodeArray (fn_7100A42980 inlines it). Role name, not the original's.
    TUnk_1CBAC8** AddLast() {
        AkUInt32 cItems = m_uLength;
        if (cItems >= m_uReserved && !fn_7100A46060(m_uReserved == 0 ? 1 : m_uReserved + (m_uReserved >> 1))) {
            return 0;
        }
        if (cItems < m_uReserved) {
            return m_pItems + m_uLength++;
        }
        return 0;
    }

    // Empties the list and gives a pool-0 block back (not the inline slot; the voice's destructor inlines it; the
    // SDK's AkArray::Term role, inferred).
    void Term() {
        if (m_pItems) {
            m_uLength = 0;
            if (m_pItems != m_aInline) {
                fn_710096C3B0(0, m_pItems);
            }
            m_pItems = 0;
            m_uReserved = 0;
        }
    }

    TUnk_1CBAC8* m_aInline[1];
    TUnk_1CBAC8** m_pItems;
    AkUInt32 m_uLength;
    AkUInt32 m_uReserved;
};

// What a voice hands its node's slots 37/38 (0x30 bytes on the caller's stack: fn_7100A42980 / fn_7100A428A0); each
// node writes itself into m_pFromNode before it hands the record on to its output bus and its parent. Lead
// (inferred): the SDK's CounterParameters for IncrementPlayCount / DecrementPlayCount. Named after the first node body
// that takes it; role names, not the original's.
struct TUnk_A4ACF0Params {
    // The callers' stores: everything 0 but the forward flags (1) and m_bAllowKick.
    TUnk_A4ACF0Params()
        : m_pGameObj(0), m_pLimiters(0), m_pFromNode(0), m_pVoice(0), m_fPriority(0), m_uForwardFlags(1),
          m_uNumKicked(0), m_bMaxConsidered(false), m_bAllowKick(true) {}

    TUnk_A70410* m_pGameObj;       // +0x0: the voice's game object (the bodies key their counts on it)
    TUnk_1CBAC8List* m_pLimiters;  // +0x8: the voice's limiters (fn_7100A524C0 adds to it; null from slot 38's caller)
    TUnk_A4BE10* m_pFromNode;      // +0x10: the node that hands the record on (null from the voice)
    TUnk_E5BE80* m_pVoice;         // +0x18 (role unproven)
    // +0x20: fn_7100A94040's first argument; TUnk_1CBA30::fn_7100A933F0 stores the new voice's priority (a float).
    AkReal32 m_fPriority;
    // +0x24: bit 0: hand the record to the output bus too (each node clears it for the bus; role unproven).
    AkUInt16 m_uForwardFlags;
    AkUInt16 m_uNumKicked;  // +0x26: fn_7100A522A0 / fn_7100A524C0 count up after fn_7100A94040 (role unproven)
    bool m_bMaxConsidered;  // +0x28: set from the node's bit 25 at +0xCA after its count (role unproven)
    bool m_bAllowKick;      // +0x29: fn_7100A522A0 / fn_7100A524C0 kick only when it is set (role unproven)
};

// The parameters with a list of excepted objects (+0x30; the SDK's ActionParamsExcept, inferred). Role names, not the
// original's.
struct AkNodeActionParamsExcept : AkNodeActionParams {
    AkNodeArray<AkNodeObjectKey>* m_pExceptList;  // +0x30
};

// A seek's parameters (kind 4, built by the seek action of unit_71009E9980; the SDK's SeekActionParams, inferred).
// Role names, not the original's.
struct AkNodeSeekActionParams : AkNodeActionParamsExcept {
    union {
        AkInt32 m_iSeekTime;      // +0x38: milliseconds
        AkReal32 m_fSeekPercent;  // +0x38: a fraction of the duration (m_bIsSeekRelativeToDuration)
    };
    AkUInt8 m_bIsSeekRelativeToDuration : 1;  // +0x3C
    AkUInt8 m_bSnapToNearestMarker : 1;
};

// What slot 7 (fn_7100A4C490) hands to slots 44 and 45 around a parent change (on its stack, after a list it owns and
// terms). The list's item type is unproven: no known override of slots 44/45 reads it. Role names, not the original's.
struct TUnk_A4C490Change {
    TUnk_A4BE10* m_pNode;                // +0x0: the node
    TUnk_A4BE10* m_pNewParent;           // +0x8
    AkNodeArray<TUnk_A4BE10*>* m_pList;  // +0x10
    AkUInt64 m_uValue;                   // +0x18: 0 (role unproven)
};

class TUnk_A4BE10 : public TUnk_E5CA98, public TUnk_E54410, public TUnk_E54428, public TUnk_E54470 {
public:
    TUnk_A4BE10();  // fn_7100A4BE10
    virtual ~TUnk_A4BE10();
    void fn_7100A12F10() override;  // slot 4 (fn_7100975E90): calls slot 54 with 0, 0
    virtual void fn_7100A4BFC0();  // slot 5: unlinks the node and gives its blocks back
    void fn_7100A083E0() override;  // slot 6: marks the node, runs slot 5, destroys it and gives it back to pool 2
    // Slot 7: sets the parent (+0x70) to in_pParent; nothing while m_bDestroying is set (TUnk_E59D90's slot 11 passes
    // the parent to the child it adds, its slot 13 null; the SDK's Parent(CAkParameterNodeBase*) role, inferred).
    virtual void fn_7100A4C490(TUnk_A4BE10* in_pParent);
    virtual TUnk_A4BE10* fn_7100975EB0();  // slot 8: m_pParent (body fn_7100975EB0)
    // Slot 9: sets the output bus (+0x78) to in_pBus (TUnk_E59980's slot 11 passes itself to the child it adds; the
    // SDK's ParentBus(CAkParameterNodeBase*) role, inferred).
    virtual void fn_7100A4C530(TUnk_A4BE10* in_pBus);
    // Slot 10: takes a game object (TUnk_E5D3C8's destructor passes its m_pGameObj; one body, fn_7100A4CA80).
    virtual void fn_7100A4CA80(TUnk_A70410* in_pGameObj);
    // Slots 11/12: add a child by node / by key; 0 here (the SDK's AddChild roles and AK_NotImplemented, inferred from
    // TUnk_E59D90's overriders: slot 12 looks the key up, runs slot 11 on the node and releases it).
    virtual AKRESULT fn_7100A4CB50(TUnk_A4BE10* in_pChild);
    virtual AKRESULT fn_7100A4CB60(AkNodeObjectKey in_id);
    virtual void fn_7100A4CB70(TUnk_A4BE10* in_pChild);  // empty; slots 5/17 call it on the parent and the bus with
                                                         // the node (a child removal)
    // Slot 14: removes the child with in_id's id (TUnk_E59D90's finds it in its child array and runs slot 13); empty here.
    virtual void fn_7100A4CB80(AkNodeObjectKey in_id);
    // Slot 15: takes in_pChild out of the child data's entries (TUnk_E59D90's slot 13 runs it on the child it removes).
    virtual void fn_7100A4CBA0(TUnk_A4BE10* in_pChild);
    // Slot 16: makes the children exactly the in_uCount nodes of in_pKeys: slot 12 on each key, then slot 13 on every
    // child whose id is not among them (TUnk_E59D90's fn_71009F8380); empty here. Lead, inferred: the SDK's
    // CAkParentNode SetChildren role.
    virtual void fn_7100A4CC30(const AkNodeObjectKey* in_pKeys, AkUInt32 in_uCount);
    virtual void fn_7100A4CC60();  // tells the output bus (slot 13) the node leaves it
    // Slot 18: fills out_pInfos (up to io_uNumItems) with each child's id, its parent's id and in_iDepth, counting in
    // io_uIndex, then goes down into the child with in_iDepth + 1 (TUnk_E59D90's fn_71009F84C0); empty here. Lead,
    // inferred: the SDK's GetChildren(io_ruNumItems, AkObjectInfo*, index_out, iDepth).
    virtual void fn_7100A4CC80(AkUInt32& io_uNumItems, TUnk_A4CC80Info* out_pInfos, AkUInt32& io_uIndex,
                               AkUInt32 in_iDepth);
    // Slot 19: adds the node's sources to io_active / io_inactive (by in_bIsActive) and the switch arguments it depends on
    // to io_gameSyncs; parents hand it to their children (the switch container passes 1 for its current path, after
    // resolving it for in_pGameObj, in_uUpdateGameSync replaced by in_uNewGameSyncValue). Empty here (inline: its one
    // copy, fn_7100A4B310, sits in TUnk_E5C258's unit). Lead, inferred from the overriders (fn_7100A6EAE0 adds the sound's
    // m_source, fn_710097E6A0): the SDK's GatherSounds.
    virtual void fn_7100A4B310(AkNodeArray<TUnk_A6F9E0*>& io_active, AkNodeArray<TUnk_A6F9E0*>& io_inactive,
                               AkNodeArray<TUnk_SwitchArg>& io_gameSyncs, bool in_bIsActive, TUnk_A70410* in_pGameObj,
                               AkUInt32 in_uUpdateGameSync, AkUInt32 in_uNewGameSyncValue) {}
    virtual bool fn_7100976490();  // true (fn_7100976490; bool: TUnk_E5D688's override tail-calls a bool function)
    virtual bool fn_7100977330(AkNodeActionParams& io_params);  // false here
    // Slot 22: false here (the layer container reads io_params); bool: the music nodes tail-call bool seeks from it.
    virtual bool fn_71009772D0(AkNodeActionParams& io_params);
    // Slot 23: in_pNode's play-to-end for the voices of in_pGameObj / in_playingID (null / 0: all); the voice-level node
    // (TUnk_E5DA90's fn_7100A6EFC0) filters its voices on them and runs their slot 8, the parents hand it to their
    // children (lead, inferred: the SDK's PlayToEnd(game object, node, playing id)).
    virtual void fn_71009764A0(TUnk_A70410* in_pGameObj, TUnk_A4BE10* in_pNode, AkUInt32 in_playingID) = 0;
    // Slot 24: a property change notification (the voice-level node hands it to each voice's fn_71009FA540; lead,
    // inferred: the SDK's ParamNotification(NotifParams&)).
    virtual void fn_7100975180(TUnk_975C60Params& in_rParams) = 0;
    // Slot 25: when property in_id applies to the node (slot 71), slot 24 with in_id, the node's key, not from a bus
    // and the two values (in_fValue goes to m_fValue, in_fDelta to m_fDelta; roles unproven).
    virtual void fn_7100A4CD80(AkUInt32 in_id, AkReal32 in_fDelta, AkReal32 in_fValue);
    // Slots 26/27: a mute ratio for in_pItem's entry (slot 27: only for in_pGameObj's voices; null: all), handed to
    // the voices' fn_7100A43A30 (lead, inferred: the SDK's two MuteNotification overloads; in_bIsFromBus: slot 26's
    // parents skip children with an output bus when it is set).
    virtual void fn_7100976540(AkReal32 in_fMuteRatio, const TUnk_A43A80Arg* in_pItem, bool in_bIsFromBus) = 0;
    virtual void fn_7100976700(AkReal32 in_fMuteRatio, TUnk_A70410* in_pGameObj, const TUnk_A43A80Arg* in_pItem,
                               bool in_bFlag) = 0;
    // Slot 28: a value change of property in_id for in_pGameObj (null: all): the node version hands it to its child
    // data's entries (fn_7100976840), the bus version (TUnk_E59980) to fn_7100A9A340, the contexts' (fn_7100A6F3A0) to
    // fn_71009FA770 (roles unproven).
    virtual void fn_7100976840(AkUInt32 in_id, TUnk_A70410* in_pGameObj, AkReal32 in_fValue) = 0;
    virtual void fn_71009772E0(AkUInt32 in_id);  // empty; TUnk_E54108 reacts to id 0x21
    virtual void fn_7100976980() = 0;  // slot 30
    // Slot 31: in_pFunc for each voice whose keys match in_key's set levels (the voice-level node's fn_7100A6F280;
    // in_pCookie goes along). Lead, inferred: the SDK's ForAllPBI(AkForAllPBIFunc, const AkRTPCKey&, void*).
    virtual void fn_7100976A80(TUnk_976A80Func in_pFunc, const TUnk_SwitchRtpcKey& in_key, void* in_pCookie) = 0;
    // Slots 32..34: the node versions (fn_7100976BA0 / CE0 / E20) pass their arguments on to the entries of their +0x68
    // block's +0xB0 list (the flag masked to bit 0); the bus versions (TUnk_E59980) hand them to fn_7100A9A040 / A140 / A240, which
    // take a game object or null for all (they compare its +0x58, TUnk_A70410::m_id). Roles unproven.
    virtual void fn_7100976BA0(bool in_bFlag, TUnk_A70410* in_pGameObj) = 0;                         // slot 32
    virtual void fn_7100976CE0(AkUInt32 in_uValue, bool in_bFlag, TUnk_A70410* in_pGameObj) = 0;  // slot 33
    virtual void fn_7100976E20(TUnk_A70410* in_pGameObj) = 0;                                      // slot 34
    // Slot 35: writes the maximum attenuation distance and answers whether there is one (the mixer-input context's
    // slot 14 forwards its argument; the body clears *out first and returns a bool).
    virtual bool fn_7100A53C40(AkReal32& out_fMaxDistance);
    // Slot 36: the bus that mixes the node (the output bus's, else the parent's; null at the top). TUnk_E59980's
    // override answers itself when it mixes; TUnk_A2AB10::fn_7100A2A8B0 asks a bus's output bus.
    virtual TUnk_E59980* fn_7100A4CDF0();
    // Slots 37/38: count a voice in / out (io_params from the voice's fn_7100A42980 / fn_7100A428A0), then hand
    // io_params on to the output bus (while bit 0 of its m_uForwardFlags is set) and the parent with m_pFromNode = this.
    // Slot 37 answers AK_Success, or 0x50 / the first other result of the node, the bus or the parent. Lead, inferred:
    // the SDK's IncrementPlayCount(CounterParameters&, bool in_bNewInstance, bool in_bSwitchingOutputBus) and
    // DecrementPlayCount.
    virtual AKRESULT fn_7100A4ACF0(TUnk_A4ACF0Params& io_params, bool in_bNewInstance, bool in_bSwitchingBus) = 0;
    virtual void fn_7100A4AE90(TUnk_A4ACF0Params& io_params) = 0;
    // Slot 39: fn_7100A520F0's counting (both kinds when bit 0 of in_uForwardFlags is set), then the same on the output
    // bus (flags 1) and the parent (bit 0 taken off when the bus had it); true when every fn_7100A4D000 succeeded.
    virtual bool fn_7100A52050(AkUInt16 in_uForwardFlags);
    // Slot 40: slot 39's reverse (fn_7100A52220, then the output bus). Flags as slot 39's: the base body tests bit 0
    // and clears it for the parent (and w, #0xfffffffe), and the layer container's overrider forwards the register
    // without a bool mask.
    virtual void fn_7100A52140(AkUInt16 in_uForwardFlags);
    // Slots 41 and 42 take the walker (TUnk_E5CD48Visitor; TUnk_E5CD48's fn_7100A5DD10 calls them on a node with
    // itself, before and after the parents, and goes on while they answer AK_Success): 41 forwards to the +0xA0 member,
    // 42 answers AK_Success.
    virtual AKRESULT fn_7100A4CE60(TUnk_E5CD48Visitor* in_pWalker);
    virtual AKRESULT fn_7100A4CE70(TUnk_E5CD48Visitor* in_pWalker);
    // Slot 43: AK_Fail (2) here. TUnk_E55600's override (fn_710097E580) takes the walker and an id (x1, w2) and runs the
    // walker's slot 5 on the decision tree's node of that key, so the slot takes them too.
    virtual AKRESULT fn_7100A4CE80(TUnk_E5CD48Visitor* in_pWalker, AkUInt32 in_uKey);
    // Slots 44/45: slot 7 (fn_7100A4C490) runs them before and after it changes the parent; empty in every known
    // table.
    virtual void fn_7100A4CC40(TUnk_A4C490Change* io_pChange);
    virtual void fn_7100A4CC50(TUnk_A4C490Change* io_pChange);
    // Slot 46: hands in_params to the modulator manager (g_pRenderHook's fn_7100A34460) for this node, then runs on
    // the parent (slot 8) with the node's id in its copy of in_scope, and on the output bus when in_scope.m_bBusCheck
    // is set (both then without it). Callers: TUnk_E56BF8's slots 7/14 (their m_trackArg), TUnk_E5ACF8's override.
    // Lead (inferred, not applied): the SDK's CAkParameterNodeBase::TriggerModulators.
    virtual void fn_7100A4CE90(const TUnk_9FA500Record& in_params, const TUnk_A4CE90Scope& in_scope,
                               TUnk_A39CA0* io_pData);
    AKRESULT fn_7100A4CFA0(AkNodeArray<TUnk_A34BC0Item>* io_pOut, AkUInt32 in_uID) override;  // slot 47; fn_7100A4CFD0 is its +8 thunk
    virtual void fn_7100A488A0() = 0;
    // Slot 49: hands the property change to fn_7100A4D400 for in_pGameObj's entry (fn_7100A4E110, made on demand).
    // Argument roles from the registers it passes on (lead, inferred: the SDK's SetAkProp(prop, game object, value
    // meaning, target value, fade curve, transition time)).
    virtual void fn_7100A49250(AkUInt32 in_propID, TUnk_A70410* in_pGameObj, AkUInt32 in_eValueMeaning,
                               AkReal32 in_fTargetValue, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) = 0;
    // Slot 50: resets property in_propID (its low byte) for every object, with the fade curve and the transition time
    // (the set-property action TUnk_E58658 calls it; unit_7100A4F7A0, not written; lead, inferred: the SDK's
    // ResetAkProp).
    virtual void fn_7100A512A0(AkUInt32 in_propID, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime);
    // Slots 51..53 (the mute action TUnk_E58808 calls them; lead, inferred: the SDK's Mute / Unmute / UnmuteAll): with
    // the fade curve and the transition time, for in_pGameObj's entry (fn_7100A4E110) or the node's own when null.
    virtual void fn_7100A492F0(TUnk_A70410* in_pGameObj, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) = 0;
    virtual void fn_7100A51460(TUnk_A70410* in_pGameObj, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime);
    virtual void fn_7100A49450(AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) = 0;
    // slot 54 (slot 4 passes false, false): bools, the voice-level node's override (fn_7100A6F460) hands both to
    // TUnk_9FA300::fn_71009FAA50 (and #1 on each)
    virtual void fn_7100977340(bool in_bA, bool in_bB);
    // Slots 55/56: TUnk_E54108's slots 84/85 forward their arguments to them (types as those slots').
    virtual void fn_71009772F0(bool in_bFlag, AkUInt32 in_uValue);
    virtual void fn_7100977300(bool in_bFlag, const AkUInt64& in_uMask);
    // Slot 57: sets m_uMaxInstances (and the child data's limit; lead, inferred: the SDK's SetMaxNumInstances).
    virtual void fn_7100A4AF80(AkUInt16 in_uMax) = 0;
    virtual void fn_7100A485C0();
    virtual void fn_7100A48740(AkUInt32 in_id, AkUInt8 in_value);  // slot 59: TUnk_E55600 handles id 0x3D
    // Slots 60/61: the value of property in_id from m_props, 0 when the node has none (identical bodies; the value types
    // are unproven, 4 bytes each).
    virtual void fn_7100A4FFA0(AkUInt8 in_id, AkInt32& out_value);
    virtual void fn_7100A50000(AkUInt8 in_id, AkInt32& out_value);
    // Slot 62: the value of property in_index + 0x4C in m_props, or null.
    virtual AkReal32* fn_7100A50220(AkUInt32 in_index);
    // Slot 63: the child index takes the updates when the child list's level is at most in_iLevel, then the child list
    // takes them (fn_7100A0B9A0).
    virtual AKRESULT fn_7100A50320(AkUInt32 in_count, const AkNodeIndexUpdate* in_pEntries, AkInt32 in_iLevel);
    // Slot 64: effect in_uIndex of the node for in_pGameObj into out_result (the entry's object and the slot value
    // fn_7100A51290 gives); a node without its own effects asks the node slot 8 answers. Answers the node (x0 kept;
    // the type is not proven). TUnk_A2AB10::fn_7100A2AA60 passes the handle's game object. Lead (inferred, not
    // applied): the SDK's GetFX.
    virtual TUnk_A4BE10* fn_7100A4AA70(AkUInt32 in_uIndex, TUnk_A4AA70Result& out_result, TUnk_A70410* in_pGameObj) = 0;
    // Slot 65: m_childIndex's fn_7100A6D000 for in_pGameObj, or the one of the node slot 8 answers.
    virtual TUnk_A0B8D0* fn_7100A4A9F0(const void* in_pGameObj) = 0;
    // Slot 66: data id in_uDataIndex of effect in_uIndex (-1 when there is none) for in_pGameObj. Lead (inferred, not
    // applied): the SDK's GetFXDataID.
    virtual void fn_7100A4ABE0(AkUInt32 in_uIndex, AkUInt32 in_uDataIndex, AkUInt32& out_uDataID,
                               const void* in_pGameObj) = 0;
    virtual void fn_7100A51730();
    // Slot 68: takes the owned entry with in_id out of m_ownedEntries, hands it to slot 69, resets it and gives it back.
    virtual void fn_7100A51820(AkUInt32 in_id);
    virtual void fn_7100A518C0(TUnk_A6AAE0Item* in_pItem);  // slot 69 (slot 68 hands it the entry it took out)
    // Slots 70/71: whether property in_id applies to the node (TUnk_E5C258's answer from its flags and parent). Inline:
    // the root's copies (fn_71009F8A80 / fn_71009F8A90) come out with the bus tables of unit_71009F7060.
    virtual bool fn_7100976FC0(AkUInt32 in_id) { return false; }
    virtual bool fn_7100977080(AkUInt32 in_id) { return true; }
    // Slot 72: slot 28 when the node's mask has one of the bits (fn_7100977110); the bus runs it always.
    virtual void fn_7100977110(AkUInt32 in_id, TUnk_A70410* in_pGameObj, AkReal32 in_fValue);
    // Slot 73: reads the node's property values and its ranged values (two bundles: a count, the ids, then the values)
    // from the bank data (the bus's fn_7100A012F0 hands io_ulDataSize on to its readers). AK_Success, or AK_Fail when a
    // bundle cannot be made. Lead, inferred: the SDK's SetInitialParams.
    virtual AKRESULT fn_7100A4A3E0(AkUInt8*& io_pData, AkUInt32& io_ulDataSize) = 0;
    // Slot 74: reads the child list from the bank data (fn_7100A0B320 for the bus; in_bFlag is the node's).
    virtual AKRESULT fn_7100A4A540(AkUInt8*& io_pData, AkUInt32& io_ulDataSize, bool in_bFlag) = 0;
    // Slot 75: reads the node's effect entries from its bank data (a count, then index, id, flag per entry; the bus's
    // fn_7100A01C40; TUnk_E59980's slot 91 passes the cursor and the size left). Lead, inferred: the SDK's
    // SetInitialFxParams.
    virtual AKRESULT fn_7100A4A720(AkUInt8*& io_pData, AkUInt32& io_ulDataSize) = 0;
    virtual void fn_7100A50760();
    // Slot 77: reads node settings from the bank data (TUnk_E5C258's override answers AK_Success); the root answers
    // AK_NotImplemented (fn_7100A50B40).
    virtual AKRESULT fn_7100A4A890(AkUInt8*& io_pData);
    // Slot 78: sets the id's bit in the aux block's mask (made first); when it was clear and the child data counts
    // (+0xC0/+0xC4) are positive, runs slot 81 with true. False when the bit was set or the block cannot be made.
    virtual bool fn_7100A4EF90(const AkUInt8* in_pId);
    // Slot 79 (body in unit_7100A4F7A0): lists the context for the ids of the mask it shares with the aux block, else
    // unlists it.
    virtual void fn_7100A51C60(TUnk_E5BF98* in_pContext, const AkUInt64* in_pMask);
    // Slot 80: drops in_pTarget from m_pAuxData's entries, then hands it every owned entry (fn_7100A47A80).
    virtual void fn_7100A51EC0(TUnk_E5BF98* in_pTarget);
    virtual void fn_7100A47D00(bool in_bFlag);  // slot 81: runs itself with false on the child data's nodes
    // Slots 82/83: fill io_pTarget, then hand it, the id and both values to slot 4 of each listed context whose entry
    // has the id's bit (82: only the contexts of in_pGameObj when it is set).
    virtual void fn_7100A4F0C0(AkUInt32 in_id, AkNodeParamTarget* io_pTarget, TUnk_A70410* in_pGameObj,
                               AkReal32 in_fValue, AkReal32 in_fDelta);
    // TUnk_E54108 reacts to id 0x21 first.
    virtual void fn_7100A4F200(AkUInt32 in_id, AkNodeParamTarget* io_pTarget, AkReal32 in_fValue,
                               AkReal32 in_fDelta);
    // Slots 84/85: hand both arguments to slot 5 / slot 6 of every listed context.
    virtual void fn_7100A4F2E0(bool in_bFlag, AkUInt32 in_uValue);
    // Slot 85 takes a mask of property ids by reference (the bus override, fn_71009FF3B0, reads it: bit 0x1D, bits
    // 0x1B/0x1C). Lead (inferred): the SDK's NotifyParamChanged / NotifyParamsChanged(bool, const AkRTPCBitArray&).
    virtual void fn_7100A4F380(bool in_bFlag, const AkUInt64& in_uMask);
    // Slot 86 (fn_7100A53120): false when in_pNode is this node's indexable base, else the parent's answer (false at
    // the top); overriders answer otherwise.
    virtual bool fn_7100A53120(TUnk_E54428* in_pNode);

    // Slot 21 with a kind-0/1/2 action for the game object (stop / pause / resume by the inferred SDK roles).
    bool fn_7100A4CC90(TUnk_A70410* in_pGameObj, AkUInt32 in_playingID, AkInt32 in_transitionTime,
                       AkUInt32 in_eFadeCurve);
    bool fn_7100A4CCE0(TUnk_A70410* in_pGameObj, AkUInt32 in_playingID, AkInt32 in_transitionTime,
                       AkUInt32 in_eFadeCurve);
    bool fn_7100A4CD30(TUnk_A70410* in_pGameObj, AkUInt32 in_playingID, AkInt32 in_transitionTime,
                       AkUInt32 in_eFadeCurve);
    AkNodeAndBus fn_7100A4CE20();  // walks up the parents to the first output bus
    // unit_7100A4F7A0 (not written): what a listed context hands the node when it is listed (fn_7100A519C0) and
    // unlisted (fn_7100A51D60), with a mask of ids and a flag (callers: TUnk_E5BF98's fn_7100A47620 / fn_7100A47790).
    void fn_7100A519C0(TUnk_E5BF98* in_pContext, const AkUInt64* in_pMask, bool in_bFlag);
    void fn_7100A51D60(TUnk_E5BF98* in_pContext, const AkUInt64* in_pMask, bool in_bFlag);
    // m_childIndex's entry for the key and this node (made when in_bCreate is set).
    TUnk_A6C680* fn_7100A4E110(const void* in_pKey, bool in_bCreate);
    // Members of unit_7100A4D340 (a42d; placeholders, roles from the bodies, names not the original's):
    // Adds the node to the renderer's node list (TUnk_1CBA30::fn_7100A92740) once, then sets bit 1 of m_pChildData's
    // +0xC8 byte; AK_Success without child data or when the bit is already set (not written).
    AKRESULT fn_7100A4D340();
    // The reverse: once m_pChildData's bit 1 is set and its +0xC4 count is 0, takes the node off the renderer's node
    // list (TUnk_1CBA30::fn_7100A92920) and clears the bit (unit_7100A4D340, not written; slot 3 of the +0x28 base
    // calls it after slot 40).
    void fn_7100A4D3B0();
    // Makes m_pAuxList (pool 2) when the node has none and, unless its priority is above in_iPriority, gives it a
    // block of in_uCount items and takes in_iPriority (AK_Success; 0x34 without memory) (unit_7100A4D340, not written).
    AKRESULT fn_7100A4D780(AkUInt32 in_uCount, AkInt32 in_iPriority);
    // Sets item in_uIndex of m_pAuxList (id and flag) when in_iPriority is at least the list's priority, which it takes.
    AKRESULT fn_7100A4D850(AkUInt32 in_uIndex, AkUInt32 in_id, bool in_bFlag, AkInt32 in_iPriority);
    AkInt32 fn_7100A4D8A0();  // the sum fn_7100A4D8E0 gathers, from 0
    void fn_7100A4D8E0(AkInt32& io_iTotal);  // adds m_pAuxList's m_iOffset of this node and its parents (not written)
    // Sets the child entry's flag (m_childIndex, made on demand) and hands the change on (not written; in_bUnused is
    // not read).
    void fn_7100A4DFA0(bool in_bFlag, const void* in_pKey, bool in_bUnused);
    void fn_7100A4E2E0(const void* in_pKey);  // fn_7100A4DFA0 with m_childList's flag
    AkInt32 fn_7100A4EF80(TUnk_A70410* in_pGameObj);  // m_childIndex's fn_7100A6CD20 for this node
    // The value of property in_key for in_rKey's game object: the base at +0x28's slot 5 and its state entries, then
    // m_pAuxData's (m_ownedEntries' fn_7100A6B1E0 for keys of kind 0x30); 0x17C bytes, not written. TUnk_A6C5A0's
    // fn_7100A6CD20 / fn_7100A6CE60 convert the result to an integer.
    AkReal32 fn_7100A4B320(const TUnk_StateKey& in_key, const TUnk_SwitchRtpcKey& in_rKey);
    // Whether property in_key has a value here: m_pAuxData's bit for it (for keys of kind 0x30 an entry in
    // m_ownedEntries too), else the base at +0x28's slot 5. Inline (role name, not the original's): the slot's key
    // temporary shares its stack slot with the callers' later locals, as an inlined body's does.
    bool HasOwnValue(AkUInt32 in_key);  // defined below AkNodeAuxData
    AkNodeAuxData* fn_7100A4F060();  // m_pAuxData, made first (pool 2) when the node has none
    // The priority of the first node up the parents (slot 8) that has its own property 6 (bit 6 of m_props.m_uMask)
    // for in_pGameObj (callers: the voice fn_7100A445A0, fn_7100A92DC0; inferred the SDK's GetPriority).
    AkNodePriority fn_7100A4F7C0(TUnk_A70410* in_pGameObj);
    // Reserves room for in_uCount owned entries (TUnk_E59980::fn_7100A01780 calls it while it reads the node).
    AKRESULT fn_7100A515A0(AkUInt32 in_uCount);
    void fn_7100A4F410();  // gives m_pAuxData back and clears it
    // Clears m_pAuxData's flags bit by bit, then gives it back (fn_7100A4F410); nothing without one. Slot 5
    // (fn_7100A4BFC0) calls it (unit_7100A46060).
    void fn_7100A47B80();
    // Makes m_pChildData (from lbl_71011CB4C0's pool) when the node has none, and the parents' and output bus's; false
    // when one fails (unit_7100A4BE10).
    bool fn_7100A4D000();
    // Starts the entry's transition of a property to a target value (slot 49 hands its arguments on; unit_7100A4BE10,
    // not written; lead, inferred: the SDK's StartSisTransition).
    void fn_7100A4D400(TUnk_A6C680* in_pEntry, AkUInt32 in_propID, AkReal32 in_fTargetValue,
                       AkUInt32 in_eValueMeaning, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime);
    // Starts the entry's mute transition to in_fRatio (slot 51 passes 0; unit_7100A4BE10, not written; lead, inferred:
    // the SDK's StartSISMuteTransitions).
    void fn_7100A4D670(TUnk_A6C680* in_pEntry, AkReal32 in_fRatio, AkUInt32 in_eFadeCurve,
                       AkInt32 in_transitionTime);
    void fn_7100A4F7A0(bool in_bOverride);  // sets m_bOverrideParent (slot 77's override calls it)
    bool fn_7100A503D0() const;  // m_bStateBit1
    // m_childIndex's fn_7100A6CE60 for this node.
    AkInt32 fn_7100A51290(AkUInt8 in_index, TUnk_A70410* in_pGameObj);
    // fn_7100A4D000, then counts a user in m_pChildData (and a second kind when in_bBoth).
    bool fn_7100A520F0(bool in_bBoth);
    // The reverse: uncounts the user(s), then fn_7100A52470.
    void fn_7100A52220(bool in_bBoth);
    // Gives m_pChildData back (fn_7100A4C1C0) once nothing uses it any more.
    void fn_7100A52470();
    // Slot 37's first call when in_bNewInstance (the bus passes true, the node bit 0 of the record's m_uForwardFlags) with
    // the record's m_pFromNode (unit_7100A4F7A0, not written).
    AKRESULT fn_7100A52D80(bool in_bBoth, TUnk_A4BE10* in_pFromNode);
    // Slot 37's count against the limiters while io_params.m_bMaxConsidered is clear (fn_7100A522A0; the node calls
    // fn_7100A524C0 instead when its child data is set up; unit_7100A4F7A0, not written).
    AKRESULT fn_7100A522A0(TUnk_A4ACF0Params& io_params, bool in_bNewInstance);
    // Slot 37's count per game object (the node's, with child data that is not m_bGlobalLimit; unit_7100A4F7A0, not
    // written).
    AKRESULT fn_7100A524C0(TUnk_A4ACF0Params& io_params, bool in_bNewInstance);
    // Slot 38's reverse of it for in_pGameObj (unit_7100A4F7A0, not written).
    void fn_7100A52BC0(TUnk_A70410* in_pGameObj);
    // Slot 38's first call (the node's and the bus's; in_bBoth from bit 0 of the record's m_uForwardFlags, true for
    // the bus) with the record's m_pFromNode; the reverse of slot 37's fn_7100A52D80 (unit_7100A4F7A0, not written).
    void fn_7100A52EC0(bool in_bBoth, TUnk_A4BE10* in_pFromNode);
    // Inline (no copy): fn_7100A52470's test without its null check; fn_7100A52220 runs it after uncounting. Role name.
    void ReleaseChildDataIfUnused() {
        if (!m_pChildData->IsInUse() && m_pChildData->IsIdle() && m_pChildData->m_objLimits.m_length == 0)
            fn_7100A4C1C0();
    }
    void fn_7100A4C1C0();  // releases m_pChildData (unit_7100A4BE10)
    // With child data: the parent's and the output bus's child data go back (fn_7100A4C1C0) once nothing uses them
    // any more (slot 5's second call; unit_7100A4BE10).
    void fn_7100A4C0D0();
    // Slot 9's first call with its argument by reference: moves the child data's counts from the old output bus (or
    // the parents) to in_pBus; may clear io_pBus (not written). noescape: the original unit defines it, so clang sees it
    // keeps no reference and slot 9 tail-calls slot 54 after it; remove it once the body is written here.
    void fn_7100A4C5F0(TUnk_A4BE10*& io_pBus __attribute__((noescape)));
    // Unlists the node's contexts from g_akNodeContexts (looked up by the node's address; static in unit_7100A46060,
    // not written; slot 5 calls it with the node).
    void fn_7100A47BE0();
    // fn_7100A4C710: with child data, slot 30 and g_bVoiceRecountPending set (callers fn_7100A012F0, fn_7100A4A890;
    // role unproven).
    void fn_7100A4C710();
    // m_bInherited of the first node up the parents that has m_bOverrideInherited set (or of the top node).
    bool fn_7100A530C0();
    // Property 0x42 (the defaults' when unset) of the first node up the parents that has m_bOverrideInherited set
    // (or of the top node): 2 answers 1, else 2 when fn_7100A530C0 answers true, else 0 (callers fn_7100A09E00,
    // TUnk_E5BE80's constructor, fn_7100A6E690; role from the body).
    AkUInt32 fn_7100A49800();
    // Whether property 0x42 of that same node is 1 (caller fn_7100A6E690).
    bool fn_7100A49A80();
    // TUnk_E5E320::fn_7100A88260 on this node, then (unless in_bBusChecked) on the output bus and its output buses
    // (TUnk_E59980::fn_7100A01D20), then the same on the parent (slot 8) with the bus marked checked once it was:
    // true when one answers true (inferred the SDK's CAkParameterNodeBase::GetStateSyncTypes; fn_710097D760 calls it
    // with false).
    bool fn_7100A51F40(AkUInt32 in_id, AkNodeArray<AkUInt32>& io_ids, bool in_bBusChecked);
    // fn_7100A51F40's first two steps (this node, then its output bus), without the parents: true when one answers
    // true (unit_71009827E0, not written; TUnk_E551D8::fn_710097D760 asks each child; role from the body).
    bool fn_7100984100(AkUInt32 in_id, AkNodeArray<AkUInt32>& io_ids);
    // Property 0x41 (60 when unset) of the first node up the parents that has m_bOverrideProp41 set (or of the top
    // node) into out_value; that node's m_bProp41Flag.
    bool fn_7100A53000(AkInt32& out_value);
    // The same for one entry (fn_7100A0BF40's refusal first; the child list takes it with fn_7100A0B4A0).
    AKRESULT fn_7100A50270(AkUInt8 in_index, AkUInt32 in_id, bool in_bFlag, AkInt32 in_iLevel);
    // m_pSubscriber's m_ref of the first node up the parents (slot 8) that has a subscriber; null when none has one.
    TUnk_A1EFB0Ref* fn_7100A537C0();

    // Role names below are inferred from use; none is the original's.
    TUnk_A6AAE0 m_ownedEntries;   // +0x40: the destructor empties it
    AkNodeAuxData* m_pAuxData;    // +0x50 (role unproven)
    AkNodeAuxList* m_pAuxList;    // +0x58: slot 5 gives it back (fn_7100A4BE00, then pool 2) (role unproven)
    TUnk_A1EFB0* m_pSubscriber;   // +0x60: fn_7100A537B0 hands it to fn_7100A1F070 (role unproven)
    AkNodeChildData* m_pChildData;  // +0x68: slot 5 runs fn_7100A4C1C0 while it is set (role unproven)
    TUnk_A4BE10* m_pParent;       // +0x70 (role unproven)
    TUnk_A4BE10* m_pOutputBus;    // +0x78: fn_7100A4CE20 stops at the first node that has one (role unproven)
    AkUInt8* m_pPositioning;      // +0x80: from pool 2 (role unproven)
    AkNodePropBlock m_props;      // +0x88
    TUnk_A0B2C0 m_childList;      // +0xA0 (role unproven)
    TUnk_A6C5A0 m_childIndex;     // +0xB0 (role unproven)
    AkUInt16 m_uSlotFlags;        // +0xC8: not set by the constructor (role unproven)
    // +0xCA: bit fields read and written as one 32-bit word; the constructor zeroes bits 0..14 and 16..26 and sets bit
    // 13 (role names unproven).
    // Bits 0..9: slot 57's value (inferred: the SDK's maximum instance count); the bus copies it to m_pChildData too.
    AkUInt32 m_uMaxInstances : 10;
    AkUInt32 m_uNodeFlags : 2;  // bits 10..11 (role unproven)
    AkUInt32 m_bOverrideParent : 1;  // fn_7100A4A820 stops walking up the parents when set
    AkUInt32 m_bActive : 1;          // 1 from the constructor
    AkUInt32 m_bPending : 1;
    AkUInt32 : 1;
    // Bits 16..25 (m_uStateFlags before; names count from bit 16): the constructor zeroes them (role names unproven).
    AkUInt32 m_bStateBit0 : 1;
    AkUInt32 m_bStateBit1 : 1;     // fn_7100A503D0
    AkUInt32 m_uStateBits2 : 3;
    AkUInt32 m_bOverrideInherited : 1;  // bit 21: fn_7100A530C0 stops walking up the parents when set
    AkUInt32 m_bOverrideProp41 : 1;  // bit 22: fn_7100A53000 stops walking up the parents when set
    AkUInt32 m_bProp41Flag : 1;      // bit 23: fn_7100A53000's answer
    AkUInt32 m_bInherited : 1;     // fn_7100A530C0's answer
    AkUInt32 m_bStateBit9 : 1;
    AkUInt32 m_bDestroying : 1;  // slot 6 sets it before slot 5 runs; fn_7100A4C490 does nothing while it is set
};

// The node root this base is part of (the base sits at its +0x28).
inline TUnk_A4BE10* TUnk_E54470::GetNode() { return static_cast<TUnk_A4BE10*>(this); }

// table 0x7100E5C258 (constructor fn_7100A48490, destructor fn_7100A484F0); 0xE0 bytes. The node level under
// TUnk_E54528, over the node root. It overrides the root's slots 37, 38, 48, 49, 51, 53, 57..59, 64..66, 70, 71,
// 73..75 and 77 and adds slots 87..89.
class TUnk_E5C258 : public TUnk_A4BE10 {
public:
    TUnk_E5C258();
    virtual ~TUnk_E5C258();
    AKRESULT fn_7100A4ACF0(TUnk_A4ACF0Params& io_params, bool in_bNewInstance, bool in_bSwitchingBus) override;  // slot 37
    void fn_7100A4AE90(TUnk_A4ACF0Params& io_params) override;
    void fn_7100A488A0() override;  // slot 48
    void fn_7100A49250(AkUInt32 in_propID, TUnk_A70410* in_pGameObj, AkUInt32 in_eValueMeaning,
                       AkReal32 in_fTargetValue, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) override;
    // slot 51
    void fn_7100A492F0(TUnk_A70410* in_pGameObj, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) override;
    void fn_7100A49450(AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) override;  // slot 53
    void fn_7100A4AF80(AkUInt16 in_uMax) override;  // slot 57
    void fn_7100A485C0() override;
    void fn_7100A48740(AkUInt32 in_id, AkUInt8 in_value) override;  // slot 59: TUnk_E55600 handles id 0x3D
    TUnk_A4BE10* fn_7100A4AA70(AkUInt32 in_uIndex, TUnk_A4AA70Result& out_result,
                               TUnk_A70410* in_pGameObj) override;  // slot 64
    TUnk_A0B8D0* fn_7100A4A9F0(const void* in_pGameObj) override;
    void fn_7100A4ABE0(AkUInt32 in_uIndex, AkUInt32 in_uDataIndex, AkUInt32& out_uDataID,
                       const void* in_pGameObj) override;
    bool fn_7100976FC0(AkUInt32 in_id) override;  // slot 70
    bool fn_7100977080(AkUInt32 in_id) override;
    AKRESULT fn_7100A4A3E0(AkUInt8*& io_pData, AkUInt32& io_ulDataSize) override;  // slot 73
    AKRESULT fn_7100A4A540(AkUInt8*& io_pData, AkUInt32& io_ulDataSize, bool in_bFlag) override;
    AKRESULT fn_7100A4A720(AkUInt8*& io_pData, AkUInt32& io_ulDataSize) override;
    AKRESULT fn_7100A4A890(AkUInt8*& io_pData) override;  // slot 77
    // Slot 87: plays the node with in_rParams (lead, inferred: the SDK's PlayInternal(AkPBIParams&); the music nodes
    // answer 1 or 2).
    virtual AKRESULT fn_71009F7400(TUnk_97A5F0Params& in_rParams) = 0;
    // Slot 88: slot 52 for the game object of every child-index entry whose property 7 is set and not 1.0 (slot 53
    // runs it after slot 52 for all; lead, inferred: the SDK's UnmuteAllObj).
    virtual void fn_7100A49360(AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime);
    virtual void fn_7100977160();

    // The modes of the first node up the parents (slot 8) that has m_bOverrideParent set, or of the top node:
    // m_uBelowThresholdMode into out_uMode, m_uVirtualQueueMode as the answer.
    AkUInt32 fn_7100A4A820(AkUInt32& out_uMode);
    // Whether in_pNode is this node, one of its parents (slot 8) or, for the first node with an output bus, that
    // bus or one of its parents (the bus's fn_7100A01160; callers fn_71009E5380, fn_7100A0AD20; inferred: the SDK's
    // IsOrIsChildOf).
    bool fn_7100A4B000(TUnk_A4BE10* in_pNode);
    void fn_7100A537B0();  // the destructor's first call (unit_7100A4F7A0): hands the object at +0x60 to fn_7100A1F070

protected:
    // +0xD0: a block from pool 2 that slots 58/59 (fn_7100A485C0, fn_7100A48740) grow with fn_710096C390 and the
    // destructor gives back (role name, not the original's).
    AkUInt8* m_pPropBundle;
    // +0xD8: bit fields; the constructor zeroes these three. fn_7100A4A820 reads the first two (walking up the parents
    // unless bit 4 of +0xCB is set). Role names, not the original's.
    AkUInt16 : 3;
    AkUInt16 m_uBelowThresholdMode : 3;
    AkUInt16 : 2;
    AkUInt16 m_uVirtualQueueMode : 4;
    AkUInt16 m_uOtherMode : 3;  // no reader seen
};

// table 0x7100E54528 (in unit_71009743E0's data; no out-of-line constructor, its destructor is inline: the node
// classes' destructors restore this table, then empty m_children); 0xF8 bytes. Adds slots 90 and 91 (pure; named
// after TUnk_E58FB0's overrider). A node with children: m_children holds them sorted by the key at the child's +0x20
// (fn_71009F7340 binary-searches it).
class TUnk_E54528 : public TUnk_E5C258 {
public:
    TUnk_E54528() {}
    virtual ~TUnk_E54528() {}
    // Slots 11..14 (unit_71009743E0: fn_7100975EC0, fn_7100975F50, fn_7100976000, fn_7100976120): the same bodies as
    // TUnk_E59D90's, with slot 91 as the test (the SDK's CAkParentNode AddChild/RemoveChild roles, inferred).
    AKRESULT fn_7100A4CB50(TUnk_A4BE10* in_pChild) override;
    AKRESULT fn_7100A4CB60(AkNodeObjectKey in_id) override;
    void fn_7100A4CB70(TUnk_A4BE10* in_pChild) override;
    void fn_7100A4CB80(AkNodeObjectKey in_id) override;
    // Slots 16 and 18 (fn_7100976180, fn_71009762C0): the same bodies as TUnk_E59D90's.
    void fn_7100A4CC30(const AkNodeObjectKey* in_pKeys, AkUInt32 in_uCount) override;
    void fn_7100A4CC80(AkUInt32& io_uNumItems, TUnk_A4CC80Info* out_pInfos, AkUInt32& io_uIndex,
                       AkUInt32 in_iDepth) override;
    // Slot 19 (fn_71009763E0): hands its arguments to each child in m_children.
    void fn_7100A4B310(AkNodeArray<TUnk_A6F9E0*>& io_active, AkNodeArray<TUnk_A6F9E0*>& io_inactive,
                       AkNodeArray<TUnk_SwitchArg>& io_gameSyncs, bool in_bIsActive, TUnk_A70410* in_pGameObj,
                       AkUInt32 in_uUpdateGameSync, AkUInt32 in_uNewGameSyncValue) override;
    // Slot 42 (fn_7100976F40): the walker's slot 2 on each child in m_children, stopping at the first answer that is
    // not AK_Success (the SDK's CAkParentNode visitor walk, inferred).
    AKRESULT fn_7100A4CE70(TUnk_E5CD48Visitor* in_pWalker) override;
    virtual AkUInt16 fn_71009771A0();  // the number of children (m_children's length; 16-bit: TUnk_E5B198::fn_71009F7340 tests it against 0xFFFF)
    virtual AKRESULT fn_71009F7340(TUnk_A4BE10* child) = 0;

    // Inline (no copy): the child with in_key in m_children, else where it would go (inferred: the SDK's
    // AkSortedKeyArray::BinarySearch; TUnk_E58FB0::fn_71009F7340 runs it). Role name, not the original's.
    TUnk_A4BE10** BinarySearchChild(AkUInt32 in_key, bool& out_bFound) const {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = m_children.m_length;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            TUnk_A4BE10** pPivot = m_children.m_items + iPivot;
            AkUInt32 pivotKey = (*pPivot)->m_key;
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
        return m_children.m_items + iBase;
    }

    AkNodeHybridArray<TUnk_A4BE10*, 8> m_children;  // +0xE0 (role name)
};

// No table of its own: the level between TUnk_E54528 and the node classes TUnk_E54108, TUnk_E58FB0 and TUnk_E5B198,
// whose tables all hold its twelve bodies (unit_71009743E0, 0x7100975180..0x7100976F40, first by address
// fn_7100975180) where TUnk_E54528's table has pure slots (and the bus level, TUnk_E59980, its own). Each hands its
// slot on to the active children (m_pChildData's m_activeChildren) except slot 23, which walks m_children. Lead,
// inferred: the SDK's CAkActiveParent<CAkParameterNode>. The name is not the original's.
class TUnk_975C60 : public TUnk_E54528 {
public:
    void fn_7100A10380(AkUInt32 in_index, const TUnk_A70410* in_pGameObj) override;  // slot 2: fn_7100975C60
    void fn_7100977320() override;  // slot 3: fn_7100975D80
    // Slot 21 (fn_71009F7520, unit_71009F7060; the tables of TUnk_E58FB0, TUnk_E5B198, TUnk_E5B8A0 and TUnk_E5CEB0 hold
    // it): while m_pChildData is in use, slot 21 on each child from the last one, skipping children with an output bus
    // when io_params comes from a bus; whether any answered true.
    bool fn_7100977330(AkNodeActionParams& io_params) override;
    void fn_71009764A0(TUnk_A70410* in_pGameObj, TUnk_A4BE10* in_pNode, AkUInt32 in_playingID) override;  // slot 23
    void fn_7100975180(TUnk_975C60Params& in_rParams) override;  // slot 24
    void fn_7100976540(AkReal32 in_fMuteRatio, const TUnk_A43A80Arg* in_pItem, bool in_bIsFromBus) override;
    void fn_7100976700(AkReal32 in_fMuteRatio, TUnk_A70410* in_pGameObj, const TUnk_A43A80Arg* in_pItem,
                       bool in_bFlag) override;  // slot 27
    void fn_7100976840(AkUInt32 in_id, TUnk_A70410* in_pGameObj, AkReal32 in_fValue) override;  // slot 28
    void fn_7100976980() override;  // slot 30
    void fn_7100976A80(TUnk_976A80Func in_pFunc, const TUnk_SwitchRtpcKey& in_key, void* in_pCookie) override;
    void fn_7100976BA0(bool in_bFlag, TUnk_A70410* in_pGameObj) override;                         // slot 32
    void fn_7100976CE0(AkUInt32 in_uValue, bool in_bFlag, TUnk_A70410* in_pGameObj) override;  // slot 33
    void fn_7100976E20(TUnk_A70410* in_pGameObj) override;                                      // slot 34
};

// What the node root's slots 82/83 fill and hand to the listed contexts' slot 4 (fn_7100A47350 compares m_nodeKey
// with its own node's key). Role names, not the original's.
struct AkNodeParamTarget {
    AkUInt32 m_uMode;     // +0x0: 0 from TUnk_9FA300::fn_71009FA540 (role unproven; the name is not the original's)
    bool m_bValid;        // +0x4: true from TUnk_9FA300::fn_71009FA540 (role unproven; the name is not the original's)
    bool m_bKindIs4;      // +0x5: the node's slot fn_7100A083C0 answers 4 (role unproven)
    AkUInt8 pad_6[0x2];
    AkUInt32 m_nodeKey;   // +0x8: the node's m_key (role unproven)
};

// An entry of the aux block: the ids it listens to (one bit each) and the context (a voice context base,
// unit_71009F6DB0.h; the root's slots 82..85 call its slots 4, 5 and 6). Kept sorted by the context's game object
// (fn_7100A46E00 / fn_7100A46E80 search it). Role names, not the original's.
struct AkNodeAuxEntry {
    AkUInt64 m_uIdMask;
    TUnk_E5BF98* m_pContext;
};

// The aux block's entries, sorted by their context's game object (role name, not the original's; it reads like the
// SDK's sorted key array). Its search stays out of line (unit_7100A1F7E0).
struct AkNodeAuxEntries : AkNodeArray<AkNodeAuxEntry> {
    // The first entry for the game object (binary search on the context's m_pGameObj); null without a block.
    AkNodeAuxEntry* fn_7100A46E00(TUnk_A70410* in_pGameObj);
    // Copies in_entry's id mask into the entry of the same context, else inserts in_entry before the first entry of
    // its game object (fn_7100A46CA0): whether it was inserted (the node's fn_7100A51C60 calls it).
    bool fn_7100A46E80(const AkNodeAuxEntry& in_entry);
    // Inserts in_entry at in_pPos, growing by fn_7100A48260 when full; false without memory (not written).
    bool fn_7100A46CA0(const AkNodeAuxEntry& in_entry, AkNodeAuxEntry* in_pPos);
};

// The node root's block at +0x50 (pool 2, 0x28 bytes): made by fn_7100A4F060, given back by fn_7100A4F410. Role
// names, not the original's.
struct AkNodeAuxData {
    AkNodeAuxData() : m_uFlags(0), m_uIdMask(0), m_uReserved(0) {}
    ~AkNodeAuxData() { m_entries.term(); }

    AkUInt64 m_uFlags;                     // +0x0: bits of byte 6 are read by the property slots (role unproven)
    AkUInt64 m_uIdMask;                    // +0x8: one bit per id; slot 78 sets them (role unproven)
    AkNodeAuxEntries m_entries;            // +0x10
    AkUInt64 m_uReserved;                  // +0x20: zeroed by the constructor, no reader seen (role unproven)
};

inline bool TUnk_A4BE10::HasOwnValue(AkUInt32 in_key) {
    if (m_pAuxData && ((m_pAuxData->m_uFlags >> (in_key & 0x3F)) & 1)) {
        if ((in_key & 0xFF) != 0x30) {
            return true;
        }
        TUnk_A6AAE0Item** ppEntry = m_ownedEntries.fn_7100A6B1E0(in_key);
        if (m_ownedEntries.m_items + m_ownedEntries.m_length != ppEntry) {
            return true;
        }
    }
    return fn_7100A87670(TUnk_StateKey(in_key));
}

// The node's list at +0x58 (m_pAuxList; laid out as far as unit_7100A4D340 reads it). Role names, not the original's.
struct AkNodeAuxListItem {
    AkUInt32 m_id;      // +0x0 (role unproven)
    AkUInt8 pad_4[1];
    bool m_bFlag;       // +0x5 (role unproven)
    AkUInt8 pad_6[2];
};

struct AkNodeAuxList {
    AkNodeAuxList();   // fn_7100A4BDF0 (unit_7100A48490): clears m_iPriority and m_iOffset
    ~AkNodeAuxList();  // fn_7100A4BE00 (unit_7100A48490): empty; slot 5 calls it before giving the list back

    AkInt32 m_iPriority;          // +0x0: fn_7100A4D850 sets items only at or above it (role unproven)
    AkUInt8 pad_4[4];
    AkNodeAuxListItem* m_pItems;  // +0x8
    AkInt32 m_iOffset;            // +0x10: fn_7100A4D8E0 adds it up the parents (role unproven)
};


// A ref-counted pool-0 block of 0x18 bytes: a byte array and its u16 count at +0x10 (fn_7100A55260 of unit_7100A54B80
// makes it, zeroing a byte per path: its TUnk_A55260 there; inferred the SDK's shared path play list). The names are not
// the original's.
struct TUnk_A1EFB0Shared {
    // Drops a reference; the last one ends the array and gives the block back to pool 0 (fn_7100A1F070 and the voice's
    // slot 0, fn_7100A433C0, inline it; role name, not the original's).
    void Release() {
        if (m_uRefCount == 1) {
            m_played.term();
            AkDelete(0, this);
        } else {
            --m_uRefCount;
        }
    }

    AkNodeArray<bool> m_played;  // +0x0: one flag per path (role unproven)
    AkUInt16 m_uRefCount;        // +0x10
};

// The sub-object at +0x38 of TUnk_A1EFB0: fn_7100A537C0 hands it out (laid out only as far as read; role names, not
// the original's).
struct TUnk_A1EFB0Ref {
    // +0x0: cleared with m_pShared when the voice's slot 0 drops a continuous path (inferred the SDK's path state list
    // index; the name is not the original's).
    AkUInt32 m_uIndex;
    AkUInt8 pad_4[0x4];
    TUnk_A1EFB0Shared* m_pShared;  // +0x8: fn_7100A1F070 releases it (role unproven)
};

// The object at the node root's +0x60 (m_pSubscriber; destructor fn_7100A1EFB0, which gives its pool-2 arrays at
// +0x18 and +0x28 back; unit_7100A1EDE0). Named after its destructor; laid out only as far as read here.
// Its first 0x38 bytes are TUnk_A1EDB0 (unit_7100A17480.h: the destructor tail-calls that one's).
struct TUnk_A1EFB0 : public TUnk_A1EDB0 {
    // fn_7100A1EFB0: gives the two pool-2 arrays back, clears their counts and releases m_ref.m_pShared.
    ~TUnk_A1EFB0();
    // Releases m_ref.m_pShared and clears it (unit_7100A1EDE0; the destructor inlines it).
    void fn_7100A1F070();

    TUnk_A1EFB0Ref m_ref;  // +0x38
};

// Drops in_pTarget's entry from the sorted entries (binary search on the target's key at +8, then the entry with that
// target; unit_7100A46060). It reads like the SDK's sorted-array Unset, a template member there (inferred).
bool fn_7100A46F40(AkNodeArray<AkNodeAuxEntry>* io_pEntries, TUnk_E5BF98* in_pTarget);

class TUnk_E5BE80;

// Counts g_uLEngineSyncCount (unit_7100979E10.h) up by one; called by fn_71009CE650 (unit_71009CCCF0). Reads like an
// out-of-line copy of the SDK's CAkLEngineCmds sync-count increment (inferred); placeholder name.
void fn_7100A4B2F0();
// An empty function no code or data refers to (placeholder name).
void fn_7100A4B4A0();

// A voice limiter (see unit_7100A924E0.h: one global instance at lbl_71011CBAC8; inferred the SDK's CAkLimiter).
// Its members here are placeholders (unit_7100A48490); the name is not the original's.
class TUnk_1CBAC8 {
public:
    // fn_7100A4B4B0 (out of line: the static constructor of unit_7100A924E0 tail-calls it for the global limiter with
    // 256, true, true). Inferred the SDK's CAkLimiter(max instances, kill newest, allow virtual); parameter names are
    // roles.
    TUnk_1CBAC8(AkUInt16 in_uMaxVoices, bool in_bKillNewest, bool in_bAllowVirtual);
    // Adds a voice (the voice's fn_7100A422C0 adds each of its limiters).
    void fn_7100A4B680(TUnk_E5BE80* in_pVoice);
    // A voice's priority changed (the voice's fn_7100A45200 calls it for each of its limiters before storing it).
    void fn_7100A4B890(AkReal32 in_fPriority, TUnk_E5BE80* in_pVoice);
    // Removes a voice (the voice's fn_7100A45F40 calls it for each of its limiters).
    void fn_7100A4B700(TUnk_E5BE80* in_pVoice);
    // With a most set (m_uMaxVoices), walks the voices past it and makes them virtual or stops them (the voices'
    // fn_7100A45B40; fn_7100A94BA0 calls it for each limiter of TUnk_1CBA30::s_limiters every frame; not written,
    // role inferred).
    void fn_7100A4BC60();

    // +0x0: its voices, sorted by their priority key (+0x308..+0x313 of the voice; fn_7100A4B700's binary search);
    // the constructor empties it. Role name, not the original's.
    AkNodeArray<TUnk_E5BE80*> m_voices;
    // +0x10: the most voices it holds (fn_71009D2AC0 sets the global limiter's; the static constructor of
    // unit_7100A924E0 sets 256; role inferred, the name is not the original's).
    AkUInt16 m_uMaxVoices;
    // +0x12: picks the order of fn_7100A4B700's search (role inferred: the SDK's kill-newest flag).
    bool m_bKillNewest;
    bool m_bAllowVirtual;  // +0x13 (role inferred from the constructor's third argument)

private:
    AkUInt8 pad_14[0x14];

public:
    // +0x28: fn_7100A4B680 counts each added voice, fn_7100A4B700 each removed one (role unproven).
    AkUInt16 m_uVoiceCount;
    // +0x2A: the voice's fn_7100A45F40 counts it down for each limiter it leaves while its m_bCountedInLimiters is set
    // (role unproven; the name is not the original's).
    AkUInt16 m_uCountedVoices;

private:
    AkUInt8 pad_2C[0x4];
};

#endif
