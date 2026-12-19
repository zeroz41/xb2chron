// The Wwise (Audiokinetic) memory manager's heaps and hook trampolines (no symbols; inferred SDK memory manager
// sources). See unit_710096A780.h; the names are not the original's.
#include "unit_710096A780.h"

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "AK/SoundEngine/unit_7100B66060.h"  // g_fFreqRatio
#include "unit_71009691D0.h"
#include "unit_710096C4C0.h"

// The memory settings in use (lbl_71011C9F38; see unit_71009691D0.h).
TUnk_1C9F38 g_memSettings;
// Set once the memory manager is up (lbl_71011CA100; proposed name s_bMemoryMgrInitialized).
static bool s_bMemoryMgrInitialized;

void fn_710096B810(TUnk_96B810& out_settings) {
    out_settings.bEnabled = true;
    out_settings.auParams[0] = 0;
    out_settings.auParams[1] = 0x4000;
    out_settings.auParams[2] = 1;
    out_settings.auParams[3] = 0x200000;
    out_settings.auParams[4] = 0x200000;
    out_settings.auParams[5] = 0x800000;
    out_settings.auParams[6] = 0x80;
    out_settings.auParams[7] = 1;
    out_settings.auParams[8] = 1;
    out_settings.auParams[9] = 0xFFFFFFFF;
    out_settings.auParams[10] = 0x400000;
    out_settings.auParams[11] = 0;
    out_settings.pfAlloc = fn_710096B870;
    out_settings.pfFree = fn_710096B880;
}

void* fn_710096B870(size_t in_uSize) {
    return aligned_alloc(0x4000, in_uSize);
}

void fn_710096B880(void* in_pAddress, AkUInt32 in_uSize, unsigned long in_uArg) {
    free(in_pAddress);
}

void TUnk_1C5E70::fn_710096BA00() {
    for (TUnk_96BA00* pPage = m_pPages; pPage;) {
        TUnk_96BA00* pNext = pPage->pNext;
        m_pfFree(pPage, pPage->uSize, pPage->uFreeArg);
        pPage = pNext;
    }
    nn::os::FinalizeSemaphore(&m_lock.m_semaphore);
    memset(this, 0, sizeof(*this));
}

// fn_710096BA60 (a block's size) matches as a void* parameter read back as the header word before the block; it
// waits for a form the source rules accept (session 65 lane v84 wip).

// fn_710096BEF0 (realloc) and fn_710096C110 (realloc aligned) are in lane v84's wip: the original keeps the two size
// reads apart and takes the smaller size with a branch, ours sinks the read and selects.

TUnk_96C1C0 TUnk_1C5E70::fn_710096C1C0() {
    TUnk_96C1C0 stats = {};
    return stats;
}

void TUnk_96C200::fn_710096C200() {
    AkInt32 expected = -1;
    if (!__atomic_compare_exchange_n(&m_lCount, &expected, 0, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
        if (m_pOwner == nn::os::GetCurrentThread()) {
            m_pOwner = nn::os::GetCurrentThread();
            m_lRecursion++;
            __atomic_fetch_add(&m_lCount, 1, __ATOMIC_SEQ_CST);
            return;
        }
        expected = -1;
        if (!__atomic_compare_exchange_n(&m_lCount, &expected, 0, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
            AkInt64 deadline = nn::os::GetSystemTick().GetInt64Value() + (AkInt64)(g_fFreqRatio * 0.01);
            for (;;) {
                expected = -1;
                if (__atomic_compare_exchange_n(&m_lCount, &expected, 0, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
                    break;
                }
                __builtin_arm_yield();
                if (nn::os::GetSystemTick().GetInt64Value() > deadline) {
                    if (__atomic_fetch_add(&m_lCount, 1, __ATOMIC_SEQ_CST) != -1) {
                        nn::os::AcquireSemaphore(&m_semaphore);
                    }
                    break;
                }
            }
        }
    }
    m_pOwner = nn::os::GetCurrentThread();
    m_lRecursion++;
}

AKRESULT fn_710096C2F0() {
    s_bMemoryMgrInitialized = true;
    return AK_Success;
}

bool fn_710096C310() {
    return s_bMemoryMgrInitialized;
}

void fn_710096C320() {
    if (s_bMemoryMgrInitialized) {
        memset(&g_memSettings, 0, sizeof(g_memSettings));
        s_bMemoryMgrInitialized = false;
    }
}

void* fn_710096C370(int pool, unsigned long size) {
    return g_memSettings.pfMalloc(pool, size);
}

void* fn_710096C380(int pool, unsigned long size, unsigned long align) {
    return g_memSettings.pfMalign(pool, size, align);
}

void* fn_710096C390(int pool, void* block, unsigned long size) {
    return g_memSettings.pfRealloc(pool, block, size);
}

void* fn_710096C3A0(int pool, void* block, unsigned long size, unsigned long align) {
    return g_memSettings.pfReallocAligned(pool, block, size, align);
}

void fn_710096C3B0(int pool, void* block) {
    g_memSettings.pfFree(pool, block);
}

// The block pools (lbl_71011CA108) and the two plug-in allocators (lbl_71011CA190 / lbl_71011CA1A0): fn_710096C400 is
// this file's static initializer, fn_710096C3C0 the pools' destructor it registers.
TUnk_1CA108 g_blockPools[1];
TUnk_E53E80 g_pluginServiceAllocA(0, 0);
TUnk_E53E80 g_pluginServiceAllocB(0, 1);
