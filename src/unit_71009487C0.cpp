// The delay effect's DSP state (inferred SDK "AkDelayFXDSP.cpp"; the effect itself is AkDelayFX.cpp / unit_71009484A0).
#include "unit_71009487C0.h"


TUnk_9487C0::TUnk_9487C0() : m_uNumProcessedChannels(0) {}

TUnk_9487C0::~TUnk_9487C0() {}

void TUnk_9487C0::fn_71009487F0(AkDelayFXParams* in_pInitialParams, AkUInt32 in_uSampleRate) {
    m_PrevParams = *in_pInitialParams;
    m_uSampleRate = in_uSampleRate;
    if (!m_PrevParams.RTPC.bFeedbackEnabled) {
        m_PrevParams.RTPC.fFeedback = 0.0f;
    }
}

AKRESULT TUnk_9487C0::fn_7100948820(AK::IAkPluginMemAlloc* in_pAllocator, AkDelayFXParams* in_pParams,
                                    AkChannelConfig in_channelConfig) {
    m_DelayMem.Term(in_pAllocator);
    m_uNumProcessedChannels = in_channelConfig.uNumChannels;
    m_bProcessLFE = in_pParams->NonRTPC.bProcessLFE;
    if (in_channelConfig.HasLFE() && !m_bProcessLFE) {
        --m_uNumProcessedChannels;
    }
    if (m_uNumProcessedChannels == 0) {
        return AK_Fail;
    }
    AkUInt32 uDelayLength = (AkUInt32)(in_pParams->NonRTPC.fDelayTime * m_uSampleRate);
    return m_DelayMem.Init(in_pAllocator, uDelayLength, m_uNumProcessedChannels);
}

void TUnk_9487C0::fn_71009489C0() {
    m_DelayMem.Reset();
}

void TUnk_9487C0::fn_7100948A40(AK::IAkPluginMemAlloc* in_pAllocator) {
    m_DelayMem.Term(in_pAllocator);
}

// fn_7100948AF0 (wip): 4 words, the original tests the bool before the feedback (the compiler hoists the fcmp here).

// The parameter object's structors. The SDK has them at the top of AkDelayFXParams.cpp (with the rest of the class);
// the current split ends this unit with them and their vtable (lbl_7100E53B50, emitted with the key function, the
// destructor), so they live here until the boundary moves to 0x71009491D0.
CAkDelayFXParams::CAkDelayFXParams() {}

CAkDelayFXParams::~CAkDelayFXParams() {}

CAkDelayFXParams::CAkDelayFXParams(const CAkDelayFXParams& in_rCopy) {
    RTPC = in_rCopy.RTPC;
    RTPC.bHasChanged = true;
    NonRTPC = in_rCopy.NonRTPC;
    NonRTPC.bHasChanged = true;
}
