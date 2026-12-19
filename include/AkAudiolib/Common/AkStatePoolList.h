#ifndef AKAUDIOLIB_COMMON_AKSTATEPOOLLIST_H
#define AKAUDIOLIB_COMMON_AKSTATEPOOLLIST_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"  // fn_710096C370 / fn_710096C3B0
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew

// Wwise (Audiokinetic) 2024.1 list template, in a header of its own so headers that unit_7100A89490.h depends on
// (unit_7100A39CA0.h) can use it too.

// A singly linked list of items from a pool block made up front, extra items from pool 0 (role name, not the
// original's; inferred SDK CAkList2 with the AkAllocAndFree policy). Removed pool items go to m_pFree. T_POOL is the
// memory pool of the block and the extra items: 0 here, 5 for the lower engine's voice command list (lbl_71011CB0F0,
// unit_7100A1F7E0; inferred the SDK's memory policy argument ArrayPoolDefault / ArrayPoolLEngineDefault).
template <typename T, int T_POOL = 0>
struct AkStatePoolList {
    struct ListItem {
        ListItem* pNextItem;
        T Item;
    };

    ListItem* m_pFirst;
    ListItem* m_pLast;
    ListItem* m_pFree;
    ListItem* m_pvMemStart;
    AkUInt32 m_ulMinNumListItems;
    AkUInt32 m_ulNumListItems;

    AkStatePoolList()
        : m_pFirst(0), m_pLast(0), m_pFree(0), m_pvMemStart(0), m_ulMinNumListItems(0), m_ulNumListItems(0) {}

    AKRESULT Init(AkUInt32 in_ulMinNumListItems) {
        m_pvMemStart = static_cast<ListItem*>(fn_710096C370(T_POOL, sizeof(ListItem) * in_ulMinNumListItems));
        if (!m_pvMemStart) {
            return AK_InsufficientMemory;
        }
        m_pFree = m_pvMemStart;
        m_ulMinNumListItems = in_ulMinNumListItems;
        ListItem* pItem = m_pFree;
        for (AkUInt32 i = 0; i < m_ulMinNumListItems; ++i) {
            AkPlacementNew(&pItem->Item) T;  // no code for a plain item
            pItem->pNextItem = pItem + 1;
            ++pItem;
        }
        (pItem - 1)->pNextItem = 0;
        return AK_Success;
    }
    bool InPool(ListItem* in_pItem) {
        return in_pItem >= m_pvMemStart && in_pItem < m_pvMemStart + m_ulMinNumListItems;
    }
    void FreeItem(ListItem* in_pItem) {
        if (InPool(in_pItem)) {
            in_pItem->pNextItem = m_pFree;
            m_pFree = in_pItem;
        } else {
            fn_710096C3B0(T_POOL, in_pItem);
        }
        --m_ulNumListItems;
    }
    void RemoveAll() {
        while (m_pFirst) {
            ListItem* pItem = m_pFirst;
            m_pFirst = pItem->pNextItem;
            if (m_pLast == pItem) {
                m_pLast = 0;
            }
            FreeItem(pItem);
        }
    }
    // Takes the first item out and frees it; AK_Fail when the list is empty (inferred the SDK's CAkList2::RemoveFirst;
    // the voice renderer's command loop, TUnk_1CBA30::fn_7100A947E0, inlines it).
    AKRESULT RemoveFirst() {
        ListItem* pItem = m_pFirst;
        if (!pItem) {
            return AK_Fail;
        }
        m_pFirst = pItem->pNextItem;
        if (m_pLast == pItem) {
            m_pLast = 0;
        }
        FreeItem(pItem);
        return AK_Success;
    }
    // Out of line in the original (fn_7100A897E0, fn_7100A89920).
    void Term();
    // The end of Term(): frees the extra items of the free list and the pool block (role name).
    void FreeBlocks() {
        ListItem* pItem = m_pFree;
        while (pItem) {
            ListItem* pNext = pItem->pNextItem;
            if (!InPool(pItem)) {
                fn_710096C3B0(T_POOL, pItem);
            }
            pItem = pNext;
        }
        if (m_pvMemStart) {
            fn_710096C3B0(T_POOL, m_pvMemStart);
            m_pvMemStart = 0;
        }
        m_ulMinNumListItems = 0;
        m_pFirst = 0;
        m_pLast = 0;
        m_pFree = 0;
    }

    // A new item at the end (a spare one, else one from pool 0); null when out of memory.
    T* AddLast() {
        ListItem* pItem = m_pFree;
        if (!pItem) {
            pItem = static_cast<ListItem*>(fn_710096C370(T_POOL, sizeof(ListItem)));
            if (!pItem) {
                return 0;
            }
            AkPlacementNew(&pItem->Item) T;  // no code for a plain item
            pItem->pNextItem = m_pFree;
            m_pFree = pItem;
        }
        if (m_pLast) {
            m_pLast->pNextItem = pItem;
        } else {
            m_pFirst = pItem;
        }
        m_pLast = pItem;
        m_pFree = pItem->pNextItem;
        pItem->pNextItem = 0;
        ++m_ulNumListItems;
        return &m_pLast->Item;
    }
    // Unlinks in_pItem (after in_pPrev, null for the first) and frees it; returns the next one.
    ListItem* Erase(ListItem* in_pItem, ListItem* in_pPrev) {
        ListItem* pNext = in_pItem->pNextItem;
        if (m_pFirst == in_pItem) {
            m_pFirst = pNext;
        } else {
            in_pPrev->pNextItem = pNext;
        }
        if (m_pLast == in_pItem) {
            m_pLast = in_pPrev;
        }
        FreeItem(in_pItem);
        return pNext;
    }
    // The same, unlinking before it reads the next item (fn_7100A8A660 has this form, the other removals Erase's).
    ListItem* RemoveItem(ListItem* in_pItem, ListItem* in_pPrev) {
        if (m_pFirst == in_pItem) {
            m_pFirst = in_pItem->pNextItem;
        } else {
            in_pPrev->pNextItem = in_pItem->pNextItem;
        }
        ListItem* pNext = in_pItem->pNextItem;
        if (m_pLast == in_pItem) {
            m_pLast = in_pPrev;
        }
        FreeItem(in_pItem);
        return pNext;
    }
};

template <typename T, int T_POOL>
void AkStatePoolList<T, T_POOL>::Term() {
    RemoveAll();
    FreeBlocks();
}

// The same list whose removed items all go back to the free list, wherever their block came from (Term() then frees
// the extra ones; inferred the SDK's CAkList2 with the AkAllocAndKeep policy). Role name, not the original's.
template <typename T>
struct AkKeepPoolList : public AkStatePoolList<T> {
    typedef typename AkStatePoolList<T>::ListItem ListItem;

    // As AkStatePoolList::Init, but each pool item is built (TUnk_A39CA0Shared's list zeroes its items here,
    // fn_7100A39E40; the plain list's Init leaves them alone: TUnk_E5E8A0::fn_71009F3D20).
    AKRESULT Init(AkUInt32 in_ulMinNumListItems) {
        this->m_pvMemStart = static_cast<ListItem*>(fn_710096C370(0, sizeof(ListItem) * in_ulMinNumListItems));
        if (!this->m_pvMemStart) {
            return AK_InsufficientMemory;
        }
        this->m_pFree = this->m_pvMemStart;
        this->m_ulMinNumListItems = in_ulMinNumListItems;
        ListItem* pItem = this->m_pFree;
        for (AkUInt32 i = 0; i < this->m_ulMinNumListItems; ++i) {
            AkPlacementNew(&pItem->Item) T;
            pItem->pNextItem = pItem + 1;
            ++pItem;
        }
        (pItem - 1)->pNextItem = 0;
        return AK_Success;
    }

    void RemoveAll() {
        while (this->m_pFirst) {
            ListItem* pItem = this->m_pFirst;
            this->m_pFirst = pItem->pNextItem;
            if (this->m_pLast == pItem) {
                this->m_pLast = 0;
            }
            pItem->pNextItem = this->m_pFree;
            this->m_pFree = pItem;
            --this->m_ulNumListItems;
        }
    }
    void Term() {
        RemoveAll();
        this->FreeBlocks();
    }
};

#endif
