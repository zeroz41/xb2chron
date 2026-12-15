#include "unit_71009743E0.h"
#include "unit_7100972DB0.h"
#include "unit_7100979E10.h"

// Wwise (Audiokinetic) 2024.1 interactive music: the music context (TUnk_E53FC0) and two small helper classes. No
// symbols, RTTI or donor: names are placeholders.

TUnk_E53FA0::~TUnk_E53FA0() {}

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

void TUnk_E53FC0::fn_710097B7E0(AkUInt64 in_uKey, AkReal32 in_fValue) {
    for (TUnk_E54098* pChild = m_pFirstChild; pChild; pChild = pChild->m_pNextSibling) {
        pChild->fn_710097B7E0(in_uKey, in_fValue);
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
