#ifndef UNIT_71009699A0_H
#define UNIT_71009699A0_H

// Wwise (Audiokinetic) code with no symbols; placeholders of unit_71009699A0 that the plug-in services' memory entries
// (TUnk_E5CC58 in AkPluginServices.h) reach.

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew
#include "AK/Tools/Common/AkLock.h"
#include "unit_710096A780.h"

// The SDK's forced inlining (inferred AkForceInline).
#ifndef AkForceInline
#define AkForceInline inline __attribute__((always_inline))
#endif

// The allocation behind TUnk_E53E38 (size, alignment; 27 callers; not written). Inferred: the SDK's per-thread
// scratch allocation (a TLS block first, then the state at lbl_71011C9E70), role unproven.
void* fn_710096A220(size_t in_uSize, size_t in_uAlignment);

// A plug-in memory allocator object (vtable lbl_7100E53E38: two destructors and five entries, as AK::IAkPluginMemAlloc
// implementations have; 8 bytes, the D0 deletes 8); fn_710096A6E0 installs its vtable in g_pluginServiceAllocC at
// start-up. Every entry allocates through fn_710096A220 (Malloc and Realloc with alignment 4), Free gives nothing back
// and Realloc copies into a new block without freeing the old one. Slot 0 is the interface's destructor D2
// (fn_710096A5A0): the implicit destructor of the derived class is replaced by the base one, emitted here first.
class TUnk_E53E38 : public AK::IAkPluginMemAlloc {
public:
    TUnk_E53E38() {}  // inlined in fn_710096A6E0 (the static init stores the vtable)
    virtual void* Malloc(size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine);  // fn_710096A4C0
    virtual void Free(void* in_pMemAddress) {}                                          // fn_710096A5C0
    virtual void* Malign(size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                         AkUInt32 in_uLine);  // fn_710096A4D0
    virtual void* Realloc(void* in_pMemAddress, size_t in_uSize, const char* in_pszFile,
                          AkUInt32 in_uLine);  // fn_710096A4E0
    virtual void* ReallocAligned(void* in_pMemAddress, size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                                 AkUInt32 in_uLine);  // fn_710096A540
    // D0 fn_710096A5B0
};
extern TUnk_E53E38 g_pluginServiceAllocC;  // lbl_71011C9EF0 (the name is not the original's)

// Settings of the allocator state lbl_71011C9E70 at +0x70 (0x10 bytes; fn_7100969EE0 fills the defaults 1, 0x20000, 1, 0;
// fn_7100969F00 copies them there and calls fn_71009699E0(uSize) uCount times). The name and the roles are not the
// original's.
struct TUnk_969EE0 {
    AkUInt32 uCount;  // +0x0: fn_71009699E0 calls (role inferred)
    AkUInt32 uSize;   // +0x4: fn_71009699E0's argument (role inferred)
    AkUInt32 uArg8;   // +0x8 (role unproven)
    AkUInt32 uArgC;   // +0xC (role unproven)
};
void fn_7100969EE0(TUnk_969EE0& out_settings);
// AK_Success, or AK_InsufficientMemory when fn_71009699E0 fails.
AKRESULT fn_7100969F00(TUnk_969EE0 in_settings);

// A block of the allocator state (header 0x28 bytes, then the space; allocations are taken from the top down, each
// preceded by its size; the twin of unit_710096C4C0's TUnk_96C4C0Item). fn_71009699E0 allocates one (pool 20,
// 256-aligned). The name is not the original's.
struct TUnk_9699E0Item {
    AkUInt32 m_uSize;               // +0x0: the block's size
    AkUInt32 m_uTop;                // +0x4: offset of the lowest allocation (m_uSize while empty)
    AkInt32 m_iInUse;               // +0x8: taken by one thread (atomic flag)
    AkUInt32 pad_C;                 // +0xC
    nn::os::ThreadType* m_pThread;  // +0x10: the thread that holds it
    TUnk_9699E0Item* m_pPrev;       // +0x18: the thread's block before this one (role inferred: fn_710096A220)
    bool m_bUsed;                   // +0x20: set when a thread takes it, cleared by fn_710096A0E0 (role unproven)
};

// The allocator state (lbl_71011C9E70, 0x80 bytes; the twin of unit_710096C4C0's TUnk_1CA108): its blocks (an array
// grown by half in pool 16), a reader/writer lock, the settings. The name is not the original's.
struct TUnk_1C9E70 {
    TUnk_1C9E70() : m_pItems(0), m_uLength(0), m_uReserved(0) {}  // inlined in fn_710096A6E0 (the static init)

    TUnk_9699E0Item** m_pItems;  // +0x0
    AkUInt32 m_uLength;          // +0x8
    AkUInt32 m_uReserved;        // +0xC
    TUnk_96A5E0 m_lock;          // +0x10
    TUnk_969EE0 m_settings;      // +0x70

    // Grows the block array's reserve by in_uGrowBy items (pool 16).
    bool GrowArray(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = m_uReserved + in_uGrowBy;
        size_t cItems = m_uLength;
        TUnk_9699E0Item** pNewItems;
        if (m_pItems) {
            pNewItems = static_cast<TUnk_9699E0Item**>(fn_710096C390(16, m_pItems, sizeof(TUnk_9699E0Item*) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
        } else {
            pNewItems = static_cast<TUnk_9699E0Item**>(fn_710096C370(16, sizeof(TUnk_9699E0Item*) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
            if (m_pItems && m_pItems != pNewItems) {
                for (size_t i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) TUnk_9699E0Item*;
                    pNewItems[i] = m_pItems[i];
                }
                fn_710096C3B0(16, m_pItems);
            }
        }
        m_pItems = pNewItems;
        m_uReserved = uNewReserve;
        return true;
    }
    // Inlined into fn_71009699E0 (the SDK's forced inlining).
    AkForceInline TUnk_9699E0Item** AddLast() {
        AkUInt32 cItems = m_uLength;
        if (cItems >= m_uReserved && !GrowArray(m_uReserved == 0 ? 1 : m_uReserved + (m_uReserved >> 1))) {
            return 0;
        }
        if (cItems < m_uReserved) {
            return m_pItems + m_uLength++;
        }
        return 0;
    }
};

// The allocator state (lbl_71011C9E70; proposed name g_allocState). fn_710096A6E0 (the static init) builds it and
// registers its destructor fn_71009699A0.
extern TUnk_1C9E70 g_allocState;
// The thread's current block of g_allocState (a TLS variable at thread-pointer offset 0x10; proposed name
// g_tlsCurrentItem, owner unknown).
extern __thread TUnk_9699E0Item* g_tlsCurrentItem;

// Adds a new empty block of in_uSize bytes (pool 20, 256-aligned) to g_allocState; null when either allocation fails.
TUnk_9699E0Item* fn_71009699E0(AkUInt32 in_uSize);
// Gives the thread's current block back (no owner, not in use) and forgets it (called by fn_7100969940 /
// fn_7100969970, the per-thread term hooks; role inferred).
void fn_710096A090();

// fn_7100969C00 answers the thread's current block's free position (null when it has no block and none can be
// added), fn_7100969E20 rolls the thread's blocks back to such a position (a mark / release pair, roles inferred from
// the bodies: fn_7100A9DD20 brackets its fn_710096A220 allocations with them).
void* fn_7100969C00();
void fn_7100969E20(void* in_pArg);

// Works on the allocator state at lbl_71011C9E70 under its lock (fn_710096A5E0); the audio manager calls it before its
// ProcessAllCommands job (role unproven).
void fn_710096A0E0();

// A term step of the memory manager (fn_7100969810 calls it after the block pools' term; role unproven).
void fn_7100969F60();

#endif
