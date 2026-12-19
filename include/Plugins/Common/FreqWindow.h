#ifndef PLUGINS_COMMON_FREQWINDOW_H
#define PLUGINS_COMMON_FREQWINDOW_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100951D60.h"

// One frequency-domain window of the phase vocoders (0x10 bytes): the class of
// "D:/wwise/SDK/source/SoundEngine/Plugins/Common/FreqWindow.cpp" (the string its allocator fn_710095F930 passes);
// class name from that file, the SDK's own (inferred CAkFreqWindow in namespace DSP) not applied. Field names are
// roles read from the members (not the original's).
// One bin: real and imaginary parts (KISS FFT's complex layout; the name is not the original's).
struct FreqWindowBin {
    AkReal32 r;
    AkReal32 i;
};

class FreqWindow {
public:
    // Alloc: m_uSize bins (fn_710095F930, AkPhaseVocoderClassic's fn_710095ED20 calls it).
    AKRESULT fn_710095F930(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uSize);
    // Free: releases the bins and clears the ready flag.
    void fn_710095F990(AK::IAkPluginMemAlloc* in_pAllocator);
    // Converts the window's own bins (Cartesian to polar: magnitude and atan2 phase), fn_710095FA00 on m_pBins.
    void fn_710095F9E0();
    void fn_710095FA00(FreqWindowBin* io_pBins);
    // Forward FFT of in_pIn into the window's bins (fn_7100953E00 with the vocoder's FFT state and scratch), then
    // marks the window ready and Cartesian. AkResamplingPhaseVocoder's Execute fn_710095F060 calls it; it passes the
    // frame count in in_uNumFrames, which the transform does not use.
    void fn_710095FD80(const AkFFTComplex* in_pIn, AkUInt32 in_uNumFrames, const AkFFTState* in_pFFTState,
                       AkFFTComplex* io_pScratch);

    FreqWindowBin* m_pBins;  // 0x00: m_uSize bins
    AkUInt32 m_uSize;        // 0x08
    bool m_bReady;           // 0x0C: set by the FFT step (fn_710095FD80), cleared by Free
    bool m_bPolar;           // 0x0D: cleared with it by the FFT step
};

#endif
