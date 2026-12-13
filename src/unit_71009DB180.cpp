#include "unit_71009DB180.h"

TUnk_E58200::~TUnk_E58200() {
    while (m_pFirst) {
        TUnk_E58200Item* pItem = m_pFirst;
        TUnk_E58200Item* pNext = pItem->m_pNext;
        if (!pNext) {
            m_pLast = 0;
        }
        m_pFirst = pNext;
        pItem->m_pNext = 0;
        fn_710096C3B0(0, pItem);
    }
    if (m_pMgr) {
        m_pMgr->fn_71009CB560(this);
    }
}

AkUInt32 TUnk_E58200::fn_71009CB140() {
    AkUInt32 uResult = TUnk_E57C70::fn_71009CB140();
    if (uResult == 1) {
        g_pPlayingIdRegistry->fn_7100A57CE0(m_source.m_uC);
        m_pMgr->fn_71009CB540(this);
    }
    return uResult;
}

void TUnk_E58200::fn_71009DB320() {
    if (!m_bStopped) {
        m_bStopped = true;
        g_pPlayingIdRegistry->fn_7100A57D80(m_source.m_uC);
        m_pMgr = 0;
    }
}

TUnk_E57CC8* TUnk_E58200::fn_71009C9E50() {
    return m_pMgr;
}

void TUnk_E58200::fn_71009DB5A0(TUnk_9CB180List* io_pList, AkUInt32 in_uFrames) {
    if (m_bPaused) {
        return;
    }
    fn_71009CB350();
    if (in_uFrames != 0 && !m_bStopped) {
        TUnk_E58200Item* pPrev = 0;
        TUnk_E58200Item* pItem = m_pFirst;
        while (pItem) {
            if (pItem->m_uFrame >= in_uFrames) {
                pItem->m_uFrame -= in_uFrames;
                pPrev = pItem;
                pItem = pItem->m_pNext;
            } else {
                TUnk_E58200Item* pNext = pItem->m_pNext;
                if (m_pFirst == pItem) {
                    m_pFirst = pNext;
                } else {
                    pPrev->m_pNext = pNext;
                }
                if (m_pLast == pItem) {
                    m_pLast = pPrev;
                }
                fn_71009CB180(io_pList, &pItem->m_event, pItem->m_uFrame, 0, false, false);
                fn_710096C3B0(0, pItem);
                pItem = pNext;
            }
        }
    }
    fn_71009CB370();
}

bool TUnk_E58200::fn_71009DB6A0() {
    return !m_bFlag && m_iRef == 1 && !m_pFirst;
}

void TUnk_E58200::fn_71009DB6D0() {
    if (m_pMgr && !m_bPaused) {
        m_pMgr->fn_71009CC8C0(this);
    }
    m_bPaused = true;
}

void TUnk_E58200::fn_71009DB720() {
    if (m_pMgr && m_bPaused) {
        m_pMgr->fn_71009CC9E0(this);
    }
    m_bPaused = false;
}

AkUInt32 TUnk_E58200::fn_71009CACB0(AkUInt32 in_uValue) {
    return in_uValue;
}

bool TUnk_E58200::fn_71009CACE0() {
    return m_pFirst != 0;
}

AkUInt16 fn_71009DC010() { return 0x14; }
AkUInt16 fn_71009DC020() { return 0x24; }
AkUInt16 fn_71009DC030() { return 0x38; }
AkUInt16 fn_71009DC040() { return 0x18; }
AkUInt16 fn_71009DC050() { return 0x24; }
AkUInt16 fn_71009DC060() { return 0x10; }
AkUInt16 fn_71009DC070() { return 0x14; }
AkUInt16 fn_71009DC080() { return 0x10; }
AkUInt16 fn_71009DC090() { return 0xC; }
AkUInt16 fn_71009DC0A0() { return 0x40; }
AkUInt16 fn_71009DC0B0() { return 0x18; }
AkUInt16 fn_71009DC0C0() { return 0xC; }
AkUInt16 fn_71009DC0D0() { return 0x10; }
AkUInt16 fn_71009DC0E0() { return 0x14; }
AkUInt16 fn_71009DC0F0() { return 0x24; }
AkUInt16 fn_71009DC100() { return 0x10; }
AkUInt16 fn_71009DC110() { return 0x28; }

TUnk_1CA618::TUnk_1CA618()
    : m_uBufferTick(0), m_uPerformCount(0), m_iLastTick(0), m_iThisTick(0), m_uCounter(0), m_iPendingWriters(0),
      m_fFractionalBuffers(0), m_bState(false), m_handlers() {}

TUnk_1CA618::~TUnk_1CA618() {
    m_handlers.Term();
}

AKRESULT TUnk_1CA618::fn_71009DC1E0() {
    AKRESULT eResult = m_queue.Init(g_initSettings.uMsgQueueSize);
    if (eResult == AK_Success) {
        eResult = m_pending.Init();
        if (eResult == AK_Success) {
            eResult = m_pausedPending.Init();
        }
    }
    AkPerformanceCounter(&m_iLastTick);
    return eResult;
}

void TUnk_1CA618::fn_71009DC2F0() {
    AkPerformanceCounter(&m_iLastTick);
}

void TUnk_1CA618::fn_71009DEED0() {
    if (g_bOfflineRendering) {
        return;
    }
    fn_71009DCE90(false);
}

void TUnk_1CA618::fn_71009E3800() {
    if (g_initSettings.bUseAudioThread) {
        m_audioThread.fn_7100AD0150();
    } else {
        fn_7100A22850();
    }
}
