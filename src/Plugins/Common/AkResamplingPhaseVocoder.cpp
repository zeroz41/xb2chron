// "D:/wwise/SDK/source/SoundEngine/Plugins/Common/AkResamplingPhaseVocoder.cpp".
#include "Plugins/Common/AkResamplingPhaseVocoder.h"

#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew

AKRESULT AkResamplingPhaseVocoder::fn_710095F540(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uNumChannels,
                                                 AkUInt32 in_uSampleRate, AkUInt32 in_uFFTSize, AkUInt32 in_uOption) {
    AKRESULT eResult = AkPhaseVocoder::fn_7100951B80(in_pAllocator, in_uNumChannels, in_uSampleRate, in_uFFTSize,
                                                     in_uOption);
    if (eResult != AK_Success)
        return eResult;
    if (in_uNumChannels) {
        m_pInputBuffers = static_cast<TUnk_95F7A0*>(in_pAllocator->Malloc(
            sizeof(TUnk_95F7A0) * in_uNumChannels,
            "D:/wwise/SDK/source/SoundEngine/Plugins/Common/AkResamplingPhaseVocoder.cpp", 31));
        if (!m_pInputBuffers)
            return AK_InsufficientMemory;
    }
    for (AkUInt32 i = 0; i < m_uNumChannels; i++)
        AkPlacementNew(&m_pInputBuffers[i]) TUnk_95F7A0();
    for (AkUInt32 i = 0; i < m_uNumChannels; i++) {
        eResult = m_pInputBuffers[i].fn_710095E7D0(in_pAllocator, m_uFFTSize + m_uFFTSize / 4);
        if (eResult != AK_Success)
            return eResult;
    }
    return AK_Success;
}

void AkResamplingPhaseVocoder::fn_710095F680(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (m_pInputBuffers) {
        for (AkUInt32 i = 0; i < m_uNumChannels; i++)
            m_pInputBuffers[i].fn_710095E830(in_pAllocator);
        in_pAllocator->Free(m_pInputBuffers);
        m_pInputBuffers = NULL;
    }
    AkPhaseVocoder::fn_7100951C40(in_pAllocator);
}

void AkResamplingPhaseVocoder::fn_710095F720(AkUInt32 in_uInitialFrames) {
    if (m_pInputBuffers) {
        AkPhaseVocoder::fn_7100951CB0();
        for (AkUInt32 i = 0; i < m_uNumChannels; i++)
            m_pInputBuffers[i].fn_710095F7A0(in_uInitialFrames);
    }
}
