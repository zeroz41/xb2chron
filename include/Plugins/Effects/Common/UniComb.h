#ifndef PLUGINS_EFFECTS_COMMON_UNICOMB_H
#define PLUGINS_EFFECTS_COMMON_UNICOMB_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// One universal comb filter (0x38 bytes, one per processed channel of the flanger): the class of
// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/Common/UniComb.cpp" (the string its Init fn_710094BA90 allocates
// the delay line with); class name from that file, the SDK's namespace (DSP, inferred) not applied. Field names are
// roles read from Init, its parameter setter fn_710094BB60, Term and Reset (not the original's).
class UniComb {
public:
    // The flanger constructs one per channel in place (every field zeroed).
    UniComb()
        : uDelayLength(0), uModDepthFrames(0), uDelayLineLength(0), pfDelayLine(NULL), uWritePos(0),
          fPrevFbackGain(0.0f), fPrevFfwdGain(0.0f), fPrevDryGain(0.0f), fFbackGain(0.0f), fFfwdGain(0.0f),
          fDryGain(0.0f) {}

    // Init: stores the gains and delay times, allocates the delay line (2 * delay + 1024 floats, line 47). The gains
    // come in the order the flanger passes its parameters (0x38, 0x34, 0x30); in_uMaxBufferLength (the global
    // context's GetMaxBufferLength) is unused.
    AKRESULT fn_710094BA90(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uDelayLength, AkUInt32 in_uMaxBufferLength,
                           AkReal32 in_fFbackGain, AkReal32 in_fFfwdGain, AkReal32 in_fDryGain, AkReal32 in_fModDepth);
    // SetParams: new gains and modulation depth.
    void fn_710094BB60(AkReal32 in_fFbackGain, AkReal32 in_fFfwdGain, AkReal32 in_fDryGain, AkReal32 in_fModDepth);
    // Term: frees the delay line and clears its length.
    void fn_710094BBB0(AK::IAkPluginMemAlloc* in_pAllocator);
    // Reset: clears the delay line and its write position.
    void fn_710094BC00();

    AkUInt32 uDelayLength;      // 0x00: rounded up to 4 frames, at least 8
    AkUInt32 uModDepthFrames;   // 0x04
    AkUInt32 uDelayLineLength;  // 0x08: 2 * delay + 1024 floats
    AkReal32* pfDelayLine;      // 0x10
    AkUInt32 uWritePos;         // 0x18
    // 0x1C..0x24: the gains in use (Init only); 0x28..0x30: the targets SetParams writes. Roles from the flanger's
    // parameter fields each one receives.
    AkReal32 fPrevFbackGain;  // 0x1C
    AkReal32 fPrevFfwdGain;   // 0x20
    AkReal32 fPrevDryGain;    // 0x24
    AkReal32 fFbackGain;      // 0x28
    AkReal32 fFfwdGain;       // 0x2C
    AkReal32 fDryGain;        // 0x30
};

#endif
