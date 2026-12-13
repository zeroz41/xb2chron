#include "unit_7100ACC4D0.h"

#include "unit_710096A780.h"   // AkNew
#include "unit_71009CF7B0.h"   // g_pFrameTicked
#include "unit_7100979E10.h"   // TUnk_E5BE80
#include "unit_7100A02D00.h"   // fn_7100A0D700
#include "unit_7100A5A300.h"   // TUnk_1CA660
#include "unit_7100ACD620.h"   // TUnk_E5FE50

// Wwise (Audiokinetic) voice pipeline source node root (unit_7100ACC4D0). The names are not the original's.

TUnk_E5FD28::TUnk_E5FD28(TUnk_E5BE80* in_pCtx) : m_pAnalysis(0), m_pCtx(in_pCtx) {
    m_pInput = 0;
    m_bIOReady = false;
    m_bWaitBuffering = false;
    m_bFlag2 = false;
}

IAkSoftwareCodec* TUnk_E5FD28::fn_7100ACD0F0(AkUInt32 in_eType, AkUInt32 in_uCodecKey, TUnk_E5BE80* in_pCtx) {
    if (in_eType == 0) {
        return 0;
    }
    if (in_eType == 2) {
        return AkNew(5, TUnk_E5FE50(in_pCtx));
    }
    if (in_uCodecKey < 0x10000) {
        return 0;
    }
    return fn_7100A0D700(in_pCtx, in_eType, in_uCodecKey);
}

void TUnk_E5FD28::fn_7100ACD170(AkUInt32 in_eReason) {
    fn_7100AADEB0();
    if (m_pCtx) {
        if (m_pCtx->m_uRegisteredNotif & 0x100000) {
            g_pFrameTicked->fn_7100A5A720(m_pCtx->m_playingID, this);
        }
        if (in_eReason != 2) {
            m_pCtx->fn_7100A44270(in_eReason);
            m_pCtx = 0;
        }
    }
}

void TUnk_E5FD28::fn_7100ACD340() {
    if (m_pCtx) {
        m_pCtx->fn_7100A442B0();
        if (m_pCtx->m_uRegisteredNotif & 0x100000) {
            g_pFrameTicked->fn_7100A5A720(m_pCtx->m_playingID, this);
        }
    }
}

void TUnk_E5FD28::fn_7100ACD3A0() {
    if (m_pCtx) {
        m_pCtx->fn_7100A442D0();
        if (m_pCtx->m_uRegisteredNotif & 0x100000) {
            g_pFrameTicked->fn_7100A5A560(m_pCtx->m_playingID, this, 0.0f);
        }
    }
}

void TUnk_E5FD28::fn_7100ACD400(AkReal32 in_fRate) {
    if (m_pCtx) {
        m_pCtx->fn_7100A442F0();
        if (m_pCtx->m_uRegisteredNotif & 0x100000) {
            g_pFrameTicked->fn_7100A5A560(m_pCtx->m_playingID, this, in_fRate);
        }
    }
}

AKRESULT TUnk_E5FD28::fn_7100ACD470() {
    if (m_pCtx->m_eOffsetState & 1) {
        return fn_7100AAF6A0();
    }
    return AK_Success;
}

void TUnk_E5FD28::fn_7100ACD490(TUnk_ACADC0* in_pInput) {}

AkUInt32 TUnk_E5FD28::fn_7100ACD4A0() {
    return 0;
}

AKRESULT TUnk_E5FD28::fn_7100ACD4B0(AkUInt32& io_uFrames) {
    TUnk_ACD4B0State state;
    state.SetRequestSize(io_uFrames);
    fn_7100992120(state);
    if (state.pData) {
        io_uFrames = state.uValidFrames;
        fn_7100AAE5A0();
    } else {
        io_uFrames = 0;
    }
    return state.result;
}

void TUnk_E5FD28::fn_7100ACD5F0() {}

AkReal32 TUnk_E5FD28::fn_7100ACD610(AkUInt32 in_uBackFrames) {
    return 0.0f;
}
