#include "unit_7100979E10.h"

// Wwise (Audiokinetic) 2024.1 interactive music: TUnk_E565A0 (a chain context of a shared tree; lead, inferred: the
// SDK's CAkChainCtx) and its chain's position helpers. No symbols, RTTI or donor: names are placeholders.

AkInt64 TUnk_ChainIter::fn_710098AD20() {
    AkInt64 iTime = m_pCtx->toChainTime(m_pItem->m_iTime);
    return iTime > 0 ? iTime : 0;
}

AkInt64 TUnk_ChainIter::fn_710098AD40(AkInt64 in_iTime) {
    return in_iTime - m_pCtx->toChainTime(m_pItem->m_iTime);
}

AkInt64 TUnk_ChainIter::fn_710098AD60(AkInt64 in_iTime) {
    return m_pCtx->toChainTime(m_pItem->m_iTime + in_iTime);
}

TUnk_E565A0::TUnk_E565A0(TUnk_E565A0* in_pParent)
    : TUnk_E54930(in_pParent), m_pLastItem(0), m_pFirstItem(0), m_uChainValue(0) {}

TUnk_E565A0::~TUnk_E565A0() {
    while (m_pFirstItem) {
        TUnk_ChainItem* pItem = m_pFirstItem;
        removeFirstItem();
        pItem->fn_7100971D40();
    }
    m_pFirstItem = 0;
    m_pLastItem = 0;
}

void TUnk_E565A0::fn_7100973B40() {
    ++m_uCount;
    fn_710098B040();
    TUnk_E54930::fn_7100973B40();
    fn_7100973740();
}

void TUnk_E565A0::fn_710098B040() {
    while (TUnk_ChainItem* pItem = m_pFirstItem) {
        fn_7100982560(pItem);
        pItem->fn_7100971820();
        removeFirstItem();
        pItem->fn_7100971D40();
    }
}

TUnk_ChainItem* TUnk_E565A0::fn_710098B0C0(AkInt64 in_iTime, TUnk_E56738* in_pCtx) {
    TUnk_ChainItem* pItem = AkNew(0, TUnk_ChainItem(in_iTime, in_pCtx));
    if (pItem) {
        pItem->m_pNext = 0;
        if (!m_pFirstItem) {
            m_pFirstItem = pItem;
        } else {
            m_pLastItem->m_pNext = pItem;
        }
        m_pLastItem = pItem;
    }
    return pItem;
}

bool TUnk_E565A0::fn_710098B4E0() {
    return false;
}

void TUnk_E565A0::fn_710098B4F0(AkInt64 in_iTime) {}

void TUnk_E565A0::fn_710098B4D0() {}

bool TUnk_E565A0::fn_710098B880() {
    if (!(m_uState & 1) && m_uState != 0) {
        return false;
    }
    for (TUnk_ChainItem* pItem = m_pFirstItem; pItem; pItem = pItem->m_pNext) {
        if (pItem->m_bBlocking) {
            return false;
        }
    }
    return true;
}

TUnk_ChainItem* TUnk_E565A0::fn_710098B960() {
    return m_pLastItem;
}

void TUnk_E56738::fn_71009739F0() {
    TUnk_E53FC0::fn_71009739F0();
    fn_710098C000();
}

void TUnk_E56738::fn_710097B6B0() {
    TUnk_E53FC0::fn_710097B6B0();
    if (m_pItem) {
        m_pItem->fn_7100971900();
    }
}

AkInt32 TUnk_E56738::fn_710098CB30() {
    return m_pParent->fn_710098AEA0(m_pItem) + m_pNode->fn_710097D390();
}

void TUnk_E56738::fn_710097B7E0(AkUInt64 in_uKey, AkReal32 in_fValue) {
    TUnk_E53FC0::fn_710097B7E0(in_uKey, in_fValue);
}

AkUInt32 TUnk_E56738::fn_710097EEE0(AkUInt32 in_uValue) {
    if (m_pNode) {
        in_uValue = m_pNode->m_key;
    }
    if (m_pParent) {
        return m_pParent->fn_710097EEE0(in_uValue);
    }
    return in_uValue;
}
