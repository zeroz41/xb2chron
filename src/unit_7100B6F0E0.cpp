// Wwise's Vorbis decoder (the rest of it) and Switch 2's general allocator; see the header for the evidence.
#include "unit_7100B6F0E0.h"
#include <new>

// ---- Wwise Vorbis decoder ----

VorbisDecodeStepFn g_pfnVorbisDecodeStep;

void fn_7100B707D0() {
    g_pfnVorbisDecodeStep = fn_7100B70800;
}

void fn_7100B756C0(int in_n, float* io_pIn, float* io_pOut, int in_flags) {
    fn_7100B756E0(in_n, io_pIn, io_pOut, in_flags);
}

int fn_7100B76450(TUnk_VorbisBlockSizes* out_pSizes, int in_shortExp, int in_longExp) {
    for (int i = 0; i < 8; i++) {
        out_pSizes->m_tables[i] = nullptr;
    }
    out_pSizes->m_blockSize0 = 1 << in_shortExp;
    out_pSizes->m_blockSize1 = 1 << in_longExp;
    if (out_pSizes->m_blockSize0 < 64 || out_pSizes->m_blockSize1 < out_pSizes->m_blockSize0 ||
        out_pSizes->m_blockSize1 > 8192) {
        return -133;
    }
    return 0;
}

// ---- Switch 2 allocator ----

// lbl_71011CEA90: the heap's storage (fn_7100B78ED0 constructs it in place); lbl_71011CFAB0: the heap once set up.
// The names are not the original's
alignas(TUnk_MallocHeap) static unsigned char s_mallocHeapStorage[sizeof(TUnk_MallocHeap)];
static TUnk_MallocHeap* s_pMallocHeap;
TUnk_MallocSizeClassTable g_mallocSizeClasses;

static TUnk_MallocHeap& mallocHeap() {
    return *reinterpret_cast<TUnk_MallocHeap*>(s_mallocHeapStorage);
}

void fn_7100B78ED0(unsigned long in_size, bool in_tagged, bool in_option) {
    TUnk_MallocHeap* heap = new (s_mallocHeapStorage) TUnk_MallocHeap;
    s_pMallocHeap = heap;
    heap->fn_7100B78F80(in_size, in_tagged, in_option);
}

void fn_7100B79170(int in_kind, void (*in_pCallback)()) {
    if (in_pCallback != nullptr) {
        fn_7100B7C620(in_pCallback);
    }
}

void fn_7100B79180() {
    s_pMallocHeap->fn_7100B791E0();
    s_pMallocHeap->~TUnk_MallocHeap();
    if (mallocHeap().m_region.m_base != 0) {
        fn_7100B7BE80(mallocHeap().m_region.m_base);
    }
    mallocHeap().m_region.m_base = 0;
    s_pMallocHeap = nullptr;
}

long fn_7100B792A0(unsigned long in_size, unsigned long in_align, unsigned long in_minSize, unsigned int in_flags,
                   unsigned long in_tag, TUnk_MallocBlockInfo* out_pInfo) {
    return s_pMallocHeap->fn_7100B792D0(in_size, in_align, in_minSize, in_flags, in_tag, out_pInfo);
}

bool fn_7100B79550(unsigned long in_address) {
    return mallocHeap().m_region.m_base <= in_address &&
           in_address < mallocHeap().m_region.m_base + mallocHeap().m_region.m_size;
}

bool fn_7100B796B0(unsigned long in_address, unsigned long* out_pValue, bool in_flag) {
    unsigned long value;
    TUnk_MallocLookup lookup = {s_pMallocHeap, &value};
    s_pMallocHeap->fn_7100B7BAA0(in_address, in_flag, &lookup);
    *out_pValue = value;
    return true;
}

void fn_7100B79700(TUnk_MallocStats* out_pStats) {
    s_pMallocHeap->fn_7100B79720(out_pStats);
}

float fn_7100B79900() {
    TUnk_MallocHeap& heap = mallocHeap();
    return (float)__atomic_load_n(&heap.m_inUse, __ATOMIC_SEQ_CST) / (float)heap.m_capacity;
}

bool TUnk_E61B60::fn_7100B79EB0(unsigned long in_address) {
    return false;
}
