// Wwise (Audiokinetic) 2024.1 code with no symbols: unit_7100A66EA0 (see unit_7100A66EA0.h; the names are not the
// original's).
#include "unit_7100A66EA0.h"

#include "unit_71009CF7B0.h"  // g_pObjectRegistry

// No caller and no data pointer reaches it (declared in unit_7100A66EA0.h).
void fn_7100A66EA0() {}

TUnk_A6AAE0::~TUnk_A6AAE0() {
    fn_7100A6ABC0();
}

void TUnk_A6AAE0::fn_7100A6ABC0() {
    for (TUnk_A6AAE0Item** it = m_items; it != m_items + m_length;) {
        TUnk_A6AAE0Item* pItem = *it;
        // Erase by swap: the last entry moves into this place.
        if (it < m_items + m_length - 1) {
            *it = *(m_items + m_length - 1);
        }
        --m_length;
        if (pItem) {
            pItem->reset();
            AkDelete(2, pItem);
        }
    }
    if (m_items) {
        m_length = 0;
        fn_710096C3B0(0, m_items);
        m_items = 0;
        m_reserved = 0;
    }
}


TUnk_A70410* TUnk_1CA628::fn_7100A69EB0(AkUInt64 in_id) {
    return g_pObjectRegistry->fn_7100A67720(in_id);
}
