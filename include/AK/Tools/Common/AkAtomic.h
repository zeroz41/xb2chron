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

// The SDK's sequentially consistent load and increment (inferred AkAtomicLoad32 / AkAtomicInc32: ldar, ldaddal; the
// audio manager's RenderAudio fn_71009DCA00).
inline AkInt32 AkAtomicLoad32(volatile AkInt32* pSrc) {
    return __atomic_load_n(pSrc, __ATOMIC_SEQ_CST);
}

inline AkInt32 AkAtomicInc32(volatile AkInt32* pValue) {
    return __atomic_add_fetch(pValue, 1, __ATOMIC_SEQ_CST);
}

// A full barrier (dmb ish; inferred AkMemoryBarrier).
inline void AkMemoryBarrier() {
    __atomic_thread_fence(__ATOMIC_SEQ_CST);
}

// The SDK's pointer atomics (inferred AkAtomicLoadPtr / AkAtomicStorePtr / AkAtomicCasPtr: ldar, stlr and a
// sequentially consistent compare-and-swap that answers whether it stored; the pipeline buffer cache's lists).
template <typename T>
inline T* AkAtomicLoadPtr(T* volatile* pSrc) {
    return __atomic_load_n(pSrc, __ATOMIC_SEQ_CST);
}

template <typename T>
inline void AkAtomicStorePtr(T* volatile* pDest, T* value) {
    __atomic_store_n(pDest, value, __ATOMIC_SEQ_CST);
}

template <typename T>
inline bool AkAtomicCasPtr(T* volatile* pDest, T* proposed, T* expected) {
    return __atomic_compare_exchange_n(pDest, &expected, proposed, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
}

#endif
