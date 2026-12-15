#ifndef AKAUDIOLIB_COMMON_AKPOOLKEYARRAY_H
#define AKAUDIOLIB_COMMON_AKPOOLKEYARRAY_H

// Wwise (Audiokinetic) 2024.1 key / value array over a pool (role names, not the original's; inferred: the SDK's
// CAkKeyArray over a pool allocator, the pool counterpart of AkStateMap in AkKeyArray.h). In a header of its own so
// it can be used without the node headers.
#include "unit_7100A70AE0.h"  // AkPoolArray

// One key / value pair (inferred: the SDK's MapStruct). Every instance seen builds its new items with key -1 (the
// growth of fn_7100B394A0 stores it before copying an old item over).
template <typename K, typename V>
struct AkPoolKeyItem {
    AkPoolKeyItem() : key(static_cast<K>(-1)) {}

    K key;
    V item;
};

// The items unordered: lookups walk it from the start and compare the result with the end (FindEx is a function of
// its own; its callers keep that end compare), removal moves the later items down.
template <typename K, typename V, int TPool>
struct AkPoolKeyArray : public AkPoolArray<AkPoolKeyItem<K, V>, TPool> {
    typedef AkPoolKeyItem<K, V> Item;

    // Walks the items (inferred: the SDK's AkArray::Iterator).
    struct Iterator {
        Item* pItem;

        Iterator& operator++() {
            ++pItem;
            return *this;
        }
        bool operator!=(const Iterator& in_rOp) const { return pItem != in_rOp.pItem; }
    };
    Iterator Begin() const {
        Iterator it;
        it.pItem = this->m_pItems;
        return it;
    }
    Iterator End() const {
        Iterator it;
        it.pItem = this->m_pItems + this->m_uLength;
        return it;
    }
    // The item of in_key, else End().
    Iterator FindEx(K in_key) const {
        Iterator it = Begin();
        for (Iterator itEnd = End(); it != itEnd; ++it) {
            if (it.pItem->key == in_key) {
                break;
            }
        }
        return it;
    }
    V* Exists(K in_key) const {
        Iterator it = FindEx(in_key);
        if (it != End()) {
            return &it.pItem->item;
        }
        return 0;
    }
    // The value of in_key, an item with that key appended when missing; null when the array cannot grow
    // (fn_7100B394A0 is the out-of-line copy for TUnk_B383E0's lists).
    V* Set(K in_key) {
        V* pSearch = Exists(in_key);
        if (!pSearch) {
            Item* pStruct = this->AddLast();
            if (pStruct) {
                pStruct->key = in_key;
                pSearch = &pStruct->item;
            }
        }
        return pSearch;
    }
    // Removes the item, the later ones move down (the SDK's AkArray::Erase(Iterator&) role: the item is compared with
    // the last one, cmp item, last).
    void Erase(Iterator& in_rIter) {
        Item* pItem = in_rIter.pItem;
        Item* pLastItem = this->m_pItems + (this->m_uLength - 1);
        if (pItem < pLastItem) {
            AKPLATFORM::AkMemMove(pItem, pItem + 1, (AkUInt32)(pLastItem - pItem) * sizeof(Item));
        }
        this->m_uLength--;
    }
    // Removes the item of in_key; whether there was one (the SDK's CAkKeyArray::Unset role).
    bool Unset(K in_key) {
        Iterator it = FindEx(in_key);
        if (it != End()) {
            Erase(it);
            return true;
        }
        return false;
    }
};

#endif
