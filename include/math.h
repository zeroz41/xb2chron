#ifndef MATH_H
#define MATH_H

// The C library's math functions, as the module imports them from NintendoSDK.

#ifdef __cplusplus
extern "C" {
#endif

float sqrtf(float x);
double sqrt(double x);
float sinf(float x);
float cosf(float x);
float acosf(float x);
float asinf(float x);
float atanf(float x);
float atan2f(float y, float x);
float tanf(float x);
float fabsf(float x);
float fmaxf(float x, float y);
float fminf(float x, float y);
float floorf(float x);
float fmodf(float x, float y);
float modff(float x, float* integral);
float ceilf(float x);
double ceil(double x);
float log2f(float x);
double log2(double x);
float logf(float x);
float powf(float x, float y);
float expf(float x);
float exp2f(float x);

// the number classes libc++'s fpclassify and isnan family name (the Switch 2 build's libc++ 19); musl's values
#define FP_NAN 0
#define FP_INFINITE 1
#define FP_ZERO 2
#define FP_SUBNORMAL 3
#define FP_NORMAL 4

#ifdef __cplusplus
}

// the C++ library's overload for a float (an assertion in WindBlender::changeNode cites `abs(time)`); libc++ 19's
// own <math.h> (the Switch 2 build) has it already
#if !defined(_LIBCPP_VERSION) || _LIBCPP_VERSION < 190000
inline float abs(float x) {
    return ::fabsf(x);
}
#endif
#endif

#endif
