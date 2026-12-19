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
    // Init: keeps the size, clears the positions and allocates in_uSize floats (AK_InsufficientMemory without them).
    AKRESULT fn_710095E7D0(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uSize);
    void fn_710095E830(AK::IAkPluginMemAlloc* in_pAllocator);  // Term
    void fn_710095E880();                                      // Reset
    // Copies in_uNumFrames held frames to out_pfBuffer (zero-padding a short buffer when in_bZeroPad, else failing).
    bool fn_710095E8C0(AkReal32* out_pfBuffer, AkUInt32 in_uNumFrames, bool in_bZeroPad);
    // Drops up to in_uNumFrames held frames; returns how many.
    AkUInt32 fn_710095E9B0(AkUInt32 in_uNumFrames);

    AkUInt32 m_uSize;        // 0x00: in floats
    AkUInt32 m_uWritePos;    // 0x04: TUnk_95F7A0's push writes here and wraps it at m_uSize (role inferred)
    AkUInt32 m_uReadPos;     // 0x08: fn_710095E8C0 reads from here (role inferred)
    AkUInt32 m_uFramesUsed;  // 0x0C
    AkReal32* m_pfBuffer;    // 0x10
};

// A CircularBuffer with one more value (0x20 bytes): its Init fn_710095E470 keeps the value at 0x18, then runs
// CircularBuffer's Init. Named after its Init; the name is not the original's.
class TUnk_95E470 : public CircularBuffer {
public:
    AKRESULT fn_710095E470(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uSize, AkUInt32 in_uValue);
    // 0 while frames are held; else how far m_uReadPos is behind m_uWritePos - in_uFrames + m_uValue (wrapped at
    // m_uSize). Called by fn_710095F060 (role unproven).
    AkUInt32 fn_710095E430(AkUInt32 in_uFrames);

    AkUInt32 m_uValue;  // 0x18 (role unproven)
};

// A CircularBuffer that resamples what it is given (0x28 bytes; inferred the SDK's resampling circular buffer of
// Plugins/Common: one per channel in AkResamplingPhaseVocoder's m_pInputBuffers). Its push interpolates linearly
// between the input frames at a fractional read index that advances by the resampling factor. The class name is not
// the original's (named after its reset); member names are roles.
class TUnk_95F7A0 : public CircularBuffer {
public:
    // Reset: clears the buffer and the interpolation state, then counts in_uInitialFrames silent frames as ready.
    void fn_710095F7A0(AkUInt32 in_uInitialFrames);
    // Push of the input frames into the buffer's own data (returns the input frames consumed).
    AkUInt16 fn_710095F7F0(AkReal32* in_pfInput, AkUInt32 in_uNumFrames, AkReal32 in_fResamplingFactor);
    // The push into a given data block (m_pfBuffer for fn_710095F7F0).
    AkUInt16 fn_710095F800(AkReal32* in_pfInput, AkUInt32 in_uNumFrames, AkReal32 in_fResamplingFactor,
                           AkReal32* io_pfData);

    AkReal32 m_fPastValue;   // 0x18: the last input frame of the previous push (interpolated from at index < 0)
    double m_dReadIndex;   // 0x20: the fractional input index of the next output frame
};

#endif
