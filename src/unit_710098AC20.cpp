#include "unit_7100979E10.h"
#include "AK/SoundEngine/unit_710098CF00.h"  // TUnk_E56D68 (the watchers), TUnk_E55D50 (TUnk_E56830::m_pTrack)
#include "unit_7100971C80.h"  // TUnk_971F40 (m_pShared's members)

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

TUnk_E56738::TUnk_E56738(TUnk_E551D8* in_pNode, TUnk_E565A0* in_pParent)
    : TUnk_E53FC0(in_pParent), m_pNode(in_pNode), m_pItem(0), m_pFirstWatcher(0), m_iEndOffset(0), m_bRulesSet(false) {
    if (m_pNode) {
        m_pNode->AddRef();
        m_pNode->fn_7100975C20();
    }
}

TUnk_E56738::~TUnk_E56738() {
    m_rules.m_pFirst = 0;
    m_rules.m_pLast = 0;
    while (TUnk_E56D68* pWatcher = m_pFirstWatcher) {
        m_pFirstWatcher = pWatcher->m_pNext;
        pWatcher->m_pNext = 0;
        TUnk_E56D68::fn_7100990350(pWatcher);
    }
    if (m_pNode) {
        m_pNode->fn_7100975C30();
        m_pNode->Release();
    }
}

TUnk_A70410* TUnk_E56738::fn_710098BC20() {
    return parentCtx()->m_pShared->m_pGameObj;
}

const TUnk_E57C70Source* TUnk_E56738::fn_710098BC30() {
    return &parentCtx()->m_pShared->m_params;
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

void TUnk_E56738::fn_710098C270(TUnk_E54098* in_pChild) {
    m_rules.fn_710098CF00(in_pChild);
}

AkUInt32 TUnk_E56738::fn_710098CB20() {
    return parentCtx()->m_pShared->m_params.m_uC;
}

AkInt32 TUnk_E56738::fn_710098CB30() {
    return parentCtx()->fn_710098AEA0(m_pItem) + m_pNode->fn_710097D390();
}

AkUInt32 TUnk_E56738::fn_710098CB70() {
    return parentCtx()->m_pShared->m_uSharedValue;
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

AkUInt32 TUnk_E56830::fn_710098CCC0() {
    return 0;
}

AkUInt32 TUnk_E56858::fn_710098CCC0() {
    return 1;
}

AkUInt32 TUnk_E56880::fn_710098CCC0() {
    return 2;
}
