#ifndef PLUGINS_COMMON_AKPHASEVOCODERCLASSIC_H
#define PLUGINS_COMMON_AKPHASEVOCODERCLASSIC_H

#include "Plugins/Common/AkResamplingPhaseVocoder.h"

#include "Plugins/Common/FreqWindow.h"

// One channel's analysis/synthesis state (0x60 bytes: the output buffer and bins set up by fn_7100951CD0 and three
// FreqWindows; Init sets all three up with the FFT size, Reset clears their ready flags). The name is not the
// original's.
struct AkPhaseVocoderChannel {
    AkPhaseVocoderChannelBins m_Bins;  // 0x00
    FreqWindow m_FreqWindows[3];       // 0x30
};

// The phase vocoder the harmonizer runs per voice (0x50 bytes): the class of
// "D:/wwise/SDK/source/SoundEngine/Plugins/Common/AkPhaseVocoderClassic.cpp" (the string its Init fn_710095ED20
// allocates the per-channel states with; class name from that file, the SDK's own not applied). It extends
// AkResamplingPhaseVocoder: Init fn_710095ED20 starts with its Init on the same object, Term fn_710095EEC0 starts with its
// Term, Reset fn_710095EF80 calls its Reset; all three own m_pChannels, which AkResamplingPhaseVocoder's code never
// touches. Field names are roles (not the original's).
class AkPhaseVocoderClassic : public AkResamplingPhaseVocoder {
public:
    AkPhaseVocoderClassic() : m_pChannels(NULL) {}

    // Init: AkResamplingPhaseVocoder's Init, the time window, then one channel state per channel.
    AKRESULT fn_710095ED20(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uNumChannels, AkUInt32 in_uSampleRate,
                           AkUInt32 in_uFFTSize, AkUInt32 in_uOption);
    // Term: AkResamplingPhaseVocoder's Term, then frees the channel states.
    void fn_710095EEC0(AK::IAkPluginMemAlloc* in_pAllocator);
    // Reset: rearms the input buffers (whole window, or a quarter, by the two flags) and clears the channel states.
    void fn_710095EF80(bool in_bOption1, bool in_bOption2);

    AkPhaseVocoderChannel* m_pChannels;  // 0x40: one per channel
    AkReal32 m_fResamplingPos;           // 0x48: Reset zeroes it, Execute fn_710095F060 reads it
};

#endif
