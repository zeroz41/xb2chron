#include "unit_7100971350.h"

// Wwise (Audiokinetic) 2024.1 interactive music: the chain item (TUnk_ChainItem; lead, inferred: the SDK's scheduled
// item of a segment chain). No symbols, RTTI or donor: names are placeholders.

TUnk_ChainItem::TUnk_ChainItem(AkInt64 in_iTime, TUnk_E56738* in_pCtx)
    : m_pNext(0), m_iTime(in_iTime), m_pFirstCmd(0), m_pCtx(in_pCtx) {
    if (m_pCtx) {
        m_pCtx->AddRef();
    }
    m_iStartOffset = 0;
    m_startFade.m_iTime = 0;
    m_iStopOffset = 0;
    m_stopTransition.m_iTime = 0;
    m_stopTransition.m_eCurve = 4;
    m_bStartPending = 0;
    m_bStopPending = 0;
    m_bBlocking = 0;
    if (m_pCtx) {
        m_pCtx->m_pItem = this;
        m_uNodeValue = m_pCtx->m_pNode->m_key;
    } else {
        m_uNodeValue = 0;
    }
}

TUnk_ChainItem::~TUnk_ChainItem() {
    m_pFirstCmd = 0;
    if (m_pCtx) {
        m_pCtx->fn_7100973740();
        m_pCtx = 0;
    }
}

void TUnk_ChainItem::fn_7100971820() {
    m_bStartPending = 0;
    m_bStopPending = 0;
    // Every command goes, so the erase's predecessor stays null (the list's erase is inline, as in fn_7100971900).
    TUnk_ChainCmd* pPrev = 0;
    TUnk_ChainCmd* pCmd = m_pFirstCmd;
    while (pCmd) {
        if (pCmd->m_eKind == 1) {
            fn_7100970C80(static_cast<TUnk_ChainCmd1*>(pCmd)->m_pKey);
        }
        TUnk_ChainCmd* pNext = pCmd->m_pNext;
        if (m_pFirstCmd == pCmd) {
            m_pFirstCmd = pNext;
        } else {
            pPrev->m_pNext = pNext;
        }
        AkDelete(0, pCmd);
        pCmd = pNext;
    }
    if (m_pCtx) {
        m_pCtx->m_pItem = 0;
        TUnk_E56738* pCtx = m_pCtx;
        m_pCtx = 0;
        if (pCtx) {
            pCtx->fn_7100973740();
        }
    }
}

void TUnk_ChainItem::fn_7100971900() {
    TUnk_ChainCmd* pPrev = 0;
    TUnk_ChainCmd* pCmd = m_pFirstCmd;
    while (pCmd) {
        if (pCmd->m_eKind == 1) {
            fn_7100970C80(static_cast<TUnk_ChainCmd1*>(pCmd)->m_pKey);
            TUnk_ChainCmd* pNext = pCmd->m_pNext;
            if (m_pFirstCmd == pCmd) {
                m_pFirstCmd = pNext;
            } else {
                pPrev->m_pNext = pNext;
            }
            AkDelete(0, pCmd);
            pCmd = pNext;
        } else {
            pPrev = pCmd;
            pCmd = pCmd->m_pNext;
        }
    }
}

void TUnk_ChainItem::fn_7100971A00(AkInt32 in_iTime, AkUInt32 in_eCurve, AkInt32 in_iOffset) {
    m_startFade.m_iTime = in_iTime;
    m_startFade.m_eCurve = in_eCurve;
    m_startFade.m_iOffset = in_iOffset;
    m_bStartPending = 1;
}
