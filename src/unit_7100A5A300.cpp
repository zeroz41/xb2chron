#include "unit_7100A5A300.h"
#include "unit_7100A02D00.h"  // g_pool6PluginAlloc

// Wwise (Audiokinetic) 2024.1 code of unit_7100A5A300 (no symbols, no RTTI).

void TUnk_1CA660::fn_7100A5A500() {
    m_items.term();
    m_entries.term();
}

TUnk_A5B150::TUnk_A5B150() : m_pOwner(0), m_bFlag(false) {}

TUnk_A5B150::~TUnk_A5B150() {
    fn_7100A5B2A0();
    m_pOwner = 0;
}

void TUnk_A5B150::fn_7100A5B1C0() {
    fn_7100A5B2A0();
    m_pOwner = 0;
}

AKRESULT TUnk_A5B150::fn_7100A5B1F0(TUnk_9F3320* in_pOwner, bool in_bFlag) {
    m_pOwner = in_pOwner;
    m_bFlag = in_bFlag;
    AKRESULT eResult = fn_7100A2AB50(&m_table1, &g_pool6PluginAlloc, 0, 8, 8);
    if (eResult == AK_Success) {
        eResult = fn_7100A2AB50(&m_table2, &g_pool6PluginAlloc, 0, 8, 8);
        if (eResult == AK_Success) {
            return fn_7100A2B210(&m_table3, &g_pool6PluginAlloc, 0, 8, 8);
        }
    }
    return eResult;
}

void TUnk_A5B150::fn_7100A5B2A0() {
    fn_7100A5B380();
    m_table3.fn_7100A5B460();
    fn_7100A5B540();
    AkUInt32 uLeft = m_table2.m_uNumUsed;
    if (uLeft) {
        bool* pbOccupied = m_table2.m_pbOccupied;
        AkUInt32 i = 0;
        do {
            while (!pbOccupied[i]) {
                ++i;
            }
            TUnk_A5B540Item* pItem = m_table2.items()[i];
            if (pItem) {
                AkDelete(0, pItem);
            }
            --uLeft;
            fn_7100A2B060(&m_table2, i);
        } while (uLeft);
    }
    fn_7100A2AC60(&m_table2, &g_pool6PluginAlloc);
    fn_7100A5B640();
    m_table1.fn_7100A5B7E0();
}

void TUnk_A5B150::fn_7100A5B380() {
    AkUInt32 uLeft = m_table3.m_uNumUsed;
    if (uLeft) {
        bool* pbOccupied = m_table3.m_pbOccupied;
        AkUInt32 i = 0;
        do {
            if (pbOccupied[i]) {
                --uLeft;
                TUnk_A5B380Item* pItem = m_table3.items()[i];
                if (pItem) {
                    AkDelete(0, pItem);
                }
            }
            ++i;
        } while (uLeft);
    }
    fn_7100A2B310(&m_table3, &g_pool6PluginAlloc);
}

void TUnk_A5B380Table::fn_7100A5B460() {
    AkUInt32 uLeft = m_uNumUsed;
    if (uLeft) {
        bool* pbOccupied = m_pbOccupied;
        AkUInt32 i = 0;
        do {
            while (!pbOccupied[i]) {
                ++i;
            }
            TUnk_A5B380Item* pItem = items()[i];
            if (pItem) {
                AkDelete(0, pItem);
            }
            --uLeft;
            fn_7100A2B760(this, i);
        } while (uLeft);
    }
    fn_7100A2B310(this, &g_pool6PluginAlloc);
}

void TUnk_A5B150::fn_7100A5B540() {
    AkUInt32 uLeft = m_table2.m_uNumUsed;
    if (uLeft) {
        bool* pbOccupied = m_table2.m_pbOccupied;
        AkUInt32 i = 0;
        do {
            if (pbOccupied[i]) {
                TUnk_A5B540Item** ppItems = m_table2.items();
                ppItems[i]->m_uCount = 0;
                TUnk_A5B540Item* pItem = ppItems[i];
                for (AkUInt32 j = 0; j < pItem->m_ids.m_length; ++j) {
                    m_pOwner->fn_71009F38E0(pItem->m_ids.m_items[j]);
                }
                pItem->m_ids.m_length = 0;
                --uLeft;
                if (ppItems[i]) {
                    AkDelete(0, ppItems[i]);
                }
            }
            ++i;
        } while (uLeft);
    }
    fn_7100A2AC60(&m_table2, &g_pool6PluginAlloc);
}

void TUnk_A5B150::fn_7100A5B640() {
    AkUInt32 uLeft = m_table1.m_uNumUsed;
    if (uLeft) {
        bool* pbOccupied = m_table1.m_pbOccupied;
        AkUInt32 i = 0;
        do {
            if (pbOccupied[i]) {
                TUnk_A5B640Item** ppItems = m_table1.items();
                ppItems[i]->m_uCount = 0;
                TUnk_A5B640Item* pItem = ppItems[i];
                for (TUnk_A5B640Pair* it = pItem->m_pairs.Begin(); it != pItem->m_pairs.End(); ++it) {
                    m_pOwner->fn_71009F0220(it->m_uFirst, it->m_uSecond);
                }
                pItem->m_pairs.m_length = 0;
                for (AkUInt32 j = 0; j < pItem->m_ids.m_length; ++j) {
                    m_pOwner->fn_71009F38E0(pItem->m_ids.m_items[j]);
                }
                --uLeft;
                pItem->m_ids.m_length = 0;
                fn_7100A5C020(&pItem->m_others, true);
                if (ppItems[i]) {
                    AkDelete(0, ppItems[i]);
                }
            }
            ++i;
        } while (uLeft);
    }
    fn_7100A2AC60(&m_table1, &g_pool6PluginAlloc);
}

void TUnk_A5B640Table::fn_7100A5B7E0() {
    AkUInt32 uLeft = m_uNumUsed;
    if (uLeft) {
        bool* pbOccupied = m_pbOccupied;
        AkUInt32 i = 0;
        do {
            while (!pbOccupied[i]) {
                ++i;
            }
            TUnk_A5B640Item* pItem = items()[i];
            if (pItem) {
                AkDelete(0, pItem);
            }
            --uLeft;
            fn_7100A2B060(this, i);
        } while (uLeft);
    }
    fn_7100A2AC60(this, &g_pool6PluginAlloc);
}

void TUnk_A5B150::fn_7100A5BFC0(AkUInt32 in_uNumIDs, const AkUInt32* in_pIDs, const AkUInt8* in_pUnused) {
    if (in_uNumIDs && in_pIDs) {
        for (AkUInt32 i = 0; i < in_uNumIDs; ++i) {
            fn_7100A5BBC0(in_pIDs[i]);
        }
    }
}

void TUnk_A5B150::fn_7100A5C9A0(AkUInt32 in_uNumIDs, const AkUInt32* in_pIDs, const AkUInt8* in_pUnused) {
    if (in_uNumIDs && in_pIDs) {
        for (AkUInt32 i = 0; i < in_uNumIDs; ++i) {
            fn_7100A5C4C0(in_pIDs[i]);
        }
    }
}
