#include "unit_71009699A0.h"

#include "AK/SoundEngine/unit_7100B66060.h"
#include "AK/Tools/Common/AkLock.h"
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
