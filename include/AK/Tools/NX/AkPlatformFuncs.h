#ifndef AK_TOOLS_NX_AKPLATFORMFUNCS_H
#define AK_TOOLS_NX_AKPLATFORMFUNCS_H

#include <string.h>

#include "AK/SoundEngine/Common/IAkPlugin.h"

// The smaller of two values (the SDK's macro: mixed operand types follow the usual conversions, so an int length
// against a size_t compares unsigned).
#define AkMin(x1, x2) (((x1) < (x2)) ? (x1) : (x2))
#define AkMax(x1, x2) (((x1) > (x2)) ? (x1) : (x2))

namespace AKPLATFORM {

// The byte count is 32-bit: callers' sizes are computed in 32 bits, then widened (the parametric EQ's Reset).
inline void AkMemSet(void* pDestination, AkInt32 iValue, AkUInt32 uNumBytes) {
    memset(pDestination, iValue, uNumBytes);
}

// The byte count is 32-bit: the file package path builder passes a size_t length and copies its low 32 bits.
inline void AkMemCpy(void* pDest, const void* pSrc, AkUInt32 uSize) {
    memcpy(pDest, pSrc, uSize);
}

// The byte count is 32-bit: a sorted array's Erase passes (AkUInt32)(last - item) * sizeof(T) and the game shifts it
// in 32 bits (`lsl w2, w9, #4`: unit_7100A70AE0 fn_7100A74620, unit_7100A61E00 fn_7100A63760).
inline void AkMemMove(void* pDest, const void* pSrc, AkUInt32 uSize) {
    memmove(pDest, pSrc, uSize);
}

// Copies at most in_uDestMaxNumChars - 1 characters and terminates the copy (the stream task's SetStreamName,
// unit_7100B66060: strncpy of min(max - 1, strlen + 1) bytes, then a 0 at that index of the destination).
inline void SafeStrCpy(char* in_pDest, const char* in_pSrc, size_t in_uDestMaxNumChars) {
    size_t iSizeCopy = AkMin(in_uDestMaxNumChars - 1, strlen(in_pSrc) + 1);
    strncpy(in_pDest, in_pSrc, iSizeCopy);
    in_pDest[iSizeCopy] = '\0';
}

// Appends what fits of in_pSrc to in_pDest, a buffer of in_uDestMaxNumChars (TUnk_E4DC40::fn_71001967F0)
inline void SafeStrCat(char* in_pDest, const char* in_pSrc, size_t in_uDestMaxNumChars) {
    int iAvailableSize = (int)(in_uDestMaxNumChars - strlen(in_pDest) - 1);
    strncat(in_pDest, in_pSrc, AkMin((size_t)iAvailableSize, (size_t)(int)strlen(in_pSrc)));
}

}  // namespace AKPLATFORM

#endif
