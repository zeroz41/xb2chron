#ifndef UNIT_7100A61E00_H
#define UNIT_7100A61E00_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "unit_7100A48490.h"

#include <string.h>

// The SDK's assertion, empty in release builds (inferred AKASSERT). An asserting body is not a trivial one: the
// play lists' destructors keep their vtable store because of it.
#ifndef AKASSERT
#define AKASSERT(Condition) ((void)0)
#endif

// The SDK's forced inlining (inferred AkForceInline: the array's growing add is inlined into every caller).
#ifndef AkForceInline
#define AkForceInline inline __attribute__((always_inline))
#endif

// The SDK's platform memmove (inferred AKPLATFORM::AkMemMove): the size is a 32-bit count of bytes.
namespace AKPLATFORM {
inline void AkMemMove(void* pDest, const void* pSrc, AkUInt32 uSize) {
    memmove(pDest, pSrc, uSize);
}
}  // namespace AKPLATFORM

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

#endif
