#ifndef UNIT_7100A61E00_H
#define UNIT_7100A61E00_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "unit_7100A48490.h"
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew
#include "unit_7100A5D500.h"
#include "AkAudiolib/Common/TUnk_E5B198.h"
#include "unit_7100979E10.h"

#include <string.h>
#include "AK/Tools/NX/AkPlatformFuncs.h"

// The SDK's assertion, empty in release builds (inferred AKASSERT). An asserting body is not a trivial one: the
// play lists' destructors keep their vtable store because of it.
#ifndef AKASSERT
#define AKASSERT(Condition) ((void)0)
#endif

// The SDK's forced inlining (inferred AkForceInline: the array's growing add is inlined into every caller).
#ifndef AkForceInline
#define AkForceInline inline __attribute__((always_inline))
#endif

// Wwise (Audiokinetic) 2024.1 code with no symbols or RTTI: the play lists of the random / sequence container. The
// class names are placeholders (TUnk_<table>) and the member names roles: none is the original's.
// Placement lead (not cut): the random play list (fn_7100A64A20..fn_7100A64F40, end of unit_7100A61E00) and the
// sequence play list (fn_7100A64F90..fn_7100A65410, start of unit_7100A64F90) look like one file (inferred SDK
// AkPlayList.cpp); their tables are in the two units' .data.

// AkNodeArray that grows by half its size (at least one item) and erases by moving the tail down (role name, not the
// original's; inferred SDK AkArray with the proportional growth policy and trivially movable items).
template <typename T>
struct AkNodeGrowArray : AkNodeArray<T> {
    bool grow(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = this->m_reserved + in_uGrowBy;
        T* pNewItems;
        size_t cItems = this->m_length;
        if (this->m_items) {
            pNewItems = static_cast<T*>(fn_710096C390(0, this->m_items, sizeof(T) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
        } else {
            pNewItems = static_cast<T*>(fn_710096C370(0, sizeof(T) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
            if (this->m_items && this->m_items != pNewItems) {
                for (size_t i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) T;
                    pNewItems[i] = this->m_items[i];
                }
                fn_710096C3B0(0, this->m_items);
            }
        }
        this->m_items = pNewItems;
        this->m_reserved = uNewReserve;
        return true;
    }

    AkForceInline T* addLast() {
        AkUInt32 cItems = this->m_length;
        if (cItems >= this->m_reserved &&
            !grow(this->m_reserved == 0 ? 1 : this->m_reserved + (this->m_reserved >> 1))) {
            return 0;
        }
        if (cItems < this->m_reserved) {
            return this->m_items + this->m_length++;
        }
        return 0;
    }

    // Walks the items (inferred SDK AkArray::Iterator).
    struct Iterator {
        T* pItem;

        Iterator& operator++() {
            ++pItem;
            return *this;
        }
        T& operator*() { return *pItem; }
        bool operator!=(const Iterator& in_rOp) const { return pItem != in_rOp.pItem; }
    };

    Iterator Begin() {
        Iterator it;
        it.pItem = this->m_items;
        return it;
    }
    Iterator End() {
        Iterator it;
        it.pItem = this->m_items + this->m_length;
        return it;
    }
    // The first item equal to in_item, else End().
    Iterator FindEx(const T& in_item) {
        Iterator it = Begin();
        for (Iterator itEnd = End(); it != itEnd; ++it) {
            if (*it == in_item) {
                break;
            }
        }
        return it;
    }

    // Removes the item, moving the ones after it down; returns the iterator to the next one.
    Iterator Erase(Iterator& in_rIter) {
        T* pItem = in_rIter.pItem;
        T* pLastItem = this->m_items + (this->m_length - 1);
        pItem->~T();
        if (pItem < pLastItem) {
            AKPLATFORM::AkMemMove(pItem, pItem + 1, static_cast<AkUInt32>(pLastItem - pItem) * sizeof(T));
        }
        --this->m_length;
        return in_rIter;
    }
};

// The common base of the two play lists (role name, not the original's; inferred SDK CAkPlayList). It has no table
// of its own; the slots are named after the random play list's entries. The container (unit_7100A610B0's
// fn_7100A61800 / fn_7100A61B60) makes one from pool 2 (0x18 bytes) and calls slot 2, then slot 3 on failure.
class TUnk_PlayList {
public:
    virtual ~TUnk_PlayList() {}
    virtual AKRESULT fn_7100A64A90() = 0;                                       // slot 2: AK_Success (inferred Init)
    virtual void fn_7100A64AA0() = 0;                                           // slot 3: frees it (inferred Destroy)
    virtual AkUInt32 fn_7100A64B00() = 0;                                       // slot 4: the item count
    virtual AkUInt32 fn_7100A64B10(AkUInt16 in_uIndex) = 0;                     // slot 5: the item's id
    virtual AKRESULT fn_7100A64B40(AkUInt32 in_uId, AkUInt32 in_uWeight) = 0;   // slot 6: adds an item
    virtual void fn_7100A64D20(AkUInt32 in_uId) = 0;                            // slot 7: removes an id
    virtual void fn_7100A64DF0() = 0;                                           // slot 8: removes all
    virtual bool fn_7100A64EE0(AkUInt32 in_uId) = 0;                            // slot 9: the id is listed
    virtual bool fn_7100A64F40(AkUInt32 in_uId, AkUInt16& out_uIndex) = 0;      // slot 10: the id's index
    virtual AkUInt32 fn_7100A64E10(AkUInt16 in_uIndex) = 0;                     // slot 11: the item's weight
    virtual void fn_7100A64E00(AkUInt16 in_uIndex, AkUInt32 in_uWeight) = 0;    // slot 12: sets the item's weight
};

// An item of the random play list: an id and its weight (role names, not the original's).
struct TUnk_PlayListRandomItem {
    AkUInt32 m_uId;
    AkUInt32 m_uWeight;
};

// table 0x7100E5D2D0 (0x18 bytes, constructor fn_7100A64A20): the random play list (inferred SDK CAkPlayListRandom:
// weighted items, the total weight). Destructors D2 fn_7100A64A40, D0 fn_7100A64A60.
class TUnk_E5D2D0 : public TUnk_PlayList {
public:
    TUnk_E5D2D0();
    virtual ~TUnk_E5D2D0();
    AKRESULT fn_7100A64A90() override;
    void fn_7100A64AA0() override;
    AkUInt32 fn_7100A64B00() override;
    AkUInt32 fn_7100A64B10(AkUInt16 in_uIndex) override;
    AKRESULT fn_7100A64B40(AkUInt32 in_uId, AkUInt32 in_uWeight) override;
    void fn_7100A64D20(AkUInt32 in_uId) override;
    void fn_7100A64DF0() override;
    bool fn_7100A64EE0(AkUInt32 in_uId) override;
    bool fn_7100A64F40(AkUInt32 in_uId, AkUInt16& out_uIndex) override;
    AkUInt32 fn_7100A64E10(AkUInt16 in_uIndex) override;
    void fn_7100A64E00(AkUInt16 in_uIndex, AkUInt32 in_uWeight) override;
    virtual AkUInt32 fn_7100A64E20();  // slot 13: the sum of the weights

    AkNodeGrowArray<TUnk_PlayListRandomItem> m_items;  // +0x8
};

// table 0x7100E5D350 (0x18 bytes, constructor fn_7100A64F90): the sequence play list (inferred SDK
// CAkPlayListSequence: ids only, every weight 50000). Destructors D2 fn_7100A64FB0, D0 fn_7100A64FD0.
class TUnk_E5D350 : public TUnk_PlayList {
public:
    TUnk_E5D350();
    virtual ~TUnk_E5D350();
    AKRESULT fn_7100A64A90() override;                                      // fn_7100A65000
    void fn_7100A64AA0() override;                                          // fn_7100A65010
    AkUInt32 fn_7100A64B00() override;                                      // fn_7100A65070
    AkUInt32 fn_7100A64B10(AkUInt16 in_uIndex) override;                    // fn_7100A65080
    AKRESULT fn_7100A64B40(AkUInt32 in_uId, AkUInt32 in_uWeight) override;  // fn_7100A650A0
    void fn_7100A64D20(AkUInt32 in_uId) override;                           // fn_7100A65280
    void fn_7100A64DF0() override;                                          // fn_7100A65320
    void fn_7100A64E00(AkUInt16 in_uIndex, AkUInt32 in_uWeight) override;   // fn_7100A65330 (empty)
    bool fn_7100A64EE0(AkUInt32 in_uId) override;                           // fn_7100A65340
    bool fn_7100A64F40(AkUInt32 in_uId, AkUInt16& out_uIndex) override;     // fn_7100A653A0
    AkUInt32 fn_7100A64E10(AkUInt16 in_uIndex) override;                    // fn_7100A65410 (50000)

    AkNodeGrowArray<AkUInt32> m_items;  // +0x8: the ids
};

// AkNodeGrowArray kept sorted by a key (role name, not the original's; inferred SDK AkSortedKeyArray): items carry
// the key in m_key.
template <typename T, typename T_KEY>
struct AkNodeSortedKeyArray : AkNodeGrowArray<T> {
    // The item with the key (out_bFound set), else where it would go.
    T* BinarySearch(T_KEY in_key, bool& out_bFound) {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = this->m_length;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            T* pPivot = this->m_items + iPivot;
            T_KEY pivotKey = pPivot->m_key;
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
        return this->m_items + iBase;
    }
    // BinarySearch as Set has it: the pivot kept as an index (the sorted Set's copies, fn_7100A1C6E0 and on, match
    // only in this form; as TUnk_A0B8D0::BinarySearch).
    T* BinarySearchSet(T_KEY in_key, bool& out_bFound) {
        AkUInt32 uNumToSearch = this->m_length;
        AkInt32 iBase = 0;
        AkInt32 iPivot = 0;
        while (uNumToSearch > 0) {
            iPivot = iBase + (uNumToSearch >> 1);
            T_KEY pivotKey = this->m_items[iPivot].m_key;
            if (pivotKey == in_key) {
                out_bFound = true;
                return this->m_items + iPivot;
            }
            if (pivotKey < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return this->m_items + iBase;
    }
    T* Exists(T_KEY in_key) {
        bool bFound;
        T* pItem = BinarySearch(in_key, bFound);
        return bFound ? pItem : 0;
    }
    // Takes over in_src's items, leaving it empty (inferred the SDK's AkArray::Transfer; the tree nodes' moves).
    void Transfer(AkNodeSortedKeyArray& in_src) {
        this->m_items = in_src.m_items;
        this->m_length = in_src.m_length;
        this->m_reserved = in_src.m_reserved;
        in_src.m_items = 0;
        in_src.m_length = 0;
        in_src.m_reserved = 0;
    }
    // Assigning moves (the tree nodes' copies in their arrays' GrowArray: fn_7100A1CE00 and on).
    AkNodeSortedKeyArray& operator=(AkNodeSortedKeyArray& in_src) {
        Transfer(in_src);
        return *this;
    }
    // The item with the key, else a default-built one inserted in its place (at the end while there is no block)
    // with the key set; null when the array cannot grow. *out_pbExists: whether it was there (inferred the SDK's
    // AkSortedKeyArray::Set; out of line for the switch value tree's levels, fn_7100A1C6E0 and on).
    T* Set(T_KEY in_key, bool* out_pbExists) {
        T* pItem = BinarySearchSet(in_key, *out_pbExists);
        if (!*out_pbExists) {
            if (pItem) {
                pItem = this->Insert((AkUInt32)(pItem - this->m_items));
            } else {
                pItem = this->AddLast();
            }
            if (pItem) {
                pItem->m_key = in_key;
            }
        }
        return pItem;
    }
    void Unset(T_KEY in_key) {
        bool bFound;
        T* pItem = BinarySearch(in_key, bFound);
        if (bFound) {
            typename AkNodeGrowArray<T>::Iterator it;
            it.pItem = pItem;
            this->Erase(it);
        }
    }
};

// A value with a random range around it (role name, not the original's; inferred the SDK's RANGED_PARAMETER: base, then
// the modifiers' minimum and maximum, all 0 on construction).
template <typename T>
struct AkNodeRanged {
    AkNodeRanged() : m_base(0), m_min(0), m_max(0) {}

    T m_base;
    T m_min;
    T m_max;
};

// A play-list state of the container per game object, kept sorted by the key (role names, not the original's;
// inferred SDK CAkRanSeqCntr's object map entry).
struct TUnk_RanSeqInfoEntry {
    // The game object (the reset-playlist action passes its pending action's m_pGameObj, null for all).
    TUnk_A70410* m_key;
    TUnk_PlaylistInfo* m_pInfo;
};

// table 0x7100E5CEB0 (in unit_7100A610B0's data; constructor fn_7100A61220, destructor fn_7100A61980, deleting
// destructor fn_7100A61AA0): the random / sequence container (inferred SDK CAkRanSeqCntr); 0x130 bytes; type id 5
// (slot fn_7100A083D0), 1 from fn_7100A083C0. Its play logic (fn_7100A61E00..fn_7100A64450) is in unit_7100A61E00.
class TUnk_E5CEB0 : public TUnk_E5B198 {
public:
    TUnk_E5CEB0();           // fn_7100A61220
    virtual ~TUnk_E5CEB0();  // fn_7100A61980
    // A new container from pool 2 (fn_71009F4340 calls it; inferred the SDK's Create, which takes the id).
    static TUnk_E5CEB0* fn_7100A61CA0();
    // Reads its bank data (unit_7100A610B0, not written; the bank reader TUnk_9F3320::fn_71009F0760 calls it on a new object;
    // inferred the SDK's SetInitialValues).
    AKRESULT fn_7100A612A0(AkUInt8* in_pData, AkUInt32 in_ulDataSize);
    // Slot 10: the base's, then destroys and drops the game object's play-list state (fn_7100A61CE0).
    void fn_7100A4CA80(TUnk_A70410* in_pGameObj) override;
    AkUInt32 fn_7100A083C0() override;  // 1
    AkUInt32 fn_7100A083D0() override;  // 5
    AKRESULT fn_71009F7400(TUnk_97A5F0Params& in_rParams) override;  // slot 87: fn_7100A638F0 (not written)
    bool fn_7100A53120(TUnk_E54428* in_pNode) override;  // slot 86: fn_7100A63740
    // The +0x10 base's slot 6: a TUnk_E5A360 for kind-1 parameters, else the base's voice (fn_7100A64450; +0x10
    // thunk fn_7100A644D0).
    TUnk_E5BE80* fn_7100A466E0(AkNodeVoiceSound* in_pSound, AkNodeVoiceSource* in_pSource, AkNodeVoiceParams& in_rParams,
                               const AkNodeVoicePriority& in_rPriority) override;

    AkUInt32 fn_7100A63620() const;  // the play mode bits (m_uMode)
    AkUInt32 fn_7100A638D0();        // the play list's item count, 0 without a play list
    // Destroys the play-list state of the game object (all of them and the global one for 0), unless locked.
    void fn_7100A63760(TUnk_A70410* in_pGameObj);
    // Sets the play type (m_uPlayType) and, when it changes, makes the matching play list again and destroys every
    // play-list state (the bank reader fn_7100A612A0 calls it; inferred the SDK's Mode()). The same type only makes a
    // missing play list.
    AKRESULT fn_7100A61800(AkUInt32 in_uPlayType);
    // Makes the play list of the play type (a sequence list for type 1, else a random one); on a failed Init it
    // destroys the play-list states and the list (AK_InsufficientMemory when the pool is empty).
    AKRESULT fn_7100A61B60();

    // Role names below are inferred from use; none is the original's.
    TUnk_PlayList* m_pPlayList;                  // +0xF8
    AkNodeSortedKeyArray<TUnk_RanSeqInfoEntry, TUnk_A70410*> m_infos;  // +0x100: sorted by m_key
    TUnk_PlaylistInfo* m_pGlobalInfo;            // +0x110 (role unproven)
    // +0x118: three floats fn_7100A612A0 reads in a row (role unproven).
    AkNodeRanged<AkReal32> m_transitionTime;
    // +0x124: fn_7100A612A0 reads three shorts and keeps the last two only when the first is not 0; the first is 1
    // from the constructor, and slot 86 answers true when it is 0 with bit 14 set (inferred the SDK's loop count, 0
    // looping forever; role unproven).
    AkNodeRanged<AkInt16> m_loopCount;
    // +0x12A: fn_7100A612A0 resets the play-list states when it changes (role unproven).
    AkUInt16 m_uAvoidRepeatCount;
    AkUInt16 m_uMode : 4;                        // +0x12C bits 0..3: fn_7100A63620 gives them
    AkUInt16 m_uRandomMode : 2;                  // bits 4-5: fn_7100A612A0 resets the states on a change (role unproven)
    AkUInt16 : 2;                                // bits 6-7: kept by the constructor
    AkUInt16 m_uPlayType : 3;                    // bits 8-10: 1 from the constructor (role unproven)
    // bit 11: the destructor clears it after emptying the play list (role unproven).
    AkUInt16 m_bListFilled : 1;
    AkUInt16 m_bFlag12 : 1;                      // bit 12: 1 from the constructor (role unproven)
    AkUInt16 m_bFlag13 : 1;                      // bit 13 (role unproven)
    AkUInt16 m_bInfosLocked : 1;                 // bit 14: slots 86 and fn_7100A63760 test it (role unproven)
    AkUInt16 m_bGlobal : 1;                      // bit 15: fn_7100A63760 keeps the per-object states when set (role unproven)
    AkUInt8 m_bExtraFlag : 1;                    // +0x12E bit 0: the constructor clears it (no reader seen; role unproven)
};


#endif
