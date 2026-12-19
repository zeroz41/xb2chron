#include "unit_7100A08570.h"

void TUnk_A085A0::fn_7100A08570(TUnk_A70410* in_pGameObj) {
    m_pGameObj = in_pGameObj;
    if (m_pGameObj) {
        m_pGameObj->addRef();
    }
}

// The state test is `orr #2; cmp #2` (compiler rule no_setcc_or_and_not_fold).
AKRESULT TUnk_A085A0::fn_7100A08740(AkInt32 in_transitionDuration, AkUInt32 in_eFadeCurve) {
    if ((m_eState == 0 || m_eState == 2) && m_uPauseCount == 0) {
        AkInt32 msDelay = 0;
        m_eState = 1;
        for (;;) {
            void* pCustomInfo = 0;
            AkUInt32 audioNodeID = fn_7100A085A0(msDelay, pCustomInfo);
            TUnk_9D02E0* pExternalSrcs = m_queuedItem.m_pExternalSrcs;
            if (m_pExternalSrcs) {
                m_pExternalSrcs->fn_71009D02E0();
            }
            if (pExternalSrcs) {
                ++pExternalSrcs->m_iRef;
            }
            m_pExternalSrcs = pExternalSrcs;
            if (audioNodeID == 0 ||
                fn_7100A08840(audioNodeID, msDelay, in_transitionDuration, in_eFadeCurve) == AK_Success) {
                break;
            }
            g_pPlayingIdRegistry->fn_7100A56DA0(m_playingID, audioNodeID, pCustomInfo);
        }
    }
    return AK_Success;
}

AKRESULT TUnk_A085A0::fn_7100A08BF0(AkInt32 in_transitionDuration, AkUInt32 in_eFadeCurve) {
    m_uBreakTime = 0;
    fn_7100A08C20(false, in_transitionDuration, in_eFadeCurve);
    return AK_Success;
}

AKRESULT TUnk_A085A0::fn_7100A08F40() {
    m_uBreakTime = 0;
    if (m_eState != 0) {
        fn_7100A08C20(true, 0, 4);
    }
    return AK_Success;
}

void TUnk_A085A0::fn_7100A09860() {
    if (m_eState == 2 && m_playList.m_length != 0) {
        fn_7100A08740(0, 4);
    }
}

void TUnk_A085A0::fn_7100A09890(AkUInt32 in_eAction, TUnk_A70410* in_pGameObj) {
    if (in_pGameObj && m_pGameObj != in_pGameObj) {
        return;
    }
    switch (in_eAction) {
    case 0:
        m_eState = 0;
        m_uPauseCount = 0;
        m_lockPlaylist.Lock();
        ClearQueuedItem();
        m_lockPlaylist.Unlock();
        break;
    case 1:
        if (m_eState != 0 && m_uPauseCount++ == 0) {
            m_uPauseTick = g_pAudioMgr->GetBufferTick();
        }
        break;
    case 2:
        if (m_uPauseCount != 0 && --m_uPauseCount == 0) {
            if (m_eState != 1) {
                fn_7100A08740(0, 4);
            }
            m_lockPlaylist.Lock();
            m_uPausedTime += g_pAudioMgr->GetBufferTick() - m_uPauseTick;
            m_uPauseTick = 0;
            m_lockPlaylist.Unlock();
        }
        break;
    }
}
