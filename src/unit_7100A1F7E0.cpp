#include "AkAudiolib/Common/AkHashTable.h"

#include "AK/Tools/Common/AkAtomic.h"
#include "AkAudiolib/Common/AkStatePoolList.h"
#include "unit_7100979E10.h"
#include "unit_7100A227E0.h"
#include "unit_7100A987D0.h"
#include "unit_7100ABA820.h"
#include "unit_71009699A0.h"
#include "unit_7100A6DF60.h"
#include "unit_7100ACD620.h"

AkJobSlot* g_akJobSlots;
unsigned long long g_akJobCursor;
bool g_bJobMgrInitialized;  // lbl_71011CAE78
bool g_bVoiceCmdQueueFull;  // lbl_71011CB118
// lbl_71011CAE30: the workers running per job type (fn_7100A20010; the term fn_7100A21380 waits for them to end).
// Proposed name, not the original's.
AkInt32 g_iJobMgrActiveWorkers[4];
LEngineList<TUnk_E5F870> g_lengineVoicesNotConnected;  // lbl_71011CB0D8
// lbl_71011CB0F0: the queued voice commands (fn_7100A21EE0 adds, fn_7100A22000 / fn_7100A221E0 run them); proposed
// name, not the original's.
AkStatePoolList<TUnk_A21EE0Item, 5> g_voiceCmds;

// Takes the next free slot of the pool, sets it up and returns its handle.
static inline unsigned long long allocJobSlot(const char* name, unsigned int type) {
    unsigned long long cursor;
    unsigned int index;
    do {
        cursor = __atomic_load_n(&g_akJobCursor, __ATOMIC_SEQ_CST);
        index = (cursor + 1) & 0xFFF;
    } while (!__atomic_compare_exchange_n(&g_akJobCursor, &cursor, index, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST));
    AkJobSlot* slot = &g_akJobSlots[index];
    while (__atomic_load_n(&slot->m_state, __ATOMIC_RELAXED) & 0xFFF) {
        fn_7100AD01F0();
        slot = &g_akJobSlots[index];
    }
    unsigned long long state = __atomic_add_fetch(&slot->m_state, 1, __ATOMIC_SEQ_CST);
    slot->m_reserved8 = 0;
    slot->m_name = name;
    slot->m_reserved18 = 0;
    slot->m_type = type;
    __atomic_store_n(&slot->m_next, (unsigned long long)-1, __ATOMIC_SEQ_CST);
    __atomic_store_n(&slot->m_dependents, 0ULL, __ATOMIC_SEQ_CST);
    __atomic_store_n(&slot->m_waits, 0x80000000u, __ATOMIC_SEQ_CST);
    return (state & ~0xFFFULL) | index;
}

// Counts itself in g_iJobMgrActiveWorkers while it runs the jobs of in_uJobType, then gives this thread's memory back.
void fn_7100A20010(AkUInt32 in_uJobType) {
    volatile AkInt32* pActive = &g_iJobMgrActiveWorkers[in_uJobType];
    AkAtomicInc32(pActive);
    TUnk_A20080Worker worker;
    worker.m_uJobType = in_uJobType;
    fn_7100A20080(&worker);
    fn_710096CC40(0);
    fn_710096A090();
    g_akJobAllocator.fn_7100A6E1A0();
    AkAtomicDec32(pActive);
}

void fn_7100A21190(TUnk_1CAD68& out_settings) {
    for (AkUInt32 i = 0; i < 3; ++i) {
        out_settings.m_uMaxActiveWorkers[i] = 0;
    }
    out_settings.m_uNumMemorySlabs = 1;
    out_settings.m_uMemorySlabSize = 0x1000;
    out_settings.m_fnRequestWorkers = 0;
    out_settings.m_pClientData = 0;
}

bool fn_7100A214E0() {
    return g_bJobMgrInitialized;
}

// One worker when no platform callback is set.
AkUInt32 fn_7100A214F0(AkUInt32 in_uType) {
    if (g_jobMgrSettings.m_fnRequestWorkers) {
        return g_uJobMgrMaxWorkers[in_uType];
    }
    return 1;
}

// Takes a pool slot for a new job, makes it wait for each of deps and kicks it.
AkJobResult fn_7100A21540(const AkJobResult* deps, int depCount, const char* name, unsigned int type) {
    AkJob job;
    unsigned long long handle = allocJobSlot(name, type);
    job.m_handle = handle;
    for (int i = 0; i < depCount; i++)
        fn_7100A21020(&job, deps[i].m_handle);
    return AkJobResult(AkJob(handle), type);
}

AkJobBuilder::~AkJobBuilder() {
    if (m_deps) {
        if (m_ownsDeps)
            g_akJobAllocator.fn_7100A6E430(m_deps);
        m_deps = 0;
    }
}

void AkJobBuilder::fn_7100A21520(unsigned long long dependency) {
    fn_7100A21020(&m_job, dependency);
}

void AkJobBuilder::fn_7100A217C0(unsigned int index, unsigned int dependency) {
    if (m_deps)
        fn_7100A21020(&m_deps[index], m_deps[dependency].m_handle);
}

void AkJobBuilder::fn_7100A217E0(unsigned int index, const AkJobResult& dependency) {
    if (m_deps)
        fn_7100A21020(&m_deps[index], dependency.m_handle);
}

// 52 = AK_InsufficientMemory when the builder got no dependency array.
AkJobResult AkJobBuilder::fn_7100A21800() {
    if (!m_deps)
        return AkJobResult(52);
    fn_7100A20A00(m_deps, m_depCount, true);
    return AkJobResult(static_cast<AkJob&&>(m_job), m_result);
}

AkJobResult::AkJobResult() : m_result(0), m_handle(-1) {}

AkJobResult::AkJobResult(unsigned int result) : m_result(result), m_handle(-1) {}

// Keeps the job's handle and kicks the job itself.
AkJobResult::AkJobResult(AkJob job, unsigned int result) : m_result(result), m_handle(job.m_handle) {
    AkJob run(static_cast<AkJob&&>(job));
    fn_7100A20A00(&run, 1, true);
}

AkJobResult::AkJobResult(AkJobResult&& other) : m_handle(-1) {
    m_handle = other.m_handle;
    m_result = other.m_result;
    other.m_handle = -1;
    other.m_result = 0;
}

AkJobResult& AkJobResult::operator=(AkJobResult&& other) {
    m_handle = other.m_handle;
    m_result = other.m_result;
    other.m_result = 0;
    other.m_handle = -1;
    return *this;
}

void fn_7100A21BE0() {}

void fn_7100A21BF0() {}

// The lower engine's init part: clears the sync count and makes the command list's 512 items (pool 5).
AKRESULT fn_7100A21C00() {
    g_uLEngineSyncCount = 0;
    return g_voiceCmds.Init(512);
}

void fn_7100A21C80() {
    g_lengineVoicesNotConnected.m_pLast = 0;
    g_lengineVoicesNotConnected.m_pFirst = 0;
    g_voiceCmds.Term();
}

void fn_7100A21DE0(TUnk_E5BE80* in_pVoice) {
    AkStatePoolList<TUnk_A21EE0Item, 5>::ListItem* pPrev = 0;
    AkStatePoolList<TUnk_A21EE0Item, 5>::ListItem* pItem = g_voiceCmds.m_pFirst;
    while (pItem) {
        if (pItem->Item.m_pVoice == in_pVoice) {
            pItem = g_voiceCmds.Erase(pItem, pPrev);
        } else {
            pPrev = pItem;
            pItem = pItem->pNextItem;
        }
    }
}

// 2 = AK_Fail when no item is left.
AKRESULT fn_7100A21EE0(AkUInt32 in_eAction, TUnk_E5BE80* in_pVoice) {
    TUnk_A21EE0Item* pCmd = g_voiceCmds.AddLast();
    if (!pCmd) {
        return AK_Fail;
    }
    pCmd->m_pVoice = in_pVoice;
    pCmd->m_uSyncCount = g_uLEngineSyncCount;
    pCmd->m_eAction = in_eAction;
    pCmd->m_bFlag = false;
    if (in_eAction <= 1) {
        g_bVoiceCmdQueueFull = true;
    }
    return AK_Success;
}

void fn_7100A21FD0() {
    if (g_bVoiceCmdQueueFull) {
        fn_7100A22000();
    }
    fn_7100A221E0();
}

void fn_7100A22760() {
    TUnk_E5F870* pVoice = g_lengineVoicesNotConnected.m_pFirst;
    while (pVoice) {
        TUnk_E5F870* pNext = pVoice->pNextItem;
        g_lengineVoicesNotConnected.RemoveItem(pVoice, 0);
        fn_7100A228D0(pVoice, 0, 0);
        pVoice = pNext;
    }
}
