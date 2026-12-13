#ifndef UNIT_7100993CA0_H
#define UNIT_7100993CA0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise's Opus WEM helpers placed before the Ogg/Opus library code of unit_7100993CA0 (no symbols; the names are not
// the original's). The Opus decoder (TUnk_E56D98, unit_7100990A50) and fn_7100AD2900 call them.

// The 'fmt ' chunk of an Opus WEM (format tag 0x3041, at least 0x24 bytes): a WAVEFORMATEX-like head, the Wwise
// channel configuration, then the Opus fields fn_7100990AC0 reads. The names after uChannelConfig are not the
// original's (roles from fn_7100990AC0).
struct TUnk_OpusWemFormat {
    AkUInt16 wFormatTag;          // 0x3041
    AkUInt16 nChannels;
    AkUInt32 nSamplesPerSec;
    AkUInt32 nAvgBytesPerSec;
    AkUInt16 nBlockAlign;
    AkUInt16 wBitsPerSample;
    AkUInt16 cbSize;
    AkUInt16 wSamplesPerBlock;    // +0x12: the decoder's frame size (divisor of positions)
    AkChannelConfig uChannelConfig;  // +0x14
    AkUInt32 uTotalFrames;        // +0x18: the decoder keeps it minus one as the last frame (role unproven)
    AkUInt32 uSeekTableSize;      // +0x1C: the size fn_7100A862D0 gets with the seek data (role unproven)
    AkInt16 iPreSkip;             // +0x20: added to sample positions (role unproven)
    AkUInt8 uVersion;             // +0x22: must be 1 (role unproven)
    AkUInt8 uMappingFamily;       // +0x23: the Opus channel mapping family
};

// Whether the format is one this decoder plays: version 1, the channel count of its configuration, the mapping
// family of that configuration and a seek table.
bool fn_7100993CA0(const TUnk_OpusWemFormat* in_pFormat);
// The Opus mapping family (0 mono/stereo, 1 surround, 255 none) and coupled stream count of a channel configuration.
void fn_7100993D60(const AkChannelConfig& in_config, AkUInt32* out_pMappingFamily, AkUInt32* out_pCoupledStreams);
// Fills a 255-byte Opus channel mapping: the given one (identity when none) for the first in_iChannels, 255 after.
void fn_7100993E40(AkInt32 in_iChannels, const AkUInt8* in_pMapping, AkUInt8* out_pMapping);

#endif
