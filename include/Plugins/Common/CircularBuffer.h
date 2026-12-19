#ifndef PLUGINS_COMMON_CIRCULARBUFFER_H
#define PLUGINS_COMMON_CIRCULARBUFFER_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// A float ring buffer (0x18 bytes): the class of "D:/wwise/SDK/source/SoundEngine/Plugins/Common/CircularBuffer.cpp"
// (the string its Init fn_710095E7D0 allocates with; class name from that file). Init keeps the length and clears the
// positions; Term fn_710095E830 frees the buffer; Reset fn_710095E880 clears it and the positions. Member names are
// roles (not the original's). fn_710095E8C0 copies frames out from 0x08 (wrapping at m_uSize) without consuming them
// and fn_710095E9B0 advances 0x08 and lowers 0x0C, so 0x08 is the read position and 0x0C the frames held. These four
// sit in DelayLineLight.cpp's split range (0x710095E830-0x710095E9DC): split lead, CircularBuffer.cpp ends at E9E0.
class CircularBuffer {
public:
    void fn_710095E830(AK::IAkPluginMemAlloc* in_pAllocator);  // Term
    void fn_710095E880();                                      // Reset
    // Copies in_uNumFrames held frames to out_pfBuffer (zero-padding a short buffer when in_bZeroPad, else failing).
    bool fn_710095E8C0(AkReal32* out_pfBuffer, AkUInt32 in_uNumFrames, bool in_bZeroPad);
    // Drops up to in_uNumFrames held frames; returns how many.
    AkUInt32 fn_710095E9B0(AkUInt32 in_uNumFrames);

    AkUInt32 m_uSize;        // 0x00: in floats
    AkUInt32 m_uWritePos;    // 0x04 (role unproven)
    AkUInt32 m_uReadPos;     // 0x08
    AkUInt32 m_uFramesUsed;  // 0x0C
    AkReal32* m_pfBuffer;    // 0x10
};

// A CircularBuffer with one more value (0x20 bytes): its Init fn_710095E470 keeps the value at 0x18, then runs
// CircularBuffer's Init. Named after its Init; the name is not the original's.
class TUnk_95E470 : public CircularBuffer {
public:
    AKRESULT fn_710095E470(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uSize, AkUInt32 in_uValue);

    AkUInt32 m_uValue;  // 0x18 (role unproven)
};

#endif
