// "D:/wwise/SDK/source/SoundEngine/Plugins/Common/AkPhaseVocoder.cpp".
#include "Plugins/Common/AkPhaseVocoder.h"

AkPhaseVocoder::AkPhaseVocoder() : m_pFFTState(NULL), m_pFFTScratch(NULL), m_uNumChannels(0), m_uFFTSize(0) {}

AkPhaseVocoder::~AkPhaseVocoder() {}

AKRESULT AkPhaseVocoder::fn_7100951B80(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uNumChannels,
                                       AkUInt32 in_uSampleRate, AkUInt32 in_uFFTSize, AkUInt32 in_uOption) {
    m_uNumChannels = in_uNumChannels;
    m_uFFTSize = in_uFFTSize;
    m_uSampleRate = in_uSampleRate;
    AKRESULT eResult = AK_InsufficientMemory;
    m_pFFTState = static_cast<AkFFTState*>(in_pAllocator->Malloc(
        fn_7100953760(1, in_uFFTSize), "D:/wwise/SDK/source/SoundEngine/Plugins/Common/AkPhaseVocoder.cpp", 49));
    if (m_pFFTState) {
        fn_71009539E0(m_pFFTState, 1, m_uFFTSize, in_uOption);
        m_pFFTScratch = in_pAllocator->Malloc(fn_71009539D0(m_pFFTState),
                                              "D:/wwise/SDK/source/SoundEngine/Plugins/Common/AkPhaseVocoder.cpp", 54);
        if (m_pFFTScratch)
            eResult = AK_Success;
    }
    return eResult;
}

void AkPhaseVocoder::fn_7100951C40(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (m_pFFTState) {
        in_pAllocator->Free(m_pFFTState);
        m_pFFTState = NULL;
    }
    if (m_pFFTScratch) {
        in_pAllocator->Free(m_pFFTScratch);
        m_pFFTScratch = NULL;
    }
    m_TimeWindow.fn_710095DFA0(in_pAllocator);
}

void AkPhaseVocoder::fn_7100951CB0() {
    m_uFrameIndex = 0;
    m_bInitPhases = true;
    m_bInputStartFill = true;
    m_bOutputReady = false;
}

AKRESULT AkPhaseVocoderChannelBins::fn_7100951CD0(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uFFTSize) {
    m_pfBins = static_cast<AkReal32*>(in_pAllocator->Malloc(
        (in_uFFTSize / 2 + 1) * sizeof(AkReal32), "D:/wwise/SDK/source/SoundEngine/Plugins/Common/AkPhaseVocoder.cpp", 86));
    if (!m_pfBins) {
        return AK_InsufficientMemory;
    }
    return m_buffer.fn_710095E470(in_pAllocator, in_uFFTSize, in_uFFTSize);
}
