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

void TUnk_ChainItem::fn_7100971400(AkInt64 in_iTime, AkUInt32 in_uFrames, bool in_bFlag, AkReal32 in_fSpeed) {
    AkInt64 iTime = in_iTime - m_iTime;
    AkInt64 iEnd = iTime + in_uFrames;
    if (m_pCtx) {
        if (m_bStartPending) {
            if (m_iStartOffset >= (AkInt32)iTime && m_iStartOffset < iEnd) {
                if (in_bFlag) {
                    m_bBlocking = 1;
                } else {
                    m_pCtx->fn_7100973D70(&m_startFade);
                }
                m_bStartPending = 0;
            }
        } else if (in_bFlag && !m_bBlocking && (m_pCtx->state() & 1)) {
            AkInt32 iLate = (AkInt32)iTime - m_pCtx->m_iEndOffset;
            TUnk_CtxTransition trans;
            trans.m_iTime = SamplesToMs(iLate > 0 ? iLate : 0);
            trans.m_eCurve = 4;
            m_pCtx->fn_7100973EC0(&trans, -1);
            m_bBlocking = 1;
        }
        if (m_bStopPending && m_iStopOffset >= (AkInt32)iTime && m_iStopOffset < iEnd) {
            m_pCtx->fn_7100973EC0(&m_stopTransition, m_iStopOffset - (AkInt32)iTime);
            m_bStopPending = 0;
        }
        if (m_pCtx && (m_pCtx->state() & 3) && !m_pCtx->isPaused()) {
            m_pCtx->fn_710098BC40((AkInt32)iTime, in_uFrames, in_fSpeed);
        }
    }
    TUnk_ChainCmd* pPrev = 0;
    TUnk_ChainCmd* pCmd = m_pFirstCmd;
    while (pCmd) {
        if (iEnd > pCmd->m_iTime) {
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
        } else {
            pPrev = pCmd;
            pCmd = pCmd->m_pNext;
        }
    }
}

AKRESULT TUnk_ChainItem::fn_7100971620(AkInt32 in_iPosition, AkReal32 in_fSpeed, TUnk_A56450::SegmentInfo* out_pInfo) {
    if (m_pCtx) {
        TUnk_E551D8* pNode = m_pCtx->m_pNode;
        out_pInfo->iPreEntryDuration = SamplesToMs(pNode->fn_710097D390());
        out_pInfo->iActiveDuration = SamplesToMs(pNode->fn_710097D3C0());
        out_pInfo->iPostExitDuration = SamplesToMs(pNode->fn_710097D3A0());
        out_pInfo->iCurrentPosition = SamplesToMs(in_iPosition);
        AkInt32 iLookAhead = m_pCtx->m_iEndOffset - in_iPosition;
        out_pInfo->iRemainingLookAheadTime = iLookAhead > 0 ? SamplesToMs(iLookAhead) : 0;
        const TUnk_NodeTiming* pTiming = pNode->fn_7100974E80();
        AkReal32 fInvRate = 1.0f / ((AkReal32)g_uSampleRate * in_fSpeed);
        out_pInfo->fBarDuration = fInvRate * pTiming->m_uBarSamples;
        out_pInfo->fBeatDuration = fInvRate * pTiming->m_uBeatSamples;
        out_pInfo->fGridDuration = fInvRate * pTiming->m_uGridSamples;
        out_pInfo->fGridOffset = fInvRate * pTiming->m_uGridOffsetSamples;
    } else {
        out_pInfo->iCurrentPosition = 0;
        out_pInfo->iPreEntryDuration = 0;
        out_pInfo->iActiveDuration = 0;
        out_pInfo->iPostExitDuration = 0;
        out_pInfo->iRemainingLookAheadTime = 0;
        out_pInfo->fBeatDuration = 0;
        out_pInfo->fBarDuration = 0;
        out_pInfo->fGridDuration = 0;
        out_pInfo->fGridOffset = 0;
    }
    return AK_Success;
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

void TUnk_ChainItem::fn_71009719A0(AkInt32 in_iOffset, AkInt32 in_iValue) {
    AkInt32 iShift = 0;
    if (m_pCtx) {
        iShift = m_pCtx->fn_710098BF20(in_iValue) + (in_iOffset - in_iValue);
    }
    m_iStartOffset = in_iOffset - iShift;
    m_startFade.m_iTime = 0;
    m_bStartPending = 1;
}

void TUnk_ChainItem::fn_7100971A00(AkInt32 in_iTime, AkUInt32 in_eCurve, AkInt32 in_iOffset) {
    m_startFade.m_iTime = in_iTime;
    m_startFade.m_eCurve = in_eCurve;
    m_startFade.m_iOffset = in_iOffset;
    m_bStartPending = 1;
}

void TUnk_ChainItem::fn_7100971A20(AkInt32 in_iTime, AkUInt32 in_eCurve, AkInt32 in_iOffset) {
    m_stopTransition.m_iTime = in_iTime;
    if (in_iOffset < m_iStartOffset) {
        m_stopTransition.m_iTime = SamplesToMs(in_iOffset - m_iStartOffset) + in_iTime;
        in_iOffset = m_iStartOffset;
    }
    m_stopTransition.m_eCurve = in_eCurve;
    m_iStopOffset = in_iOffset;
    m_bStopPending = 1;
}

void TUnk_ChainItem::fn_7100971AA0(bool in_bFlag) {
    if (m_stopTransition.m_iTime != 0 || !m_pCtx) {
        return;
    }
    TUnk_E551D8* pNode = m_pCtx->m_pNode;
    AkInt32 iOffset = pNode->fn_710097D3C0();
    if (in_bFlag) {
        iOffset += pNode->fn_710097D3A0();
    }
    m_iStopOffset = iOffset;
}

void TUnk_ChainItem::fn_7100971B20(AkInt64 in_iTime) {
    if (m_pCtx && (m_pCtx->state() & 1) && !m_bBlocking) {
        AkInt32 iLate = (AkInt32)(in_iTime - m_iTime) - m_pCtx->m_iEndOffset;
        TUnk_CtxTransition trans;
        trans.m_iTime = SamplesToMs(iLate > 0 ? iLate : 0);
        trans.m_eCurve = 4;
        m_pCtx->fn_7100973EC0(&trans, -1);
        m_bBlocking = 1;
    } else {
        fn_7100971820();
    }
}
