// Wwise's Vorbis decoder (the rest of it) and Switch 2's general allocator; see the header for the evidence.
#include "unit_7100B6F0E0.h"
#include <algorithm>
#include <new>
#include <string.h>
#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_7100B6EB00.h"

// ---- Wwise Vorbis decoder ----

void TUnk_B6F070Vorbis::fn_7100B6F580() {
    int i = 0;
    do {
        int blockSize = m_pEntry->m_blockSizes[m_iBlockFlag];
        float* src = m_ppWork[i];
        float* dst = m_ppSaved[i];
        AKPLATFORM::AkMemCpy(dst, src + blockSize / 4, blockSize / 4 * sizeof(float));
    } while (++i < m_iChannels);
    m_bReady = true;
}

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
    out_pSizes->m_blockSizes[0] = 1 << in_shortExp;
    out_pSizes->m_blockSizes[1] = 1 << in_longExp;
    if (out_pSizes->m_blockSizes[0] < 64 || out_pSizes->m_blockSizes[1] < out_pSizes->m_blockSizes[0] ||
        out_pSizes->m_blockSizes[1] > 8192) {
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

// Takes a lock, trying 2001 times before it waits
static void lockSpinning(nn::os::Mutex& io_mutex) {
    for (int i = 0; i < 2001; i++) {
        if (io_mutex.TryLock()) {
            return;
        }
    }
    io_mutex.Lock();
}

static TUnk_MallocHeap& mallocHeap() {
    return *reinterpret_cast<TUnk_MallocHeap*>(s_mallocHeapStorage);
}

void fn_7100B78ED0(unsigned long in_size, bool in_tagged, bool in_option) {
    TUnk_MallocHeap* heap = new (s_mallocHeapStorage) TUnk_MallocHeap;
    s_pMallocHeap = heap;
    heap->fn_7100B78F80(in_size, in_tagged, in_option);
}

void TUnk_MallocHeap::fn_7100B78F80(unsigned long in_size, bool in_tagged, bool in_option) {
    g_mallocSizeClasses = fn_7100B7A780();
    nn::os::IsVirtualAddressMemoryEnabled();
    m_option = in_option;
    m_tagged = in_tagged;
    if (fn_7100B7BDA0(&m_region.m_base, in_size)) {
        __atomic_store_n(&m_region.m_used, 0, __ATOMIC_SEQ_CST);
        m_region.m_size = in_size;
    }
    m_small.fn_7100B7A520(&m_region);
    m_large.init(&m_region);
    m_capacity = fn_7100B7BE90();
    __atomic_store_n(&m_inUse, 0, __ATOMIC_SEQ_CST);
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

void TUnk_MallocHeap::fn_7100B791E0() {
    m_large.release();
    m_small.release();
    if (m_region.m_base != 0) {
        fn_7100B7BE80(m_region.m_base);
    }
    m_region.m_base = 0;
    fn_7100B7BEA0(0, true);
    fn_7100B7C760();
}

bool fn_7100B792A0(unsigned long in_size, unsigned long in_align, unsigned long in_minSize, unsigned int in_flags,
                   void* in_tag, TUnk_MallocBlockInfo* out_pInfo) {
    return s_pMallocHeap->fn_7100B792D0(in_size, in_align, in_minSize, in_flags, in_tag, out_pInfo);
}

bool fn_7100B79550(unsigned long in_address) {
    return mallocHeap().m_region.m_base <= in_address &&
           in_address < mallocHeap().m_region.m_base + mallocHeap().m_region.m_size;
}

bool fn_7100B796B0(const void* in_p, void** out_pTag, bool in_flag) {
    void* tag;
    TUnk_MallocLookup lookup = {s_pMallocHeap, &tag};
    s_pMallocHeap->fn_7100B7BAA0(in_p, in_flag, &lookup);
    *out_pTag = tag;
    return true;
}

void fn_7100B79700(TUnk_MallocStats* out_pStats) {
    s_pMallocHeap->fn_7100B79720(out_pStats);
}

float fn_7100B79900() {
    TUnk_MallocHeap& heap = mallocHeap();
    return (float)__atomic_load_n(&heap.m_inUse, __ATOMIC_SEQ_CST) / (float)heap.m_capacity;
}

TUnk_E61B60::TUnk_E61B60() {}

TUnk_E61B80::TUnk_E61B80() {}

bool TUnk_E61B60::fn_7100B79EB0(unsigned long in_address) {
    return false;
}

inline TUnk_MallocLargeBlock* TUnk_E61B80::findBlock(unsigned long in_address) {
    TUnk_MallocLargeBlock* end = m_blocks.end();
    TUnk_MallocLargeBlock* begin = m_blocks.begin();
    TUnk_MallocLargeBlock* it = end;
    if (end - begin != 0) {
        it = std::lower_bound(
            begin, end, in_address,
            [](const TUnk_MallocLargeBlock& block, unsigned long address) { return block.m_address < address; });
    }
    return it != end ? it : nullptr;
}

void TUnk_E61B80::fn_7100B79E50(unsigned long in_address, TUnk_MallocBlockInfo* out_pInfo) {
    TUnk_MallocLargeBlock* block = findBlock(in_address);
    TUnk_MallocLargeRef ref = {in_address, block};
    fn_7100B7A380(&ref, out_pInfo);
}

bool TUnk_E61B80::fn_7100B79EB0(unsigned long in_address) {
    TUnk_MallocLargeBlock* block = findBlock(in_address);
    if (block->m_committed != 0) {
        if (!fn_7100B7C4D0(block->m_address, block->m_committed)) {
            return false;
        }
        block->m_committed = 0;
        // subtracts the size it has just cleared (0): the original's atomic or-with-zero (ldset xzr)
        __atomic_fetch_sub(&m_committedBytes, block->m_committed, __ATOMIC_RELAXED);
    }
    block->m_pNext = nullptr;
    return true;
}

void TUnk_E61B60::fn_7100B7A520(TUnk_MallocRegion* io_pRegion) {
    m_head = io_pRegion->take(0x100020000, 0x10000);
    m_pPageMap = reinterpret_cast<unsigned short*>(m_head.allocate(0x20000));
    m_pageArea = io_pRegion->take(0x180000, 0x10000);
    m_pageCount = 0;
    m_pPages = reinterpret_cast<TUnk_MallocPage*>(m_pageArea.m_base);
    memset(m_pPageMap, 0, 0x20000);
    __atomic_store_n(&m_committedBytes, 0, __ATOMIC_SEQ_CST);
    for (int i = 0; i < 22; i++) {
        m_bins[i].m_lanes[0].m_pPage = nullptr;
        m_bins[i].m_lanes[1].m_pPage = nullptr;
        m_bins[i].m_pFreed = nullptr;
    }
    for (int i = 0; i < 4; i++) {
        m_pFreePages[i] = nullptr;
    }
}

TUnk_E61B80::~TUnk_E61B80() {}

TUnk_E61B60::~TUnk_E61B60() {}

unsigned long TUnk_E61B60::fn_7100B7B6A0() {
    unsigned long returned = 0;
    while (__atomic_load_n(&m_pPendingHead, __ATOMIC_SEQ_CST) != nullptr) {
        if (!m_spanMutex.TryLock()) {
            return returned;
        }
        TUnk_MallocPage* page = __atomic_load_n(&m_pPendingHead, __ATOMIC_SEQ_CST);
        if (page == nullptr) {
            m_spanMutex.Unlock();
            return returned;
        }
        const TUnk_MallocSizeClass& sizeClass = g_mallocSizeClasses.m_classes[page->m_classIndex];
        if (!fn_7100B7C4D0(page->m_start, sizeClass.m_pageBytes)) {
            m_spanMutex.Unlock();
            return returned;
        }
        TUnk_MallocPage* next = page->m_pNext;
        __atomic_store_n(&m_pPendingHead, next, __ATOMIC_SEQ_CST);
        if (next == nullptr) {
            m_pPendingTail = nullptr;
        }
        m_spanMutex.Unlock();
        returned += sizeClass.m_pageBytes;
        unsigned int pageCount = g_mallocSizeClasses.m_classes[page->m_classIndex].m_pageCount;
        lockSpinning(m_pageMutex);
        TUnk_MallocPage* first = m_pFreePages[pageCount - 1];
        page->m_flags = 2;
        page->m_pNext = first;
        m_pFreePages[pageCount - 1] = page;
        m_pageMutex.Unlock();
    }
    return returned;
}

unsigned long TUnk_E61B80::fn_7100B7B7E0() {
    unsigned long returned = 0;
    while (__atomic_load_n(&m_pPendingHead, __ATOMIC_SEQ_CST) != nullptr) {
        if (!m_pendingMutex.TryLock()) {
            return returned;
        }
        TUnk_MallocLargeBlock* block = __atomic_load_n(&m_pPendingHead, __ATOMIC_SEQ_CST);
        if (block == nullptr) {
            m_pendingMutex.Unlock();
            return returned;
        }
        unsigned long committed = block->m_committed;
        if (committed != 0) {
            if (!fn_7100B7C4D0(block->m_address, committed)) {
                m_pendingMutex.Unlock();
                return returned;
            }
            block->m_committed = 0;
        }
        TUnk_MallocLargeBlock* next = block->m_pNext;
        __atomic_store_n(&m_pPendingHead, next, __ATOMIC_SEQ_CST);
        if (next == nullptr) {
            m_pPendingTail = nullptr;
        }
        m_pendingMutex.Unlock();
        returned += committed;
        TUnk_MallocLargeBucket& bucket = m_buckets[g_mallocSizeClasses.m_classes[block->classIndex()].m_bucketIndex];
        lockSpinning(bucket.m_mutex);
        block->m_pNext = bucket.m_pFree;
        bucket.m_pFree = block;
        bucket.m_freeCount++;
        bucket.m_mutex.Unlock();
    }
    return returned;
}

bool TUnk_E61B80::fn_7100B7B940(unsigned long in_address, TUnk_MallocBlockInfo* out_pInfo, bool in_alignToSlot) {
    TUnk_MallocLargeBlock* block;
    unsigned long addr = in_address;
    if (!in_alignToSlot) {
        block = findBlock(in_address);
        if (block == nullptr) {
            return false;
        }
    } else {
        if (m_blocks.size() == 0) {
            return false;
        }
        TUnk_MallocLargeBlock* end = m_blocks.end();
        TUnk_MallocLargeBlock* begin = m_blocks.begin();
        TUnk_MallocLargeBlock* it = std::upper_bound(
            begin, end, in_address,
            [](unsigned long address, const TUnk_MallocLargeBlock& b) { return address < b.m_address; });
        if (it == begin) {
            return false;
        }
        block = it - 1;
        addr = block->m_address;
        if (!(addr <= in_address && in_address < addr + block->m_classSize)) {
            return false;
        }
    }
    if (block->m_committed == 0) {
        return false;
    }
    out_pInfo->m_address = reinterpret_cast<void*>(addr);
    out_pInfo->m_start = reinterpret_cast<void*>(addr);
    out_pInfo->m_usable = block->m_sizeAndClass & 0xFFFFFFFFFFFFFFUL;
    out_pInfo->m_slotSize = block->m_committed;
    out_pInfo->m_classSize = block->m_classSize;
    out_pInfo->m_tag = block->m_pNext;
    return true;
}


