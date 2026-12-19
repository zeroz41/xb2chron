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

// Once per audio frame (the audio manager calls it before its ProcessAllCommands job; role inferred), under the write
// lock: gives back the blocks no thread holds once more than the settings' uLimitCount are empty (keeping uNumBlocks),
// counts down the blocks' second argument (a block whose count is out is emptied), then moves the blocks in use to the
// front of the array.
void fn_710096C8C0(AkUInt32 pool) {
    TUnk_1CA108& rPool = g_blockPools[pool];
    rPool.m_lock.fn_710096A5E0();
    AkUInt32 uNumEmpty = 0;
    for (AkUInt32 i = 0; i < rPool.m_uLength;) {
        if (rPool.m_uLength <= rPool.m_settings.uNumBlocks) {
            break;
        }
        TUnk_96C4C0Item* pItem = rPool.m_pItems[i];
        if (__atomic_load_n(&pItem->m_iInUse, __ATOMIC_SEQ_CST) == 0) {
            if (pItem->m_uTop == pItem->m_uSize) {
                uNumEmpty++;
            }
            if (uNumEmpty > rPool.m_settings.uLimitCount) {
                if (rPool.m_uLength > i) {
                    fn_710096C3B0(19, rPool.m_pItems[i]);
                    TUnk_96C4C0Item** ppItem = rPool.m_pItems + i;
                    TUnk_96C4C0Item** ppLast = rPool.m_pItems + rPool.m_uLength - 1;
                    if (ppItem < ppLast) {
                        *ppItem = *ppLast;
                    }
                    rPool.m_uLength--;
                }
            } else {
                i++;
            }
        } else {
            i++;
        }
    }
    AkUInt32 uLength = rPool.m_uLength;
    if (uLength) {
        for (AkUInt32 i = 0; i < uLength; i++) {
            TUnk_96C4C0Item* pItem = rPool.m_pItems[i];
            if (__atomic_load_n(&pItem->m_iInUse, __ATOMIC_SEQ_CST) == 0) {
                AkInt32 iCount = pItem->m_uArg;
                if (iCount > 0) {
                    pItem->m_uArg = iCount - 1;
                } else {
                    pItem->m_uTop = pItem->m_uSize;
                }
            }
        }
        // Blocks in use to the front: the last unchecked block is swapped forward unless it is empty.
        AkInt32 iFirst = 0;
        AkUInt32 uEnd = uLength;
        for (;;) {
            AkInt32 iLast = uEnd - 1;
            if (iLast < iFirst) {
                break;
            }
            TUnk_96C4C0Item* pLast = rPool[iLast];
            if (pLast->m_uTop == pLast->m_uSize) {
                uEnd--;
            } else {
                rPool[iLast] = rPool[iFirst];
                rPool[iFirst] = pLast;
                iFirst++;
            }
        }
    }
    rPool.m_lock.UnlockWrite();
}

// fn_710096CE40 (the allocation over these blocks), fn_710096CC40 and Malign / Realloc are in the lane's wip: the
// first two read the thread-local block table (the linker relaxed the original's TLS descriptor sequence), and
// Malign / Realloc match only once fn_710096CE40 is defined here (dead-argument elimination drops the name it never
// reads).
// Malloc is the key function: it emits the vtable, the deleting destructor (fn_710096D200) and Free (fn_710096D210),
// which are identical. Malloc itself differs by one word (`mov x4, x2`, the name the original's call drops).
void* TUnk_E53E80::Malloc(size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine) {
    return fn_710096CE40(m_poolId, m_iArg, in_uSize, 4, in_pszFile);
}

void* TUnk_E53E80::ReallocAligned(void* in_pMemAddress, size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                                  AkUInt32 in_uLine) {
    void* pNew = fn_710096CE40(m_poolId, m_iArg, in_uSize, in_uAlignment, in_pszFile);
    if (in_pMemAddress && pNew) {
        size_t uOldSize = static_cast<const size_t*>(in_pMemAddress)[-1];
        AKPLATFORM::AkMemCpy(pNew, in_pMemAddress, AkMin(uOldSize, in_uSize));
    }
    return pNew;
}
