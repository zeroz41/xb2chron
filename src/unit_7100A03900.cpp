// Wwise (Audiokinetic) pipeline buffer code of unit_7100A03900 (no symbols): the buffers' per-channel-count cache and
// the channel index functions. The names are not the original's.
#include "unit_7100A03900.h"
#include "unit_7100A02D00.h"
#include "unit_71009CF7B0.h"  // g_uNumSamplesPerFrame
#include "AK/Tools/Common/AkAtomic.h"
#include <string.h>

// lbl_71011CABB0: the cache's lists, by channel count - 1 (proposed name; not the original's).
static TUnk_CachedBuffer* s_apCachedBuffers[36];

void fn_7100A04090() {
    memset(s_apCachedBuffers, 0, sizeof(s_apCachedBuffers));
}

void fn_7100A040C0() {
    for (AkUInt64 i = 0; i < 36; i++) {
        TUnk_CachedBuffer* pPrev = 0;
        TUnk_CachedBuffer* pItem = s_apCachedBuffers[i];
        while (pItem) {
            TUnk_CachedBuffer* pNext = AkAtomicLoadPtr(&pItem->m_pNext);
            if (++pItem->m_uAge > 3) {
                if (pPrev) {
                    pPrev->m_pNext = pNext;
                } else {
                    s_apCachedBuffers[i] = pNext;
                }
                fn_710096C3B0(5, pItem);
            } else {
                pPrev = pItem;
            }
            pItem = pNext;
        }
    }
}

void fn_7100A04160() {
    for (AkUInt64 i = 0; i < 36; i++) {
        TUnk_CachedBuffer* pItem = s_apCachedBuffers[i];
        while (pItem) {
            TUnk_CachedBuffer* pNext = AkAtomicLoadPtr(&pItem->m_pNext);
            fn_710096C3B0(5, pItem);
            pItem = pNext;
        }
        s_apCachedBuffers[i] = 0;
    }
}

AkUInt8 fn_7100A04430(const AkChannelConfig& in_config, AkUInt8 in_uIndex) {
    return in_uIndex;
}

// lbl_7100C4489A: the pipeline index of each channel, by channel count - 1 (proposed name; not the original's).
static const AkUInt8 s_aChannelIndices[8][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0}, {0, 1, 0, 0, 0, 0, 0, 0}, {0, 2, 1, 0, 0, 0, 0, 0}, {0, 1, 2, 3, 0, 0, 0, 0},
    {0, 2, 1, 3, 4, 0, 0, 0}, {0, 2, 1, 3, 4, 5, 0, 0}, {0, 2, 1, 3, 4, 5, 6, 0}, {0, 2, 1, 5, 6, 3, 4, 7},
};

AkUInt8 fn_7100A044A0(const AkChannelConfig& in_config, AkUInt8 in_uIndex) {
    return s_aChannelIndices[in_config.uNumChannels - 1][in_uIndex];
}
