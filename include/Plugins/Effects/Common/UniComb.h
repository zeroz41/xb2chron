#ifndef PLUGINS_EFFECTS_COMMON_UNICOMB_H
#define PLUGINS_EFFECTS_COMMON_UNICOMB_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// One universal comb filter (0x38 bytes, one per processed channel of the flanger): the class of
// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/Common/UniComb.cpp" (the string its Init fn_710094BA90 allocates
// the delay line with); class name from that file, the SDK's namespace (DSP, inferred) not applied. Field names are
// roles read from Init, its parameter setter fn_710094BB60, Term and Reset (not the original's).
class UniComb {
public:
    // Init: stores the gains and delay times, allocates the delay line (fn_710094BA90).
    // SetParams: new gains and modulation depth (fn_710094BB60).
    // Term: frees the delay line and clears its length.
    void fn_710094BBB0(AK::IAkPluginMemAlloc* in_pAllocator);
    // Reset: clears the delay line and its write position.
    void fn_710094BC00();

    AkUInt32 uDelayLength;      // 0x00: rounded up to 4 frames, at least 8
    AkUInt32 uModDepthFrames;   // 0x04
    AkUInt32 uDelayLineLength;  // 0x08: 2 * delay + 1024 floats
    AkReal32* pfDelayLine;      // 0x10
    AkUInt32 uWritePos;         // 0x18
    AkReal32 fGains[7];         // 0x1C: Init's and SetParams' float arguments
};

#endif
