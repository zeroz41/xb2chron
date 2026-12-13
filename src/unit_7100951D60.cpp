#include "Plugins/Common/AkPhaseVocoder.h"

#include "AK/Tools/NX/AkPlatformFuncs.h"

void AkPhaseVocoderChannelBins::fn_7100951D60(AK::IAkPluginMemAlloc* in_pAllocator) {
    m_buffer.fn_710095E830(in_pAllocator);
    if (m_pfBins) {
        in_pAllocator->Free(m_pfBins);
    }
}

void AkPhaseVocoderChannelBins::fn_7100951DB0(AkUInt32 in_uFFTSize, bool in_bFlag) {
    m_buffer.fn_710095E880();
    if (m_pfBins) {
        AKPLATFORM::AkMemSet(m_pfBins, 0, (in_uFFTSize / 2 + 1) * sizeof(AkReal32));
    }
    m_uCount = 0;
    m_bFlagB = in_bFlag;
}

AkUInt32 fn_71009539D0(const AkFFTState* in_pState) {
    return in_pState->m_uSize * sizeof(AkFFTComplex);
}

void fn_7100953EF0(const AkFFTComplex* in_pIn, AkFFTComplex* io_pA, AkFFTComplex* io_pB, const AkFFTState* in_pState) {
    fn_7100953C80(in_pIn, io_pA, io_pB, 1, in_pState);
}
