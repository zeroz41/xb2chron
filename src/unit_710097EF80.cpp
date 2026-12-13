#include "unit_710097EF80.h"

void TUnk_E55BC0::fn_71009785B0() {
    for (TUnk_97EF00* pItem = m_pFirstItem; pItem; pItem = pItem->m_pNext) {
        if (pItem->m_pCtx) {
            pItem->m_pCtx->fn_71009785B0();
        }
    }
}

bool TUnk_E55BC0::fn_710098B880() {
    if (!(m_uState & 1) && m_uState != 0) {
        return false;
    }
    return m_pLastItem->m_pCtx->fn_710098B880();
}

void* TUnk_E55BC0::fn_710097EED0() {
    return m_pSwitchNode;
}

AkUInt32 TUnk_E55BC0::fn_710097EEE0(AkUInt32 in_uValue) {
    if (m_pSwitchNode) {
        in_uValue = m_pSwitchNode->m_key;
    }
    if (m_pParent) {
        return m_pParent->fn_710097EEE0(in_uValue);
    }
    return in_uValue;
}

AkUInt32 TUnk_E55BC0::fn_7100978830() {
    return 1;
}

TUnk_SwitchRtpcKey* TUnk_E55D20::fn_710097F0C0() {
    return &m_rtpcKey;
}
