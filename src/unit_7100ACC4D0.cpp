#include "unit_7100ACC4D0.h"

#include <math.h>

#include "unit_710096A780.h"   // AkNew
#include "unit_71009CF7B0.h"   // g_pFrameTicked
#include "unit_7100979E10.h"   // TUnk_E5BE80
#include "unit_7100A02D00.h"   // fn_7100A0D700
#include "unit_7100A6FA10.h"   // TUnk_A6F9E0 (the voice's source description)
#include "unit_7100A5A300.h"   // TUnk_1CA660
#include "unit_7100ACD620.h"   // TUnk_E5FE50
#include "unit_7100ABA820.h"   // TUnk_E5FC78

// Wwise (Audiokinetic) voice pipeline: the out-of-place effect node TUnk_E5FC78, then the source node root
// (unit_7100ACC4D0). The names are not the original's.

void TUnk_E5FC78::fn_7100ACBC90(TUnk_ACD4B0State& io_state) {
    m_uRequestedFrames = io_state.MaxFrames();
    if (m_bEnded) {
        io_state.result = AK_NoMoreData;
        fn_7100ACBCC0(io_state);
        return;
    }
    if (m_bufferIn.uValidFrames != 0) {
        fn_7100ACBCC0(io_state);
    }
}

void TUnk_E5FC78::fn_7100AAE5A0() {
    m_bufferOut.m_uFrameOffset = 0;
    m_bufferOut.m_bHasFrameOffset = 0;
    if (m_bufferOut.pData) {
        fn_710096C3B0(5, m_bufferOut.pData);
        m_bufferOut.Clear();
    }
}

AKRESULT TUnk_E5FC78::fn_7100ACD470() {
    m_pEffect->Reset();
    m_pInput->fn_7100AAE5A0();
    m_bufferIn.Clear();
    m_bEnded = false;
    return m_pInput->fn_7100ACD470();
}

void TUnk_E5FC78::fn_7100993B70(AkUInt32 in_uFrames) {
    if (m_bufferIn.m_bHasFrameOffset) {
        m_bufferIn.m_uFrameOffset -= in_uFrames;
    }
    if (m_bufferOut.m_bHasFrameOffset) {
        m_bufferOut.m_uFrameOffset -= in_uFrames;
    }
    if (m_pInput) {
        m_pInput->fn_7100993B70(in_uFrames);
    }
}

void TUnk_E5FC78::fn_7100AAE5B0(AkUInt32 in_eBehavior) {
    if (in_eBehavior != 2) {
        m_pEffect->Reset();
        fn_7100ACC210();
    }
    TUnk_E5FA68::fn_7100AAE5B0(in_eBehavior);
}

AKRESULT TUnk_E5FC78::fn_7100ACBAD0(AK::IAkPlugin* in_pPlugin, const TUnk_A4AA70Result& in_fxDesc,
                                    AkUInt32 in_uFXIndex, TUnk_E5F870* in_pCbx, AkAudioFormat& io_format) {
    m_pEffect = static_cast<AK::IAkOutOfPlaceEffectPlugin*>(in_pPlugin);
    m_bufferIn.Clear();
    m_bufferOut.Clear();
    m_uConsumedFrames = 0;
    m_fAvgInFrames = 1.0f;
    m_fAvgOutFrames = 1.0f;
    AKRESULT eResult = TUnk_E5FA68::fn_7100ACBAD0(in_pPlugin, in_fxDesc, in_uFXIndex, in_pCbx, io_format);
    if (eResult != AK_Success) {
        return eResult;
    }
    eResult = m_pEffect->Init(&g_pool6PluginAlloc, &m_ctx, m_fx.m_pParam, io_format);
    if (eResult == AK_Success) {
        m_bufferOut.channelConfig = io_format.channelConfig;
        eResult = m_pEffect->Reset();
        if (eResult == AK_Success) {
            return eResult;
        }
    }
    fn_7100ACBF90(static_cast<TUnk_E5BE80*>(in_pCbx->m_pCtx), eResult, m_fx.m_uID);
    return eResult;
}

void TUnk_E5FC78::fn_7100ACC030() {
    fn_7100ACC070();
    fn_7100ACBBF0();
    if (m_bufferOut.pData) {
        m_bufferOut.m_uFrameOffset = 0;
        m_bufferOut.m_bHasFrameOffset = 0;
        fn_710096C3B0(5, m_bufferOut.pData);
        m_bufferOut.pData = 0;
        m_bufferOut.SetRequestSize(0);
        m_bufferOut.uValidFrames = 0;
    }
    m_bufferIn.m_uFrameOffset = 0;
    m_bufferIn.m_bHasFrameOffset = 0;
}

void TUnk_E5FC78::fn_7100ACC070() {
    if (m_pEffect) {
        m_pEffect->Term(&g_pool6PluginAlloc);
        m_pEffect = 0;
    }
}

AKRESULT TUnk_E5FC78::fn_7100ACC210() {
    if (m_pInput) {
        m_pInput->fn_7100AAE5A0();
    }
    m_bufferIn.Clear();
    return AK_Success;
}

AkChannelConfig TUnk_E5FC78::fn_7100ACC170() {
    return m_bufferOut.channelConfig;
}

AK::IAkPlugin* TUnk_E5FC78::fn_7100ACC220() {
    return m_pEffect;
}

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
            g_pFrameTicked->fn_7100A5A720(m_pCtx->GetPlayingID(), this);
        }
        if (in_eReason != 2) {
            m_pCtx->fn_7100A44270(in_eReason);
            m_pCtx = 0;
        }
    }
}

void TUnk_E5FD28::fn_7100ACD1F0() {
    AkReal32 fDuration = 0.0f;
    if (m_bIOReady) {
        fDuration = fn_7100AAE050();
    }
    m_pCtx->UpdateParams();
    // m_fValues[1]: the pitch in cents (role unproven).
    AkReal32 fTime = exp2f(m_pCtx->m_params.m_fValues[1] * (-1.0f / 1200.0f)) * fDuration;
    m_pCtx->fn_7100A44290(fTime);
    g_pPlayingIdRegistry->fn_7100A56EC0(m_pCtx->GetPlayingID(), fDuration, fTime, m_pCtx->fn_71009FAC30(),
                                        m_pCtx->m_pSource->m_media.m_uId, m_pCtx->m_pSource->m_media.m_eType == 1);
    if (m_pCtx->m_uRegisteredNotif & 0x100000) {
        g_pFrameTicked->fn_7100A5A620(m_pCtx->GetPlayingID(), this);
    }
}

void TUnk_E5FD28::fn_7100ACD340() {
    if (m_pCtx) {
        m_pCtx->fn_7100A442B0();
        if (m_pCtx->m_uRegisteredNotif & 0x100000) {
            g_pFrameTicked->fn_7100A5A720(m_pCtx->GetPlayingID(), this);
        }
    }
}

void TUnk_E5FD28::fn_7100ACD3A0() {
    if (m_pCtx) {
        m_pCtx->fn_7100A442D0();
        if (m_pCtx->m_uRegisteredNotif & 0x100000) {
            g_pFrameTicked->fn_7100A5A560(m_pCtx->GetPlayingID(), this, 0.0f);
        }
    }
}

void TUnk_E5FD28::fn_7100ACD400(AkReal32 in_fRate) {
    if (m_pCtx) {
        m_pCtx->fn_7100A442F0();
        if (m_pCtx->m_uRegisteredNotif & 0x100000) {
            g_pFrameTicked->fn_7100A5A560(m_pCtx->GetPlayingID(), this, in_fRate);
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
