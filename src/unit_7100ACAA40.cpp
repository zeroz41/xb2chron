#include "unit_7100ACAA40.h"
#include "unit_7100ABA820.h"

void TUnk_ACADC0::fn_7100ACADD0() {
    m_pInput = nullptr;
}

void TUnk_E5F988::fn_7100993B50() {}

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

TUnk_E5F988::~TUnk_E5F988() {}

AKRESULT TUnk_E5F9F8::fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) {
    if (in_eBehavior == 1) {
        m_inputBuffer.uValidFrames = 0;
    }
    if (m_bInputEnded) {
        return AK_Success;
    }
    return m_pInput->fn_7100AAE5C0(in_eBehavior, in_bUseSourceOffset);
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

TUnk_E5F9F8::~TUnk_E5F9F8() {}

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
