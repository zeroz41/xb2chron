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
