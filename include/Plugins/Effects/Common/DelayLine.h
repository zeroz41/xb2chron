#ifndef PLUGINS_EFFECTS_COMMON_DELAYLINE_H
#define PLUGINS_EFFECTS_COMMON_DELAYLINE_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// A float delay line (0x18 bytes): the class of "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/Common/DelayLine.cpp"
// (the string its Init fn_71009C67E0 allocates the buffer with, line 41; class name from that file, the SDK's
// namespace not applied). Init keeps at least 4 frames; Term fn_71009C6860 and Reset fn_71009C68B0 follow it in the
// binary (the split puts them in ERUnitDual.cpp). The room reverb's four-line groups hold four of them.
// Member names are roles (not the original's).
class DelayLine {
public:
    // Init: length (at least 4), buffer allocation, offset 0.
    AKRESULT fn_71009C67E0(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uDelayLineLength);
    // Term: frees the buffer.
    void fn_71009C6860(AK::IAkPluginMemAlloc* in_pAllocator);
    // Reset: clears the buffer.
    void fn_71009C68B0();

    AkUInt32 uDelayLineLength;  // 0x00
    AkReal32* pfDelay;          // 0x08
    AkUInt32 uCurOffset;        // 0x10
};

#endif
