#ifndef AK_TOOLS_COMMON_AKMATH_H
#define AK_TOOLS_COMMON_AKMATH_H

#include <math.h>

#include "AK/SoundEngine/Common/IAkPlugin.h"

namespace AK {

// Decibels to linear gain, 10^(dB/20) as 2^(dB * log2(10)/20): the effect parameter classes call exp2f with
// 0.1660964 (0x3E2A152D) times the value.
inline AkReal32 dBToLin(AkReal32 in_fdB) {
    return exp2f(in_fdB * 0.1660964f);
}

// Clamps a value to [in_fMin, in_fMax] (fminnm with the maximum, then fmaxnm with the minimum).
inline AkReal32 AkClamp(AkReal32 in_value, AkReal32 in_fMin, AkReal32 in_fMax) {
    return fmaxf(fminf(in_value, in_fMax), in_fMin);
}

}  // namespace AK

#endif
