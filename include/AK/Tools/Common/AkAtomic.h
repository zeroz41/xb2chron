#ifndef AK_TOOLS_COMMON_AKATOMIC_H
#define AK_TOOLS_COMMON_AKATOMIC_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// The SDK's atomic helpers (inferred names AkAtomicStore32 / AkAtomicDec32: a release store, and a sequentially
// consistent decrement that answers the new value).
inline void AkAtomicStore32(volatile AkInt32* pDest, AkInt32 value) {
    __atomic_store_n(pDest, value, __ATOMIC_RELEASE);
}

inline AkInt32 AkAtomicDec32(volatile AkInt32* pValue) {
    return __atomic_sub_fetch(pValue, 1, __ATOMIC_SEQ_CST);
}

#endif
