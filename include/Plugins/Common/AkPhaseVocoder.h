#ifndef PLUGINS_COMMON_AKPHASEVOCODER_H
#define PLUGINS_COMMON_AKPHASEVOCODER_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "Plugins/Common/TimeWindow.h"

// FFT helpers of the vocoders (code in unit_7100951D60; KISS-FFT-like real FFT setup, the SDK names unknown).
// fn_7100953760: bytes of the FFT state for (in_uKind, in_uSize); fn_71009539E0 sets the state up;
// fn_71009539D0: bytes of the scratch buffer the state needs (8 bytes per point of its size at +0x2C).
AkUInt32 fn_7100953760(AkUInt32 in_uKind, AkUInt32 in_uSize);
void fn_71009539E0(void* io_pState, AkUInt32 in_uKind, AkUInt32 in_uSize, AkUInt32 in_uOption);
AkUInt32 fn_71009539D0(void* in_pState);

// The phase vocoder base (0x38 bytes): the class of "D:/wwise/SDK/source/SoundEngine/Plugins/Common/AkPhaseVocoder.cpp"
// (the string its Init fn_7100951B80 allocates the FFT state and scratch with; class name from that file, the SDK's
// own not applied). Constructor fn_7100951B50 and the empty out-of-line destructor fn_7100951B70 precede that file's
// code; AkResamplingPhaseVocoder derives from it (its Init fn_710095F540 calls fn_7100951B80 on the same object, its
// Term fn_710095F680 tail-calls fn_7100951C40, its Reset fn_710095F720 calls fn_7100951CB0). Field names are roles
// (not the original's).
class AkPhaseVocoder {
public:
    AkPhaseVocoder();
    ~AkPhaseVocoder();

    // Init: keeps the channel count, sample rate and FFT size, allocates the FFT state and its scratch.
    AKRESULT fn_7100951B80(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uNumChannels, AkUInt32 in_uSampleRate,
                           AkUInt32 in_uFFTSize, AkUInt32 in_uOption);
    // Term: frees the FFT state, the scratch and the window.
    void fn_7100951C40(AK::IAkPluginMemAlloc* in_pAllocator);
    // Reset: clears the frame counter and rearms the start flags.
    void fn_7100951CB0();

    TimeWindow m_TimeWindow;      // 0x00
    void* m_pFFTState;            // 0x10
    void* m_pFFTScratch;          // 0x18
    AkUInt32 m_uNumChannels;      // 0x20
    AkUInt32 m_uSampleRate;       // 0x24
    AkUInt32 m_uFFTSize;          // 0x28
    AkUInt32 m_uFrameIndex;       // 0x2C: Reset zeroes it, Execute advances it
    bool m_bInitPhases;           // 0x30: Reset sets it
    bool m_bInputStartFill;       // 0x31: Reset sets it
    bool m_bOutputReady;          // 0x32: Reset clears it
};

#endif
