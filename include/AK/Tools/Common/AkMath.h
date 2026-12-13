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


// Decibels to linear gain the SDK's fast way (inferred AkMath::FastdBToLin): 0 when |dB/20| > 37, 1 at 0 dB, else
// the exponent bits of 2^(dB * log2(10) / 20) times a quadratic fit of the mantissa.
inline AkReal32 FastdBToLin(AkReal32 in_fdB) {
    AkReal32 fExp = in_fdB * 0.05f;
    if (fabsf(fExp) > 37.0f)
        return 0.0f;
    if (fExp == 0.0f)
        return 1.0f;
    union {
        AkReal32 f;
        AkUInt32 u;
    } exponent, mantissa;
    AkUInt32 bits = (AkUInt32)(in_fdB * 1393317.625f + 1065353216.0f);
    exponent.u = bits & 0xFF800000;
    mantissa.u = (bits & 0x007FFFFF) | 0x3F800000;
    return ((0.32518977f * mantissa.f + 0.020805772f) * mantissa.f + 0.65304345f) * exponent.f;
}

// Base-10 logarithm the SDK's fast way (inferred AkMath::FastLog10): the exponent bits times log10(2) plus a rational
// fit of the mantissa m in [1, 2), 1.1581186 * (m^3 - 1) / (m + 1)^3.
inline AkReal32 FastLog10(AkReal32 in_fX) {
    union {
        AkReal32 f;
        AkUInt32 u;
    } num;
    num.f = in_fX;
    AkUInt32 uBits = num.u;
    num.u = (uBits & 0x007FFFFF) | 0x3F800000;
    AkReal32 fExp = (AkReal32)((AkInt32)((uBits >> 23) & 0xFF) - 127);
    AkReal32 fMantissa = num.f;
    AkReal32 fNum = 1.1581186f * fMantissa * fMantissa * fMantissa - 1.1581186f;
    AkReal32 fPlusOne = fMantissa + 1.0f;
    return fNum / (fPlusOne * fPlusOne * fPlusOne) + fExp * 0.30103f;
}

// Linear gain to decibels with FastLog10 (inferred AkMath::FastLinTodB): 1e-38 is added so that 0 stays finite.
inline AkReal32 FastLinTodB(AkReal32 in_fLinValue) {
    return FastLog10(in_fLinValue + 1.0e-38f) * 20.0f;
}

// Whether a float is neither infinite nor NaN: its exponent bits are not all set (inferred the SDK's
// AkMath::IsValidFloatInput; fn_71009D28D0 tests the bits with bics against 0x7F800000).
inline bool IsValidFloatInput(AkReal32 in_fValue) {
    union {
        AkReal32 f;
        AkUInt32 u;
    } value;
    value.f = in_fValue;
    return (value.u & 0x7F800000) != 0x7F800000;
}

// The same for a double (fn_71009D20D0 tests a 64-bit position's bits with bics against 0x7FF0000000000000).
inline bool IsValidFloatInput(double in_fValue) {
    union {
        double f;
        AkUInt64 u;
    } value;
    value.f = in_fValue;
    return (value.u & 0x7FF0000000000000) != 0x7FF0000000000000;
}

}  // namespace AK

#endif
