#ifndef UNIT_7100B6F0E0_H
#define UNIT_7100B6F0E0_H

#include "nn/os.h"
#include "unit_7100B7BDA0.h"

// This unit holds two kinds of code (a split lead: the second starts at 0x7100B78ED0):
//  1. 0x7100B6F0E0-0x7100B78ED0: the rest of Wwise's Vorbis decoder (unit_7100B6A800 registers it as codec id 4); its
//     helpers take AK::MemoryMgr pools (fn_710096C370/fn_710096C3B0), its .data holds the Vorbis window tables.
//  2. 0x7100B78ED0-0x7100B7BD8C: Switch 2's general allocator behind malloc/free (MinigameUpdatableObject's malloc
//     calls fn_7100B792A0, free calls fn_7100B79430) and MemManager's region hooks (yvm2's first stubs).
// No symbols survive for either; every name below is a placeholder or inferred (and then not the original's).

// ---- Wwise Vorbis decoder ----

// The Vorbis setup's block sizes (fn_7100B76450 fills it): 1 << the header's two exponents, then eight pointers it
// clears. The struct's and members' names are not the original's
struct TUnk_VorbisBlockSizes {
    int m_blockSizes[2]; // 0x00: short block, long block
    void* m_tables[8];   // 0x08: cleared on setup (role unproven)
};

// Fills the block sizes from their exponents; -133 (OV_EBADHEADER) unless 64 <= short <= long <= 8192
int fn_7100B76450(TUnk_VorbisBlockSizes* out_pSizes, int in_shortExp, int in_longExp);

// The transform fn_7100B76F20 runs (0x648 bytes); fn_7100B756C0 forwards to it unchanged
void fn_7100B756E0(int in_n, float* io_pIn, float* io_pOut, int in_flags);
void fn_7100B756C0(int in_n, float* io_pIn, float* io_pOut, int in_flags);

// A decode step fn_7100B76F20 calls through g_pfnVorbisDecodeStep; fn_7100B707D0 installs it
int fn_7100B70800(long in_a, long in_b, int* io_pA, int* io_pB, int in_count);
typedef int (*VorbisDecodeStepFn)(long, long, int*, int*, int);
// lbl_71011CEA58 (the name is not the original's)
extern VorbisDecodeStepFn g_pfnVorbisDecodeStep;
void fn_7100B707D0();

// ---- Switch 2 allocator ----


// What a free or a size query reports about a block (0x30 bytes, filled by fn_7100B79430 and fn_7100B79580).
// The struct's and members' names are not the original's
struct TUnk_MallocBlockInfo {
    void* m_address;           // 0x00: the block
    void* m_start;             // 0x08: the block again (role unproven)
    unsigned long m_usable;    // 0x10: its slot size, minus the tag when blocks carry one
    unsigned long m_slotSize;  // 0x18
    unsigned long m_classSize; // 0x20: its size class's slot size (role unproven)
    void* m_tag;               // 0x28: the tag stored in the slot's last 8 bytes, when blocks carry one (the owner)
};

// One size class (0x38 bytes); g_mallocSizeClasses holds 70 (fn_7100B7A780 builds them)
struct TUnk_MallocSizeClass {
    unsigned int m_count;       // 0x00: fn_7100B792D0 takes the small arena when it is above 1 (role unproven)
    unsigned int m_pageCount;   // 0x04: pages a small page of this class spans (fn_7100B7B6A0 files it under it)
    unsigned long m_pageBytes;  // 0x08: bytes fn_7100B7B6A0 returns for one of its pages (role unproven)
    unsigned long m_alignment;  // 0x10: the largest power of two dividing m_slotSize (fn_7100B7A780; fn_7100B7ADA0)
    unsigned long m_minSize;    // 0x18: one more than the previous class's slot size (fn_7100B7A780)
    unsigned long m_slotSize;   // 0x20
    unsigned char m_bucketIndex;  // 0x28: the large arena's bucket for blocks of this class (fn_7100B7B7E0)
    unsigned char pad_29[0x7];
    unsigned long m_pageSize;   // 0x30 (role unproven)
};
struct TUnk_MallocSizeClassTable {
    TUnk_MallocSizeClass m_classes[70];
};
// lbl_71011CFAB8 (the name is not the original's)
extern TUnk_MallocSizeClassTable g_mallocSizeClasses;
// builds the 70 size classes (fn_7100B78F80 copies them into g_mallocSizeClasses)
TUnk_MallocSizeClassTable fn_7100B7A780();

// The first size class at or after the one a size falls in whose slots are aligned to in_align (70 if none), 0xFF for
// sizes over 1 TB: 32-byte classes up to 64, then two per power of two (the bit under the top bit picks)
unsigned char fn_7100B7ADA0(unsigned long in_size, unsigned long in_align);

// A part of the heap's region an arena takes for itself (0x18 bytes: the small arena's head at 0x28 and page area at
// 0x40, the large arena's block records at 0x40); fn_7100B7A520 and fn_7100B78F80 take them, fn_7100B791E0 returns
// their pages. The names are not the original's
struct TUnk_MallocArea {
    unsigned long m_base = 0;
    unsigned long m_used = 0;  // bytes handed out; their pages go back on release
    unsigned long m_size = 0;

    void release() {
        if (m_used != 0) {
            fn_7100B7C4D0(m_base, m_used);
        }
        m_base = 0;
        m_used = 0;
        m_size = 0;
    }
    // backs in_size more bytes of the area with pages; their address, 0 when the area is full or backing fails
    // (inlined in fn_7100B7A520)
    unsigned long allocate(unsigned long in_size) {
        if (m_used + in_size > m_size) {
            return 0;
        }
        if (!fn_7100B7BEC0(m_base + m_used, in_size)) {
            return 0;
        }
        unsigned long address = m_base + m_used;
        m_used += in_size;
        return address;
    }
};

// The address range the heap reserves (0x20 bytes, the heap's at 0x8)
struct TUnk_MallocRegion {
    unsigned long m_base;    // 0x00
    unsigned long m_used;    // 0x08: bytes handed out (the heap's setup takes 2 MB for the large arena)
    unsigned long m_chunks;  // 0x10: chunks handed out (role unproven)
    unsigned long m_size;    // 0x18
    // carves in_size bytes, their end aligned to in_align, off the region (m_used and m_chunks are atomic); an empty
    // area when the region is full (inlined in fn_7100B78F80 and fn_7100B7A520)
    TUnk_MallocArea take(unsigned long in_size, unsigned long in_align) {
        unsigned long end;
        for (;;) {
            unsigned long used = __atomic_load_n(&m_used, __ATOMIC_SEQ_CST);
            end = (used + in_size + in_align - 1) & ~(in_align - 1);
            if (end >= m_size) {
                return TUnk_MallocArea{};
            }
            if (__atomic_compare_exchange_n(&m_used, &used, end, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
                break;
            }
        }
        __atomic_fetch_add(&m_chunks, 1, __ATOMIC_SEQ_CST);
        return TUnk_MallocArea{m_base + end - in_size, 0, in_size};
    }
};

// The two arenas' interface (tables lbl_7100E61B60 and lbl_7100E61B80: two slots each)
class TUnk_MallocArena {
public:
    virtual void fn_7100B79E50(unsigned long in_address, TUnk_MallocBlockInfo* out_pInfo) = 0;  // frees a block
    virtual bool fn_7100B79EB0(unsigned long in_address) = 0;  // the large arena returns a block's pages
};

// A freed small block (fn_7100B79EC0): a page's first freed block is in its bin's list (m_pNext and m_pPrev; one
// before the head when below it, else after it) and holds the page's other freed blocks in m_pFreed, linked through
// their m_pNext. The names are not the original's
struct TUnk_MallocSpan {
    TUnk_MallocSpan* m_pNext;   // 0x00
    TUnk_MallocSpan* m_pPrev;   // 0x08
    TUnk_MallocSpan* m_pFreed;  // 0x10
};
// One small-arena page (0x18 bytes)
struct TUnk_MallocPage {
    unsigned char m_classIndex;  // 0x00: index into g_mallocSizeClasses
    unsigned char m_laneIndex;   // 0x01: which of its bin's two lanes allocates from it (fn_7100B79EC0)
    unsigned char pad_2[0x2];
    unsigned short m_freeCount;  // 0x04: its freed slots (fn_7100B79EC0 returns the page when all are; role unproven)
    // 0x06: 2 once filed as free (fn_7100B7B6A0), 4 or-ed in while its pages wait to be returned; fn_7100B79EC0 keeps
    // a page whose bit 0 is set (role unproven)
    unsigned short m_flags;
    unsigned long m_start;       // 0x08: its first slot
    union {
        TUnk_MallocPage* m_pNext;      // 0x10: the next page in the pending or a free-page list (fn_7100B7B6A0)
        TUnk_MallocSpan* m_pFreeHead;  // 0x10: while in use, its first freed block (fn_7100B79EC0)
    };
};

// fn_7100B79EC0's argument: the block, its page map entry and its page
struct TUnk_MallocPageRef {
    unsigned long m_address;
    unsigned short* m_pMapEntry;
    TUnk_MallocPage* m_pPage;
};

// One of a small bin's two lanes (0x28 bytes): a lock and the page allocations under it take from (a page's
// m_laneIndex picks it). The names are not the original's
struct TUnk_MallocSmallLane {
    nn::os::Mutex m_mutex{true};  // 0x00
    TUnk_MallocPage* m_pPage;     // 0x20
};
// One small size class's bin in the small arena (0x70 bytes, 22 from 0x70): two lanes, the second taken when the
// first is busy (fn_7100B7AEC0), and the pages' first freed blocks under a busy mutex. The names are not the original's
struct TUnk_MallocSmallBin {
    TUnk_MallocSmallBin() { nn::os::InitializeBusyMutex(&m_freedMutex); }
    ~TUnk_MallocSmallBin() { nn::os::FinalizeBusyMutex(&m_freedMutex); }

    TUnk_MallocSmallLane m_lanes[2];      // 0x00
    nn::os::BusyMutexType m_freedMutex;   // 0x50
    TUnk_MallocSpan* m_pFreed;            // 0x68: the pages' first freed blocks (fn_7100B79EC0)
};

// The small arena (table lbl_7100E61B60, 0xA88 bytes, the heap's at 0x28): 64 KB pages after a 128 KB head, each of
// one size class. The class's and members' names are not the original's
class TUnk_E61B60 : public TUnk_MallocArena {
public:
    TUnk_E61B60();
    ~TUnk_E61B60();
    void fn_7100B79E50(unsigned long in_address, TUnk_MallocBlockInfo* out_pInfo) override;
    bool fn_7100B79EB0(unsigned long in_address) override;
    void fn_7100B79EC0(TUnk_MallocPageRef in_ref, TUnk_MallocBlockInfo* out_pInfo);  // frees the block on its page
    unsigned char* fn_7100B7AEC0(unsigned char in_index);  // a block of a small size class (0x4E0 bytes, not written)
    void fn_7100B7A520(TUnk_MallocRegion* io_pRegion);  // takes its head and page area from the region
    unsigned long fn_7100B7B6A0();  // files the pending pages as free once their memory is returned; the bytes returned

    bool contains(unsigned long in_address) const {
        return m_head.m_base <= in_address && in_address < m_head.m_base + m_head.m_size;
    }
    TUnk_MallocPage* getPage(unsigned long in_address) const {
        return &m_pPages[m_pPageMap[(unsigned int)(in_address - m_head.m_base - 0x20000) >> 16]];
    }
    // returns the areas' pages and forgets the pages (inlined in fn_7100B791E0)
    void release() {
        m_pageArea.release();
        m_head.release();
        for (int i = 0; i < 4; i++) {
            m_pFreePages[i] = nullptr;
        }
        m_pPageMap = nullptr;
        m_pageCount = 0;
        m_pPages = nullptr;
    }

    nn::os::Mutex m_mutex{true};       // 0x08
    // 0x28: the 128 KB head fn_7100B7A520 takes from the heap's region, the page map first (role unproven)
    TUnk_MallocArea m_head;            // 0x28
    // 0x40: the 1.5 MB page records area fn_7100B7A520 takes next (role unproven)
    TUnk_MallocArea m_pageArea;        // 0x40
    unsigned short* m_pPageMap = nullptr;  // 0x58: page index per 64 KB (the head's start, cleared by fn_7100B7A520)
    unsigned long m_pageCount = 0;     // 0x60: cleared by fn_7100B7A520 (role unproven)
    TUnk_MallocPage* m_pPages = nullptr;  // 0x68: the page records (fn_7100B7A520: the page area's base)
    TUnk_MallocSmallBin m_bins[22];    // 0x70: one per small size class
    nn::os::Mutex m_pageMutex{true};   // 0xA10: held while taking a free page (fn_7100B7AEC0)
    TUnk_MallocPage* m_pFreePages[4];  // 0xA30: free pages by the class's page count (role unproven)
    nn::os::Mutex m_spanMutex{true};   // 0xA50 (role unproven)
    // 0xA70: pages whose memory is still to be returned, first and last (linked through m_pNext; fn_7100B7B6A0)
    TUnk_MallocPage* m_pPendingHead = nullptr;
    TUnk_MallocPage* m_pPendingTail = nullptr;
    unsigned long m_committedBytes;    // 0xA80: fn_7100B79430/fn_7100B7AC60 set the heap's m_inUse to it plus the large arena's
};

// One large-arena block (0x28 bytes); the arena keeps them sorted by address
struct TUnk_MallocLargeBlock {
    unsigned long m_address;    // 0x00
    unsigned long m_committed;  // 0x08: bytes of pages backing it (fn_7100B7C4D0 returns them)
    unsigned long m_classSize;  // 0x10: what a size query reports as the class size (fn_7100B7B940)
    unsigned long m_sizeAndClass;  // 0x18: the requested size (low 56 bits) and the size class (top byte)
    unsigned char classIndex() const {
        unsigned char index = m_sizeAndClass >> 56;
        return index >= 70 ? 0xFF : index;
    }
    TUnk_MallocLargeBlock* m_pNext;  // 0x20: the next block in a bucket's or the pending list (fn_7100B7A380)
};

// The large arena's sorted blocks (0x10 bytes at 0x30). Its constructor clears all 16 bytes, padding included: a
// value-initialized class that is not an aggregate (private members) gives that, so its members are private
class TUnk_MallocLargeBlockList {
public:
    TUnk_MallocLargeBlock* begin() const { return m_pBlocks; }
    // the count is read with acquire (fn_7100B7B940, fn_7100B7A200)
    TUnk_MallocLargeBlock* end() const { return m_pBlocks + __atomic_load_n(&m_count, __ATOMIC_ACQUIRE); }
    unsigned int size() const { return m_count; }
    void setStorage(TUnk_MallocLargeBlock* in_pBlocks) { m_pBlocks = in_pBlocks; }
    void clear() {
        m_pBlocks = nullptr;
        __atomic_store_n(&m_count, 0, __ATOMIC_RELEASE);
        m_spare = 0;
    }

private:
    TUnk_MallocLargeBlock* m_pBlocks;  // sorted by address
    unsigned int m_count;              // some readers load it with acquire (fn_7100B7A200)
    unsigned int m_spare;              // only cleared (fn_7100B791E0; role unproven)
};

// One large-arena bucket (0x30 bytes, 25 from 0x58): blocks of one size class whose pages were returned
struct TUnk_MallocLargeBucket {
    nn::os::Mutex m_mutex{true};       // 0x00
    TUnk_MallocLargeBlock* m_pFree;    // 0x20: linked through m_pNext (fn_7100B7A380)
    unsigned int m_freeCount;          // 0x28
    unsigned int m_blockCount;         // 0x2C: fn_7100B79720 reports it with m_freeCount (role unproven)
};

// fn_7100B7A380's argument: the address and the block found for it (null if none)
struct TUnk_MallocLargeRef {
    unsigned long m_address;
    TUnk_MallocLargeBlock* m_pBlock;
};

// The large arena (table lbl_7100E61B80, 0x540 bytes, the heap's at 0xAB0). The class's and members' names are not
// the original's
class TUnk_E61B80 : public TUnk_MallocArena {
public:
    TUnk_E61B80();
    ~TUnk_E61B80();
    void fn_7100B79E50(unsigned long in_address, TUnk_MallocBlockInfo* out_pInfo) override;
    bool fn_7100B79EB0(unsigned long in_address) override;
    void fn_7100B7A380(TUnk_MallocLargeRef* in_pRef, TUnk_MallocBlockInfo* out_pInfo);  // frees the found block
    bool fn_7100B7B940(unsigned long in_address, TUnk_MallocBlockInfo* out_pInfo, bool in_alignToSlot);
    // a block of a large size class, in_size bytes of pages for in_needed (0x2EC bytes, not written)
    unsigned char* fn_7100B7B3A0(unsigned char in_index, unsigned long in_size, unsigned long in_needed, void* in_tag);
    unsigned long fn_7100B7B7E0();  // returns the pending blocks' pages and files them in their buckets; the bytes

    // the block holding an address (a binary search of the sorted blocks), null past the last
    TUnk_MallocLargeBlock* findBlock(unsigned long in_address);
    // takes its block records area from the region and empties the buckets (inlined in fn_7100B78F80)
    void init(TUnk_MallocRegion* io_pRegion) {
        m_pRegion = io_pRegion;
        m_recordArea = io_pRegion->take(0x200000, 8);
        m_blocks.setStorage(reinterpret_cast<TUnk_MallocLargeBlock*>(m_recordArea.m_base));
        for (int i = 0; i < 25; i++) {
            m_buckets[i].m_pFree = nullptr;
            m_buckets[i].m_freeCount = 0;
            m_buckets[i].m_blockCount = 0;
        }
        __atomic_store_n(&m_committedBytes, 0, __ATOMIC_SEQ_CST);
    }
    // returns the records area's pages and forgets the blocks (inlined in fn_7100B791E0)
    void release() {
        m_recordArea.release();
        m_blocks.clear();
    }

    nn::os::Mutex m_mutex{true};          // 0x08
    TUnk_MallocRegion* m_pRegion;         // 0x28: the heap's region (fn_7100B78F80)
    TUnk_MallocLargeBlockList m_blocks{}; // 0x30
    // 0x40: the 2 MB block records area fn_7100B78F80 takes from the region; the blocks start at its base
    TUnk_MallocArea m_recordArea;         // 0x40
    TUnk_MallocLargeBucket m_buckets[25]; // 0x58: blocks whose pages were returned, by size class
    unsigned long m_committedBytes;       // 0x508: atomic
    nn::os::Mutex m_pendingMutex{true};   // 0x510
    // 0x530: blocks whose pages could not be returned yet, first and last (linked through m_pNext; fn_7100B7A380)
    TUnk_MallocLargeBlock* m_pPendingHead = nullptr;
    TUnk_MallocLargeBlock* m_pPendingTail = nullptr;
};

// The statistics fn_7100B79720 fills (MemManager's terminate passes a 0x3818-byte buffer)
// One size class's figures (0x38 bytes): the small classes with slots first, then one per large bucket. The names
// are not the original's
struct TUnk_MallocStatsClass {
    unsigned int m_kind;           // 0x00: 0 small, 1 large
    unsigned char m_classIndex;    // 0x04
    unsigned long m_size;          // 0x08: the small class's slot size, the large class's page size
    unsigned long m_inUse;         // 0x10: the large bucket's m_blockCount minus its m_freeCount (role unproven)
    unsigned long m_free;          // 0x18: the large bucket's m_freeCount
    unsigned long m_blocks;        // 0x20: the large bucket's m_blockCount
    unsigned long m_reserved[2];   // 0x28: only cleared (role unproven)
};
struct TUnk_MallocStats {
    unsigned long m_capacity;      // 0x00: the heap's m_capacity
    unsigned long m_inUse;         // 0x08: the heap's m_inUse
    unsigned long m_reserved[5];   // 0x10: only cleared (role unproven)
    unsigned long m_regionChunks;  // 0x38: the region's m_chunks
    unsigned long m_regionUsed;    // 0x40
    unsigned long m_regionSize;    // 0x48
    TUnk_MallocStatsClass m_classes[255];  // 0x50 (the callers' frames give the size)
};

// fn_7100B796B0's request to fn_7100B7BAA0: the heap and where to store what it finds (role unproven)
struct TUnk_MallocLookup {
    class TUnk_MallocHeap* m_pHeap;
    void** m_pResult;
};

// The heap (0x1020 bytes at lbl_71011CEA90, constructed in place by fn_7100B78ED0). The class's and members' names
// are not the original's
class TUnk_MallocHeap {
public:
    void fn_7100B78F80(unsigned long in_size, bool in_tagged, bool in_option);  // sets the heap up
    void fn_7100B791E0();  // releases what the heap holds
    bool fn_7100B792D0(unsigned long in_size, unsigned long in_align, unsigned long in_minSize, unsigned int in_flags,
                       void* in_tag, TUnk_MallocBlockInfo* out_pInfo);
    void fn_7100B79720(TUnk_MallocStats* out_pStats);
    // fn_7100B792D0 for heaps whose blocks carry a tag: 8 more bytes, the tag stored in the last 8
    bool fn_7100B7AC60(unsigned long in_size, unsigned long in_align, unsigned long in_minSize, unsigned int in_flags,
                       void* in_tag, TUnk_MallocBlockInfo* out_pInfo);
    void fn_7100B7BAA0(const void* in_p, bool in_flag, TUnk_MallocLookup* io_pLookup);

    bool m_tagged = false;          // 0x000: blocks carry an 8-byte tag at their end
    bool m_option = false;           // 0x001 (role unproven)
    TUnk_MallocRegion m_region{};   // 0x008
    TUnk_E61B60 m_small;            // 0x028
    TUnk_E61B80 m_large;            // 0x0AB0
    unsigned long m_capacity = 0;   // 0x0FF0
    nn::os::Mutex m_mutex{true};    // 0x0FF8
    unsigned long m_inUse;          // 0x1018: read atomically
};


void fn_7100B78ED0(unsigned long in_size, bool in_tagged, bool in_option);
void fn_7100B79170(int in_kind, void (*in_pCallback)());
bool fn_7100B792A0(unsigned long in_size, unsigned long in_align, unsigned long in_minSize, unsigned int in_flags,
                   void* in_tag, TUnk_MallocBlockInfo* out_pInfo);
void fn_7100B79430(const void* in_p, TUnk_MallocBlockInfo* out_pInfo);
bool fn_7100B79550(unsigned long in_address);  // integer range check (the original adds size + base as integers)
bool fn_7100B79580(const void* in_p, TUnk_MallocBlockInfo* out_pInfo, bool in_alignToSlot);
bool fn_7100B796B0(const void* in_p, void** out_pTag, bool in_flag);
void fn_7100B79700(TUnk_MallocStats* out_pStats);
float fn_7100B79900();
void fn_7100B79180();

#endif
