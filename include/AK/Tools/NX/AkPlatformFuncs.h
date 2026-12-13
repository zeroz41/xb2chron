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

}  // namespace AKPLATFORM

#endif
