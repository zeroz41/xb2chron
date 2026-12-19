// "D:/wwise/SDK/source/SoundEngine/Plugins/Common/AkPhaseVocoderClassic.cpp".
#include "Plugins/Common/AkPhaseVocoderClassic.h"

#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew

AKRESULT AkPhaseVocoderClassic::fn_710095ED20(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uNumChannels,
                                              AkUInt32 in_uSampleRate, AkUInt32 in_uFFTSize, AkUInt32 in_uOption) {
    AKRESULT eResult = AkResamplingPhaseVocoder::fn_710095F540(in_pAllocator, in_uNumChannels, in_uSampleRate,
                                                               in_uFFTSize, in_uOption);
    if (eResult != AK_Success)
        return eResult;
    eResult = m_TimeWindow.fn_710095D6A0(in_pAllocator, m_uFFTSize, 2, true, false);
    if (m_uNumChannels) {
        m_pChannels = static_cast<AkPhaseVocoderChannel*>(
            in_pAllocator->Malloc(sizeof(AkPhaseVocoderChannel) * m_uNumChannels,
                                  "D:/wwise/SDK/source/SoundEngine/Plugins/Common/AkPhaseVocoderClassic.cpp", 41));
        if (!m_pChannels)
            return AK_InsufficientMemory;
        for (AkUInt32 i = 0; i < m_uNumChannels; i++)
            AkPlacementNew(&m_pChannels[i]) AkPhaseVocoderChannel();
        for (AkUInt32 i = 0; i < m_uNumChannels; i++) {
            AkPhaseVocoderChannel* pChannel = &m_pChannels[i];
            AkUInt32 uFFTSize = m_uFFTSize;
            AKRESULT eChannelResult = pChannel->m_Bins.fn_7100951CD0(in_pAllocator, uFFTSize);
            if (eChannelResult != AK_Success)
                return eChannelResult;
            eChannelResult = pChannel->m_FreqWindows[0].fn_710095F930(in_pAllocator, uFFTSize);
            if (eChannelResult != AK_Success)
                return eChannelResult;
            eChannelResult = pChannel->m_FreqWindows[1].fn_710095F930(in_pAllocator, uFFTSize);
            if (eChannelResult != AK_Success)
                return eChannelResult;
            eChannelResult = pChannel->m_FreqWindows[2].fn_710095F930(in_pAllocator, uFFTSize);
            if (eChannelResult != AK_Success)
                return eChannelResult;
        }
    }
    return eResult;
}

void AkPhaseVocoderClassic::fn_710095EEC0(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkResamplingPhaseVocoder::fn_710095F680(in_pAllocator);
    if (m_pChannels) {
        for (AkUInt32 i = 0; i < m_uNumChannels; i++) {
            AkPhaseVocoderChannel* pChannel = &m_pChannels[i];
            pChannel->m_Bins.fn_7100951D60(in_pAllocator);
            pChannel->m_FreqWindows[0].fn_710095F990(in_pAllocator);
            pChannel->m_FreqWindows[1].fn_710095F990(in_pAllocator);
            pChannel->m_FreqWindows[2].fn_710095F990(in_pAllocator);
        }
        in_pAllocator->Free(m_pChannels);
        m_pChannels = NULL;
    }
}

void AkPhaseVocoderClassic::fn_710095EF80(bool in_bOption1, bool in_bOption2) {
    if (m_pChannels) {
        if (in_bOption1)
            AkResamplingPhaseVocoder::fn_710095F720(m_pInputBuffers[0].m_uSize);
        else
            AkResamplingPhaseVocoder::fn_710095F720(in_bOption2 ? m_uFFTSize : m_uFFTSize / 4);
        for (AkUInt32 i = 0; i < m_uNumChannels; i++) {
            AkPhaseVocoderChannel* pChannel = &m_pChannels[i];
            pChannel->m_Bins.fn_7100951DB0(m_uFFTSize, in_bOption2);
            pChannel->m_FreqWindows[0].m_bReady = false;
            pChannel->m_FreqWindows[1].m_bReady = false;
            pChannel->m_FreqWindows[2].m_bReady = false;
        }
    }
    m_fResamplingPos = 0.0f;
}
