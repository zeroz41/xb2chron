#ifndef UNIT_7100971350_H
#define UNIT_7100971350_H

#include "unit_7100979E10.h"
#include "unit_71009CF7B0.h"  // g_uSampleRate

// Wwise (Audiokinetic) 2024.1 interactive music: TUnk_ChainItem, an item of a chain context (declared in
// unit_7100979E10.h). No symbols, RTTI or donor: names are placeholders.

// Samples to milliseconds at g_uSampleRate, rounded half away from zero; inline at every use (inferred the SDK's
// AkTimeConv::SamplesToMilliseconds; the name is not the original's).
inline AkInt32 SamplesToMs(AkInt32 in_iSamples) {
    double fMs = (double)in_iSamples * 1000.0 / (double)g_uSampleRate;
    return (AkInt32)(fMs > 0.0 ? fMs + 0.5 : fMs - 0.5);
}

#endif
