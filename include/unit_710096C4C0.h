#ifndef UNIT_710096C4C0_H
#define UNIT_710096C4C0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew
#include "AK/Tools/Common/AkLock.h"
#include "unit_710096A780.h"

// A plug-in allocator over the memory manager's named allocation fn_710096CE40 (vtable lbl_7100E53E80, 0x10 bytes:
// the D0 deletes 16): the two words at +8 are its first two arguments (fn_710096C400 sets up g_pluginServiceAllocA/B
// with 0/0 and 0/1). Free gives nothing back and Realloc copies into a new block without freeing the old one. Slot 0
// is the interface's destructor (fn_710096A5A0, unit_71009699A0). The name is not the original's.
class TUnk_E53E80 : public AK::IAkPluginMemAlloc {
public:
    TUnk_E53E80(int in_poolId, int in_iArg) : m_poolId(in_poolId), m_iArg(in_iArg) {}  // inlined in fn_710096C400
    virtual void* Malloc(size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine);  // fn_710096D100
    virtual void Free(void* in_pMemAddress) {}                                          // fn_710096D210
    virtual void* Malign(size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                         AkUInt32 in_uLine);  // fn_710096D120
    virtual void* Realloc(void* in_pMemAddress, size_t in_uSize, const char* in_pszFile,
                          AkUInt32 in_uLine);  // fn_710096D140
    virtual void* ReallocAligned(void* in_pMemAddress, size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                                 AkUInt32 in_uLine);  // fn_710096D1A0
    // D0 fn_710096D200

    int m_poolId;  // +0x8: fn_710096CE40's pool argument
    int m_iArg;    // +0xC: fn_710096CE40's second argument (role unproven)
};

// The SDK's forced inlining (inferred AkForceInline).
#ifndef AkForceInline
#define AkForceInline inline __attribute__((always_inline))
#endif

// A block fn_710096CE40 carves allocations from (header 0x18 bytes, then the space; allocations are taken from the
// top down, each preceded by its size). fn_710096C4C0 allocates one (pool 19, 256-aligned). The name is not the
// original's.
struct TUnk_96C4C0Item {
    AkUInt32 m_uSize;               // +0x0: the block's size
    AkUInt32 m_uTop;                // +0x4: offset of the lowest allocation (m_uSize while empty)
    AkInt32 m_iInUse;               // +0x8: taken by one thread (atomic flag)
    AkUInt32 m_uArg;                // +0xC: the second argument of the allocations it holds
    nn::os::ThreadType* m_pThread;  // +0x10: the thread that holds it
};

// The settings fn_710096C6E0 fills with defaults (one block of 0x80000 bytes, then 1, 0, false) and fn_710096C700
// copies into the pool (0x14 bytes). The name and the roles of the last three fields are not the original's.
struct TUnk_96C6E0 {
    AkUInt32 uNumBlocks;   // +0x0: blocks fn_710096C700 allocates up front
    AkUInt32 uBlockSize;   // +0x4: the block size and the granularity of larger blocks
    AkUInt32 uLimitCount;  // +0x8 (role unproven)
    AkUInt32 uLimitSize;   // +0xC (role unproven)
    bool bDebugFlag;       // +0x10 (role unproven)
};

// Fills the default settings (called by fn_7100969890, the memory settings' default filler).
void fn_710096C6E0(TUnk_96C6E0& out_settings);

// A block pool (0x88 bytes): its blocks (an array grown by half in pool 16; inferred SDK AkArray with the
// proportional growth policy), a reader/writer lock, the settings. The name is not the original's.
struct TUnk_1CA108 {
    TUnk_1CA108() : m_pItems(0), m_uLength(0), m_uReserved(0) {}  // inlined in fn_710096C400 (the array's ctor)

    TUnk_96C4C0Item** m_pItems;  // +0x0
    AkUInt32 m_uLength;          // +0x8
    AkUInt32 m_uReserved;        // +0xC
    TUnk_96A5E0 m_lock;          // +0x10
    TUnk_96C6E0 m_settings;      // +0x70

    // Grows the block array's reserve by in_uGrowBy items (pool 16).
    bool GrowArray(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = m_uReserved + in_uGrowBy;
        size_t cItems = m_uLength;
        TUnk_96C4C0Item** pNewItems;
        if (m_pItems) {
            pNewItems = static_cast<TUnk_96C4C0Item**>(fn_710096C390(16, m_pItems, sizeof(TUnk_96C4C0Item*) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
        } else {
            pNewItems = static_cast<TUnk_96C4C0Item**>(fn_710096C370(16, sizeof(TUnk_96C4C0Item*) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
            if (m_pItems && m_pItems != pNewItems) {
                for (size_t i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) TUnk_96C4C0Item*;
                    pNewItems[i] = m_pItems[i];
                }
                fn_710096C3B0(16, m_pItems);
            }
        }
        m_pItems = pNewItems;
        m_uReserved = uNewReserve;
        return true;
    }
    // The array's element access (the SDK AkArray's operator[] takes an unsigned index: fn_710096C8C0 indexes with
    // signed counters through it, uxtw).
    TUnk_96C4C0Item*& operator[](AkUInt32 in_uIndex) { return m_pItems[in_uIndex]; }
    // Inlined into fn_710096C4C0 (the SDK's forced inlining).
    AkForceInline TUnk_96C4C0Item** AddLast() {
        AkUInt32 cItems = m_uLength;
        if (cItems >= m_uReserved && !GrowArray(m_uReserved == 0 ? 1 : m_uReserved + (m_uReserved >> 1))) {
            return 0;
        }
        if (cItems < m_uReserved) {
            return m_pItems + m_uLength++;
        }
        return 0;
    }

    // Adds a new empty block of in_uSize bytes (pool 19, 256-aligned) to the array; null when either allocation fails.
    // The second argument is never read (the callers in this file pass nothing for it).
    TUnk_96C4C0Item* fn_710096C4C0(AkUInt32 in_uArg, AkUInt32 in_uSize);
};

// The block pools (lbl_71011CA108, unit_710096A780's .bss; proposed name g_blockPools, one pool).
extern TUnk_1CA108 g_blockPools[1];
// Sets the pool up from the settings, allocating its first blocks (called by fn_71009691D0; inferred init).
AKRESULT fn_710096C700(const TUnk_96C6E0& in_settings);
// Frees the pool's blocks and its block array (inferred term).
void fn_710096C7A0();

// Each thread's current block per pool and second argument (a TLS variable at thread-pointer offset 0x18; proposed
// name g_tlsCurrentBlock, owner unknown).
extern __thread TUnk_96C4C0Item* g_tlsCurrentBlock[1][2];

#endif
