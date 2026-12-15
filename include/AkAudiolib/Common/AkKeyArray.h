#ifndef AKAUDIOLIB_COMMON_AKKEYARRAY_H
#define AKAUDIOLIB_COMMON_AKKEYARRAY_H

// Wwise (Audiokinetic) 2024.1 key / value array (inferred: the SDK's AkKeyArray.h; the file name is a lead, not
// proven). Moved out of unit_7100A89490.h so node headers can hold one without that header's includes.
#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew
#include "unit_710096A780.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"  // AkMemMove

// The SDK's forced inlining (inferred AkForceInline; as in unit_7100A61E00.h).
#ifndef AkForceInline
#define AkForceInline inline __attribute__((always_inline))
#endif

// Array of key / value pairs, the items unordered (role name, not the original's; inferred SDK CAkKeyArray): lookups
// walk it, removal moves the last item into the hole. Pool 0; grows by half its size (at least one item).
template <typename K, typename V>
struct AkStateMap {
    struct Item {
        K key;
        V item;
    };

    Item* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;

    AkStateMap() : m_items(0), m_length(0), m_reserved(0) {}

    // Walks the items (inferred SDK AkArray::Iterator).
    struct Iterator {
        Item* pItem;

        Iterator& operator++() {
            ++pItem;
            return *this;
        }
        Item& operator*() { return *pItem; }
        bool operator!=(const Iterator& in_rOp) const { return pItem != in_rOp.pItem; }
    };

    Iterator Begin() {
        Iterator it;
        it.pItem = m_items;
        return it;
    }
    Iterator End() {
        Iterator it;
        it.pItem = m_items + m_length;
        return it;
    }
    Item& Last() { return *(m_items + m_length - 1); }
    // The item for in_key, added (its value left as it is) when missing; null when the array cannot grow (inferred
    // SDK CAkKeyArray::Set(key); TUnk_E5B138's out-of-line copy fn_7100A27FC0).
    V* Set(K in_key) {
        V* pSearch = Exists(in_key);
        if (!pSearch) {
            Item* pStruct = AddLast();
            if (pStruct) {
                pStruct->key = in_key;
                pSearch = &pStruct->item;
            }
        }
        return pSearch;
    }
    // Removes the item, the later ones move down (inferred SDK AkArray::Erase: memmove).
    void Erase(Item* in_pItem) {
        Item* pLastItem = m_items + (m_length - 1);
        if (in_pItem < pLastItem) {
            AKPLATFORM::AkMemMove(in_pItem, in_pItem + 1, (AkUInt32)(pLastItem - in_pItem) * sizeof(Item));
        }
        m_length--;
    }
    // Removes the item for in_key, if any (inferred SDK CAkKeyArray::Unset).
    void Unset(K in_key) {
        Iterator it;
        it.pItem = FindEx(in_key);
        if (it != End()) {
            Erase(it);
        }
    }
    // Erase through an iterator by reference (inferred SDK AkArray::Erase(Iterator&)): TUnk_1CA660's Unset copies
    // compare the item with the last one (cmp item, last), the Item* form the other way round.
    void Erase(Iterator& in_rIter) {
        Item* pItem = in_rIter.pItem;
        Item* pLastItem = m_items + (m_length - 1);
        if (pItem < pLastItem) {
            AKPLATFORM::AkMemMove(pItem, pItem + 1, (AkUInt32)(pLastItem - pItem) * sizeof(Item));
        }
        m_length--;
    }

    Item* FindEx(K in_key) {
        Item* it = m_items;
        for (Item* itEnd = m_items + m_length; it != itEnd; ++it) {
            if (it->key == in_key) {
                break;
            }
        }
        return it;
    }
    V* Exists(K in_key) {
        Item* it = FindEx(in_key);
        if (it != m_items + m_length) {
            return &it->item;
        }
        return 0;
    }

    // Grows the reserve by in_uGrowBy items: reallocates a block it has, else allocates one and copies the items over.
    bool GrowArray(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = m_reserved + in_uGrowBy;
        size_t cbNewSize = sizeof(Item) * uNewReserve;
        Item* pNewItems;
        if (m_items) {
            pNewItems = static_cast<Item*>(fn_710096C390(0, m_items, cbNewSize));
            if (!pNewItems) {
                return false;
            }
        } else {
            AkUInt32 cItems = m_length;
            pNewItems = static_cast<Item*>(fn_710096C370(0, cbNewSize));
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
    // Grows the reserve to in_uReserve when it is smaller (inferred SDK AkArray::Reserve; TUnk_1CA660::fn_7100A5A300
    // returns it).
    AKRESULT Reserve(AkUInt32 in_uReserve) {
        if (in_uReserve > m_reserved) {
            if (!GrowArray(in_uReserve - m_reserved)) {
                return AK_InsufficientMemory;
            }
        }
        return AK_Success;
    }
    // By half the reserve, at least one item.
    bool GrowArray() { return GrowArray(m_reserved == 0 ? 1 : m_reserved + (m_reserved >> 1)); }
    // Inlined into every caller (Set's out-of-line copy fn_7100A89B60 has it and the growth inlined).
    AkForceInline Item* AddLast() {
        AkUInt32 cItems = m_length;
        if (cItems >= m_reserved && !GrowArray()) {
            return 0;
        }
        if (cItems < m_reserved) {
            AkUInt32 uIndex = m_length++;
            return AkPlacementNew(m_items + uIndex) Item;
        }
        return 0;
    }
    V* Set(K in_key, const V& in_item) {
        V* pSearch = Exists(in_key);
        if (pSearch) {
            *pSearch = in_item;
        } else {
            Item* pStruct = AddLast();
            if (pStruct) {
                pStruct->key = in_key;
                pStruct->item = in_item;
                pSearch = &pStruct->item;
            }
        }
        return pSearch;
    }
    // Moves the last item into the hole; the iterator stays on it.
    Iterator EraseSwap(Iterator& in_rIter) {
        if (in_rIter.pItem < m_items + m_length - 1) {
            *in_rIter.pItem = Last();
        }
        --m_length;
        return in_rIter;
    }
    // Empties it, keeping the reserve (the SDK's AkArray::RemoveAll role; TUnk_E55D50's destructor runs it before
    // Term).
    void RemoveAll() { m_length = 0; }
    void Term() {
        if (m_items) {
            m_length = 0;
            fn_710096C3B0(0, m_items);
            m_items = 0;
            m_reserved = 0;
        }
    }
};

#endif
