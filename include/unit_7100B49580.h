#ifndef UNIT_7100B49580_H
#define UNIT_7100B49580_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"  // AKPLATFORM::AkMemCpy (SpatialHybridArray::Transfer)
#include "source/SpatialAudio/Common/AkGeometrySet.h"  // SpatialVec3f / SpatialVec3d
#include "unit_7100A70AE0.h"  // AkPoolArray (SpatialPathSet, SpatialItemQueue)

// Wwise (Audiokinetic) spatial-audio code after unit_7100B28E90, with no symbols, RTTI or donor. The one string it
// references is the assert path "D:/wwise/SDK/source/SpatialAudio/Common\AkStochasticPath.h" (lbl_7100C2C0D4): the
// SDK's stochastic path tracer. Known only through
// what unit_7100B28E90's tasks call; type names are roles (the names are not the original's) and the functions stay
// fn_<addr>.

class TUnk_E60BB0;            // the 0x1A8-byte traced path (below), counted; an item holds one through TUnk_B49970
class TUnk_A70410;            // unit_71009F6DB0: the game object an item holds at +0x10 (counted at +0x60)
struct SpatialContextData;    // what the processor keeps at +0x0 (the task context's m_pData)
struct SpatialTaskContext;    // unit_7100B28E90: what the tasks' slot 2 is handed
class TUnk_E606A0;            // unit_7100B28E90: the emitter-side spatial component
class TUnk_E60B78;            // the ray-direction sampler the traces draw from (table 0x7100E60B78; fn_7100B405B0 builds
                              // one on its stack; TUnk_E60BD0 derives from it)
class TUnk_B3D790;     // what fn_7100B4DC40 takes as its fourth argument; TUnk_E606A0::fn_7100B3D790 and
                              // fn_7100B4E150 pass null (role unknown; the name is not the original's)

// A counted reference to a traced path (8 bytes; role name, not the original's). Its destructor (fn_7100B49970) and
// fn_7100B49F20 drop the path's count (TUnk_E60BB0::fn_7100B496C0 inlined).
class TUnk_B49970 {
public:
    TUnk_B49970() : m_pPath(0) {}
    ~TUnk_B49970();  // fn_7100B49970
    // Holds in_pPath (counted up first when in_bAddRef), then drops the path held before.
    void fn_7100B49F20(TUnk_E60BB0* in_pPath, bool in_bAddRef);

    TUnk_E60BB0* m_pPath;  // (the name is not the original's)
};

// A 0x20-byte item of the spatial queues (role name, not the original's): fn_7100B41140 keeps the items in a heap
// ordered by m_fKey, the smallest first. Its constructor is inline (fn_7100B41140 clears +0x8 and +0x10 for its
// temporary); the assignment and the destructor are not.
class SpatialQueueItem {
public:
    SpatialQueueItem() : m_pSource(0) {}
    ~SpatialQueueItem();                                             // fn_7100B498D0
    // fn_7100B49AE0: returns nothing (the original leaves x0 unset after the copy).
    void operator=(const SpatialQueueItem& in_rOther);

    double m_fKey;                  // the heap's order (role unproven; not the original's name)
    TUnk_B49970 m_path;          // +0x8 (the name is not the original's)
    TUnk_A70410* m_pSource;         // +0x10: counted with addRef / release (the name is not the original's)
    AkUInt32 m_uValue;              // +0x18: copied along (role unproven; not the original's name)
    AkUInt8 pad_1C[0x4];
};

// An item of SpatialItemQueue::m_taken (8 bytes, sorted by itself; TUnk_<function>: named after its Set,
// fn_7100AEF020 in TUnk_E604B8's unit). fn_7100B41320 sets a game object's id there through TUnk_E606A0's
// fn_7100B3D650 (role inferred: the game objects a queue took this round).
struct TUnk_AEF020 {
    AkUInt64 GetKey() const { return m_uKey; }
    AkUInt64 m_uKey;
};

// A queue of items (0x30 bytes; role name, not the original's): an array whose first m_uHeapSize items fn_7100B41140
// orders as a heap and a second pool-9 array; fn_7100B3D700 empties both every in_uFrames calls, fn_7100B3D1E0 terms
// both.
struct SpatialItemQueue {
    SpatialItemQueue() : m_uHeapSize(0), m_uFrames(0) {}

    AkPoolArray<SpatialQueueItem, 9> m_items;  // +0x0 (the name is not the original's)
    AkUInt32 m_uHeapSize;  // +0x10 (role unproven; not the original's name)
    AkUInt8 pad_14[0x4];
    AkPoolSortedKeyArray<AkUInt64, TUnk_AEF020, 9> m_taken;  // +0x18 (role unproven; not the original's name)
    AkUInt32 m_uFrames;    // +0x28: counted up by fn_7100B3D700 (role unproven; not the original's name)
    AkUInt8 pad_2C[0x4];

    void Term() {
        m_items.Term();
        m_taken.Term();
    }
};

// FNV-1 32-bit hash (offset basis 0x811C9DC5, prime 0x01000193; multiply, then xor each byte). The role of the SDK's
// AK::FNVHash32 (inferred); the name is not the original's.
class SpatialFnvHash32 {
public:
    SpatialFnvHash32() : m_uHash(2166136261u) {}

    AkUInt32 Compute(const void* in_pData, AkUInt32 in_uSize) {
        const AkUInt8* pData = static_cast<const AkUInt8*>(in_pData);
        const AkUInt8* pEnd = pData + in_uSize;
        AkUInt32 uHash = m_uHash;
        while (pData < pEnd) {
            uHash *= 16777619u;
            uHash ^= *pData++;
        }
        m_uHash = uHash;
        return uHash;
    }
    AkUInt32 Get() const { return m_uHash; }

    AkUInt32 m_uHash;
};

// A growable array with room for N items inside the object (the SDK's AkArray over AkHybridAllocator reads like
// this: the buffer first, then items, length, reserved). Blocks come from pool Pool. The name is not the original's.
template <typename T, AkUInt32 N, int Pool>
struct SpatialHybridArray {
    AkUInt8 m_buffer[sizeof(T) * N];
    T* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;

    AkUInt32 Length() const { return m_length; }
    T* Begin() const { return m_items; }
    T* End() const { return m_items + m_length; }
    T& Last() { return m_items[m_length - 1]; }

    void Term() {
        if (m_items) {
            m_length = 0;
            if (static_cast<void*>(m_items) != m_buffer) {
                fn_710096C3B0(Pool, m_items);
            }
            m_items = 0;
            m_reserved = 0;
        }
    }
    // Takes in_src's items (copying its buffer when they are there) and leaves in_src empty (the SDK's
    // AkArray::Transfer role; SpatialPathB::fn_7100AFF050 inlines it).
    void Transfer(SpatialHybridArray& in_src) {
        Term();
        if (static_cast<void*>(in_src.m_items) == in_src.m_buffer) {
            AKPLATFORM::AkMemCpy(m_buffer, in_src.m_buffer, sizeof(m_buffer));
            m_items = reinterpret_cast<T*>(m_buffer);
        } else {
            m_items = in_src.m_items;
        }
        m_length = in_src.m_length;
        m_reserved = in_src.m_reserved;
        in_src.m_items = 0;
        in_src.m_length = 0;
        in_src.m_reserved = 0;
    }
};

// A growable array whose blocks come from pool Pool (the SDK's AkArray reads like this: items, length, reserved).
// The destructor empties it and gives the block back. The name is not the original's.
template <typename T, int Pool>
struct SpatialArray {
    T* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;

    ~SpatialArray() { Term(); }

    void Term() {
        if (m_items) {
            m_length = 0;
            fn_710096C3B0(Pool, m_items);
            m_items = 0;
            m_reserved = 0;
        }
    }
};

// The scratch state fn_7100B52A60 keeps on its stack around fn_7100AF0380 (0x38 bytes; role name, not the
// original's): a copy of the tracer's first word and two arrays, of pool 11 and of pool 9 (element types not yet
// known). Its destructor (fn_7100B4C5E0) is out of line: the original calls it.
struct SpatialTraceScratch {
    ~SpatialTraceScratch();

    AkUInt64 m_owner;                     // +0x0: the tracer's first word (role unproven)
    AkUInt8 pad_8[0x8];
    SpatialArray<AkUInt8, 11> m_first;    // +0x10 (role unproven)
    AkUInt8 pad_20[0x8];
    SpatialArray<AkUInt8, 9> m_second;    // +0x28 (role unproven)
};

// The plane a reflecting surface lies in: an id, then the unit normal and the distance from the origin
// (fn_7100B49800 mirrors a point across it). Role names, not the original's.
struct TUnk_B49800 {
    AkUInt32 m_uId;         // +0x0: hashed by fn_7100B49580 (role unproven)
    SpatialVec3f m_normal;  // +0x4 (role unproven)
    AkReal32 m_fDist;       // +0x10 (role unproven)
};

// What a path node's m_pSurface points at: its plane through +0x48 (role names, not the original's).
struct SpatialPathSurface {
    AkUInt8 pad_0[0x48];
    TUnk_B49800* m_pPlane;  // +0x48 (role unproven)
};

// What a path node's m_pEdge points at: its id at +0x8 (role names, not the original's). fn_7100AEFDD0 (in
// TUnk_E604B8's unit) reads a segment from +0xC (origin), +0x18 (direction) and +0x58 (length).
struct SpatialPathEdge {
    // The point of the edge a path from in_from to in_to bends around, kept 0.0001 inside the ends; whether the
    // bend lies on the edge (role inferred from the code).
    bool fn_7100AEFDD0(const SpatialVec3f& in_from, const SpatialVec3f& in_to, SpatialVec3f& out_point) const;

    AkUInt8 pad_0[0x8];
    AkUInt32 m_uId;  // +0x8 (role unproven)
};

// One point of a path, 0x28 bytes: fn_7100B49580 hashes the id of its edge (or else of its surface) and the 64-bit
// key it points at (role names, not the original's).
struct SpatialPathNode {
    // The image of in_point: mirrored across the surface's plane (true), or the edge's bend point between in_to and
    // in_from (role inferred from the code).
    bool fn_7100B49800(const SpatialVec3f& in_from, const SpatialVec3f& in_to, const SpatialVec3f& in_point,
                       SpatialVec3f& out_point) const;

    AkUInt8 pad_0[0xC];
    AkInt32 m_eKind;               // +0xC: the last node's kind 1 enters the hash (role unproven)
    SpatialPathSurface* m_pSurface;  // +0x10 (role unproven)
    SpatialPathEdge* m_pEdge;        // +0x18: null for a reflection point (role unproven)
    AkUInt64* m_pKey;                // +0x20 (role unproven)
};

class TUnk_E60BB0;

// The block pool the 0x1A8-byte paths come from (35 per block, pool 11), shared by count (role names, not the
// original's). A block holds the items, the next block, the count of free items and the free list, which links
// through an item's first word.
struct SpatialPathFreeItem {
    SpatialPathFreeItem* pNextItem;
};

struct SpatialPathBlock {
    enum { kItems = 35 };

    AkUInt8 m_data[0x1A8 * kItems];
    SpatialPathBlock* pNextItem;   // +0x39F8
    AkUInt32 m_uFree;              // +0x3A00
    SpatialPathFreeItem* m_pFree;  // +0x3A08

    bool Contains(const AkUInt8* in_p) const { return in_p >= m_data && in_p < m_data + sizeof(m_data); }
};

struct SpatialPathPool {
    SpatialPathBlock* m_pFirst;
    AkUInt32 m_uRefCount;

    // Gives in_pItem back to its block; a block whose items are all free is unlinked and given back to pool 11.
    void Free(TUnk_E60BB0* in_pItem) {
        const AkUInt8* pItem = reinterpret_cast<const AkUInt8*>(in_pItem);
        SpatialPathBlock* pPrev = 0;
        SpatialPathBlock* pBlock = m_pFirst;
        while (pBlock && !pBlock->Contains(pItem)) {
            pPrev = pBlock;
            pBlock = pBlock->pNextItem;
        }

        SpatialPathFreeItem* pFreeItem = reinterpret_cast<SpatialPathFreeItem*>(in_pItem);
        if (!pBlock->m_pFree) {
            pBlock->m_pFree = pFreeItem;
            pFreeItem->pNextItem = 0;
        } else {
            pFreeItem->pNextItem = pBlock->m_pFree;
            pBlock->m_pFree = pFreeItem;
        }
        if (++pBlock->m_uFree == SpatialPathBlock::kItems) {
            if (pBlock == m_pFirst)
                m_pFirst = pBlock->pNextItem;
            else
                pPrev->pNextItem = pBlock->pNextItem;
            fn_710096C3B0(11, pBlock);
        }
    }
};

// table 0x7100E60BB0 (no RTTI): a traced path, 0x1A8 bytes (its deleting destructor fn_7100B53DA0), counted and
// handed out by a SpatialPathPool; constructed by fn_7100B4BDF0. The destructor is inline (fn_7100B4C560, the D0
// far from it).
class TUnk_E60BB0 {
public:
    virtual ~TUnk_E60BB0() {
        m_nodes.Term();
        if (m_pPool) {
            if (--m_pPool->m_uRefCount == 0) {
                fn_710096C3B0(11, m_pPool);
            }
            m_pPool = 0;
        }
    }

    AkUInt32 fn_7100B49580();  // the FNV-1 hash of the path (cached in m_uHash)
    void fn_7100B496C0();      // drops a count; the last one destroys the path and gives it back to its pool

    AkUInt8 pad_8[0x28];
    SpatialHybridArray<SpatialPathNode, 8, 11> m_nodes;  // +0x30 (the name is not the original's)
    AkUInt8 pad_180[0x14];
    AkUInt32 m_uHash;           // +0x194: 0 until fn_7100B49580 computes it (the name is not the original's)
    AkUInt32 m_uRefCount;       // +0x198 (the name is not the original's)
    SpatialPathPool* m_pPool;   // +0x1A0 (the name is not the original's)
};

// A counted hold on a SpatialPathPool (role name, not the original's): drops the count and gives the pool back to
// pool 11 at 0 (inline in the destructors of TUnk_E606A0 (+0x50), TUnk_B3D920 (+0x70) and fn_7100ADCB20's class
// (+0x58), each time right before the SpatialPathSet that points at it).
struct SpatialPathPoolRef {
    SpatialPathPoolRef() : m_pPool(0) {}
    ~SpatialPathPoolRef() {
        SpatialPathPool* pPool = m_pPool;
        if (pPool) {
            if (--pPool->m_uRefCount == 0) {
                fn_710096C3B0(11, pPool);
            }
            m_pPool = 0;
        }
    }

    SpatialPathPool* m_pPool;
};

// An entry of a SpatialPairArray (0x20 bytes): an array of 8-byte values (pool 11) and the key they belong to. Role
// names, not the original's. Its destructor gives the values' block back (fn_7100ADE120's second walk).
struct SpatialPairEntry {
    ~SpatialPairEntry() { m_values.Term(); }

    AkPoolArray<AkUInt64, 11> m_values;  // +0x0
    AkUInt64 m_key;                      // +0x10
    AkUInt8 pad_18[0x8];
};
// The entries, sorted by key (pool 10; fn_7100ADF2D0 searches them by halves). Role name, not the original's.
typedef AkPoolArray<SpatialPairEntry, 10> SpatialPairArray;
// A pair array and the number of values in all its entries (role names, not the original's).
struct TUnk_ADE120 {
    TUnk_ADE120() : m_uCount(0) {}
    // The destructor empties it (SpatialPathSet's destructor, inline in fn_7100B3D1E0 / fn_7100ADCB20).
    ~TUnk_ADE120() { fn_7100ADE120(); }
    // Empties every entry, then the array, and clears the count (23 callers).
    void fn_7100ADE120();

    SpatialPairArray m_array;  // +0x0
    AkUInt32 m_uCount;         // +0x10: one less per value fn_7100ADF2D0 removes
    AkUInt8 pad_14[0x4];
};

struct SpatialPathTableEntry;  // what TUnk_ADCCA0's buckets hold (0x10 bytes, from 0x3200-byte blocks; role unknown)

// What a SpatialPathSet holds at +0x30 (TUnk_<function>: no table; role unknown, the name is not the original's): a
// bucket array (pool 11) over entries taken from 0x3200-byte blocks of 0x320 (fn_7100ADCCA0 gives every entry back to
// its block and a block whose entries are all free to pool 11). The size is the span up to the next known field.
class TUnk_ADCCA0 {
public:
    TUnk_ADCCA0() : m_uCount(0) {}
    // Clears the block list and the two values after it; run by the holder's constructor body (fn_7100ADA8B0 stores
    // them after every member of the SpatialPathSet; role name, not the original's).
    void InitBlocks() {
        m_pBlocks = NULL;
        m_uSpare = 0;
        m_uBuilt = 0;
    }
    ~TUnk_ADCCA0() {
        fn_7100ADCCA0();
        m_buckets.Term();
    }
    void fn_7100ADCCA0();  // empties the buckets (the entries go back to their blocks), clears m_uCount

    AkPoolArray<SpatialPathTableEntry*, 11> m_buckets;  // +0x0 (the name is not the original's)
    AkUInt32 m_uCount;   // +0x10: cleared by fn_7100ADCCA0 (role unproven; not the original's name)
    AkUInt8 pad_14[0x4];
    // +0x18: the first 0x3200-byte block of 800 entries (pool 11; each block links the next at +0x3200, like
    // SpatialBlockPool's): fn_7100ADCCA0 gives every entry back and frees a block whose entries are all free
    void* m_pBlocks;
    AkUInt64 m_uSpare;  // +0x20: 0 when built (fn_7100ADA8B0; role unknown, not the original's name)
    AkUInt32 m_uBuilt;  // +0x28: 0 when built (fn_7100ADA8B0; role unknown, not the original's name)
    AkUInt8 pad_2C[0x4];
};

// Three values a SpatialPathSet holds twice (+0x60, +0x78), 1, 3, 7 when built (fn_7100ADA8B0; low-bit masks?). A
// type of its own: the six stores schedule as the original only when built by a constructor per triple, not as
// arrays. Role unknown; the names are not the original's.
struct SpatialPathMasks {
    SpatialPathMasks() : m_uFirst(1), m_uSecond(3), m_uThird(7) {}

    AkUInt64 m_uFirst;
    AkUInt64 m_uSecond;
    AkUInt64 m_uThird;
};

// What the spatial components hold at +0x58 (TUnk_E606A0, the listener's at +0x980 of 0xA0-byte entries in
// fn_7100B4E150): the paths fn_7100B4DC40 traces for it. 0xA0 bytes (role name, not the original's).
class SpatialPathSet {
public:
    bool fn_7100B49870();      // counts m_iHold down; whether it was still above 0
    bool fn_7100B49890();      // m_iHold above 0
    AkReal32 fn_7100B498A0();  // m_uHits / m_uRays, 1 with no rays
    // Drops every path, empties the pair group and the table, clears +0x90 (fn_7100ADCBE0, AkSink.cpp's unit). The
    // destructor runs it, and so do its holders' destructors before theirs (fn_7100B3D1E0, fn_7100ADCB20).
    void fn_7100ADCBE0();
    // Inline in fn_7100ADA8B0 (TUnk_E606A0's): points at the holder's pool reference, holds 3 rounds.
    explicit SpatialPathSet(SpatialPathPoolRef* in_pPoolRef)
        : m_pPoolRef(in_pPoolRef), m_uState(0), m_iHold(3), m_uRays(0), m_uHits(0) { m_table.InitBlocks(); }
    ~SpatialPathSet() { fn_7100ADCBE0(); }

    // The names below are not the original's (roles unproven).
    SpatialPathPoolRef* m_pPoolRef;  // +0x0: the holder's pool reference, just before it (fn_7100ADA8B0 sets it)
    AkPoolArray<TUnk_E60BB0*, 11> m_paths;  // +0x8: each counted (fn_7100ADCBE0 drops them)
    TUnk_ADE120 m_pairs;                    // +0x18
    TUnk_ADCCA0 m_table;                    // +0x30
    SpatialPathMasks m_masksA;  // +0x60
    SpatialPathMasks m_masksB;  // +0x78
    AkUInt32 m_uState;       // +0x90: 0 when built, cleared by fn_7100ADCBE0 (role unproven)
    AkInt32 m_iHold;    // +0x94: set to 3 when a trace found something (fn_7100B4DBA0) (role unproven)
    AkUInt32 m_uRays;   // +0x98 (role unproven)
    AkUInt32 m_uHits;   // +0x9C (role unproven)
};

// The object fn_7100B41140 builds on its stack to work through a queue (0x38 bytes; role name, not the original's).
class SpatialItemProcessor {
public:
    // fn_7100B4A220: m_pData = in_pData, +0x8 = min(in_uFirst, 4), +0xC = min(in_uSecond, 8), +0x10 = the settings'
    // +0x14 (at most 31), +0x14 = 100000, +0x18 = in_fFirst, +0x1C = in_uValue, +0x28 / +0x2C = in_fSecond /
    // in_fThird, +0x20 / +0x24 / +0x30 cleared.
    SpatialItemProcessor(AkUInt32 in_uValue, AkUInt32 in_uFirst, AkUInt32 in_uSecond, SpatialContextData* in_pData,
                         AkReal32 in_fFirst, AkReal32 in_fSecond, AkReal32 in_fThird);
    ~SpatialItemProcessor();                    // fn_7100B4A280 (does nothing)
    void fn_7100B509F0(AkUInt32 in_uValue);     // +0x20 = in_uValue
    void fn_7100B50A00(bool in_bValue);         // +0x24 = in_bValue
    void fn_7100B50A10(AkUInt32 in_uValue);     // +0x14 = in_uValue
    void fn_7100B50A20(AkUInt32 in_uValue);     // +0x10 = in_uValue
    // Works through a queue: the items, the task context and how many items it may take.
    void fn_7100B4F640(SpatialItemQueue* io_pQueue, SpatialTaskContext* in_pCtx, AkUInt32 in_uLimit);
    // Traces the paths of in_pComp from its position with in_pSampler's rays; holds them 3 rounds when it found any.
    AkReal32 fn_7100B4DBA0(TUnk_E606A0* in_pComp, TUnk_E60B78* in_pSampler);
    void fn_7100B4DC40(const SpatialVec3d& in_from, SpatialPathSet* io_pPaths, TUnk_B3D790* in_pFilter,
                       AkUInt32 in_uId, TUnk_E60B78* in_pSampler, bool in_bFlag);

    SpatialContextData* m_pData;  // (the name is not the original's)
    AkUInt32 m_uOrderA;    // +0x8: at most 4 (the SDK's reflection order limit, inferred; role unproven)
    AkUInt32 m_uOrderB;    // +0xC: at most 8 (the SDK's diffraction order limit, inferred; role unproven)
    AkUInt32 m_uLimit;     // +0x10: the settings' m_uDefaultLimit, at most 31 (role unproven)
    AkUInt32 m_uMaxDistance;  // +0x14: 100000 (role unproven)
    AkReal32 m_fLength;    // +0x18 (role unproven)
    AkUInt32 m_uId;        // +0x1C: passed on by fn_7100B4DBA0 (role unproven)
    AkUInt32 m_uMode;      // +0x20 (role unproven)
    bool m_bOption;        // +0x24 (role unproven)
    AkReal32 m_fRadius;    // +0x28 (role unproven)
    AkReal32 m_fSpread;    // +0x2C (role unproven)
    AkUInt32 m_uFound;     // +0x30: not 0 after a trace that found something (fn_7100B4DBA0) (role unproven)
};

#endif
