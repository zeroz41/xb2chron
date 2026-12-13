#ifndef UNIT_7100A02D00_H
#define UNIT_7100A02D00_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A02D00 with no symbols, no RTTI. The names are not the original's.

// A pipeline buffer (0x30 bytes): an AkAudioBuffer, then the position information a source's constructor sets to
// -1 / 1.0f / -1 / 1 (inferred SDK AkPipelineBuffer with AkBufferPosInformation).
class TUnk_A04380 : public AkAudioBuffer {
public:
    // Gives the data back: to the per-channel-count cache lbl_71011CABB0 when it holds a frame of
    // g_uNumSamplesPerFrame samples for at most 36 channels, else to pool 5; then clears the data and maximum.
    void fn_7100A04380();

    AkUInt32 pad_18[6];
};

#endif
