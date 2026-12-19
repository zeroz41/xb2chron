#ifndef PLUGINS_EFFECTS_COMMON_ALLPASSFILTER_H
#define PLUGINS_EFFECTS_COMMON_ALLPASSFILTER_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "Plugins/Effects/Common/DelayLine.h"

// The room reverb's 0x320-byte processing block (CAkRoomVerbFX +0x150, allocated by its Init with
// "AkRoomVerbFX.cpp" line 438, first word cleared and the rest memset). Only Term fn_71009C7090, Reset fn_71009C70E0
// and the processing fn_71009C7100 are known; the split puts them in AllpassFilter.cpp (no string ties them to a
// file). Member names are roles (not the original's).
class TUnk_9C7090 {
public:
    // Term: frees the buffer and clears its length.
    void fn_71009C7090(AK::IAkPluginMemAlloc* in_pAllocator);
    // Reset: clears the buffer.
    void fn_71009C70E0();

    AkUInt32 uBufferLength;  // 0x00: in floats
    AkReal32* pfBuffer;      // 0x08
    AkUInt8 pad_10[0x310];
};

// The three output buffers fn_71009C8380 takes by value (fn_71009C8340 builds it from three pointer arguments).
struct TUnk_9C8380Outputs {
    AkReal32* pfOut[3];
};

// A four-line feedback delay group of the room reverb (0x90 bytes; CAkRoomVerbFX holds an array of 0xA8-byte entries
// starting with one, followed by a DelayLine): four delay lines and a one-pole damping filter per line, whose
// coefficients Init fn_71009C7840 and fn_71009C76C0 compute from the reverb time. The split puts its members in
// AllpassFilter.cpp (no string ties them to a file). Names are roles (not the original's).
class TUnk_9C7A40 {
public:
    struct LowpassState {
        AkReal32 fMem;  // cleared by Reset
        AkReal32 fB0;
        AkReal32 fA1;
    };

    // Damping coefficients from the reverb time (fn_71009C76C0).
    void fn_71009C76C0(AkReal32 in_fReverbTime, AkReal32 in_fHFDamping, AkUInt32 in_uSampleRate);
    // Init: the four delay lines (lengths in in_puDelayLengths), then the damping coefficients.
    AKRESULT fn_71009C7840(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32* in_puDelayLengths, AkReal32 in_fReverbTime,
                           AkReal32 in_fHFDamping, AkUInt32 in_uSampleRate);
    // Term: the four delay lines.
    void fn_71009C7A40(AK::IAkPluginMemAlloc* in_pAllocator);
    // Reset: the four delay lines and the filter memories.
    void fn_71009C7A90();
    // Processing entry points: each forwards to its body with the frame count moved second.
    void fn_71009C7AE0(AkReal32* io_pfBuffer, AkReal32* out_pfBuffer, AkUInt32 in_uNumFrames);
    void fn_71009C7B00(AkReal32* io_pfBuffer, AkUInt32 in_uNumFrames, AkReal32* out_pfBuffer);
    void fn_71009C7EF0(AkReal32* io_pfBuffer, AkReal32* out_pfBuffer1, AkReal32* out_pfBuffer2, AkUInt32 in_uNumFrames);
    void fn_71009C7F20(AkReal32* io_pfBuffer, AkUInt32 in_uNumFrames, AkReal32* out_pfBuffer1, AkReal32* out_pfBuffer2);
    void fn_71009C8340(AkReal32* io_pfBuffer, AkReal32* out_pfBuffer1, AkReal32* out_pfBuffer2, AkReal32* out_pfBuffer3,
                       AkUInt32 in_uNumFrames);
    void fn_71009C8380(AkReal32* io_pfBuffer, AkUInt32 in_uNumFrames, TUnk_9C8380Outputs in_outputs);

    DelayLine delayLines[4];       // 0x00
    LowpassState lowpassStates[4];  // 0x60
};

// An allpass filter (0x18 bytes): the class of "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/Common/AllpassFilter.cpp"
// (the string its Init fn_71009C8810 allocates the delay line with, line 41; class name from that file, the SDK's
// namespace not applied). Term fn_71009C88A0 and Reset fn_71009C88F0 follow Init in the binary (the split puts them
// in AkFXSrcSilence.cpp). The delay line holds two floats per frame (Init allocates and Reset clears length * 8
// bytes). Member names are roles (not the original's).
class AllpassFilter {
public:
    // Init: length (at least 1), 16-byte aligned delay line, gain.
    AKRESULT fn_71009C8810(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uDelayLineLength, AkReal32 in_fG);
    // Term: frees the delay line.
    void fn_71009C88A0(AK::IAkPluginMemAlloc* in_pAllocator);
    // Reset: clears the delay line.
    void fn_71009C88F0();

    AkUInt32 uDelayLineLength;  // 0x00
    AkReal32* pfDelay;          // 0x08: two floats per frame
    AkUInt32 uCurOffset;        // 0x10
    AkReal32 fG;                // 0x14
};

#endif
