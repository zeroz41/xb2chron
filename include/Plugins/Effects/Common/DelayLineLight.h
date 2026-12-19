#ifndef PLUGINS_EFFECTS_COMMON_DELAYLINELIGHT_H
#define PLUGINS_EFFECTS_COMMON_DELAYLINELIGHT_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// A float delay line (0x18 bytes): the class of "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/Common/DelayLineLight.cpp"
// (the string its Init allocates the buffer with; class name from that file). The harmonizer keeps one per channel to
// delay its dry path. Init fn_710095E9E0 rounds the length down to a multiple of 4 and allocates it; Term
// fn_710095EA50 and Reset fn_710095EAA0 follow it in the binary (the split puts them in AkPhaseVocoderClassic.cpp).
// Member names are roles (not the original's).
class DelayLineLight {
public:
    DelayLineLight() : uDelayLineLength(0), pfDelay(NULL), uCurOffset(0) {}

    AKRESULT fn_710095E9E0(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uDelayLineLength);
    void fn_710095EA50(AK::IAkPluginMemAlloc* in_pAllocator);
    void fn_710095EAA0();
    // Process: swaps the buffer with the delay line four frames at a time (wrapping at the end); the harmonizer's
    // fn_71009605C0 calls it. It follows Reset in the binary (the split puts it in AkPhaseVocoderClassic.cpp).
    void fn_710095EAE0(AkReal32* io_pfBuffer, AkUInt32 in_uNumFrames);

    AkUInt32 uDelayLineLength;  // 0x00
    AkReal32* pfDelay;          // 0x08
    AkUInt32 uCurOffset;        // 0x10
};

#endif
