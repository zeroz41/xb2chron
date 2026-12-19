#include "unit_7100ACAA40.h"
#include "unit_7100ABA820.h"
#include "unit_71009CF7B0.h"  // g_uSampleRate
#include "unit_7100A987D0.h"  // LEngineKeyArray

// The voice's m_outputs Set (fn_7100ACAA40) and its GrowArray (fn_7100ACAC20) open this unit; their callers
// (TUnk_E5F870::fn_7100AC88A0 / fn_7100AC9500) are unit_7100ABA820's, so they are instantiated here explicitly.
template TUnk_E5F870::OutputEntry* LEngineKeyArray<TUnk_E5F870::OutputEntry, AkUInt8>::Set(AkUInt8 in_key,
                                                                                             bool* out_pbExists);

void TUnk_ACADC0::fn_7100ACD490(TUnk_ACADC0* in_pInput) {
    m_pInput = in_pInput;
}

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

void TUnk_E5F9F8::fn_7100ACAF40(TUnk_ACD4B0State& io_state) {
    m_resampler.m_uRequestedFrames = io_state.MaxFrames();
    m_bBufferStarted = false;
    m_resampler.fn_7100AA9380(m_pInput->fn_7100993B60(), m_pCtx->m_uPitchNoRamp == 0);
    if (m_inputBuffer.uValidFrames) {
        fn_7100ACAFE0(io_state);
        return;
    }
    if (m_bInputEnded) {
        io_state.result = AK_NoMoreData;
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

AKRESULT TUnk_E5F9F8::fn_7100ACB8C0(const AkAudioFormat& in_format, TUnk_E5BE80* in_pCtx, AkUInt32 in_uSampleRate) {
    m_pCtx = in_pCtx;
    m_bInputEnded = false;
    m_bFirstRun = true;
    return m_resampler.fn_7100AA9520(in_format, in_uSampleRate);
}

void TUnk_E5F9F8::fn_7100ACB8E0() {
    if (m_outputBuffer.pData) {
        m_outputBuffer.m_uFrameOffset = 0;
        m_outputBuffer.m_bHasFrameOffset = 0;
        m_outputBuffer.fn_7100A04380();
    }
    m_inputBuffer.uValidFrames = 0;
    m_inputBuffer.m_uFrameOffset = 0;
    m_inputBuffer.m_bHasFrameOffset = 0;
    m_pCtx = nullptr;
    m_resampler.fn_7100AA9970();
}

void TUnk_E5F9F8::fn_7100ACB950(TUnk_E5FD28* in_pInput) {
    m_pInput = in_pInput;
    TUnk_E5BE80* pCtx = in_pInput->m_pCtx;
    m_pCtx = pCtx;
    m_resampler.fn_7100AA8FA0(in_pInput->fn_7100993B60(), &pCtx->m_mediaFormat, &m_outputBuffer, g_uSampleRate);
    m_bInputEnded = false;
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

void TUnk_E5FB18::fn_7100ACBC90(TUnk_ACD4B0State& io_state) {
    if (m_bEnded) {
        io_state.result = AK_NoMoreData;
        fn_7100ACBCC0(io_state);
    }
}
