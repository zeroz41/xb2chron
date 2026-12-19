#ifndef UNIT_710096A780_H
#define UNIT_710096A780_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "nn/os.h"

// Wwise (Audiokinetic) code with no symbols; placeholders of unit_710096A780. Both jump through the memory hook
// table at lbl_71011C9F38: fn_710096C370 through its +0x18 entry (allocation; the spatial-audio code passes it a
// pool id 0 and a size), fn_710096C3B0 through its +0x38 entry (gives a block back: pool id 0 and the block).
void* fn_710096C370(int pool, unsigned long size);
// Whether the memory manager is set up (its flag byte lbl_71011CA100; inferred AK::MemoryMgr::IsInitialized: the
// stream manager's create returns null without it).
bool fn_710096C310();
// Sets that flag (the last step of fn_71009691D0; returns AK_Success).
AKRESULT fn_710096C2F0();
// Clears the memory settings lbl_71011C9F38 and that flag when it is set (the last step of fn_7100969810).
void fn_710096C320();
void fn_710096C3B0(int pool, void* block);
// The memory hook table's per-thread entries (unit_7100969920; +0x0 and +0x8 of lbl_71011C9F38, each called when set;
// the second then runs fn_710096A090): every sound-engine thread calls the first when it starts and the second when it
// ends (inferred AK::MemoryMgr::InitForThread / TermForThread).
void fn_7100969920();
void fn_7100969940();
// Calls the hook table's +0x10 entry when set, then fn_710096A090 (unit_7100969920; the bank thread runs it after each
// pass over its queue, the audio manager's job fn_7100A219C0 too; role unproven).
void fn_7100969970();
// Resizes a block through the hook table's +0x28 entry (pool id, block, new size; inferred AkRealloc: unit_7100A02D00's
// growing write buffer keeps the old size when it returns null).
void* fn_710096C390(int pool, void* block, unsigned long size);
// Aligned allocation through the hook table's +0x20 entry (pool id, size, alignment; inferred AkMalign).
void* fn_710096C380(int pool, unsigned long size, unsigned long align);
// Aligned resize through the hook table's +0x30 entry (pool id, block, size, alignment; inferred AkReallocAligned).
void* fn_710096C3A0(int pool, void* block, unsigned long size, unsigned long align);

// The SDK's AkNew / AkDelete over them (inferred: a non-throwing placement form, so the block is tested for null
// before the object is built; the delete runs the virtual destructor, then gives the block back).
struct AkPoolNewKey {};
inline void* operator new(unsigned long size, int pool, const AkPoolNewKey&) throw() {
    return fn_710096C370(pool, size);
}
#define AkNew(_pool, _what) new ((_pool), AkPoolNewKey()) _what
template <class T>
inline void AkDelete(int pool, T* object) {
    object->~T();
    fn_710096C3B0(pool, object);
}

// Two plug-in memory allocator objects of one class (vtable lbl_7100E53E80: two destructors and five entries, as
// AK::IAkPluginMemAlloc implementations have), set up by fn_710096C400 with a second word of 0 and of 1 << 32; the
// plug-in services' memory entries hand them out.
class TUnk_E53E80;
extern TUnk_E53E80 g_pluginServiceAllocA;  // lbl_71011CA190 (the name is not the original's)
extern TUnk_E53E80 g_pluginServiceAllocB;  // lbl_71011CA1A0 (the name is not the original's)

// Per-pool work of the memory manager (the pool table lbl_71011CA108 has 0x88-byte entries; role unproven): the
// audio manager calls fn_710096C8C0(0) before its ProcessAllCommands job and fn_710096CC40(0) in EndPerformIteration.
// Both index the pool table and the thread-local block table unsigned (uxtw / umaddl): the pool id is unsigned.
void fn_710096C8C0(AkUInt32 pool);
void fn_710096CC40(AkUInt32 pool);

// An aligned allocation with a name (unit_710096C4C0; pool id, a second argument the callers pass 0, size, alignment
// and a name: the lower engine's "ProcessVoicesAsync" block; inferred AkMalign with a debug name, role unproven).
void* fn_710096CE40(int pool, int in_iArg, unsigned long size, unsigned long align, const char* name);

// The settings of one memory manager heap (0x48 bytes; fn_710096B810 fills the defaults, fn_71009691D0 copies four
// of them into the memory settings and gives each enabled one to its heap's fn_710096B890). The name and the roles
// are not the original's.
struct TUnk_96B810 {
    typedef void* (*AllocHook)(size_t in_uSize);  // the default is fn_710096B870 (aligned_alloc, 0x4000)
    // The term passes the page, its +0x18 word and its +0x10 word; the default is fn_710096B880 (free).
    typedef void (*FreeHook)(void* in_pAddress, AkUInt32 in_uSize, unsigned long in_uArg);

    bool bEnabled;           // +0x0: true by default; fn_710096B890 sets up a second part when set (role unproven)
    AkUInt32 auParams[12];   // +0x4: 0, 0x4000, 1, 0x200000, 0x200000, 0x800000, 0x80, 1, 1, ~0, 0x400000, 0 by
                             // default (roles unproven)
    AllocHook pfAlloc;       // +0x38: the heap is not used without it (role inferred)
    FreeHook pfFree;         // +0x40: the heap is not used without it (role inferred)
};

// Fills a heap's default settings.
void fn_710096B810(TUnk_96B810& out_settings);
// The default page hooks of TUnk_96B810 (inferred).
void* fn_710096B870(size_t in_uSize);
void fn_710096B880(void* in_pAddress, AkUInt32 in_uSize, unsigned long in_uArg);

// The memory manager's heap statistics (0x80 bytes; fn_710096C1C0 returns them all zero in this build). The roles
// are not proven: fn_7100969720 sums the field at +0x18 over the heaps as the total reserved size.
struct TUnk_96C1C0 {
    unsigned long uStat0;             // +0x0 (role unproven)
    unsigned long uStat8;             // +0x8 (role unproven)
    unsigned long uStat10;            // +0x10 (role unproven)
    unsigned long uReserved;          // +0x18: summed as the total reserved size (role inferred)
    unsigned long uMoreStats[12];     // +0x20 (roles unproven)
};

// A page a heap took through its pfAlloc hook (the header at the page's start; fn_710096BA00 gives each back through
// pfFree with its +0x18 and +0x10 words). The name is not the original's.
struct TUnk_96BA00 {
    unsigned long uUnknown0;  // +0x0 (role unproven)
    TUnk_96BA00* pNext;       // +0x8
    unsigned long uFreeArg;   // +0x10: pfFree's third argument (role unproven)
    AkUInt32 uSize;           // +0x18: pfFree's second argument (role inferred)
};

// The header of a span in a heap's span range (at the start of its page; role inferred). The name is not the
// original's.
struct TUnk_96BA60 {
    unsigned char aHeader[0x1C];  // +0x0 (not mapped)
    AkUInt32 uSizeFlags;          // +0x1C: the size of the span's blocks, low 3 bits flags (role inferred)
};

// Recursive semaphore-backed spinlock (0x38 bytes, at +0x19B8 of TUnk_1C5E70; role inferred). The name is not the
// original's.
struct TUnk_96C200 {
    void fn_710096C200();

    volatile AkInt32 m_lCount;           // +0x0
    AkInt32 m_lRecursion;                // +0x4
    nn::os::SemaphoreType m_semaphore;   // +0x8: initialized by fn_710096B890 (0, 0x7FFFFFFF)
    nn::os::ThreadType* m_pOwner;        // +0x30
};

// A memory manager heap (0x2000 bytes; two in unit_71009691D0's .bss, lbl_71011C5E70 / lbl_71011C7E70; inferred the
// SDK's TLSF-based heap). Its functions are unit_710096A780's; the names are not the original's.
class TUnk_1C5E70 {
public:
    AKRESULT fn_710096B890(TUnk_96B810 in_settings);           // init (fn_71009691D0): AK_Fail without pfAlloc
    void fn_710096BA00();                                       // term (fn_7100969810)
    AkUInt32 fn_710096BA60(void* in_pAddress);                  // a block's size (header word & ~7)
    void* fn_710096BAA0(AkUInt32 in_uSize);                     // malloc
    void* fn_710096BCB0(AkUInt32 in_uSize, AkUInt32 in_uAlignment);  // malign
    void* fn_710096BEF0(void* in_pAddress, AkUInt32 in_uSize);                // realloc
    void fn_710096BFA0(void* in_pAddress);                                    // free
    void* fn_710096C110(void* in_pAddress, AkUInt32 in_uSize, AkUInt32 in_uAlignment);  // realloc aligned
    TUnk_96C1C0 fn_710096C1C0();                                // statistics (all zero)

    TUnk_96BA00* m_pPages;                    // +0x0: pages taken through m_pfAlloc, given back by the term
    unsigned long m_uSizeParam;               // +0x8: the settings' auParams[11] (role unproven)
    unsigned long m_uZeroAtInit;              // +0x10: zero at init (role unproven)
    TUnk_96B810::AllocHook m_pfAlloc;         // +0x18: the settings' pfAlloc
    TUnk_96B810::FreeHook m_pfFree;           // +0x20: the settings' pfFree
    unsigned char pad_28[0x1888 - 0x28];      // +0x28: fn_710096B180's part (not mapped)
    char* m_pSpanBegin;                       // +0x1888: start of the range of page-aligned spans (role inferred)
    char* m_pSpanEnd;                         // +0x1890: its end (role inferred)
    unsigned char pad_1898[0x19A8 - 0x1898];  // +0x1898 (not mapped)
    AkUInt32 m_uPageSize;                     // +0x19A8: a span's header is at its page start
    unsigned char pad_19AC[0x19B8 - 0x19AC];  // +0x19AC (not mapped)
    TUnk_96C200 m_lock;                       // +0x19B8
    unsigned char pad_19F0[0x2000 - 0x19F0];  // +0x19F0 (a copy of the settings at +0x19F0; not mapped)
};

#endif
