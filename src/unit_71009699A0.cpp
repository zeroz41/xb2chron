#include "unit_71009699A0.h"

#include "AK/SoundEngine/unit_7100B66060.h"
#include "AK/Tools/Common/AkLock.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_7100ACD620.h"

void TUnk_96A5E0::fn_710096A5E0() {
    m_mutex.Lock();
    for (;;) {
        AkInt32 lCount = __atomic_load_n(&m_lCount, __ATOMIC_SEQ_CST);
        AkInt32 lNewCount = lCount - 1;
        // The readers' path comes first: with the swap after it, the count test stays `subs w9, w8, #1` + `b.ge`.
        if (lNewCount >= 0) {
            // Readers hold it: spin for a while, then sleep until they are gone, then wait on the event.
            if (__atomic_load_n(&m_lCount, __ATOMIC_SEQ_CST) != 0) {
                AkInt64 deadline = nn::os::GetSystemTick().GetInt64Value() + (AkInt64)(g_fFreqRatio * 0.01);
                while (__atomic_load_n(&m_lCount, __ATOMIC_SEQ_CST) != 0) {
                    __builtin_arm_yield();
                    if (nn::os::GetSystemTick().GetInt64Value() > deadline) {
                        break;
                    }
                }
                while (__atomic_load_n(&m_lCount, __ATOMIC_SEQ_CST) != 0) {
                    fn_7100AD01F0();
                }
            }
            __atomic_fetch_add(&m_lWaiters, 1, __ATOMIC_SEQ_CST);
            if (__atomic_load_n(&m_lCount, __ATOMIC_SEQ_CST) != 0) {
                nn::os::WaitEvent(&m_event);
            }
            __atomic_fetch_add(&m_lWaiters, -1, __ATOMIC_SEQ_CST);
            continue;
        }
        if (__atomic_compare_exchange_n(&m_lCount, &lCount, lNewCount, false, __ATOMIC_SEQ_CST,
                                        __ATOMIC_SEQ_CST)) {
            break;
        }
    }
    m_pOwner = nn::os::GetCurrentThread();
}

void* TUnk_E53E38::Malloc(size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine) {
    return fn_710096A220(in_uSize, 4);
}

void* TUnk_E53E38::Malign(size_t in_uSize, size_t in_uAlignment, const char* in_pszFile, AkUInt32 in_uLine) {
    return fn_710096A220(in_uSize, in_uAlignment);
}

// The block's size is the word before it (fn_710096A220's block header).
void* TUnk_E53E38::Realloc(void* in_pMemAddress, size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine) {
    void* pNew = fn_710096A220(in_uSize, 4);
    if (in_pMemAddress && pNew) {
        size_t uOldSize = static_cast<const size_t*>(in_pMemAddress)[-1];
        AKPLATFORM::AkMemCpy(pNew, in_pMemAddress, AkMin(uOldSize, in_uSize));
    }
    return pNew;
}

void* TUnk_E53E38::ReallocAligned(void* in_pMemAddress, size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                                  AkUInt32 in_uLine) {
    void* pNew = fn_710096A220(in_uSize, in_uAlignment);
    if (in_pMemAddress && pNew) {
        size_t uOldSize = static_cast<const size_t*>(in_pMemAddress)[-1];
        AKPLATFORM::AkMemCpy(pNew, in_pMemAddress, AkMin(uOldSize, in_uSize));
    }
    return pNew;
}

