#ifndef PLUGINS_COMMON_AKPHASEVOCODER_H
#define PLUGINS_COMMON_AKPHASEVOCODER_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "Plugins/Common/TimeWindow.h"

// The FFT state the vocoders run (fn_7100953760 sizes it, fn_71009539E0 builds it, fn_71009539D0 gives the scratch size).
#include "unit_7100951D60.h"
#include "Plugins/Common/CircularBuffer.h"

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
    AkFFTState* m_pFFTState;      // 0x10
    void* m_pFFTScratch;          // 0x18
    AkUInt32 m_uNumChannels;      // 0x20
    AkUInt32 m_uSampleRate;       // 0x24
    AkUInt32 m_uFFTSize;          // 0x28
    AkUInt32 m_uFrameIndex;       // 0x2C: Reset zeroes it, Execute advances it
    bool m_bInitPhases;           // 0x30: Reset sets it
    bool m_bInputStartFill;       // 0x31: Reset sets it
    bool m_bOutputReady;          // 0x32: Reset clears it
};

// The first part of AkPhaseVocoderClassic's per-channel state (0x30 bytes): a ring buffer and one float per FFT bin.
// Init fn_7100951CD0 (AkPhaseVocoder.cpp) allocates the bins and sets the ring buffer up; Term fn_7100951D60 and
// Reset fn_7100951DB0 follow it in the binary (the split starts unit_7100951D60 at Term: split lead, the three look
// like one file). Named after its role; the name is not the original's.
class AkPhaseVocoderChannelBins {
public:
    AKRESULT fn_7100951CD0(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uFFTSize);  // Init (not written)
    void fn_7100951D60(AK::IAkPluginMemAlloc* in_pAllocator);                             // Term
    void fn_7100951DB0(AkUInt32 in_uFFTSize, bool in_bFlag);                             // Reset

    TUnk_95E470 m_buffer;  // 0x00
    AkReal32* m_pfBins;    // 0x20: in_uFFTSize / 2 + 1 floats
    AkUInt32 m_uCount;     // 0x28: Reset zeroes it (role unproven)
    bool m_bFlagA;         // 0x2C (role unproven)
    bool m_bFlagB;         // 0x2D: Reset takes its flag (role unproven)
};

#endif
