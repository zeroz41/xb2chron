#ifndef UNIT_710096A780_H
#define UNIT_710096A780_H

// Wwise (Audiokinetic) code with no symbols; placeholders of unit_710096A780. Both jump through the memory hook
// table at lbl_71011C9F38: fn_710096C370 through its +0x18 entry (allocation; the spatial-audio code passes it a
// pool id 0 and a size), fn_710096C3B0 through its +0x38 entry (gives a block back: pool id 0 and the block).
void* fn_710096C370(int pool, unsigned long size);
// Whether the memory manager is set up (its flag byte lbl_71011CA100; inferred AK::MemoryMgr::IsInitialized: the
// stream manager's create returns null without it).
bool fn_710096C310();
void fn_710096C3B0(int pool, void* block);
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
void fn_710096C8C0(int pool);
void fn_710096CC40(int pool);

// An aligned allocation with a name (unit_710096C4C0; pool id, a second argument the callers pass 0, size, alignment
// and a name: the lower engine's "ProcessVoicesAsync" block; inferred AkMalign with a debug name, role unproven).
void* fn_710096CE40(int pool, int in_iArg, unsigned long size, unsigned long align, const char* name);

// The memory manager's heap statistics (0x80 bytes; fn_710096C1C0 returns them all zero in this build). The roles
// are not proven: fn_7100969720 sums the field at +0x18 over the heaps as the total reserved size.
struct TUnk_96C1C0 {
    unsigned long uStat0;             // +0x0 (role unproven)
    unsigned long uStat8;             // +0x8 (role unproven)
    unsigned long uStat10;            // +0x10 (role unproven)
    unsigned long uReserved;          // +0x18: summed as the total reserved size (role inferred)
    unsigned long uMoreStats[12];     // +0x20 (roles unproven)
};

// A memory manager heap (0x2000 bytes; two in unit_71009691D0's .bss, lbl_71011C5E70 / lbl_71011C7E70; inferred the
// SDK's TLSF-based heap). Its functions are unit_710096A780's; the names are not the original's.
class TUnk_1C5E70 {
public:
    void fn_710096BA00();                                       // term (fn_7100969810)
    unsigned int fn_710096BA60(void* in_pAddress);              // a block's size (header word & ~7)
    void* fn_710096BAA0(unsigned long in_uSize);                // malloc
    void* fn_710096BCB0(unsigned long in_uSize, unsigned int in_uAlignment);  // malign
    void* fn_710096BEF0(void* in_pAddress, unsigned long in_uSize);           // realloc
    void fn_710096BFA0(void* in_pAddress);                                    // free
    void* fn_710096C110(void* in_pAddress, unsigned long in_uSize, unsigned int in_uAlignment);  // realloc aligned
    TUnk_96C1C0 fn_710096C1C0();                                // statistics (all zero)

    unsigned char m_control[0x2000];  // layout not mapped (fn_710096BA60 reads +0x1888, +0x1890, +0x19A8)
};

#endif
