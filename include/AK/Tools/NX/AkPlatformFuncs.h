#ifndef AK_TOOLS_NX_AKPLATFORMFUNCS_H
#define AK_TOOLS_NX_AKPLATFORMFUNCS_H

#include <string.h>

#include "AK/SoundEngine/Common/IAkPlugin.h"

namespace AKPLATFORM {

// The byte count is 32-bit: callers' sizes are computed in 32 bits, then widened (the parametric EQ's Reset).
inline void AkMemSet(void* pDestination, AkInt32 iValue, AkUInt32 uNumBytes) {
    memset(pDestination, iValue, uNumBytes);
}

}  // namespace AKPLATFORM

#endif
