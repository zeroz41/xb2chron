// The memory manager's init, default hooks and term (inferred SDK AkMemoryMgr.cpp; see unit_71009691D0.h).
#include "unit_71009691D0.h"


// Set while the heaps are up (lbl_71011C5E60; proposed name s_bHeapsInitialized).
static bool s_bHeapsInitialized;
// Memory category (id & 0x1FFFFFFF) to heap index (lbl_7100C37670; proposed name s_memIdToHeap).
static const AkUInt32 s_memIdToHeap[21] = {0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 0};
// The two built-in heaps (lbl_71011C5E70, lbl_71011C7E70; proposed names s_heap0 / s_heap1).
static TUnk_1C5E70 s_heap0;
static TUnk_1C5E70 s_heap1;
// The heaps by index (lbl_7100E8FF88; proposed name s_pHeaps): the init clears an entry it does not set up.
static TUnk_1C5E70* s_pHeaps[4] = {&s_heap0, &s_heap1, NULL, NULL};

// The default hooks (static: the init takes their addresses with adrp+add, not through the GOT; the compiler emits
// them after the init, where it first uses them). The names are not the original's.
static void fn_7100969650() {}  // hook 0: nothing (inferred init for thread)

static void fn_7100969660() {}  // hook 1: nothing (inferred term for thread)

static void fn_7100969670() {}  // hook 2: nothing (inferred trim for thread)

static void* fn_7100969680(AkInt32 in_poolId, size_t in_uSize) {
    return s_pHeaps[s_memIdToHeap[in_poolId & 0x1FFFFFFF]]->fn_710096BAA0(in_uSize);
}

static void* fn_71009696A0(AkInt32 in_poolId, size_t in_uSize, AkUInt32 in_uAlignment) {
    return s_pHeaps[s_memIdToHeap[in_poolId & 0x1FFFFFFF]]->fn_710096BCB0(in_uSize, in_uAlignment);
}

static void* fn_71009696C0(AkInt32 in_poolId, void* in_pAddress, size_t in_uSize) {
    return s_pHeaps[s_memIdToHeap[in_poolId & 0x1FFFFFFF]]->fn_710096BEF0(in_pAddress, in_uSize);
}

static void* fn_71009696E0(AkInt32 in_poolId, void* in_pAddress, size_t in_uSize, AkUInt32 in_uAlignment) {
    return s_pHeaps[s_memIdToHeap[in_poolId & 0x1FFFFFFF]]->fn_710096C110(in_pAddress, in_uSize, in_uAlignment);
}

static void fn_7100969700(AkInt32 in_poolId, void* in_pAddress) {
    s_pHeaps[s_memIdToHeap[in_poolId & 0x1FFFFFFF]]->fn_710096BFA0(in_pAddress);
}

static size_t fn_7100969720() {
    size_t uTotal = 0;
    for (AkUInt32 i = 0; i < 4; i++) {
        if (s_pHeaps[i]) {
            uTotal += s_pHeaps[i]->fn_710096C1C0().uReserved;
        }
    }
    return uTotal;
}

static size_t fn_71009697D0(AkInt32 in_poolId, void* in_pAddress) {
    return s_pHeaps[s_memIdToHeap[in_poolId & 0x1FFFFFFF]]->fn_710096BA60(in_pAddress);
}

AKRESULT fn_71009691D0(TUnk_1C9F38* in_pSettings) {
    if (fn_710096C310()) {
        return AK_Success;
    }
    if (!in_pSettings) {
        return AK_Fail;
    }
    g_memSettings.uDebugLevel = in_pSettings->uDebugLevel;
    g_memSettings.blockPools = in_pSettings->blockPools;
    g_memSettings.allocState = in_pSettings->allocState;

    AKRESULT eResult;
    if (in_pSettings->pfMalloc) {
        if (!in_pSettings->pfMalign || !in_pSettings->pfRealloc || !in_pSettings->pfReallocAligned ||
            !in_pSettings->pfFree) {
            return AK_Fail;
        }
        g_memSettings.pfInitForThread = in_pSettings->pfInitForThread;
        g_memSettings.pfTermForThread = in_pSettings->pfTermForThread;
        g_memSettings.pfTrimForThread = in_pSettings->pfTrimForThread;
        g_memSettings.pfMalloc = in_pSettings->pfMalloc;
        g_memSettings.pfMalign = in_pSettings->pfMalign;
        g_memSettings.pfRealloc = in_pSettings->pfRealloc;
        g_memSettings.pfReallocAligned = in_pSettings->pfReallocAligned;
        g_memSettings.pfFree = in_pSettings->pfFree;
        g_memSettings.pfTotalReservedMemorySize = in_pSettings->pfTotalReservedMemorySize;
        g_memSettings.pfSizeOfMemory = in_pSettings->pfSizeOfMemory;
        eResult = fn_710096C700(g_memSettings.blockPools);
    } else {
        if (in_pSettings->pfMalign || in_pSettings->pfRealloc || in_pSettings->pfReallocAligned ||
            in_pSettings->pfFree || in_pSettings->pfSizeOfMemory) {
            return AK_Fail;
        }
        g_memSettings.pfInitForThread = fn_7100969650;
        g_memSettings.pfTermForThread = fn_7100969660;
        g_memSettings.pfTrimForThread = fn_7100969670;
        g_memSettings.pfMalloc = fn_7100969680;
        g_memSettings.pfMalign = fn_71009696A0;
        g_memSettings.pfRealloc = fn_71009696C0;
        g_memSettings.pfReallocAligned = fn_71009696E0;
        g_memSettings.pfFree = fn_7100969700;
        g_memSettings.pfTotalReservedMemorySize = fn_7100969720;
        g_memSettings.pfSizeOfMemory = fn_71009697D0;
        for (AkUInt32 i = 0; i < 4; i++) {
            TUnk_96B810 heapSettings = in_pSettings->heaps[i];
            g_memSettings.heaps[i] = heapSettings;
            if (heapSettings.pfAlloc && heapSettings.pfFree) {
                if (s_pHeaps[i]) {
                g_memSettings.heaps[i] = in_pSettings->heaps[i];
                eResult = s_pHeaps[i]->fn_710096B890(heapSettings);
                if (eResult != AK_Success) {
                    return eResult;
                }
                }
            } else {
                s_pHeaps[i] = NULL;
            }
        }
        s_bHeapsInitialized = true;
        eResult = fn_710096C700(g_memSettings.blockPools);
    }
    if (eResult == AK_Success) {
        eResult = fn_7100969F00(g_memSettings.allocState);
        if (eResult == AK_Success) {
            eResult = fn_710096C2F0();
        }
    }
    return eResult;
}

void fn_7100969810() {
    fn_710096C7A0();
    fn_7100969F60();
    if (s_bHeapsInitialized) {
        for (AkUInt32 i = 0; i < 4; i++) {
            if (s_pHeaps[i]) {
                s_pHeaps[i]->fn_710096BA00();
            }
        }
        s_bHeapsInitialized = false;
    }
    fn_710096C320();
}

void fn_7100969890(TUnk_1C9F38& out_settings) {
    out_settings.pfInitForThread = NULL;
    out_settings.pfTermForThread = NULL;
    out_settings.pfTrimForThread = NULL;
    out_settings.pfMalloc = NULL;
    out_settings.pfMalign = NULL;
    out_settings.pfRealloc = NULL;
    out_settings.pfReallocAligned = NULL;
    out_settings.pfFree = NULL;
    out_settings.pfTotalReservedMemorySize = NULL;
    out_settings.pfSizeOfMemory = NULL;
    for (AkUInt32 i = 0; i < 4; i++) {
        fn_710096B810(out_settings.heaps[i]);
    }
    out_settings.heaps[0].auParams[0] = 0x200000;
    out_settings.heaps[0].auParams[3] = 0x800000;
    out_settings.heaps[1].bEnabled = false;
    out_settings.heaps[2].pfAlloc = NULL;
    out_settings.heaps[2].pfFree = NULL;
    out_settings.heaps[3].pfAlloc = NULL;
    out_settings.heaps[3].pfFree = NULL;
    fn_710096C6E0(out_settings.blockPools);
    fn_7100969EE0(out_settings.allocState);
    for (AkUInt32 i = 0; i < 5; i++) {
        out_settings.apReserved[i] = NULL;
    }
    out_settings.uDebugLevel = 0;
}
