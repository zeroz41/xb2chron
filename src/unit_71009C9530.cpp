#include "unit_71009C9530.h"

TUnk_E57CC8* TUnk_E57AD0::fn_71009C9E50() {
    return m_pMgr;
}

AkUInt32 TUnk_E57AD0::fn_71009CB3D0() {
    if (m_pMidiNode) {
        return m_pMidiNode->m_key;
    }
    return 0;
}

bool TUnk_E57AD0::fn_71009C9E80(TUnk_9F33E0* in_pEntry) {
    return m_handle.m_pEntry == in_pEntry;
}

bool TUnk_E57AD0::fn_71009C9E90(const AkUInt8* in_pData) {
    return m_handle.m_pData == in_pData;
}

void TUnk_E57AD0::fn_710097B7C0(AkUInt32 in_uTime) {
    fn_710097B590(in_uTime);
}

void TUnk_E57AD0::fn_710097B6B0() {
    if (m_pMgr && !m_bPaused) {
        m_pMgr->fn_71009CC8C0(this);
    }
    m_bPaused = true;
}

void TUnk_E57AD0::fn_710097B6E0() {
    if (m_pMgr && m_bPaused) {
        m_pMgr->fn_71009CC9E0(this);
    }
    m_bPaused = false;
}

void TUnk_E57AD0::fn_710097B590(AkUInt32 in_uTime) {
    fn_71009CB350();
    if (in_uTime == (AkUInt32)-1) {
        m_uStopTime = 0;
        m_bStopped = true;
        fn_71009CB300();
        if (!m_bStopReleased) {
            m_bStopReleased = true;
            fn_71009CB370();
        }
    } else if (in_uTime < m_uStopTime) {
        m_uStopTime = in_uTime;
    }
    TUnk_E5BF98* pTarget = this;
    AkUInt64 uMask = pTarget->fn_71009FD660();
    pTarget->fn_7100A47790(&uMask, pTarget->fn_71009CAE10());
    fn_71009CB370();
}

// The parent of in_pNode as the music node it is (a MIDI clip's ancestors are music nodes).
static TUnk_E54108* MusicParent(TUnk_A4BE10* in_pNode) {
    return static_cast<TUnk_E54108*>(in_pNode->fn_7100975EB0());
}

AkReal32 TUnk_E57AD0::fn_71009C9D60() {
    AkReal32 fTempo = 0.0f;
    AkInt32 iValue;
    bool bOwn;
    m_pMidiNode->fn_71009843E0(bOwn, iValue);
    for (TUnk_E54108* pParent = MusicParent(m_pMidiNode); pParent && !bOwn; pParent = MusicParent(pParent)) {
        pParent->fn_7100975B80(bOwn, iValue);
    }
    if (iValue == 0) {
        bOwn = false;
        for (TUnk_E54108* pParent = MusicParent(m_pMidiNode); pParent && !bOwn; pParent = MusicParent(pParent)) {
            pParent->fn_7100975BF0(bOwn, fTempo);
        }
        return fTempo;
    }
    return 0.0f;
}

void TUnk_E57AD0::fn_71009CA100(const TUnk_A43A80Arg* in_pKey, AkReal32 in_fGain, bool in_bFlag) {
    fn_71009CA220(&m_gains, in_pKey, in_fGain, in_bFlag);
    AkReal32 fGain = 1.0f;
    for (TUnk_E57AD0Gain* it = m_gains.m_items; it != m_gains.m_items + m_gains.m_length; ++it) {
        fGain *= it->m_fGain;
    }
    bool bMuted = fGain == 0.0f;
    m_bDisabled = bMuted;
    if (bMuted) {
        m_pMgr->fn_71009CC3C0(this);
    }
}
