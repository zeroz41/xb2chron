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

void TUnk_E565A0::fn_710098B430(TUnk_989F50* in_pWindow) {
    TUnk_ChainItem* pItem = in_pWindow->m_iter.m_pItem;
    AkInt64 iTimeLeft = 0;
    bool bUnbounded = true;
    if (pItem->m_pNext || fn_710098B4E0()) {
        AkInt64 iCur = toChainTime(pItem->m_iTime);
        iCur = iCur > 0 ? iCur : 0;
        AkInt64 iNext = toChainTime(pItem->m_pNext->m_iTime);
        iNext = iNext > 0 ? iNext : 0;
        iTimeLeft = iNext - iCur;
        bUnbounded = false;
    }
    in_pWindow->fn_710098AAD0(iTimeLeft, bUnbounded);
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

void TUnk_E565A0::fn_710098B800(AkUInt64* out_uFirst, AkUInt64* out_uSecond) {
    TUnk_ChainItem* pItem = m_pFirstItem;
    TUnk_E56738* pCtx = pItem->m_pCtx;
    if (!pCtx) {
        *out_uFirst = 0;
        *out_uSecond = 0;
        return;
    }
    AkInt64 iFirst = pItem->m_iStartOffset + pItem->m_iTime;
    AkInt64 iSecond = pItem->m_iTime + pCtx->m_iEndOffset;
    for (pItem = pItem->m_pNext; pItem && pItem->m_pCtx; pItem = pItem->m_pNext) {
        AkInt64 iItemFirst = pItem->m_iStartOffset + pItem->m_iTime;
        AkInt64 iItemSecond = pItem->m_iTime + pItem->m_pCtx->m_iEndOffset;
        if (iItemFirst < iFirst) {
            iFirst = iItemFirst;
        }
        if (iItemSecond < iSecond) {
            iSecond = iItemSecond;
        }
    }
    *out_uFirst = toChainTime(iFirst);
    *out_uSecond = toChainTime(iSecond);
}

void TUnk_E565A0::fn_710098B8C0(AkInt64 in_iTime) {
    AddRef();
    if (state() == 0) {
        fn_7100973B40();
    } else if (state() & 1) {
        TUnk_ChainItem* pItem = m_pFirstItem;
        if (pItem) {
            AkInt64 iTime = in_iTime - m_uOffset;
            AkUInt32 uChainValue = m_uChainValue;
            do {
                pItem->fn_7100971B20(iTime + uChainValue);
                pItem = pItem->m_pNext;
            } while (pItem);
        }
    }
    fn_7100973740();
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

void TUnk_E56738::fn_7100973B40() {
    AddRef();
    m_rules.fn_710098CE80();
    if (TUnk_ChainItem* pItem = m_pItem) {
        pItem->m_pCtx->m_pItem = 0;
        TUnk_E56738* pCtx = pItem->m_pCtx;
        pItem->m_pCtx = 0;
        if (pCtx) {
            pCtx->fn_7100973740();
        }
    }
    TUnk_E53FC0::fn_7100973B40();
    fn_7100973740();
}

AKRESULT TUnk_E56738::fn_710098BB60(TUnk_A70410* in_pGameObj, TUnk_E57C70Source& in_rUserParams) {
    fn_7100973680();
    AkUInt16 uNumTracks = m_pNode->fn_71009771A0();
    for (AkUInt32 i = 0; i < uNumTracks; ++i) {
        TUnk_E55D50* pTrack = m_pNode->fn_710097CD10(i);
        if (pTrack->mode() != 3) {
            continue;
        }
        TUnk_E56D68* pWatcher = TUnk_E56D68::fn_71009902D0(this, pTrack);
        if (!pWatcher) {
            continue;
        }
        if (pWatcher->m_pTrack->info()) {
            pWatcher->fn_7100990620();
        }
        if (!m_pFirstWatcher) {
            m_pFirstWatcher = pWatcher;
            pWatcher->m_pNext = 0;
        } else {
            pWatcher->m_pNext = m_pFirstWatcher;
            m_pFirstWatcher = pWatcher;
        }
    }
    return AK_Success;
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

void TUnk_E56738::fn_710098BC40(AkInt32 in_iTime, AkUInt32 in_uFrames, AkReal32 in_fSpeed) {
    AddRef();
    AkUInt32 uFrames = ((state() & 2) && m_uMinTime != 0xFFFFFFFF) ? m_uMinTime : in_uFrames;
    fn_710098BD00(in_iTime, uFrames);
    AkUInt32 uFirst = m_pNode->fn_710097D390();
    TUnk_E54098* pChild = m_pFirstChild;
    while (pChild) {
        TUnk_E56BF8* pTrackCtx = static_cast<TUnk_E56BF8*>(pChild);
        pChild = pChild->m_pNextSibling;
        if ((pTrackCtx->state() & 3) && !pTrackCtx->isPaused()) {
            pTrackCtx->fn_710098F600(uFirst + in_iTime, uFrames, in_fSpeed);
        }
    }
    fn_7100973740();
}

AkInt32 TUnk_E56738::fn_710098BF20(AkInt32 in_iValue) {
    m_iEndOffset = in_iValue;
    AkUInt32 uFirst = m_pNode->fn_710097D390();
    AkUInt16 uNumTracks = m_pNode->fn_71009771A0();
    AkInt32 iMax = 0;
    for (AkUInt32 i = 0; i < uNumTracks; ++i) {
        AkInt32 iPosition = m_pNode->fn_710097CD10(i)->fn_7100984820(uFirst + in_iValue);
        if (iPosition > iMax) {
            iMax = iPosition;
        }
    }
    return iMax;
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

void TUnk_E56738::fn_710097B7E0(void* in_pOwner, AkReal32 in_fValue) {
    TUnk_E53FC0::fn_710097B7E0(in_pOwner, in_fValue);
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
