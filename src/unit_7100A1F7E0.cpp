#include "AkAudiolib/Common/AkHashTable.h"

#include "unit_7100A6DF60.h"
#include "unit_7100ACD620.h"

AkJobSlot* g_akJobSlots;
unsigned long long g_akJobCursor;
bool g_bJobMgrInitialized;  // lbl_71011CAE78
bool g_bVoiceCmdQueueFull;  // lbl_71011CB118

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
            fn_7100A6E430(&g_akJobAllocator, m_deps);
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

void fn_7100A21FD0() {
    if (g_bVoiceCmdQueueFull) {
        fn_7100A22000();
    }
    fn_7100A221E0();
}
