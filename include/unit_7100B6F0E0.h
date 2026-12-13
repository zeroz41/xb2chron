#ifndef UNIT_7100B6F0E0_H
#define UNIT_7100B6F0E0_H

#include "nn/os.h"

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
    int m_blockSize0;    // 0x00: short block
    int m_blockSize1;    // 0x04: long block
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
    unsigned char pad_4[0x1C];
    unsigned long m_slotSize;   // 0x20
    unsigned char pad_28[0x8];
    unsigned long m_pageSize;   // 0x30 (role unproven)
};
struct TUnk_MallocSizeClassTable {
    TUnk_MallocSizeClass m_classes[70];
};
// lbl_71011CFAB8 (the name is not the original's)
extern TUnk_MallocSizeClassTable g_mallocSizeClasses;

// The address range the heap reserves (0x20 bytes, the heap's at 0x8)
struct TUnk_MallocRegion {
    unsigned long m_base;    // 0x00
    unsigned long m_used;    // 0x08: bytes handed out (the heap's setup takes 2 MB for the large arena)
    unsigned long m_chunks;  // 0x10: chunks handed out (role unproven)
    unsigned long m_size;    // 0x18
};

// The two arenas' interface (tables lbl_7100E61B60 and lbl_7100E61B80: two slots each)
class TUnk_MallocArena {
public:
    virtual void fn_7100B79E50(unsigned long in_address, TUnk_MallocBlockInfo* out_pInfo) = 0;  // frees a block
    virtual bool fn_7100B79EB0(unsigned long in_address) = 0;  // the large arena returns a block's pages
};

// One small-arena page (0x18 bytes)
struct TUnk_MallocPage {
    unsigned char m_classIndex;  // 0x00: index into g_mallocSizeClasses
    unsigned char pad_1[0x7];
    unsigned long m_start;       // 0x08: its first slot
    unsigned char pad_10[0x8];
};

// fn_7100B79EC0's argument: the block, its page map entry and its page
struct TUnk_MallocPageRef {
    unsigned long m_address;
    unsigned short* m_pMapEntry;
    TUnk_MallocPage* m_pPage;
};

// The small arena (table lbl_7100E61B60, 0xA88 bytes, the heap's at 0x28): 64 KB pages after a 128 KB head, each of
// one size class. The class's and members' names are not the original's
class TUnk_E61B60 : public TUnk_MallocArena {
public:
    TUnk_E61B60();
    ~TUnk_E61B60();
    void fn_7100B79E50(unsigned long in_address, TUnk_MallocBlockInfo* out_pInfo) override;
    bool fn_7100B79EB0(unsigned long in_address) override;
    void fn_7100B79EC0(TUnk_MallocPageRef in_ref);  // frees the block on its page

    bool contains(unsigned long in_address) const { return m_base <= in_address && in_address < m_base + m_size; }
    TUnk_MallocPage* getPage(unsigned long in_address) const {
        return &m_pPages[m_pPageMap[(unsigned int)(in_address - m_base - 0x20000) >> 16]];
    }

    nn::os::Mutex m_mutex{true};  // 0x08
    unsigned long m_base;              // 0x28
    unsigned char pad_30[0x8];
    unsigned long m_size;              // 0x38
    unsigned char pad_40[0x18];
    unsigned short* m_pPageMap;        // 0x58: page index per 64 KB
    unsigned char pad_60[0x8];
    TUnk_MallocPage* m_pPages;         // 0x68
    unsigned char pad_70[0xA18];
};

// One large-arena block (0x28 bytes); the arena keeps them sorted by address
struct TUnk_MallocLargeBlock {
    unsigned long m_address;    // 0x00
    unsigned long m_committed;  // 0x08: bytes of pages backing it (fn_7100B7C4D0 returns them)
    unsigned char pad_10[0x10];
    unsigned long m_state;      // 0x20: cleared once its pages are returned (role unproven)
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
    void fn_7100B7B940(unsigned long in_address, TUnk_MallocBlockInfo* out_pInfo, bool in_alignToSlot);

    // the block holding an address (a binary search of the sorted blocks), null past the last
    TUnk_MallocLargeBlock* findBlock(unsigned long in_address);

    unsigned char pad_8[0x28];
    TUnk_MallocLargeBlock* m_pBlocks;  // 0x30: sorted by address
    unsigned int m_blockCount;         // 0x38: read with acquire
    unsigned char pad_3C[0x4CC];
    unsigned long m_committedBytes;    // 0x508: atomic
    unsigned char pad_510[0x30];
};

// The statistics fn_7100B79720 fills (MemManager's terminate passes a 0x3818-byte buffer)
struct TUnk_MallocStats {
    unsigned char pad_0[0x3818];  // fn_7100B79720's figures (layout not mapped; the callers' frames give the size)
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

void fn_7100B7BE80(unsigned long in_base);
bool fn_7100B7C4D0(unsigned long in_address, unsigned long in_size);  // returns pages (next unit)  // returns the region (next unit)
void fn_7100B7C620(void (*in_pCallback)());  // next unit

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
