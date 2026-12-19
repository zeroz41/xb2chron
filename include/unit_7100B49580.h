#ifndef UNIT_7100B49580_H
#define UNIT_7100B49580_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"  // AKPLATFORM::AkMemCpy (SpatialHybridArray::Transfer)
#include "source/SpatialAudio/Common/AkGeometrySet.h"  // SpatialVec3f / SpatialVec3d
#include "unit_7100A70AE0.h"  // AkPoolArray (SpatialPathSet, SpatialItemQueue)
#include <math.h>

// Wwise (Audiokinetic) spatial-audio code after unit_7100B28E90, with no symbols, RTTI or donor. The one string it
// references is the assert path "D:/wwise/SDK/source/SpatialAudio/Common\AkStochasticPath.h" (lbl_7100C2C0D4): the
// SDK's stochastic path tracer. Known only through
// what unit_7100B28E90's tasks call; type names are roles (the names are not the original's) and the functions stay
// fn_<addr>.

class TUnk_E60BB0;            // the 0x1A8-byte traced path (below), counted; an item holds one through TUnk_B49970
class TUnk_A70410;            // unit_71009F6DB0: the game object an item holds at +0x10 (counted at +0x60)
class SpatialManager;        // unit_7100AD42F0: what the tasks' slot 2 is handed
class TUnk_E606A0;            // unit_7100B28E90: the emitter-side spatial component
class TUnk_E60678;            // unit_7100B28E90: the spatial component TUnk_E60A40 refreshes
class TUnk_ADCB20;            // TUnk_E60558.h: an emitter's m_children item
class TUnk_B3D790;     // what fn_7100B4DC40 takes as its fourth argument; TUnk_E606A0::fn_7100B3D790 and
                              // fn_7100B4E150 pass null (role unknown; the name is not the original's)

// table 0x7100E60B78 (no RTTI): the ray-direction sampler the traces draw from, 0x18 bytes (its D0 fn_7100B49460 deletes
// 0x18; fn_7100B405B0 builds one on its stack; TUnk_E60BD0 derives from it). Its random numbers come from the three
// 64-bit LCG seeds (multiplier 6364136223846793005, increment 1) of the SpatialPathMasks it points at: the first gives
// the height, the second the angle, the third the [0, 1) numbers of slot 4 (role names, not the original's).
class TUnk_E60B78 {
public:
    // Inline: fn_7100B405B0 and fn_7100B4E150 build one on their stack.
    TUnk_E60B78(AkReal32 in_fHeightRange, AkReal32 in_fAngleRange, SpatialPathMasks* in_pRandom)
        : m_fHeightRange(in_fHeightRange), m_fAngleRange(in_fAngleRange), m_pRandom(in_pRandom) {}
    virtual ~TUnk_E60B78() {}              // fn_7100B406A0 (does nothing)
    virtual void fn_7100B49470() {}        // slot 2: does nothing
    virtual SpatialVec3f fn_7100B49480();  // slot 3: a direction on the unit sphere (the height in [-1, m_fHeightRange - 1])
    virtual AkReal32 fn_7100B49550();      // slot 4: a number in [0, 1) from the third seed

    // The seed's next value (the LCG step) and its top 31 bits (role inferred from the code).
    static AkUInt32 NextRandom(AkUInt64& io_uSeed) {
        io_uSeed = io_uSeed * 6364136223846793005ull + 1;
        return static_cast<AkUInt32>(io_uSeed >> 33);
    }

    AkReal32 m_fHeightRange;      // +0x8: 1.0 in fn_7100B4E150 (role unproven)
    AkReal32 m_fAngleRange;       // +0xC: 2 pi in fn_7100B4E150 (role unproven)
    SpatialPathMasks* m_pRandom;  // +0x10: the seeds (fn_7100B4E150 passes the path set's +0x60) (role unproven)
};

// table 0x7100E60BD0 (no RTTI): a TUnk_E60B78 that turns its directions into the frame of three axes (0x40 bytes; its
// D0 fn_7100B55330, the D2 is the base's). fn_7100B4E150 builds one on its stack around a surface normal, which goes
// into m_axisW with two axes across it (role names, not the original's).
class TUnk_E60BD0 : public TUnk_E60B78 {
public:
    TUnk_E60BD0(AkReal32 in_fHeightRange, AkReal32 in_fAngleRange, SpatialPathMasks* in_pRandom,
                const SpatialVec3f& in_normal)
        : TUnk_E60B78(in_fHeightRange, in_fAngleRange, in_pRandom), m_axisW(in_normal) {
        if (fabsf(in_normal.X) > fabsf(in_normal.Z)) {
            m_axisV.X = -in_normal.Y;
            m_axisV.Y = in_normal.X;
            m_axisV.Z = 0.0f;
        } else {
            m_axisV.X = 0.0f;
            m_axisV.Y = -in_normal.Z;
            m_axisV.Z = in_normal.Y;
        }
        m_axisV.Normalize();
        m_axisU = m_axisV.Cross(in_normal);
    }

    SpatialVec3f fn_7100B49480();  // fn_7100B55340: the base's direction in the frame, the height along -m_axisW

    SpatialVec3f m_axisU;  // +0x18 (role unproven)
    SpatialVec3f m_axisV;  // +0x24 (role unproven)
    SpatialVec3f m_axisW;  // +0x30 (role unproven)
};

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

// The queue arrays build their items in a new block and assign them over (fn_7100B49BC0, fn_7100B4A0C0).
template <>
struct AkPoolArrayReallocMove<SpatialQueueItem> {
    enum { value = 0 };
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

    // Takes the heap's first item into out_rItem (fn_7100B49DA0) and drops the items after the heap; whether there
    // was one (role inferred from the code).
    bool fn_7100B49CF0(SpatialQueueItem& out_rItem);
    // Moves the heap's first item (the smallest m_fKey) right after the heap, which shrinks by one, and sifts the
    // heap's new first item down; returns the moved item (null when the heap is empty).
    SpatialQueueItem* fn_7100B49DA0();

    static void SwapItems(SpatialQueueItem& io_rA, SpatialQueueItem& io_rB) {
        SpatialQueueItem tmp;
        tmp = io_rA;
        io_rA = io_rB;
        io_rB = tmp;
    }
};

// SpatialFnvHash32: in AkGeometrySet.h (TUnk_E604B8 holds one).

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

    // Grows the reserve by in_uGrowBy items, moving out of the inside buffer when it no longer fits (the SDK's
    // AkArray::GrowArray role; the SpatialPathNode instance is out of line in TUnk_E60558's unit, fn_7100AF7620).
    bool GrowArray(AkUInt32 in_uGrowBy);

    // Sets the length to in_uiSize, building the new items (the SDK's AkArray::Resize role; inlined in
    // TUnk_E60BB0::fn_7100B54700).
    bool Resize(AkUInt32 in_uiSize) {
        AkUInt32 cItems = m_length;
        if (in_uiSize < cItems) {
            m_length = in_uiSize;
            return true;
        }
        if (in_uiSize > m_reserved) {
            if (!GrowArray(in_uiSize - m_reserved)) {
                return false;
            }
        }
        for (size_t i = cItems; i < in_uiSize; ++i) {
            AkPlacementNew(m_items + i) T;
        }
        m_length = in_uiSize;
        return true;
    }

    // Copies in_src's items in (bitwise), keeping room for one more (role inferred from fn_7100B54700).
    bool Copy(const SpatialHybridArray& in_src) {
        AkUInt32 uLength = in_src.m_length;
        if (uLength + 1 > m_reserved && !GrowArray(uLength + 1 - m_reserved)) {
            return false;
        }
        if (!Resize(uLength)) {
            return false;
        }
        memcpy(m_items, in_src.m_items, uLength * sizeof(T));  // a size_t size (AkMemCpy takes an AkUInt32)
        return true;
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

// One point of a path, 0x28 bytes: fn_7100B49580 hashes the id of its edge (or else of its surface) and the 64-bit
// key it points at (role names, not the original's).
struct SpatialPathNode {
    // The point is zeroed member by member (fn_7100AF7620 and fn_7100B54700 store X/Y as one word, then Z).
    SpatialPathNode() : m_pSurface(0), m_pEdge(0) {
        m_point.X = 0.0f;
        m_point.Y = 0.0f;
        m_point.Z = 0.0f;
    }

    // The image of in_point: mirrored across the surface's plane (true), or the edge's bend point between in_to and
    // in_from (role inferred from the code).
    bool fn_7100B49800(const SpatialVec3f& in_from, const SpatialVec3f& in_to, const SpatialVec3f& in_point,
                       SpatialVec3f& out_point) const;

    SpatialVec3f m_point;            // +0x0 (role unproven; the name is not the original's)
    AkInt32 m_eKind;               // +0xC: the last node's kind 1 enters the hash (role unproven)
    SpatialPathSurface* m_pSurface;  // +0x10 (role unproven)
    TUnk_E604B8* m_pEdge;            // +0x18: null for a reflection point (role unproven)
    AkUInt64* m_pKey;                // +0x20 (role unproven)
};

// table 0x7100E60BB0 (no RTTI): a traced path, 0x1A8 bytes (its deleting destructor fn_7100B53DA0), counted and
// handed out by a SpatialPathPool; constructed by fn_7100B4BDF0. The destructor is inline (fn_7100B4C560, the D0
// far from it).
class TUnk_E60BB0 {
public:
    TUnk_E60BB0()
        : m_origin(),
          m_direction(),
          m_fLengthA(0.0),
          m_fLengthB(0.0),
          m_uFlags(0),
          m_uHash(0),
          m_uRefCount(0),
          m_pPool(0) {
        m_nodes.m_items = 0;
        m_nodes.m_length = 0;
        m_nodes.m_reserved = 0;
    }

    virtual ~TUnk_E60BB0() {
        m_nodes.Term();
        SpatialPathPool* pPool = m_pPool;
        if (pPool) {
            if (--pPool->m_uRefCount == 0) {
                fn_710096C3B0(11, pPool);
            }
            m_pPool = 0;
        }
    }

    AkUInt32 fn_7100B49580();  // the FNV-1 hash of the path (cached in m_uHash)
    void fn_7100B496C0();      // drops a count; the last one destroys the path and gives it back to its pool
    // Copies in_rOther's origin, lengths, flags and nodes (the hash is recomputed later; the count and pool stay);
    // false when the nodes do not fit (role inferred from the code; five tracer functions call it).
    bool fn_7100B54700(const TUnk_E60BB0& in_rOther);

    SpatialVec3d m_origin;      // +0x8 (role unproven; the name is not the original's)
    // +0x20: three floats (fn_7100B4BDF0 stores in_from - m_origin there as floats; fn_7100B54700 copies it as one
    // 12-byte block) (role unproven; the name is not the original's)
    SpatialVec3f m_direction;
    SpatialHybridArray<SpatialPathNode, 8, 11> m_nodes;  // +0x30 (the name is not the original's)
    double m_fLengthA;          // +0x180 (role unproven; the name is not the original's)
    double m_fLengthB;          // +0x188 (role unproven; the name is not the original's)
    AkUInt32 m_uFlags;          // +0x190 (role unproven; the name is not the original's)
    AkUInt32 m_uHash;           // +0x194: 0 until fn_7100B49580 computes it (the name is not the original's)
    AkUInt32 m_uRefCount;       // +0x198 (the name is not the original's)
    SpatialPathPool* m_pPool;   // +0x1A0 (the name is not the original's)
};

// Subobjects of TUnk_B4CEF0Item matching its layout and memberwise copy behavior (role unknown; the names are not the original's).
struct SpatialCandidateHeader {
    SpatialCandidateHeader() : m_uKind(0) {}
    AkUInt32 m_uKind;            // +0x0
};

struct SpatialCandidateBody {
    SpatialCandidateBody() : m_points() {}
    SpatialVec3d m_points[8];    // +0x0..+0xC0 (+0x8..+0xC8 in TUnk_B4CEF0Item)
    AkUInt32 m_hashes[8];        // +0xC0..+0xE0 (+0xC8..+0xE8)
    AkUInt16 m_u16Value;         // +0xE0 (+0xE8)
};

struct SpatialCandidateTail {
    // m_uTail is set first: the unrolled copy loop of fn_7100B543C0 stores it before m_uState / m_fLimit.
    SpatialCandidateTail() : m_uTail(0) {
        m_uState = 0;
        m_fLimit = 1.0f;
    }
    AkUInt64 m_uArray[8];        // +0x0..+0x40 (+0xF0..+0x130)
    AkUInt32 m_uState;           // +0x40 (+0x130)
    AkReal32 m_fLimit;           // +0x44 (+0x134: 1.0f)
    AkUInt64 m_uTail;            // +0x48 (+0x138)
};

// A 0x140-byte path summary record (role unknown; the names are not the original's).
struct TUnk_B4CEF0Item : public SpatialCandidateHeader, public SpatialCandidateBody {
    TUnk_B4CEF0Item() : m_u32Value(0) {
        m_u16Value = 0;
        for (int i = 0; i < 8; ++i) {
            m_tail.m_uArray[i] = 0;
        }
    }
    TUnk_B4CEF0Item& operator=(const TUnk_B4CEF0Item& in_rOther) {
        SpatialCandidateHeader::operator=(in_rOther);
        SpatialCandidateBody::operator=(in_rOther);
        m_u32Value = in_rOther.m_u32Value;
        m_tail = in_rOther.m_tail;
        return *this;
    }

    AkUInt32 m_u32Value;         // +0xEC
    SpatialCandidateTail m_tail; // +0xF0..+0x140
};

// 16-byte aligned pool array (role unknown; the names are not the original's).
template <typename T, int TPool>
struct AkPoolArrayAligned {
    T* m_pItems;
    AkUInt32 m_uLength;
    AkUInt32 m_uReserved;

    // Grows the reserve by in_uGrowBy items: realloc of an existing block, else a new 16-byte aligned block (the
    // SDK's AkArray::GrowArray role, inferred; the name is not the original's).
    bool fn_7100B543C0(AkUInt32 in_uGrowBy);
    inline T* AddLast() {
        AkUInt32 cItems = m_uLength;
        if (cItems >= m_uReserved && !fn_7100B543C0(m_uReserved == 0 ? 1 : m_uReserved + (m_uReserved >> 1))) {
            return 0;
        }
        if (cItems < m_uReserved) {
            T* pEnd = m_pItems + m_uLength++;
            AkPlacementNew(pEnd) T;
            return pEnd;
        }
        return 0;
    }
    void fn_7100B4CEF0(const T& in_rItem);
};

// A 0x300-byte candidate record kept in an IAkPluginMemAlloc array (role unknown; the names are not the original's).
struct TUnk_B4D8B0Item {
    TUnk_B4D8B0Item() {}

    double m_fKey;               // +0x0
    TUnk_E60BB0 m_path;          // +0x8..+0x1B0
    TUnk_B4CEF0Item m_info;      // +0x1B0..+0x2F0
    void* m_pOwner;              // +0x2F0
    AkUInt32 m_uOwnerVal;        // +0x2F8
};

// Array of 0x300-byte candidate records (role name, not the original's).
struct SpatialCandidateArray {
    bool fn_7100B571E0(AkUInt32 in_uGrowBy);
    TUnk_B4D8B0Item* fn_7100B4D8B0(double in_fKey);
    // Heapsort over m_pItems[0..m_uLength-1] by m_fKey (role inferred, the name is not the original's).
    void fn_7100B50880();
    void fn_7100B58E90(TUnk_B4D8B0Item& io_rA, TUnk_B4D8B0Item& io_rB);

    AK::IAkPluginMemAlloc* m_pAlloc;  // +0x0
    TUnk_B4D8B0Item* m_pItems;    // +0x8
    AkUInt32 m_uLength;           // +0x10
    AkUInt32 m_uReserved;         // +0x14
    AkUInt32 m_uSortedCount;      // +0x18
};

inline void SpatialPathSet::Reset(bool in_bPairs) {
    for (TUnk_E60BB0** it = m_paths.m_pItems, **end = m_paths.m_pItems + m_paths.m_uLength; it != end; ++it) {
        if (*it) {
            (*it)->fn_7100B496C0();
            *it = 0;
        }
    }
    m_paths.m_uLength = 0;
    m_table.fn_7100ADCCA0();
    if (in_bPairs) {
        m_pairs.fn_7100ADE120();
    }
    m_table.m_uBuilt = 0;
    m_uState = 0;
    m_iHold = 3;
    m_uRays = 0;
    m_uHits = 0;
}

// The object fn_7100B41140 builds on its stack to work through a queue (0x38 bytes; role name, not the original's).
class SpatialItemProcessor {
public:
    // fn_7100B4A220: m_pData = in_pData, +0x8 = min(in_uFirst, 4), +0xC = min(in_uSecond, 8), +0x10 = the settings'
    // +0x14 (at most 31), +0x14 = 100000, +0x18 = in_fFirst, +0x1C = in_uValue, +0x28 / +0x2C = in_fSecond /
    // in_fThird, +0x20 / +0x24 / +0x30 cleared.
    SpatialItemProcessor(AkUInt32 in_uValue, AkUInt32 in_uFirst, AkUInt32 in_uSecond, SpatialItemB8* in_pData,
                         AkReal32 in_fFirst, AkReal32 in_fSecond, AkReal32 in_fThird);
    ~SpatialItemProcessor();                    // fn_7100B4A280 (does nothing)
    void fn_7100B509F0(AkUInt32 in_uValue);     // +0x20 = in_uValue
    void fn_7100B50A00(bool in_bValue);         // +0x24 = in_bValue
    void fn_7100B50A10(AkUInt32 in_uValue);     // +0x14 = in_uValue
    void fn_7100B50A20(AkUInt32 in_uValue);     // +0x10 = in_uValue
    // Works through a queue: the items, the task context and how many items it may take.
    void fn_7100B4F640(SpatialItemQueue* io_pQueue, SpatialManager* in_pManager, AkUInt32 in_uLimit);
    // Traces from in_pShape's in_pOwner side (0x154 bytes, not written yet; builds a TUnk_E60BD0 on its stack around
    // a surface normal and runs fn_7100B4DC40; TUnk_E60B10's slot 2 calls it; roles unproven).
    AkReal32 fn_7100B4E150(SpatialNodeShape* in_pShape, SpatialNodeOwner* in_pOwner);
    // Traces the paths from in_pFrom to in_pTo for in_pOwner into io_pPaths (0x1DC bytes, not written; TUnk_E60AA8's
    // slot 2 calls it with the shapes in either order; roles unproven).
    AkReal32 fn_7100B4F450(SpatialNodeShape* in_pFrom, SpatialNodeShape* in_pTo, SpatialNodeOwner* in_pOwner,
                           TUnk_E604D8* io_pPaths);
    // Traces the paths from in_pEmitter's position to in_pShape for in_pOwner into io_pChild's paths (0xBC bytes, not
    // written; TUnk_E609D8's slot 2 calls it after fn_7100B3F920 found a way; roles unproven).
    AkReal32 fn_7100B4F250(TUnk_E606A0* in_pEmitter, TUnk_ADCB20* io_pChild, SpatialNodeShape* in_pShape,
                           SpatialNodeOwner* in_pOwner);
    // Traces the paths from in_pShape to in_pSubject's record in_uIndex for in_pOwner into io_pChild's paths (0x13C
    // bytes, not written; TUnk_E60A40's slot 2 calls it after fn_7100B3FB20 found a way; roles unproven).
    AkReal32 fn_7100B4F310(SpatialNodeShape* in_pShape, TUnk_ADCB20* io_pChild, SpatialNodeOwner* in_pOwner,
                           TUnk_E60678* in_pSubject, AkUInt32 in_uIndex);
    // Traces the paths from in_pEmitter to in_pSubject's record in_uIndex (0x13C bytes, not written; TUnk_E60838's slot
    // 2 calls it for every position the record refresh kept; roles unproven).
    AkReal32 fn_7100B4ECB0(TUnk_E606A0* in_pEmitter, TUnk_E60678* in_pSubject, AkUInt32 in_uIndex);
    // As fn_7100B4ECB0 for TUnk_E607D0's slot 2 (0x13C bytes, not written; roles unproven).
    AkReal32 fn_7100B4EFD0(TUnk_E606A0* in_pEmitter, TUnk_E60678* in_pSubject, AkUInt32 in_uIndex);
    // Traces the paths of in_pComp from its position with in_pSampler's rays; holds them 3 rounds when it found any.
    AkReal32 fn_7100B4DBA0(TUnk_E606A0* in_pComp, TUnk_E60B78* in_pSampler);
    void fn_7100B4DC40(const SpatialVec3d& in_from, SpatialPathSet* io_pPaths, TUnk_B3D790* in_pFilter,
                       AkUInt32 in_uId, TUnk_E60B78* in_pSampler, bool in_bFlag);

    SpatialItemB8* m_pData;  // +0x0: the manager's m_lastItem (the name is not the original's)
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
