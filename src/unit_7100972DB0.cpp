#include "unit_71009743E0.h"
#include "unit_7100971C80.h"
#include "unit_7100972DB0.h"
#include "unit_7100979E10.h"

// Wwise (Audiokinetic) 2024.1 interactive music: the music context (TUnk_E53FC0) and two small helper classes. No
// symbols, RTTI or donor: names are placeholders.

AKRESULT TUnk_971F40::fn_7100972DB0(TUnk_989F50* in_pWindow, TUnk_E54930* in_pCtx, const AkNodeListEntry* in_pEntry,
                                    AkInt64 in_iTime, AkInt32 in_iStartOffset, bool in_bLookAhead) {
    TUnk_SeqItem* pItem = AkNew(0, TUnk_SeqItem());
    if (!pItem) {
        return AK_Fail;
    }
    TUnk_E53F80* pCmd = AkNew(0, TUnk_E53F80());
    if (!pCmd) {
        pItem->release();
        return AK_Fail;
    }
    pItem->m_triggerID = in_pEntry->m_uKey;
    pItem->m_uNodeId = in_pEntry->m_uNodeId;
    pItem->m_iTime = in_iTime;
    pItem->m_uDuration = (AkInt64)in_pEntry->m_iDontRepeatTime * g_uSampleRate / 1000;
    pItem->m_iStartOffset = in_iStartOffset;
    if (in_pCtx) {
        in_pCtx->m_uOffset = in_iTime;
        in_pCtx->AddRef();
        TUnk_E54930* pOld = pItem->m_pCtx;
        pItem->m_pCtx = in_pCtx;
        if (pOld) {
            pOld->fn_7100973740();
        }
        TUnk_E551D8* pNode = in_pCtx->fn_7100978760(0);
        pItem->m_iStopOffset = pNode ? pNode->fn_710097D3C0() + pNode->fn_710097D3A0() : 0;
    }
    pItem->m_bLookAhead = in_bLookAhead ? in_pEntry->m_uNumSegmentLookAhead != 0 : false;
    m_items.AddFirst(pItem);
    pCmd->m_iTime = in_pWindow->m_iter.fn_710098AD40(in_iTime - in_pWindow->fn_710098AC20(0));
    ++pItem->m_uRefCount;
    TUnk_SeqItem* pOldItem = pCmd->m_pItem;
    pCmd->m_pItem = pItem;
    if (pOldItem) {
        pOldItem->release();
    }
    TUnk_ChainItem* pChainItem = in_pWindow->m_iter.m_pItem;
    if (pChainItem->m_pFirstCmd) {
        pCmd->m_pNext = pChainItem->m_pFirstCmd;
        pChainItem->m_pFirstCmd = pCmd;
    } else {
        pChainItem->m_pFirstCmd = pCmd;
        pCmd->m_pNext = 0;
    }
    return AK_Success;
}

AKRESULT TUnk_971F40::fn_7100973320(TUnk_970C80Key* in_pKey, AkUInt32 in_uSkip, AkInt64 in_iTime) {
    TUnk_989F50 window(m_pOwner, false);
    if (!window.m_iter.m_pItem) {
        return AK_Fail;
    }
    for (; in_uSkip != 0; --in_uSkip) {
        m_pOwner->fn_710098B2E0(&window, false);
    }
    TUnk_E53FA0* pCmd = AkNew(0, TUnk_E53FA0());
    if (!pCmd) {
        return AK_Fail;
    }
    pCmd->m_iTime = window.m_iter.fn_710098AD40(in_iTime - window.fn_710098AC20(0));
    pCmd->m_pKey = in_pKey;
    TUnk_ChainItem* pItem = window.m_iter.m_pItem;
    if (pItem->m_pFirstCmd) {
        pCmd->m_pNext = pItem->m_pFirstCmd;
        pItem->m_pFirstCmd = pCmd;
    } else {
        pItem->m_pFirstCmd = pCmd;
        pCmd->m_pNext = 0;
    }
    return AK_Success;
}

TUnk_E53FC0::TUnk_E53FC0(TUnk_E53FC0* in_pParent)
    : TUnk_E54098(in_pParent), m_pFirstChild(0), m_pStopTransition(0), m_pPauseTransition(0), m_uCount(0),
      m_fStopValue(0), m_fPauseValue(1.0f), m_uMinTime(0xFFFFFFFF), m_uPauseCount(0), m_uState(0), m_bPaused(0) {}

TUnk_E53FC0::~TUnk_E53FC0() {
    if (m_pStopTransition) {
        g_pTransitionManager->fn_7100A91EC0(m_pStopTransition, this);
    }
    if (m_pPauseTransition) {
        g_pTransitionManager->fn_7100A91EC0(m_pPauseTransition, this);
    }
    m_pFirstChild = 0;
}

void TUnk_E53FC0::fn_7100973680() {
    if (m_pParent) {
        fn_7100974420();
    }
}

void TUnk_E53FC0::fn_7100973690(TUnk_E54098* in_pChild) {
    if (m_pFirstChild) {
        in_pChild->m_pNextSibling = m_pFirstChild;
        m_pFirstChild = in_pChild;
    } else {
        m_pFirstChild = in_pChild;
        in_pChild->m_pNextSibling = 0;
    }
    ++m_uCount;
}

// Slot 12: a transition's value for a target (0x1000000 start / 0x2000000 stop, 0x4000000 pause / 0x8000000 resume).
// The stop and pause fades end in slot 2 (time -1) and slot 3. Inferred: the SDK's CAkMusicCtx::TransUpdateValue.
void TUnk_E53FC0::fn_7100A43E80(AkInt64 in_eTarget, AkReal32 in_fValue, bool in_bTerminated) {
    bool bFadeOut = false;
    switch ((AkInt32)in_eTarget) {
    case 0x2000000:
        bFadeOut = true;
    case 0x1000000:
        m_fStopValue = in_fValue;
        fn_710097B7E0(&m_fStopValue, in_fValue);
        if (in_bTerminated) {
            m_pStopTransition = 0;
            if (bFadeOut) {
                fn_710097B590(0xFFFFFFFF);
            }
        }
        break;
    case 0x4000000:
        bFadeOut = true;
    case 0x8000000:
        m_fPauseValue = in_fValue;
        fn_710097B7E0(&m_fPauseValue, in_fValue);
        if (in_bTerminated) {
            m_pPauseTransition = 0;
            if (bFadeOut) {
                fn_710097B6B0();
            }
        }
        break;
    }
}

void TUnk_E53FC0::fn_71009736E0(TUnk_E54098* in_pChild) {
    TUnk_E54098* pPrev = 0;
    TUnk_E54098* pItem = m_pFirstChild;
    while (pItem && pItem != in_pChild) {
        pPrev = pItem;
        pItem = pItem->m_pNextSibling;
    }
    if (pItem) {
        TUnk_E54098* pNext = pItem->m_pNextSibling;
        if (m_pFirstChild == pItem) {
            m_pFirstChild = pNext;
        } else {
            pPrev->m_pNextSibling = pNext;
        }
        fn_7100973740();
    }
}

// The last release unlinks the context from its parent (releasing the parent) or, at the root, from the engine,
// then destroys it (inferred: the SDK's CAkMusicCtx::Release).
void TUnk_E53FC0::fn_7100973740() {
    if (--m_uCount == 0) {
        if (m_pParent) {
            m_pParent->fn_71009736E0(this);
            m_pParent = 0;
        } else {
            // Only root contexts (matrix-aware ones) are in the engine's list.
            fn_7100970B40(static_cast<TUnk_E54930*>(this));
        }
        this->~TUnk_E53FC0();
        fn_710096C3B0(0, this);
    }
}

// Slot 2: stops the children and the context at in_uTime (the earliest time given wins; 0 or a context that is not
// playing stops now through slot 15, a playing one goes to state 2). Inferred: the SDK's CAkMusicCtx::_Stop.
void TUnk_E53FC0::fn_710097B590(AkUInt32 in_uTime) {
    AddRef();
    for (TUnk_E54098* pChild = m_pFirstChild; pChild; pChild = pChild->m_pNextSibling) {
        pChild->fn_710097B780();
        pChild->fn_710097B590(in_uTime);
    }
    TUnk_E54098* pChild = m_pFirstChild;
    while (pChild) {
        TUnk_E54098* pNext = pChild->m_pNextSibling;
        pChild->fn_710097B7A0();
        pChild = pNext;
    }
    if (in_uTime < m_uMinTime) {
        m_uMinTime = in_uTime;
    }
    if (m_uMinTime == 0 || m_uState == 0 || m_bPaused) {
        fn_7100973B40();
    } else if (m_uState <= 2) {
        m_uState = 2;
    }
    fn_7100973740();
}

void TUnk_E53FC0::fn_71009739F0() {
    m_uState = 1;
}

void TUnk_E53FC0::fn_7100973B40() {
    m_uState = 4;
}

void TUnk_E53FC0::fn_710097B6B0() {
    for (TUnk_E54098* pChild = m_pFirstChild; pChild; pChild = pChild->m_pNextSibling) {
        pChild->fn_710097B6B0();
    }
    m_bPaused = 1;
    if (m_pStopTransition) {
        g_pTransitionManager->fn_7100A91F40(m_pStopTransition);
    }
}

void TUnk_E53FC0::fn_710097B6E0() {
    for (TUnk_E54098* pChild = m_pFirstChild; pChild; pChild = pChild->m_pNextSibling) {
        pChild->fn_710097B6E0();
    }
    m_bPaused = 0;
    if (m_pStopTransition) {
        g_pTransitionManager->fn_7100A91F70(m_pStopTransition);
    }
}

void TUnk_E53FC0::fn_710097BC70() {
    ++m_uCount;
    TUnk_E54098* pChild = m_pFirstChild;
    while (pChild) {
        TUnk_E54098* pNext = pChild->m_pNextSibling;
        pChild->fn_710097BC70();
        pChild = pNext;
    }
    if (m_uState & 2) {
        fn_7100973B40();
    }
    fn_7100973740();
}

void TUnk_E53FC0::fn_7100973CE0() {
    ++m_uCount;
    TUnk_E54098* pChild = m_pFirstChild;
    while (pChild) {
        TUnk_E54098* pNext = pChild->m_pNextSibling;
        pChild->fn_710097BC70();
        pChild = pNext;
    }
    if (m_uState & 2) {
        fn_7100973B40();
    }
    fn_7100973740();
}

void TUnk_E53FC0::fn_7100973D70(TUnk_CtxFade* in_pFade) {
    if (m_uState & 0xE) {
        return;
    }
    if (m_pStopTransition) {
        g_pTransitionManager->fn_7100A91FA0(m_pStopTransition, 0x1000000, 1.0f, in_pFade->m_iTime, in_pFade->m_eCurve,
                                            0);
    } else if (in_pFade->m_iTime > 0) {
        TUnk_A919A0Params params(this, 0x1000000, 0.0f, 1.0f, in_pFade->m_iTime, in_pFade->m_eCurve, 29,
                                 false, true, false);
        m_pStopTransition = g_pTransitionManager->fn_7100A919A0(params, 0);
        if (!m_pStopTransition) {
            fn_7100A43E80(params.m_eTarget, params.m_fTargetValue, true);
        } else if (in_pFade->m_iOffset) {
            // The offset in frames moves the transition's start (not before tick 0).
            AkInt32 iFrames = in_pFade->m_iOffset / (AkUInt16)g_uNumSamplesPerFrame;
            if (iFrames < 0 && m_pStopTransition->m_uStartTick <= (AkUInt32)-iFrames) {
                m_pStopTransition->m_uStartTick = 0;
            } else {
                m_pStopTransition->m_uStartTick += iFrames;
            }
        }
    }
    fn_71009739F0();
}

void TUnk_E53FC0::fn_710097B780() {
    ++m_uCount;
}

void TUnk_E53FC0::fn_710097B7A0() {
    fn_7100973740();
}

void TUnk_E53FC0::fn_7100974030() {
    fn_710097B590(0);
}

void TUnk_E53FC0::fn_7100974040(TUnk_CtxTransition* in_pTrans) {
    if (m_uPauseCount++ != 0) {
        return;
    }
    if (m_pPauseTransition) {
        g_pTransitionManager->fn_7100A91FA0(m_pPauseTransition, 0x4000000, 0.0f, in_pTrans->m_iTime, in_pTrans->m_eCurve,
                                            0);
    } else {
        TUnk_A919A0Params params(this, 0x4000000, 1.0f, 0.0f, in_pTrans->m_iTime, in_pTrans->m_eCurve, 29,
                                 false, true, false);
        m_pPauseTransition = g_pTransitionManager->fn_7100A919A0(params, 0);
        if (!m_pPauseTransition) {
            fn_7100A43E80(params.m_eTarget, params.m_fTargetValue, true);
        }
    }
}

void TUnk_E53FC0::fn_7100974260(AkUInt32 in_paramID, AkReal32 in_fValue) {
    fn_710097B8A0(in_paramID, in_fValue);
}

void TUnk_E53FC0::fn_7100974270() {
    fn_710097BC80();
}

void TUnk_E53FC0::fn_7100974280() {}

bool TUnk_E53FC0::fn_71009742A0() const {
    return m_pStopTransition && m_pStopTransition->fn_7100A90F80();
}

void TUnk_E53FC0::fn_710097B7E0(void* in_pOwner, AkReal32 in_fValue) {
    for (TUnk_E54098* pChild = m_pFirstChild; pChild; pChild = pChild->m_pNextSibling) {
        pChild->fn_710097B7E0(in_pOwner, in_fValue);
    }
}

void TUnk_E53FC0::fn_710097B8A0(AkUInt32 in_paramID, AkReal32 in_fValue) {
    TUnk_E54098* pChild = m_pFirstChild;
    while (pChild) {
        TUnk_E54098* pNext = pChild->m_pNextSibling;
        pChild->fn_710097B8A0(in_paramID, in_fValue);
        pChild = pNext;
    }
}

void TUnk_E53FC0::fn_710097BC80() {
    TUnk_E54098* pChild = m_pFirstChild;
    while (pChild) {
        TUnk_E54098* pNext = pChild->m_pNextSibling;
        pChild->fn_710097BC80();
        pChild = pNext;
    }
}

void TUnk_E53FC0::fn_710097B7C0(AkUInt32 in_uTime) {}
