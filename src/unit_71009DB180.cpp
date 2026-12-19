#include "unit_71009DB180.h"
#include "classes/TUnk_1CA628.h"  // g_pObjectRegistry's class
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
    : m_uBufferTick(0), m_iPerformCount(0), m_iLastTick(0), m_iThisTick(0), m_uCallsWithoutBuffers(0), m_iPendingWriters(0),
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

void TUnk_1CA618::fn_71009DC320() {
    fn_71009DC500();
    fn_71009DC7C0();
    fn_71009DC8E0();
    m_queue.Term();
    m_pending.Term();
    m_pausedPending.Term();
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

// A pending action that will not run: a play action (0x403; 0x503 after its fn_71009E52A0, whose answer the original
// does not use) gives its path (slot 12), and the playing id loses the action (fn_7100A57D80). Inlined into
// fn_71009DC7C0, fn_71009DC8E0 and fn_71009E2300 (inferred the SDK's NotifyDelayAborted role; no symbol).
static inline void abortPendingAction(AkActionPending* in_pPending) {
    TUnk_HistArray histArray;
    histArray.m_uArraySize = 0;
    AkUInt16 eType = in_pPending->m_pAction->m_eActionType;
    if (eType == 0x403 || eType == 0x503) {
        if (eType == 0x503) {
            static_cast<TUnk_E58418*>(in_pPending->m_pAction)->fn_71009E52A0();
        }
        static_cast<TUnk_E58490*>(in_pPending->m_pAction)->fn_71009E5960(histArray);
    }
    g_pPlayingIdRegistry->fn_7100A57D80(in_pPending->m_source.m_uC);
}

// Drops the action's reference and gives the pending action back to pool 0 (inlined; no symbol).
static inline void deletePendingAction(AkActionPending* in_pPending) {
    in_pPending->m_pAction->Release();
    in_pPending->~AkActionPending();
    fn_710096C3B0(0, in_pPending);
}

void TUnk_1CA618::fn_71009DC7C0() {
    TUnk_1CA618PendingItem* pItem = m_pausedPending.m_pFirst;
    while (pItem) {
        AkActionPending* pPending = pItem->m_pPending;
        abortPendingAction(pPending);
        TUnk_1CA618PendingItem* pNext = pItem->m_pNext;
        m_pausedPending.RemoveItem(pItem, 0);
        deletePendingAction(pPending);
        pItem = pNext;
    }
}

void TUnk_1CA618::fn_71009DC8E0() {
    TUnk_1CA618PendingItem* pItem = m_pending.m_pFirst;
    while (pItem) {
        AkActionPending* pPending = pItem->m_pPending;
        abortPendingAction(pPending);
        TUnk_1CA618PendingItem* pNext = pItem->m_pNext;
        m_pending.RemoveItem(pItem, 0);
        deletePendingAction(pPending);
        pItem = pNext;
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

AKRESULT TUnk_1CA618::fn_71009DCA00(bool in_bAllowSyncRender, bool in_bFlag) {
    bool bHasMessages = HasMessages();
    if (bHasMessages) {
        // The end-of-list marker (type 0, 4 bytes).
        fn_71009DCB40(0, 4);
        FinishQueueWrite();
        AkSpinWaitForZero(&m_iPendingWriters);
        AkMemoryBarrier();
        AkAtomicInc32(&m_iPerformCount);
    }
    bool bSync = in_bAllowSyncRender && !g_initSettings.bUseAudioThread;
    if (g_bOfflineRendering || bSync) {
        fn_71009DCE90(in_bFlag);
    } else if (bHasMessages) {
        WakeupEventsConsumer();
    }
    return AK_Success;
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

TUnk_E58418::TUnk_E58418(AkUInt16 in_eActionType, TUnk_A06E20Ptr& io_rContList)
    : TUnk_E58490(in_eActionType), m_pPauseTransition(0), m_pTransition(0), m_contList(io_rContList), m_uSeqID(0),
      m_pFadeBack(0), m_uPauseCount(0), m_ePlaybackState(0), m_playTargetID(0), m_bNeedNotifyDelay(1),
      m_bIsFirstPlay(false), m_bInstigatorUncounted(false), m_uLoopValue(0), m_bLoopFlag(0), m_uCount(1),
      m_pTransitionUser(0), m_pInstigator(0), m_uActionPauseCount(0), m_pNode(0), m_uNodeValue(0), m_uNodeKind(4),
      m_pMidiNote(0) {
    m_playHistory.m_histArray.m_uArraySize = 0;
    m_pTickedPath = 0;
    m_uTickedState = 0;
}

TUnk_E58418* TUnk_E58418::fn_71009E4A70(AkUInt16 in_eActionType, TUnk_A06E20Ptr& io_rContList) {
    return new (1) TUnk_E58418(in_eActionType, io_rContList);
}

AKRESULT TUnk_E58418::fn_71009E4DF0(TUnk_A90F80* in_pTransition, TUnk_E5C0D8* in_pUser) {
    m_pTransitionUser = in_pUser;
    if (in_pUser && m_pPauseTransition) {
        g_pTransitionManager->fn_7100A91EC0(m_pPauseTransition, in_pUser);
    }
    m_pPauseTransition = 0;
    AKRESULT eResult = AK_Success;
    if (in_pTransition) {
        eResult = g_pTransitionManager->fn_7100A91CA0(in_pTransition, m_pTransitionUser);
    }
    if (eResult == AK_Success) {
        m_pPauseTransition = in_pTransition;
    }
    return eResult;
}

AKRESULT TUnk_E58418::fn_71009E4E70(TUnk_A90F80* in_pTransition, TUnk_E5C0D8* in_pUser) {
    m_pTransitionUser = in_pUser;
    if (in_pUser && m_pTransition) {
        g_pTransitionManager->fn_7100A91EC0(m_pTransition, in_pUser);
    }
    m_pTransition = 0;
    AKRESULT eResult = AK_Success;
    if (in_pTransition) {
        eResult = g_pTransitionManager->fn_7100A91CA0(in_pTransition, m_pTransitionUser);
    }
    if (eResult == AK_Success) {
        m_pTransition = in_pTransition;
    }
    return eResult;
}

// An out-of-line copy of the index lookup that the queue processing fn_71009DD060 (not written yet) calls on entry 9
// as TUnk_E5A980: the explicit instantiation stands in for that caller's calls until it is written. (Its TUnk_A4BE10
// copy 0x71009E0600 is not identical yet: the original tests the item for null after the unlock, ours a flag.)
template TUnk_E5A980* AkIndexItem::fn_71009E04C0<TUnk_E5A980>(AkUInt32 in_key);

void TUnk_1CA618::fn_71009E0D20(AkUInt32 in_playingID) {
    TUnk_1CA618PendingItem* pPrev = 0;
    TUnk_1CA618PendingItem* pItem = m_pausedPending.m_pFirst;
    while (pItem) {
        AkActionPending* pPending = pItem->m_pPending;
        if (pPending->m_source.m_uC == in_playingID) {
            if (pPending->m_uPauseCount == 0) {
                fn_71009E2300(pPending);
                TUnk_1CA618PendingItem* pNext = pItem->m_pNext;
                m_pausedPending.RemoveItem(pItem, pPrev);
                pItem = pNext;
                continue;
            }
            --pPending->m_uPauseCount;
        }
        pPrev = pItem;
        pItem = pItem->m_pNext;
    }
}

void TUnk_1CA618::fn_71009E0BE0(AkUInt32 in_playingID) {
    for (TUnk_1CA618PendingItem* pItem = m_pausedPending.m_pFirst; pItem; pItem = pItem->m_pNext) {
        AkActionPending* pPending = pItem->m_pPending;
        if (pPending->m_source.m_uC == in_playingID && pPending->m_pAction->m_eActionType != 0x1820) {
            ++pPending->m_uPauseCount;
        }
    }
    TUnk_1CA618PendingList::IteratorEx it = m_pending.BeginEx();
    while (it.pItem) {
        AkActionPending* pPending = it.pItem->m_pPending;
        if (pPending->m_source.m_uC == in_playingID && pPending->m_pAction->m_eActionType != 0x1820) {
            fn_71009E2040(pPending->m_pAction->m_ulElementID, pPending, 0);
            it = m_pending.Erase(it);
        } else {
            ++it;
        }
    }
}

void TUnk_1CA618::fn_71009E2200(TUnk_E58508* in_pAction) {
    for (TUnk_1CA618PendingItem* pItem = m_pausedPending.m_pFirst; pItem; pItem = pItem->m_pNext) {
        AkActionPending* pPending = pItem->m_pPending;
        if (pPending->m_pAction == in_pAction) {
            ++pPending->m_uPauseCount;
        }
    }
    TUnk_1CA618PendingList::IteratorEx it = m_pending.BeginEx();
    while (it.pItem) {
        AkActionPending* pPending = it.pItem->m_pPending;
        if (pPending->m_pAction == in_pAction) {
            fn_71009E2040(pPending->m_pAction->m_ulElementID, pPending, 0);
            it = m_pending.Erase(it);
        } else {
            ++it;
        }
    }
}

void TUnk_1CA618::fn_71009DF1A0(TUnk_E5A598* in_pEvent, TUnk_A70410* in_pGameObj, AkUInt64 in_gameObjID,
                                AkUInt32 in_playingID, AkUInt32 in_targetPlayingID,
                                const TUnk_A567A0Params& in_customParams, AkUInt32 in_uFrameOffset, bool in_bFlag) {
    for (TUnk_E58508* pAction = in_pEvent->m_pFirstItem; pAction; pAction = pAction->m_pNextEventAction) {
        AkActionPending* pPending = 0;
        if (!(pAction->m_eActionType & 1)) {
            pPending = AkNew(0, AkActionPending(0));
        } else if (in_pGameObj && in_pGameObj->m_pPositions) {
            pPending = AkNew(0, AkActionPending(in_pGameObj));
        }
        if (pPending) {
            pPending->m_playingID = in_targetPlayingID;
            pPending->m_pAction = pAction;
            pPending->m_source.m_uC = in_playingID;
            pPending->m_source.m_uA = in_customParams.uCustomParam;
            pPending->m_source.m_uB = in_customParams.uReserved;
            TUnk_9D02E0* pSources = in_customParams.pSources;
            if (pPending->m_source.m_pData) {
                pPending->m_source.m_pData->fn_71009D02E0();
            }
            if (pSources) {
                ++pSources->m_iRef;
            }
            pPending->m_source.m_pData = pSources;
            g_pAudioMgr->fn_71009DF360(pPending, in_uFrameOffset, in_bFlag);
        }
    }
}

AKRESULT TUnk_1CA618::fn_71009DFE60(AkUInt32 in_actionID, AkUInt32 in_playingID) {
    TUnk_1CA618PendingList::IteratorEx it = m_pausedPending.BeginEx();
    while (it.pItem) {
        AkActionPending* pPending = it.pItem->m_pPending;
        if (pPending->m_pAction->m_key == in_actionID &&
            (in_playingID == 0 || pPending->m_source.m_uC == in_playingID)) {
            if (pPending->m_uPauseCount == 0) {
                fn_71009E2300(pPending);
                it = m_pausedPending.Erase(it);
                continue;
            }
            --pPending->m_uPauseCount;
        }
        ++it;
    }
    return AK_Success;
}

// Whether a pending action is of in_pGameObj (any when null) and in_playingID (any when 0).
static inline bool CheckObjAndPlayingID(TUnk_A70410* in_pGameObj, TUnk_A70410* in_pActual, AkUInt32 in_playingID,
                                        AkUInt32 in_actualID) {
    if (!in_pGameObj || in_pGameObj == in_pActual) {
        if (!in_playingID || in_playingID == in_actualID) {
            return true;
        }
    }
    return false;
}

void TUnk_1CA618::fn_71009E2760(TUnk_A70410* in_pGameObj, AkNodeArray<AkNodeObjectKey>* in_pExceptList, bool in_bFlag,
                                AkUInt32 in_playingID) {
    for (TUnk_1CA618PendingItem* pItem = m_pausedPending.m_pFirst; pItem; pItem = pItem->m_pNext) {
        AkActionPending* pPending = pItem->m_pPending;
        TUnk_E58508* pAction = pPending->m_pAction;
        if (((pAction->m_eActionType & 0xFF00) != 0x300 || in_bFlag) &&
            CheckObjAndPlayingID(in_pGameObj, pPending->m_pGameObj, in_playingID, pPending->m_source.m_uC) &&
            !fn_71009E29E0(pAction, in_pExceptList) && pAction->m_eActionType != 0x1820) {
            ++pPending->m_uPauseCount;
        }
    }
    TUnk_1CA618PendingList::IteratorEx it = m_pending.BeginEx();
    while (it.pItem) {
        AkActionPending* pPending = it.pItem->m_pPending;
        TUnk_E58508* pAction = pPending->m_pAction;
        if (((pAction->m_eActionType & 0xFF00) != 0x300 || in_bFlag) &&
            CheckObjAndPlayingID(in_pGameObj, pPending->m_pGameObj, in_playingID, pPending->m_source.m_uC) &&
            !fn_71009E29E0(pAction, in_pExceptList) && pAction->m_eActionType != 0x1820) {
            fn_71009E2040(pAction->m_ulElementID, pPending, 0);
            it = m_pending.Erase(it);
        } else {
            ++it;
        }
    }
}

AKRESULT TUnk_1CA618::fn_71009E2BA0(TUnk_A70410* in_pGameObj, AkNodeArray<AkNodeObjectKey>* in_pExceptList,
                                AkUInt32 in_playingID) {
    TUnk_1CA618PendingList::IteratorEx it = m_pending.BeginEx();
    while (it.pItem) {
        AkActionPending* pPending = it.pItem->m_pPending;
        if (CheckObjAndPlayingID(in_pGameObj, pPending->m_pGameObj, in_playingID, pPending->m_source.m_uC) &&
            !fn_71009E29E0(pPending->m_pAction, in_pExceptList) && pPending->m_pAction->m_eActionType != 0x1820) {
            abortPendingAction(pPending);
            it = m_pending.Erase(it);
            deletePendingAction(pPending);
        } else {
            ++it;
        }
    }
    it = m_pausedPending.BeginEx();
    while (it.pItem) {
        AkActionPending* pPending = it.pItem->m_pPending;
        if (CheckObjAndPlayingID(in_pGameObj, pPending->m_pGameObj, in_playingID, pPending->m_source.m_uC) &&
            !fn_71009E29E0(pPending->m_pAction, in_pExceptList) && pPending->m_pAction->m_eActionType != 0x1820) {
            abortPendingAction(pPending);
            it = m_pausedPending.Erase(it);
            deletePendingAction(pPending);
        } else {
            ++it;
        }
    }
    return AK_Success;
}

void TUnk_1CA618::fn_71009E3240(TUnk_A70410* in_pGameObj, AkNodeArray<AkNodeObjectKey>* in_pExceptList, bool in_bFlag,
                                AkUInt32 in_playingID) {
    TUnk_1CA618PendingList::IteratorEx it = m_pausedPending.BeginEx();
    while (it.pItem) {
        AkActionPending* pPending = it.pItem->m_pPending;
        if (CheckObjAndPlayingID(in_pGameObj, pPending->m_pGameObj, in_playingID, pPending->m_source.m_uC) &&
            !fn_71009E29E0(pPending->m_pAction, in_pExceptList)) {
            if (in_bFlag || pPending->m_uPauseCount == 0) {
                fn_71009E2300(pPending);
                it = m_pausedPending.Erase(it);
                continue;
            }
            --pPending->m_uPauseCount;
        }
        ++it;
    }
    g_pAudioMgr->fn_71009E3540(in_pGameObj, in_pExceptList, in_bFlag, in_playingID);
}

AKRESULT TUnk_1CA618::fn_71009E1280(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj, AkUInt32 in_playingID) {
    TUnk_1CA618PendingList::IteratorEx it = m_pending.BeginEx();
    while (it.pItem) {
        AkActionPending* pPending = it.pItem->m_pPending;
        TUnk_E58508* pAction = pPending->m_pAction;
        if (CheckObjAndPlayingID(in_pGameObj, pPending->m_pGameObj, in_playingID, pPending->m_source.m_uC) &&
            pAction->m_eActionType != 0x1820 && (!in_pNode || fn_71009E1F00(in_pNode, pAction))) {
            abortPendingAction(pPending);
            it = m_pending.Erase(it);
            deletePendingAction(pPending);
        } else {
            ++it;
        }
    }
    it = m_pausedPending.BeginEx();
    while (it.pItem) {
        AkActionPending* pPending = it.pItem->m_pPending;
        TUnk_E58508* pAction = pPending->m_pAction;
        if (CheckObjAndPlayingID(in_pGameObj, pPending->m_pGameObj, in_playingID, pPending->m_source.m_uC) &&
            pAction->m_eActionType != 0x1820 && (!in_pNode || fn_71009E1F00(in_pNode, pAction))) {
            abortPendingAction(pPending);
            it = m_pausedPending.Erase(it);
            deletePendingAction(pPending);
        } else {
            ++it;
        }
    }
    return AK_Success;
}

void TUnk_1CA618::fn_71009E3540(TUnk_A70410* in_pGameObj, AkNodeArray<AkNodeObjectKey>* in_pExceptList, bool in_bFlag,
                                AkUInt32 in_playingID) {
    for (TUnk_1CA618PendingItem* pItem = m_pending.m_pFirst; pItem; pItem = pItem->m_pNext) {
        AkActionPending* pPending = pItem->m_pPending;
        if ((!in_pGameObj || pPending->m_pGameObj == in_pGameObj) &&
            (!in_playingID || pPending->m_source.m_uC == in_playingID)) {
            TUnk_E58508* pAction = pPending->m_pAction;
            if (!fn_71009E29E0(pAction, in_pExceptList) && pAction->m_eActionType == 0x503) {
                static_cast<TUnk_E58418*>(pAction)->fn_71009E5310();
            }
        }
    }
}

bool TUnk_1CA618::fn_71009E29E0(TUnk_E58508* in_pAction, AkNodeArray<AkNodeObjectKey>* in_pExceptList) {
    if (!in_pExceptList || !in_pAction->m_ulElementID) {
        return false;
    }
    bool bCheckedBus = false;
    TUnk_A4BE10* pNode = in_pAction->fn_71009E6540();
    TUnk_A4BE10* pBus = 0;
    TUnk_A4BE10* pNodeIt = pNode;
    while (pNodeIt) {
        for (AkNodeObjectKey* it = in_pExceptList->Begin(); it != in_pExceptList->End(); ++it) {
            AkNodeObjectKey key;
            key.m_id = pNodeIt->m_key;
            key.m_bIsBus = pNodeIt->fn_7100A083C0() == 4;
            if (*it == key) {
                pNode->Release();
                return true;
            }
        }
        if (!bCheckedBus) {
            pBus = pNodeIt->m_pOutputBus;
            if (pBus) {
                bCheckedBus = true;
            }
        }
        pNodeIt = pNodeIt->fn_7100975EB0();
    }
    while (pBus) {
        for (AkNodeObjectKey* it = in_pExceptList->Begin(); it != in_pExceptList->End(); ++it) {
            AkNodeObjectKey key;
            key.m_id = pBus->m_key;
            key.m_bIsBus = pBus->fn_7100A083C0() == 4;
            if (*it == key) {
                pNode->Release();
                return true;
            }
        }
        pBus = pBus->m_pOutputBus;
    }
    if (pNode) {
        pNode->Release();
    }
    return false;
}

AKRESULT TUnk_1CA618::fn_71009E3D80(AkActionPending* in_pPending) {
    if (in_pPending) {
        for (TUnk_1CA618PendingList::IteratorEx it = m_pending.BeginEx(); it.pItem; ++it) {
            AkActionPending* pPending = it.pItem->m_pPending;
            if (pPending == in_pPending) {
                TUnk_E58508* pAction = pPending->m_pAction;
                AkUInt32 uPauseCount = 0;
                if (pAction->m_eActionType == 0x503) {
                    TUnk_E58418* pPlayAction = static_cast<TUnk_E58418*>(pAction);
                    uPauseCount = pPlayAction->m_uActionPauseCount;
                    pPlayAction->m_uActionPauseCount = 0;
                    --uPauseCount;
                }
                fn_71009E2040(pAction->m_ulElementID, pPending, uPauseCount);
                // Erased through a copy of the iterator: erasing the loop's own iterator swaps the loop registers.
                m_pending.Erase(TUnk_1CA618PendingList::IteratorEx(it));
                return AK_Success;
            }
        }
        for (TUnk_1CA618PendingItem* pItem = m_pausedPending.m_pFirst; pItem; pItem = pItem->m_pNext) {
            AkActionPending* pPending = pItem->m_pPending;
            if (pPending == in_pPending) {
                if (pPending->m_pAction->m_eActionType == 0x503) {
                    pPending->m_uPauseCount += static_cast<TUnk_E58418*>(pPending->m_pAction)->m_uActionPauseCount;
                } else {
                    ++pPending->m_uPauseCount;
                }
                break;
            }
        }
    }
    return AK_Success;
}

bool TUnk_1CA618::fn_71009E1F00(TUnk_A4BE10* in_pNode, TUnk_E58508* in_pAction) {
    bool bIsElementOf = false;
    if (in_pNode && in_pAction) {
        TUnk_A4BE10* pTarget = in_pAction->fn_71009E6540();
        if (pTarget) {
            if (pTarget == in_pNode) {
                bIsElementOf = true;
            } else {
                TUnk_A4BE10* pParent = pTarget->fn_7100975EB0();
                if (in_pNode->fn_7100A083C0() == 4) {
                    TUnk_A4BE10* pBus = pTarget->m_pOutputBus;
                    while (pParent && !pBus) {
                        pBus = pParent->m_pOutputBus;
                        pParent = pParent->fn_7100975EB0();
                    }
                    while (pBus) {
                        if (pBus == in_pNode) {
                            bIsElementOf = true;
                            break;
                        }
                        pBus = pBus->m_pOutputBus;
                    }
                } else {
                    while (pParent) {
                        if (pParent == in_pNode) {
                            bIsElementOf = true;
                            break;
                        }
                        pParent = pParent->fn_7100975EB0();
                    }
                }
            }
            pTarget->Release();
        }
    }
    return bIsElementOf;
}
