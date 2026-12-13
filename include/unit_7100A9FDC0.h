#ifndef UNIT_7100A9FDC0_H
#define UNIT_7100A9FDC0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) mixing routines with no symbols; placeholders of unit_7100A9FDC0. The plug-in services' mixer
// (TUnk_E5CAE8 in AkPluginServices.h) forwards its entries here unchanged. Pointer parameters whose pointee type
// is not recovered stay void*; their names are roles.
struct AkRamp;

void fn_7100AA1810(void* in_pSrc, void* io_pDst, AkUInt32 in_uNumFrames);
void fn_7100AA1920(void* in_pSrc, void* io_pDst, AkUInt32 in_uNumFrames);
// Ramped mix of one channel: in_uNumFrames frames from in_fGain stepping by in_fStep per frame.
void fn_7100AA1930(void* in_pSrc, void* io_pDst, AkUInt32 in_uNumFrames, AkReal32 in_fGain, AkReal32 in_fStep);
// Mixes a buffer into a buffer of the given channel setup (the services pass it without the LFE) with a gain ramp;
// the last argument is 1 / the output buffer's maximum frame count.
void fn_7100AA1940(AkAudioBuffer* in_pInput, AkAudioBuffer* in_pOutput, AkChannelConfig in_channelConfig,
                   const AkRamp& in_gain, void* in_pArg4, void* in_pArg5, AkReal32 in_fOneOverNumFrames);
// Mixes a buffer into another with a gain ramp; the last argument is 1 / the input's valid frame count.
void fn_7100AA1950(AkAudioBuffer* in_pInput, AkAudioBuffer* in_pOutput, const AkRamp& in_gain,
                   AkReal32 in_fOneOverNumFrames);
void fn_7100AA1980(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, AkUInt32 in_uArg4);
void fn_7100AA1B80(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4, AkUInt32 in_uArg5,
                   AkUInt32 in_uArg6);
void fn_7100AA1BC0(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4, void* in_pArg5,
                   AkUInt32 in_uArg6);
void fn_7100AA1E50(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4, void* in_pArg5,
                   void* in_pArg6, AkUInt32 in_uArg7, AkUInt32 in_uArg8);

#endif
