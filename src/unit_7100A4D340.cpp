// Wwise (Audiokinetic) 2024.1 code with no symbols: members of the node root TUnk_A4BE10 (see unit_7100A48490.h; the
// names are not the original's).
#include "unit_7100A48490.h"

TUnk_A6C680* TUnk_A4BE10::fn_7100A4E110(const void* in_pKey, bool in_bCreate) {
    return m_childIndex.fn_7100A6C680(in_pKey, this, in_bCreate);
}

AkNodeAuxData* TUnk_A4BE10::fn_7100A4F060() {
    if (!m_pAuxData) {
        m_pAuxData = AkNew(2, AkNodeAuxData());
    }
    return m_pAuxData;
}

void TUnk_A4BE10::fn_7100A4F410() {
    if (m_pAuxData) {
        AkDelete(2, m_pAuxData);
    }
    m_pAuxData = 0;
}
