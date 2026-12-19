// The AkFDNReverbFX registration (id 115; its factory reads "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFDNReverb/AkFDNReverbFX.cpp"). The
// SDK places it in AkFDNReverbFX.cpp; the current split puts the start of this unit's range on it.
#include "AK/SoundEngine/Common/IAkPlugin.h"

AK_IMPLEMENT_PLUGIN_FACTORY(AkFDNReverbFX, AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, 115)

// FreqWindow.cpp

#include "Plugins/Common/FreqWindow.h"

AKRESULT FreqWindow::fn_710095F930(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uSize) {
    m_uSize = in_uSize;
    m_pBins = (FreqWindowBin*)in_pAllocator->Malloc(in_uSize * sizeof(FreqWindowBin),
                                                    "D:/wwise/SDK/source/SoundEngine/Plugins/Common/FreqWindow.cpp", 27);
    return m_pBins ? AK_Success : AK_InsufficientMemory;
}

void FreqWindow::fn_710095F990(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (m_pBins) {
        in_pAllocator->Free(m_pBins);
        m_pBins = NULL;
    }
    m_bReady = false;
}

void FreqWindow::fn_710095F9E0() { fn_710095FA00(m_pBins); }

void FreqWindow::fn_710095FD80(const AkFFTComplex* in_pIn, AkUInt32 in_uNumFrames, const AkFFTState* in_pFFTState,
                               AkFFTComplex* io_pScratch) {
    // The bins are the FFT's complex values (same 8-byte layout).
    fn_7100953E00(in_pIn, reinterpret_cast<AkFFTComplex*>(m_pBins), io_pScratch, in_pFFTState);
    m_bReady = true;
    m_bPolar = false;
}
