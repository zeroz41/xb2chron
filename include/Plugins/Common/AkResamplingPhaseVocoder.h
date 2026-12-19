#ifndef PLUGINS_COMMON_AKRESAMPLINGPHASEVOCODER_H
#define PLUGINS_COMMON_AKRESAMPLINGPHASEVOCODER_H

#include "Plugins/Common/AkPhaseVocoder.h"

#include "Plugins/Common/CircularBuffer.h"

// The resampling phase vocoder (0x40 bytes): the class of
// "D:/wwise/SDK/source/SoundEngine/Plugins/Common/AkResamplingPhaseVocoder.cpp" (the string its Init fn_710095F540
// allocates the per-channel input buffers with; class name from that file, the SDK's own not applied). It extends
// AkPhaseVocoder: Init fn_710095F540 starts with AkPhaseVocoder's Init on the same object, Term fn_710095F680 ends with
// its Term, Reset fn_710095F720 calls its Reset. Field names are roles (not the original's).
class AkResamplingPhaseVocoder : public AkPhaseVocoder {
public:
    AkResamplingPhaseVocoder() : m_pInputBuffers(NULL) {}

    // Init: AkPhaseVocoder's Init, then one input ring buffer per channel (FFT size + a quarter).
    AKRESULT fn_710095F540(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uNumChannels, AkUInt32 in_uSampleRate,
                           AkUInt32 in_uFFTSize, AkUInt32 in_uOption);
    // Term: frees the input ring buffers, then AkPhaseVocoder's Term.
    void fn_710095F680(AK::IAkPluginMemAlloc* in_pAllocator);
    // Reset: AkPhaseVocoder's Reset and every input ring buffer's.
    void fn_710095F720(AkUInt32 in_uInitialFrames);

    TUnk_95F7A0* m_pInputBuffers;  // 0x38: one per channel (0x28 bytes each; reset by fn_710095F720)
};

#endif
