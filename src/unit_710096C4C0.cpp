// The meter effect's registration (id 129, with its global callback). The SDK places it in
// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkMeter/AkMeterFX.cpp"; the current split ends this unit with it.
#include "Plugins/Effects/AkMeter/AkMeterFX.h"
#include "Plugins/Effects/AkMeter/AkMeterFXParams.h"
#include "unit_710096C4C0.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"

AK::PluginRegistration AkMeterFXRegistration(AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, 129, CreateAkMeterFX,
                                             CreateAkMeterFXParams, fn_710096EBB0, NULL);

void fn_710096C6E0(TUnk_96C6E0& out_settings) {
    out_settings.uNumBlocks = 1;
    out_settings.uBlockSize = 0x80000;
    out_settings.uLimitCount = 1;
    out_settings.uLimitSize = 0;
    out_settings.bDebugFlag = false;
}

TUnk_96C4C0Item* TUnk_1CA108::fn_710096C4C0(AkUInt32 in_uArg, AkUInt32 in_uSize) {
    TUnk_96C4C0Item** ppItem = AddLast();
    if (!ppItem) {
        return NULL;
    }
    *ppItem = NULL;
    TUnk_96C4C0Item* pItem = static_cast<TUnk_96C4C0Item*>(fn_710096C380(19, in_uSize, 256));
    AkUInt32 uLast = m_uLength - 1;
    if (!pItem) {
        m_uLength = uLast;
        return NULL;
    }
    m_pItems[uLast] = pItem;
    pItem->m_uSize = in_uSize;
    pItem->m_uTop = in_uSize;
    __atomic_store_n(&pItem->m_iInUse, 0, __ATOMIC_SEQ_CST);
    pItem->m_pThread = NULL;
    pItem->m_uArg = 0;
    return pItem;
}

// Copies the settings into the pool and allocates its first blocks: AK_InsufficientMemory when one fails.
AKRESULT fn_710096C700(const TUnk_96C6E0& in_settings) {
    TUnk_96C6E0 settings = in_settings;
    g_blockPools[0].m_settings = settings;
    for (AkUInt32 i = 0; i < settings.uNumBlocks; i++) {
        if (!g_blockPools[0].fn_710096C4C0(0, settings.uBlockSize)) {
            return AK_InsufficientMemory;
        }
    }
    return AK_Success;
}

// Frees the pool's blocks from the last one, then its block array, under the write lock.
void fn_710096C7A0() {
    TUnk_1CA108& rPool = g_blockPools[0];
    rPool.m_lock.fn_710096A5E0();
    for (AkInt32 i = rPool.m_uLength; i > 0; --i) {
        AkUInt32 uIndex = i - 1;
        if (uIndex < rPool.m_uLength) {
            fn_710096C3B0(19, rPool.m_pItems[uIndex]);
            TUnk_96C4C0Item** pItem = rPool.m_pItems + uIndex;
            TUnk_96C4C0Item** pLast = rPool.m_pItems + rPool.m_uLength - 1;
            if (pItem < pLast) {
                *pItem = *pLast;
            }
            rPool.m_uLength--;
        }
    }
    if (rPool.m_pItems) {
        rPool.m_uLength = 0;
        fn_710096C3B0(16, rPool.m_pItems);
        rPool.m_pItems = NULL;
        rPool.m_uReserved = 0;
    }
    rPool.m_lock.UnlockWrite();
}

// fn_710096CE40 (the allocation over these blocks) and Malloc / Malign / Realloc (which match once it is defined
// here: the original passes no name to it, dead-argument elimination within the unit) are in the lane's wip: two
// words differ (the in-use exchange's `cmp w12, #0; b.ne` and a kept `== 0` test of the search result).
void* TUnk_E53E80::ReallocAligned(void* in_pMemAddress, size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                                  AkUInt32 in_uLine) {
    void* pNew = fn_710096CE40(m_poolId, m_iArg, in_uSize, in_uAlignment, in_pszFile);
    if (in_pMemAddress && pNew) {
        size_t uOldSize = static_cast<const size_t*>(in_pMemAddress)[-1];
        AKPLATFORM::AkMemCpy(pNew, in_pMemAddress, AkMin(uOldSize, in_uSize));
    }
    return pNew;
}

