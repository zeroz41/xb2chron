#include "unit_7100ACAA40.h"
#include "unit_7100ABA820.h"

void TUnk_ACADC0::fn_7100ACADD0() {
    m_pInput = nullptr;
}

void TUnk_E5F988::fn_7100993B50(TUnk_ACD4B0State& io_state) {}

void TUnk_E5F988::fn_7100AAE5A0() {
    if (m_pInput) {
        m_pInput->fn_7100AAE5A0();
    }
}

AKRESULT TUnk_E5F988::fn_7100ACD4B0(AkUInt32& io_uFrames) {
    return m_pInput->fn_7100ACD4B0(io_uFrames);
}

void TUnk_E5F988::fn_7100AAE5B0(AkUInt32 in_eBehavior) {
    m_state.fn_7100AAFA60();
    if (m_pInput) {
        m_pInput->fn_7100AAE5B0(in_eBehavior);
    }
}

void TUnk_E5F9F8::fn_7100AAE5A0() {
    m_outputBuffer.m_uFrameOffset = 0;
    m_outputBuffer.m_bHasFrameOffset = 0;
    if (m_outputBuffer.pData) {
        m_outputBuffer.fn_7100A04380();
        m_outputBuffer.Clear();
        m_resampler.m_uOutFrameOffset = 0;
    }
}

void TUnk_E5F9F8::fn_7100AAE5B0(AkUInt32 in_eBehavior) {
    if (in_eBehavior != 2) {
        if (m_inputBuffer.pData) {
            m_pInput->fn_7100AAE5A0();
        }
        m_inputBuffer.Clear();
        m_resampler.fn_7100AA9960();
        if (in_eBehavior == 0) {
            m_bInputEnded = false;
        }
    }
    if (!m_bInputEnded) {
        m_pInput->fn_7100AAE5B0(in_eBehavior);
    }
}

AKRESULT TUnk_E5F9F8::fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) {
    if (in_eBehavior == 1) {
        m_inputBuffer.uValidFrames = 0;
    }
    if (m_bInputEnded) {
        return AK_Success;
    }
    return m_pInput->fn_7100AAE5C0(in_eBehavior, in_bUseSourceOffset);
}

AKRESULT TUnk_E5F9F8::fn_7100ACD470() {
    m_pInput->fn_7100AAE5A0();
    m_inputBuffer.Clear();
    m_resampler.fn_7100AA9960();
    if (m_bInputEnded) {
        return AK_Success;
    }
    return m_pInput->fn_7100ACD470();
}

void TUnk_E5F9F8::fn_7100993B70(AkUInt32 in_uFrames) {
    if (m_inputBuffer.m_bHasFrameOffset) {
        m_inputBuffer.m_uFrameOffset -= in_uFrames;
    }
    if (m_outputBuffer.m_bHasFrameOffset) {
        m_outputBuffer.m_uFrameOffset -= in_uFrames;
    }
    if (m_pInput) {
        m_pInput->fn_7100993B70(in_uFrames);
    }
}

AKRESULT TUnk_E5F9F8::fn_7100ACB8C0(const AkAudioFormat& in_format, TUnk_9FA300* in_pCtx, AkUInt32 in_uSampleRate) {
    m_pCtx = in_pCtx;
    m_bInputEnded = false;
    m_bFirstRun = true;
    return m_resampler.fn_7100AA9520(in_format, in_uSampleRate);
}

void TUnk_E5F9F8::fn_7100ACB9B0(const AkAudioFormat& in_format) {
    TUnk_ChannelIndexFunc pfnIndex = m_pInput->fn_7100993B90();
    if (pfnIndex) {
        m_resampler.fn_7100AA9820(in_format.channelConfig, pfnIndex);
    }
}

void TUnk_E5FA68::fn_7100AAE5B0(AkUInt32 in_eBehavior) {
    if (in_eBehavior == 0) {
        m_bEnded = false;
    } else if (m_bEnded) {
        return;
    }
    m_pInput->fn_7100AAE5B0(in_eBehavior);
}

AKRESULT TUnk_E5FA68::fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) {
    if (m_bEnded) {
        return AK_Success;
    }
    return m_pInput->fn_7100AAE5C0(in_eBehavior, in_bUseSourceOffset);
}

AKRESULT TUnk_E5FA68::fn_7100ACBBA0() {
    if (m_bMediaReady) {
        return AK_Success;
    }
    AKRESULT eResult = m_ctx.fn_7100AA0650(m_fx.m_pFx, 0);
    if (eResult == AK_Success) {
        m_bMediaReady = true;
    }
    return eResult;
}

void TUnk_E5FA68::fn_7100ACBBF0() {
    m_fx.fn_7100A126C0();
}
