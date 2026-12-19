#include "unit_71009CCCF0.h"
#include "unit_71009C9530.h"  // TUnk_E57AD0
#include "unit_71009CF7B0.h"  // g_bInitialized, g_uParamMode
#include "unit_7100A987D0.h"  // fn_7100A99C80
#include "unit_71009DB180.h"  // g_pAudioMgr
#include "unit_71009E50F0.h"  // TUnk_E58418

TUnk_E57CE8::TUnk_E57CE8() {}

TUnk_E57CE8::~TUnk_E57CE8() {}

void TUnk_E57CE8::fn_71009CCE40() {
    if (!m_pFirstCtx)
        return;
    // Whether more contexts remain is read before the stop (the original loads the list head ahead of the call).
    bool bMore;
    do {
        // The contexts of this manager are clip contexts (slot 14 of TUnk_E57AD0's table is fn_710097B590).
        TUnk_E57AD0* pCtx = static_cast<TUnk_E57AD0*>(m_pFirstCtx);
        fn_71009CB560(pCtx);
        bMore = m_pFirstCtx != NULL;
        pCtx->fn_710097B590(-1);
    } while (bMore);
}

void TUnk_E57CE8::fn_71009CD520(TUnk_9EB7D0* in_pSlot, bool in_bReload) {
    for (TUnk_E57C70* pItem = m_pFirstCtx; pItem;) {
        TUnk_E57AD0* pCtx = static_cast<TUnk_E57AD0*>(pItem);
        pItem = pItem->m_pNextCtx;
        if (pCtx->fn_71009C9E80(in_pSlot) && (!in_bReload || !pCtx->fn_71009C9EA0())) {
            TUnk_E54098* pChild = pCtx;
            pChild->fn_710097B7C0(-1);
        }
    }
}

void TUnk_E57CE8::fn_71009CD5E0(const AkUInt8* in_pData, bool in_bReload) {
    for (TUnk_E57C70* pItem = m_pFirstCtx; pItem;) {
        TUnk_E57AD0* pCtx = static_cast<TUnk_E57AD0*>(pItem);
        pItem = pItem->m_pNextCtx;
        if (pCtx->fn_71009C9E90(in_pData) && (!in_bReload || !pCtx->fn_71009C9EA0())) {
            TUnk_E54098* pChild = pCtx;
            pChild->fn_710097B7C0(-1);
        }
    }
}

AkUInt32 TUnk_9CD6A0::fn_71009CD910() {
    return ++m_iRef;
}

AkUInt32 TUnk_9CD6A0::fn_71009CD930() {
    AkInt32 iRef = --m_iRef;
    if (iRef == 0) {
        this->~TUnk_9CD6A0();
        fn_710096C3B0(0, this);
        return 0;
    }
    return iRef;
}

TUnk_9CD990::TUnk_9CD990(TUnk_E57C70* in_pCtx, TUnk_A4BE10* in_pNode)
    : m_iRef(1), m_pVoices(0), m_pCtx(in_pCtx), m_pNode(in_pNode) {
    m_event.m_byType = 0;
    m_event.m_byChan = 0xFF;
    m_bNoteOnPending = 0;
    m_eState = 0;
    m_bHeld = 0;
    if (m_pCtx) {
        m_pCtx->fn_71009CB350();
    }
    if (m_pNode) {
        m_pNode->AddRef();
    }
}

TUnk_9CD990::~TUnk_9CD990() {
    if (m_pCtx) {
        m_pCtx->fn_71009CB370();
    }
    if (m_pNode) {
        m_pNode->Release();
    }
    if (m_pVoices) {
        m_pVoices->fn_71009CD930();
    }
}

AkUInt32 TUnk_9CD990::fn_71009CDA90() {
    AkInt32 iRef = --m_iRef;
    if (iRef == 0) {
        this->~TUnk_9CD990();
        fn_710096C3B0(0, this);
        return 0;
    }
    return iRef;
}

bool TUnk_9CD990::fn_71009CE600() {
    if (m_event.m_byType == 0x90 && m_event.m_byVelocity != 0 && m_eState == 1) {
        m_bNoteOnPending = 0;
        m_eState = 2;
        m_event.m_byType = 0x80;
        return true;
    }
    return false;
}

void TUnk_9CD990::fn_71009CE900() {
    for (TUnk_9CD6A0Voice* pLink = m_pVoices->m_pVoices; pLink; pLink = pLink->m_pNext) {
        TUnk_E5BE80* pVoice = pLink->m_pVoice;
        pVoice->m_uPendingOffset = -1;
        TUnk_CtxTransition trans;
        trans.m_iTime = 0;
        trans.m_eCurve = 4;
        pVoice->fn_7100A42E70(trans, true);
    }
}

void TUnk_9CD990::fn_71009CE960(AkUInt32 in_uOffset) {
    for (TUnk_9CD6A0Voice* pLink = m_pVoices->m_pVoices; pLink; pLink = pLink->m_pNext) {
        TUnk_CtxTransition trans;
        trans.m_iTime = 0;
        trans.m_eCurve = 4;
        pLink->m_pVoice->fn_7100A42F80(&trans);
    }
    for (AkStatePoolList<TUnk_9CD6A0PlayAction>::ListItem* pItem = m_pVoices->m_actions.m_pFirst; pItem;
         pItem = pItem->pNextItem)
        g_pAudioMgr->fn_71009E2200(pItem->Item.m_pAction);
}

void TUnk_9CD990::fn_71009CEA00(AkUInt32 in_uOffset) {
    for (TUnk_9CD6A0Voice* pLink = m_pVoices->m_pVoices; pLink; pLink = pLink->m_pNext) {
        TUnk_E5BE80* pVoice = pLink->m_pVoice;
        TUnk_CtxTransition trans;
        trans.m_iTime = 0;
        trans.m_eCurve = 4;
        pVoice->m_uSeekPosition = in_uOffset;
        pVoice->fn_7100A43020(&trans, false);
    }
    for (AkStatePoolList<TUnk_9CD6A0PlayAction>::ListItem* pItem = m_pVoices->m_actions.m_pFirst; pItem;
         pItem = pItem->pNextItem)
        g_pAudioMgr->fn_71009E30C0(pItem->Item.m_pAction);
}

TUnk_E57D08::TUnk_E57D08()
    : m_pData(NULL), m_uDataSize(0), m_uFormat(0), m_uNumTracks(0), m_uDivision(0), m_fTempo(0.0f) {
    m_track.m_bEnded = 0;
    m_pos.m_uEventIndex = 0;
    m_pos.m_uNextTick = 0;
    m_pos.m_uTick = 0;
    m_pos.m_fTickFrac = 0.0f;
    m_bHeaderRead = 0;
    m_bReady = 0;
    m_bLoop = 1;
}

TUnk_E57D08::~TUnk_E57D08() {}

AKRESULT TUnk_E57D08::fn_71009CEB40(AkUInt8* in_pData, AkUInt32 in_uSize) {
    m_bHeaderRead = 0;
    m_bReady = 0;
    if (in_pData && in_uSize) {
        m_pData = in_pData;
        m_uDataSize = in_uSize;
        if (fn_7100A0E900(m_pData, m_uDataSize)) {
            AkUInt8* pData = m_pData;
            if (!m_bHeaderRead && pData && m_uDataSize) {
                m_uFormat = 0;
                m_uNumTracks = 0;
                m_uDivision = 0;
                m_bReady = 0;
                m_bHeaderRead = 1;
                m_uDivision = (AkUInt16)((pData[0] << 8) | pData[1]);
                if (m_uDivision) {
                    memcpy(&m_fTempo, pData + 2, sizeof(m_fTempo));
                    m_bReady = m_fTempo >= 0.0f && m_fTempo < 10000.0f;
                    if (m_bReady) {
                        m_track.m_bEnded = 0;
                        m_track.m_byRunningStatus = 0;
                        m_track.m_uDelta = 0;
                        m_track.m_pEnd = pData + m_uDataSize;
                        m_track.m_pCursor = NULL;
                        m_track.m_pStart = pData + 6;
                        UpdateTickDurations();
                    }
                }
            }
            if (m_bReady)
                m_bReady = fn_71009CECB0();
        }
    }
    if (!m_bReady) {
        m_pData = NULL;
        m_uDataSize = 0;
        return AK_Fail;
    }
    return AK_Success;
}

bool TUnk_E57D08::fn_71009CECB0() {
    bool bOk = m_track.Rewind();
    m_pos.m_uEventIndex = 0;
    m_pos.m_uNextTick = m_track.m_uDelta;
    m_pos.m_uTick = 0;
    m_pos.m_fTickFrac = 0.0f;
    return bOk;
}

void TUnk_E57D08::fn_71009CEEC0(float in_fTempo) {
    if (in_fTempo != 0.0f)
        m_fTempo = in_fTempo;
    UpdateTickDurations();
}

void TUnk_E57D08::fn_71009CEF10(bool in_bLoop) {
    m_bLoop = in_bLoop;
}

AkUInt32 TUnk_E57D08::fn_71009CEF40(float in_fElapsedMs) {
    if (!m_bReady)
        return 2;
    fn_71009CECB0();
    float fTicks = m_fTicksPerMs * in_fElapsedMs + m_pos.m_fTickFrac;
    float fWholeTicks = floorf(fTicks);
    m_pos.m_fTickFrac = fTicks - fWholeTicks;
    m_pos.m_uTick = m_pos.m_uTick + (AkUInt32)fWholeTicks;
    while (IsPlaying()) {
        if (m_pos.m_uNextTick >= m_pos.m_uTick)
            return 1;
        fn_71009CF020();
    }
    return 2;
}

void TUnk_E57D08::fn_71009CF370() {
    fn_71009CECB0();
}

void TUnk_E57D08::fn_71009CF380(TUnk_E57D08Position& out_pos) const {
    out_pos.m_uTick = m_pos.m_uTick;
    out_pos.m_fTickFrac = m_pos.m_fTickFrac;
    out_pos.m_uEventIndex = m_pos.m_uEventIndex;
    out_pos.m_uNextTick = m_pos.m_uNextTick;
}

void TUnk_E57D08::fn_71009CF3C0(const TUnk_E57D08Position& in_pos) {
    fn_71009CECB0();
    for (AkUInt32 i = 0; i < in_pos.m_uEventIndex; ++i)
        fn_71009CF020();
    m_pos.m_uNextTick = in_pos.m_uNextTick;
    m_pos.m_uTick = in_pos.m_uTick;
    m_pos.m_fTickFrac = in_pos.m_fTickFrac;
}


bool fn_71009CF670() {
    return g_bInitialized;
}

void fn_71009CF680(AkUInt32 in_uMode) {
    if (g_uParamMode != in_uMode)
        fn_7100A99C80();
    g_uParamMode = in_uMode;
}
