#include "unit_71009DB180.h"
#include "unit_71009E50F0.h"  // TUnk_E58418 (the play-and-continue action)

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

bool TUnk_9D43F0::fn_71009DB790() {
    for (AkUInt32 i = 0; i < 13; ++i) {
        if (!m_items[i].m_list.fn_71009DBE60(11)) {
            return false;
        }
    }
    return true;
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
    : m_uBufferTick(0), m_uPerformCount(0), m_iLastTick(0), m_iThisTick(0), m_uCallsWithoutBuffers(0), m_iPendingWriters(0),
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

// The pending action of type 0x503 is a TUnk_E58418 (its table's slot 12); both pending lists hand it the fade back.
static inline void continuePlayAction(TUnk_E58508* in_pAction, TUnk_ContinueItem* in_pFadeBack) {
    if (in_pAction->m_eActionType == 0x503) {
        static_cast<TUnk_E58418*>(in_pAction)->fn_71009E52E0(in_pFadeBack);
    }
}

void TUnk_1CA618::fn_71009E36E0(TUnk_ContinueItem* in_pFadeBack) {
    for (TUnk_1CA618PendingItem* pItem = m_pending.m_pFirst; pItem; pItem = pItem->m_pNext) {
        continuePlayAction(pItem->m_pPending->m_pAction, in_pFadeBack);
    }
    for (TUnk_1CA618PendingItem* pItem = m_pausedPending.m_pFirst; pItem; pItem = pItem->m_pNext) {
        continuePlayAction(pItem->m_pPending->m_pAction, in_pFadeBack);
    }
}

AKRESULT TUnk_1CA618::fn_71009E3770() {
    fn_7100A40360(true, false);
    AKRESULT eResult;
    {
        TUnk_A1F540 lock;
        if (g_initSettings.bUseAudioThread) {
            eResult = m_audioThread.fn_7100AD0070();
        } else {
            fn_7100A22840();
            eResult = AK_Success;
        }
    }
    fn_71009DCA00(false, false);
    return eResult;
}

void TUnk_1CA618::fn_71009E3800() {
    if (g_initSettings.bUseAudioThread) {
        m_audioThread.fn_7100AD0150();
    } else {
        fn_7100A22850();
    }
}

AkActionPending::~AkActionPending() {
    if (m_pGameObj) {
        m_pGameObj->release();
    }
}

AkUInt64 AkActionPending::fn_71009E3960() {
    if (m_pGameObj) {
        return m_pGameObj->m_id;
    }
    return (AkUInt64)-1;
}

void TUnk_E58418::fn_71009E5960(TUnk_HistArray& out_rHistArray) {
    out_rHistArray = m_playHistory.m_histArray;
}

void TUnk_1CA618::fn_71009E3E90(const TUnk_A22960* in_pSettings) {
    TUnk_1CA618Msg* pItem = g_pAudioMgr->fn_71009DCB40(55, sizeof(AkUInt32) + sizeof(TUnk_A22960));
    pItem->outputSettings.settings = *in_pSettings;
    FinishQueueWrite();
}

// Inlined into the BeginPerform job only (no copy of its own).
inline AkJobResult TUnk_1CA618::BeginPerform(bool in_bFlag) {
    if (in_bFlag) {
        m_frame.m_uNumBuffers = 0;
        m_frame.m_iNumDone = 0;
        m_frame.m_bRender = false;
    } else {
        AkInt32 iNumBuffers = fn_71009DED20();
        m_frame.m_uNumBuffers = iNumBuffers;
        m_frame.m_iNumDone = 0;
        m_frame.m_bRender = iNumBuffers > 0;
    }
    if (m_frame.m_bRender) {
        if (m_iLastTick < m_iThisTick) {
            m_iLastTick = m_iThisTick;
        }
        m_uCallsWithoutBuffers = 0;
    } else if (++m_uCallsWithoutBuffers > g_initSettings.uMaxHardwareTimeoutMs / g_iAudioWaitTimeMs) {
        bool bOutputLive = g_uOutputState != 2 || g_bOutputSignaled;
        if (bOutputLive && (m_iThisTick - m_iLastTick) / g_fFreqRatio > g_initSettings.uMaxHardwareTimeoutMs) {
            // The hardware timed out: reset the output and start counting again.
            fn_7100A40360(true, true);
            AkPerformanceCounter(&m_iLastTick);
            m_uCallsWithoutBuffers = 0;
        }
    }
    return fn_71009DEEF0();
}

void TUnk_1CA618::fn_71009DCE90(bool in_bFlag) {
    fn_7100A1F520();
    AkJobResult()
        .AkMakeJobAfter(
            [pMgr = this] {
                fn_7100A1F4B0();
                AkPerformanceCounter(&pMgr->m_iThisTick);
                AkJobResult result = fn_71009D1060(2);
                fn_7100A1F4F0();
                return result;
            },
            "CAkAudioMgr::PerformPrologue")
        .AkMakeJobAfter(
            [pMgr = this, in_bFlag] {
                fn_7100A1F4B0();
                AkJobResult result = pMgr->BeginPerform(in_bFlag);
                fn_7100A1F4F0();
                return result;
            },
            "CAkAudioMgr::BeginPerform")
        .AkMakeJobAfter(
            [] {
                fn_7100A1F4B0();
                AkJobResult result = fn_71009D1060(0x40);
                fn_7100A1F4F0();
                return result;
            },
            "CAkAudioMgr::EndPerform")
        .AkMakeJobAfter(
            [pMgr = this] {
                fn_7100A1F4B0();
                pMgr->m_frame = TUnk_1CA618Frame();
                AkJobResult result;
                fn_7100A1F4F0();
                return result;
            },
            "CAkAudioMgr::PerformEpilogue")
        .fn_7100A219C0();
    fn_7100A1F530();
}

// Inlined into the ProcessMsgQueue job only (no copy of its own).
inline AkJobResult TUnk_1CA618::ProcessMsgQueue() {
    bool bRecount = false;
    bool bProcessed = fn_71009DD060(false, &bRecount);
    if (bRecount || g_uOutputRequestsSeen != g_uOutputRequests) {
        m_frame.m_uNumBuffers = fn_71009DED20();
    }
    bool bPending = fn_71009E1020();
    if (bProcessed || bPending) {
        m_bState = true;
    } else if (!m_bState) {
        return AkJobResult(1);
    }
    if (m_frame.m_uNumBuffers != 0) {
        return fn_71009D1060(8);
    }
    return AkJobResult(1);
}

// Inlined into the ProcessPlayCmds job only (no copy of its own). Static on a pointer: the original loads
// m_frame.m_uNumBuffers only after testing m_bState (a member's this would let the load move up).
inline AkJobResult TUnk_1CA618::ProcessPlayCmds(TUnk_1CA618* in_pMgr) {
    if (in_pMgr->m_bState && in_pMgr->m_frame.m_uNumBuffers != 0) {
        fn_71009D4E80();
        g_pObjectRegistry->fn_7100A69DC0();
        in_pMgr->m_bState = false;
    }
    fn_7100A9C300();
    if (g_bVoiceCmdQueueFull) {
        fn_7100A22000();
    }
    if (in_pMgr->m_frame.m_uNumBuffers != 0 &&
        (g_bOfflineRendering || in_pMgr->m_frame.m_iNumDone <= g_platformInitSettings.uMaxBuffersPerPerform)) {
        return in_pMgr->fn_71009DF040();
    }
    return AkJobResult(1);
}

// Inlined into the EndPerformIteration job only (no copy of its own).
inline AkJobResult TUnk_1CA618::EndPerformIteration() {
    ++m_frame.m_iNumDone;
    --m_frame.m_uNumBuffers;
    fn_710096CC40(0);
    ++m_uBufferTick;
    return fn_71009DEEF0();
}

AkJobResult TUnk_1CA618::fn_71009DEEF0() {
    return AkJobResult()
        .AkMakeJobAfter(
            [pMgr = this] {
                fn_7100A1F4B0();
                AkJobResult result = pMgr->m_frame.m_uNumBuffers != 0 ? fn_71009D1060(4) : AkJobResult(1);
                fn_7100A1F4F0();
                return result;
            },
            "CAkAudioMgr::BeginPerformIteration")
        .AkMakeJobAfter(
            [pMgr = this] {
                fn_7100A1F4B0();
                AkJobResult result = pMgr->ProcessMsgQueue();
                fn_7100A1F4F0();
                return result;
            },
            "CAkAudioMgr::ProcessMsgQueue")
        .AkMakeJobAfter(
            [pMgr = this] {
                fn_7100A1F4B0();
                AkJobResult result = ProcessPlayCmds(pMgr);
                fn_7100A1F4F0();
                return result;
            },
            "CAkAudioMgr::ProcessPlayCmds");
}

AkJobResult TUnk_1CA618::fn_71009DF040() {
    fn_710096C8C0(0);
    fn_710096A0E0();
    return fn_71009D1060(0x10)
        .AkMakeJobAfter(
            [pMgr = this] {
                fn_7100A1F4B0();
                AkUInt32 uBufferTick = pMgr->m_uBufferTick;
                g_pTransitionManager->fn_7100A92350(uBufferTick + 1);
                g_pTickedArray->fn_7100A563C0(uBufferTick + 1);
                fn_7100A21FD0();
                g_pRenderHook->fn_7100A34B80();
                AkJobResult result = fn_7100AD04E0();
                fn_7100A1F4F0();
                return result;
            },
            "CAkAudioMgr::ProcessAllCommands")
        .AkMakeJobAfter(
            [] {
                fn_7100A1F4B0();
                fn_7100A040C0();
                TUnk_1CBA30::fn_7100A929A0();
                TUnk_1CBA30::fn_7100A947E0();
                g_pRenderHook->fn_7100A34BA0();
                AkJobResult result = fn_71009D1060(0x20);
                fn_7100A1F4F0();
                return result;
            },
            "CAkAudioMgr::EndRender")
        .AkMakeJobAfter(
            [pMgr = this] {
                fn_7100A1F4B0();
                AkJobResult result = pMgr->EndPerformIteration();
                fn_7100A1F4F0();
                return result;
            },
            "CAkAudioMgr::EndPerformIteration");
}
