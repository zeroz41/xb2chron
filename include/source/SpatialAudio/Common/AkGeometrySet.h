#ifndef SOURCE_SPATIALAUDIO_COMMON_AKGEOMETRYSET_H
#define SOURCE_SPATIALAUDIO_COMMON_AKGEOMETRYSET_H

#include "unit_710096A780.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew
#include "unit_7100A70AE0.h"
#include "unit_7100A48490.h"  // AkPoolArray (SpatialPathSet)

#include <math.h>

#define AkForceInline inline __attribute__((always_inline))

// Wwise (Audiokinetic) spatial-audio code with no symbols, RTTI or donor (neither Switch 1 nor the 2.0.0 dump
// holds it); the unit is named after the "D:/wwise/SDK/source/SpatialAudio/Common/AkGeometrySet.cpp" string it
// holds (used only by fn_7100B1FD00, fn_7100B233C0, fn_7100B27F80), and it spans several of the library's files.
// The classes below are known by their tables only (TUnk_<table>). Every destructor pair in the unit's tables has
// the deleting destructor with the body inlined, so the destructors are inline here: they are emitted with the
// tables wherever a constructor is (fn_7100B15DF0 for the 0x7100E605B8 / 0x7100E605D8 SpatialBoxTree instances so far). type names that are not TUnk_ are roles (the
// names are not the original's) and the functions stay fn_<addr>.

// A growable array of plain items: m_items from a pool (pool 0 unless TPool says otherwise; fn_710096C3B0 frees it),
// m_length in use of m_capacity. term() empties it and gives the block back. (role name, not the original's)
template <typename T, int TPool = 0>
struct SpatialPodArray {
    T* m_items;
    unsigned int m_length;
    unsigned int m_capacity;

    // Grows the reserve by half (at least one item): reallocates a block it has, else allocates one and moves the
    // items over (the SDK's AkArray::GrowArray role with the proportional policy).
    bool GrowArray() {
        unsigned int uNewReserve = m_capacity + (m_capacity == 0 ? 1 : m_capacity + (m_capacity >> 1));
        T* pNewItems;
        unsigned long cItems = m_length;
        if (m_items) {
            pNewItems = static_cast<T*>(fn_710096C390(TPool, m_items, sizeof(T) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
        } else {
            pNewItems = static_cast<T*>(fn_710096C370(TPool, sizeof(T) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
            if (m_items && m_items != pNewItems) {
                for (unsigned long i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) T;
                    pNewItems[i] = m_items[i];
                }
                fn_710096C3B0(TPool, m_items);
            }
        }
        m_items = pNewItems;
        m_capacity = uNewReserve;
        return true;
    }
    // Appends a default item (the SDK's AkArray::AddLast role): null when the array cannot grow.
    AkForceInline T* AddLast() {
        unsigned long cItems = m_length;
        if (cItems >= m_capacity && !GrowArray()) {
            return 0;
        }
        if (cItems < m_capacity) {
            T* pEnd = m_items + m_length++;
            AkPlacementNew(pEnd) T;
            return pEnd;
        }
        return 0;
    }
    AkForceInline T* AddLast(const T& in_rItem) {
        T* pItem = AddLast();
        if (pItem) {
            *pItem = in_rItem;
        }
        return pItem;
    }

    // Destroys the items from in_uSize on, or grows the block (fn_7100AFEEC0) and adds default items up to it (the
    // SDK's AkArray::Resize role); false when it cannot grow. Defined for TUnk_E60518's SpatialPathB array only.
    bool fn_7100AFA1E0(unsigned int in_uSize);
    // Grows the reserve by in_uGrowBy items (the SDK's AkArray::GrowArray(in_uGrowBy) role, out of line for the big
    // path items); false when it cannot. Declared for SpatialPathA (TUnk_E604D8::fn_7100AFE870) and SpatialPathB
    // (TUnk_E60518::fn_7100AFE960, fn_7100AFA1E0) only; not written yet.
    bool fn_7100AFF200(unsigned int in_uGrowBy);
    bool fn_7100AFEEC0(unsigned int in_uGrowBy);
    // Inserts a default-built item at in_uIndex, moving the following ones up (the SDK's AkArray::Insert role).
    T* Insert(unsigned int in_uIndex) {
        unsigned int cItems = m_length;
        if (cItems >= m_capacity && !GrowArray()) {
            return 0;
        }
        if (cItems < m_capacity) {
            T* pItem = m_items + in_uIndex;
            if (in_uIndex < m_length) {
                AKPLATFORM::AkMemMove(pItem + 1, pItem, (AkUInt32)(m_length - in_uIndex) * sizeof(T));
            }
            AkPlacementNew(pItem) T;
            ++m_length;
            return m_items + in_uIndex;
        }
        return 0;
    }
    // The item equal to in_key (out_bFound set), else where it would go (the AkPoolSortedKeyArray::BinarySearchSet
    // form: the search halves an index range).
    T* BinarySearchSet(T in_key, bool& out_bFound) const {
        int iBase = 0;
        unsigned int uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            int iPivot = iBase + (uNumToSearch >> 1);
            if (m_items[iPivot] == in_key) {
                out_bFound = true;
                return m_items + iPivot;
            }
            if (m_items[iPivot] < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return m_items + iBase;
    }
    // The item in_key, inserted in order when missing (the SDK's AkSortedKeyArray::Set role over plain keys;
    // fn_7100AEECA0, TUnk_E604B8.cpp's unit). Defined for SpatialNodeShape::m_linkedIDs only.
    T* fn_7100AEECA0(T in_key, bool& out_bExists);

    // Walks the items (the SDK's AkArray::Iterator role).
    struct Iterator {
        T* pItem;

        bool operator!=(const Iterator& in_rOp) const { return pItem != in_rOp.pItem; }
    };
    Iterator Begin() {
        Iterator it;
        it.pItem = m_items;
        return it;
    }
    Iterator End() {
        Iterator it;
        it.pItem = m_items + m_length;
        return it;
    }
    // The first item equal to in_item, else End() (the SDK's AkArray::FindEx role).
    Iterator FindEx(const T& in_item) {
        Iterator it = Begin();
        for (Iterator itEnd = End(); it != itEnd; ++it.pItem) {
            if (*it.pItem == in_item) {
                break;
            }
        }
        return it;
    }
    // Removes the item, moving the ones after it down (the SDK's AkArray::Erase role for plain items).
    void Erase(Iterator& in_rIter) {
        T* pItem = in_rIter.pItem;
        T* pLastItem = m_items + (m_length - 1);
        if (pItem < pLastItem) {
            AKPLATFORM::AkMemMove(pItem, pItem + 1, static_cast<AkUInt32>(pLastItem - pItem) * sizeof(T));
        }
        --m_length;
    }
    void RemoveAll() { m_length = 0; }

    void term() {
        if (m_items) {
            m_length = 0;
            fn_710096C3B0(TPool, m_items);
            m_items = 0;
            m_capacity = 0;
        }
    }
    // Destroys the items, empties it and gives the block back (the SDK's AkArray::Term role for items with a
    // destructor; TUnk_E60518::Term).
    void Term() {
        if (m_items) {
            for (T *it = m_items, *end = m_items + m_length; it != end; ++it) {
                it->~T();
            }
            m_length = 0;
            fn_710096C3B0(TPool, m_items);
            m_items = 0;
            m_capacity = 0;
        }
    }
    // Terms it and takes in_rSource's block, leaving in_rSource empty (the SDK's AkArray::Transfer role;
    // TUnk_E60518::Transfer).
    void Transfer(SpatialPodArray& in_rSource) {
        Term();
        m_items = in_rSource.m_items;
        m_length = in_rSource.m_length;
        m_capacity = in_rSource.m_capacity;
        in_rSource.m_items = 0;
        in_rSource.m_length = 0;
        in_rSource.m_capacity = 0;
    }
};

// The search halves an index range; a missing item goes in at its place, or by AddLast when the array has no block
// (the AkPoolSortedKeyArray::Set form).
// Not identical yet (0x1B8 bytes against the original's 0x1C4: the search step stays a branch where the original, as
// AkPoolSortedKeyArray::Set, selects with cset/csinc; the search forms tried compile the same). Kept as the only
// emitter of its GrowArray (fn_7100AEEE80, identical): SpatialNodeShape::fn_7100AEE510 calls it.
template <typename T, int TPool>
T* SpatialPodArray<T, TPool>::fn_7100AEECA0(T in_key, bool& out_bExists) {
    T* pItem = BinarySearchSet(in_key, out_bExists);
    if (!out_bExists) {
        if (pItem) {
            pItem = Insert((unsigned int)(pItem - m_items));
        } else {
            pItem = AddLast();
        }
        if (pItem) {
            *pItem = in_key;
        }
    }
    return pItem;
}

// The items of the TUnk_E60558 / TUnk_E60578 arrays (not read yet; role name, not the original's).
struct SpatialQueryItem;

// table 0x7100E60578 (no RTTI; slots fn_7100B0C930, fn_7100B0C980). Built by fn_7100B0C660; 0x1A0 bytes, the
// same shape as TUnk_E60558.
class TUnk_E60578 {
public:
    virtual ~TUnk_E60578();

private:
    unsigned char pad_8[0x188];
    SpatialPodArray<SpatialQueryItem> m_array;  // the name is not the original's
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

// FNV-1 64-bit hash (offset basis 0xCBF29CE484222325, prime 0x100000001B3), the 64-bit twin of SpatialFnvHash32:
// the SDK's AK::FNVHash64 role (inferred); the name is not the original's.
class SpatialFnvHash64 {
public:
    SpatialFnvHash64() : m_uHash(14695981039346656037ull) {}

    AkUInt64 Compute(const void* in_pData, AkUInt32 in_uSize) {
        const AkUInt8* pData = static_cast<const AkUInt8*>(in_pData);
        const AkUInt8* pEnd = pData + in_uSize;
        AkUInt64 uHash = m_uHash;
        while (pData < pEnd) {
            uHash *= 1099511628211ull;
            uHash ^= *pData++;
        }
        m_uHash = uHash;
        return uHash;
    }

    AkUInt64 m_uHash;
};

// Three floats / three doubles (role names, not the original's; inferred: the SDK's AkVector / AkVector64). Passed
// by value, each is a homogeneous aggregate (registers s0-s2 / d0-d2).
struct SpatialVec3f {
    // The SDK's Ak3DVector operator roles (inferred; TUnk_E604B8's edge math uses them).
    SpatialVec3f operator-(const SpatialVec3f& in_b) const {
        SpatialVec3f v;
        v.X = X - in_b.X;
        v.Y = Y - in_b.Y;
        v.Z = Z - in_b.Z;
        return v;
    }
    SpatialVec3f operator+(const SpatialVec3f& in_b) const {
        SpatialVec3f v;
        v.X = X + in_b.X;
        v.Y = Y + in_b.Y;
        v.Z = Z + in_b.Z;
        return v;
    }
    SpatialVec3f operator*(float in_f) const {
        SpatialVec3f v;
        v.X = X * in_f;
        v.Y = Y * in_f;
        v.Z = Z * in_f;
        return v;
    }
    float Dot(const SpatialVec3f& in_b) const { return X * in_b.X + Y * in_b.Y + Z * in_b.Z; }
    SpatialVec3f Cross(const SpatialVec3f& in_b) const {
        SpatialVec3f v;
        v.X = Y * in_b.Z - Z * in_b.Y;
        v.Y = Z * in_b.X - X * in_b.Z;
        v.Z = X * in_b.Y - Y * in_b.X;
        return v;
    }
    float Length() const { return sqrtf(X * X + Y * Y + Z * Z); }
    // Scales this to unit length, to the zero vector when its length is 0 (the SDK's Normalize role; inferred from
    // SpatialNodeShape::fn_7100AEB290, which makes the box's axes with it).
    void Normalize() {
        float len = Length();
        if (len != 0.0f) {
            X /= len;
            Y /= len;
            Z /= len;
        } else {
            X = 0.0f;
            Y = 0.0f;
            Z = 0.0f;
        }
    }

    float X;
    float Y;
    float Z;
};
struct TUnk_9FAD10Pos;
struct SpatialVec3d {
    SpatialVec3d() = default;
    // From a game-object position, field by field (inferred: Ak3DVector64's constructor from an AkVector64; defined
    // in AK/SoundEngine/unit_7100B28E90.h, which sees TUnk_9FAD10Pos).
    inline SpatialVec3d(const TUnk_9FAD10Pos& in_pos);
    // From a float vector (inferred: Ak3DVector64's constructor from an Ak3DVector).
    SpatialVec3d(const SpatialVec3f& in_v) : X(in_v.X), Y(in_v.Y), Z(in_v.Z) {}
    // The SDK's AkVector64 operator- / Dot roles (inferred; fn_7100AEEB90 squares a difference with them).
    SpatialVec3d operator-(const SpatialVec3d& in_b) const {
        SpatialVec3d v;
        v.X = X - in_b.X;
        v.Y = Y - in_b.Y;
        v.Z = Z - in_b.Z;
        return v;
    }
    SpatialVec3d operator+(const SpatialVec3d& in_b) const {
        SpatialVec3d v;
        v.X = X + in_b.X;
        v.Y = Y + in_b.Y;
        v.Z = Z + in_b.Z;
        return v;
    }
    double Dot(const SpatialVec3d& in_b) const { return X * in_b.X + Y * in_b.Y + Z * in_b.Z; }

    double X;
    double Y;
    double Z;
};

// table 0x7100E60558 (no RTTI; slots fn_7100B0B050, fn_7100B0B0A0). Built by fn_7100B0AD40 and fn_7100B16BE0;
// 0x1A0 bytes (the deleting destructor's sized delete). An array of 0x190 bytes of unknown use, then m_array.
struct SpatialScaledTransform;  // unit_7100AD42F0.h
struct SpatialTransform;        // unit_7100AD42F0.h
class TUnk_B1F1B0;              // unit_7100AD42F0.h
struct TUnk_B29510;            // unit_7100AD42F0.h
class TUnk_E60558 {
public:
    virtual ~TUnk_E60558();

    // Keeps in_point (a point of in_pTriangle, inferred) placed by m_pTransform's rotation and position when it is
    // nearer m_position than the nearest so far; sets m_bFound. Answers false (fn_7100B0B2E0 calls it per point; the
    // roles are read from its code, unproven).
    bool fn_7100B0C190(const TUnk_B29510* in_pTriangle, const SpatialVec3f& in_point);

private:
    // The names below are roles read from fn_7100B0AD40 / fn_7100B0C190, not the original's (unproven).
    unsigned char pad_8[0x110];
    SpatialVec3d m_position;                // +0x118: the point the distances are measured from
    unsigned char pad_130[0x10];
    SpatialScaledTransform* m_pTransform;   // +0x140: the item entry the triangles are placed by
    unsigned char pad_148[0x24];
    float m_fNearestDistSq;                 // +0x16C: FLT_MAX at first
    SpatialVec3d m_nearest;                 // +0x170: the nearest placed point so far
    bool m_bFound;                          // +0x188
    unsigned char pad_189[0x7];
    SpatialPodArray<SpatialQueryItem> m_array;  // the name is not the original's
};
// A box given by its centre, three unit axes and the half extent along each (0x48 bytes; role name, not the
// original's: SpatialNodeShape holds one at +0xB10 laid out like its own first 0x48 bytes).
struct SpatialOrientedBox {
    SpatialVec3d m_center;
    SpatialVec3f m_axes[3];
    SpatialVec3f m_halfExtents;
};

// A 0x60-byte item of the arrays fn_7100B18460 walks (TUnk_<function>: no table; role name, not the original's):
// a rectangle given by its centre, two axes (doubles) and a half extent along each, used while m_bActive is 1.
// Roles read from fn_7100AE00C0 and fn_7100B18460; the names are not the original's.
struct TUnk_AE00C0 {
    TUnk_AE00C0() : m_pOwner(NULL), m_center(), m_axisY(), m_axisX(), m_bActive(false) {}

    // The point of the rectangle closest to in_point (clamped along m_axisX, then m_axisY; unit_7100ADFE40).
    SpatialVec3d fn_7100AE00C0(SpatialVec3d in_point) const;

    void* m_pOwner;          // +0x0: handed to fn_7100AEEB90 by fn_7100B18460 (role unproven)
    SpatialVec3d m_center;   // +0x8
    SpatialVec3d m_axisY;    // +0x20 (role unproven)
    SpatialVec3d m_axisX;    // +0x38 (role unproven)
    float m_fHalfX;          // +0x50: the half extent along m_axisX (role unproven)
    float m_fHalfY;          // +0x54: the half extent along m_axisY (role unproven)
    bool m_bActive;          // +0x58: fn_7100B18460 skips the item unless it is 1 (role unproven)
};

// An axis-aligned box of doubles: m_min / m_max per axis; the constructor zeroes it (role name, not the original's;
// inferred: the superliminal RTree's Rect).
struct SpatialBox {
    SpatialBox() {
        for (int index = 0; index < 3; ++index) {
            m_min[index] = 0.0;
            m_max[index] = 0.0;
        }
    }
    double m_min[3];
    double m_max[3];
};

struct SpatialFloatBox {
    SpatialFloatBox() {
        for (int index = 0; index < 3; ++index) {
            m_min[index] = 0.0f;
            m_max[index] = 0.0f;
        }
    }
    float m_min[3];
    float m_max[3];
};

// Hands out T-sized items from blocks of TCount kept in a list; a block comes from pool TPool (fn_710096C380, 16-byte
// aligned) when no block has a free item and goes back (fn_710096C3B0) when all its items are free. An item's first
// 8 bytes link it into its block's free list. (role names, not the original's)
template <typename T, int TCount, int TPool>
struct SpatialBlockPool {
    struct FreeItem {
        FreeItem* m_pNext;
    };
    struct Block {
        Block() : m_pNext(NULL) {
            FreeItem* pFree = NULL;
            for (int index = 0; index < TCount; ++index) {
                FreeItem* pItem = reinterpret_cast<FreeItem*>(m_items[index]);
                pItem->m_pNext = pFree;
                pFree = pItem;
            }
            m_pFree = pFree;
            m_uFree = TCount;
        }
        bool Contains(void* in_pItem) {
            return in_pItem >= m_items[0] && in_pItem < m_items[TCount];
        }

        unsigned char m_items[TCount][sizeof(T)];
        Block* m_pNext;
        unsigned int m_uFree;
        FreeItem* m_pFree;
    };

    SpatialBlockPool() : m_pBlocks(NULL) {}

    AkForceInline void AddFirst(Block* in_pBlock) {
        if (m_pBlocks == NULL) {
            m_pBlocks = in_pBlock;
            in_pBlock->m_pNext = NULL;
        } else {
            in_pBlock->m_pNext = m_pBlocks;
            m_pBlocks = in_pBlock;
        }
    }
    // A free item (not constructed), or null when no block can be had.
    AkForceInline void* Alloc() {
        Block* pBlock = m_pBlocks;
        while (pBlock && !pBlock->m_pFree) {
            pBlock = pBlock->m_pNext;
        }
        if (!pBlock) {
            void* pMem = fn_710096C380(TPool, sizeof(Block), 16);
            if (!pMem) {
                return NULL;
            }
            pBlock = AkPlacementNew(pMem) Block();
            AddFirst(pBlock);
        }
        FreeItem* pItem = pBlock->m_pFree;
        if (!pItem) {
            return NULL;
        }
        pBlock->m_pFree = pItem->m_pNext;
        pItem->m_pNext = NULL;
        --pBlock->m_uFree;
        return pItem;
    }
    // Destroys in_pItem and gives it back (out of line in the SpatialManager geometry pool's instance,
    // fn_7100B14160; the name is not the original's).
    void fn_7100B14160(T* in_pItem);
    // the item's own storage holds the free-list link while it is free
    AkForceInline void Free(T* in_pItem) {
        Block* pPrev = NULL;
        Block* pBlock = NULL;
        for (Block* pIt = m_pBlocks; pIt; pIt = pIt->m_pNext) {
            if (pIt->Contains(in_pItem)) {
                pBlock = pIt;
                break;
            }
            pPrev = pIt;
        }
        FreeItem* pItem = reinterpret_cast<FreeItem*>(in_pItem);
        if (pBlock->m_pFree == NULL) {
            pBlock->m_pFree = pItem;
            pItem->m_pNext = NULL;
        } else {
            pItem->m_pNext = pBlock->m_pFree;
            pBlock->m_pFree = pItem;
        }
        if (++pBlock->m_uFree == TCount) {
            if (pBlock == m_pBlocks) {
                m_pBlocks = pBlock->m_pNext;
            } else {
                pPrev->m_pNext = pBlock->m_pNext;
            }
            fn_710096C3B0(TPool, pBlock);
        }
    }

    Block* m_pBlocks;
};

// A bounding-box tree over DATATYPE items in 3-D double boxes, 16 branches per node, nodes from a SpatialBlockPool
// of 4-node blocks in pool 10 (role name, not the original's; inferred: the superliminal RTree template as Wwise
// adapted it: a node keeps its boxes and its children/items in separate arrays, allocation can fail and reports
// AK_InsufficientMemory). Instances (each with its own table, no RTTI): SpatialBoxTree<SpatialNodeShape*> =
// table 0x7100E60598, SpatialBoxTree<TUnk_E605B8_Item*> = 0x7100E605B8, SpatialBoxTree<TUnk_E605D8_Item*> =
// 0x7100E605D8, SpatialBoxTree<TUnk_E605F8_Item*> = 0x7100E605F8 and SpatialBoxTree<TUnk_E60618_Item*> =
// 0x7100E60618 (TUnk_B1F1B0's two trees: fn_7100B13DA0 builds them, fn_7100B14160 destroys them; also built by
// fn_7100B2CDE0 / fn_7100B2DFB0; their items not read yet). The member functions keep the fn_<addr> name of the
// 0x7100E60598 instance; the inferred RTree name is in each comment.
class TUnk_B10080;
struct TUnk_B1E060;
struct TUnk_E605F8_Item;
struct TUnk_E60618_Item;

template <typename DATATYPE>
struct SpatialBoxTreeTraits {
    typedef SpatialBox Box;
    enum { BLOCK_COUNT = 4 };
};
template <>
struct SpatialBoxTreeTraits<TUnk_E605F8_Item*> {
    typedef SpatialFloatBox Box;
    enum { BLOCK_COUNT = 7 };
};
template <>
struct SpatialBoxTreeTraits<TUnk_E60618_Item*> {
    typedef SpatialFloatBox Box;
    enum { BLOCK_COUNT = 7 };
};

template <typename DATATYPE>
class SpatialBoxTree {
public:
    typedef typename SpatialBoxTreeTraits<DATATYPE>::Box Box;
    enum { MAXNODES = 16, MINNODES = 4, BLOCK_COUNT = SpatialBoxTreeTraits<DATATYPE>::BLOCK_COUNT };

    struct Node {
        Node() : m_count(0), m_level(-1) {}
        bool IsInternalNode() const { return m_level > 0; }

        Box m_rect[MAXNODES];
        union {
            Node* m_child;
            DATATYPE m_data;
        } m_branch[MAXNODES];
        int m_count;
        int m_level;  // 0 for a leaf
    };
    // A box with its child node (inner nodes) or item (leaves).
    struct Branch {
        Box m_rect;
        Node* m_child;
        DATATYPE m_data;
    };
    // The split's working set (inferred: the RTree's PartitionVars).
    struct PartitionVars {
        enum { NOT_TAKEN = -1 };
        int m_partition[MAXNODES + 1];
        int m_total;
        int m_minFill;
        int m_count[2];
        Box m_cover[2];
        double m_area[2];
        Branch m_branchBuf[MAXNODES + 1];
        int m_branchCount;
        SpatialBox m_coverSplit;
        double m_coverSplitArea;
    };

    SpatialBoxTree() : m_root(NULL), m_uSpare(0) {}
    virtual ~SpatialBoxTree() {
        if (m_root) {
            fn_7100B11540(m_root);
            m_root = NULL;
        }
    }

    // Starts with an empty leaf root (SpatialItemB8::fn_7100B2B720 runs it per tree; the name is not the original's).
    AkForceInline AKRESULT Init() {
        AKRESULT res = AK_Success;
        m_root = AllocNode(res);
        if (m_root) {
            m_root->m_level = 0;
        }
        return res;
    }
    // Frees every node (the destructor's body; SpatialItemB8::fn_7100B2BAB0 runs it per tree; the name is not the
    // original's).
    AkForceInline void Term() {
        if (m_root) {
            fn_7100B11540(m_root);
            m_root = NULL;
        }
    }
    // RemoveAll (inferred): frees every node and starts over with an empty leaf root.
    AKRESULT fn_7100B111E0();
    // Insert (inferred): adds a_data with box a_rect (inlined into SpatialGraphNode::fn_7100B10840).
    AKRESULT Insert(const Box& a_rect, DATATYPE a_data);
    // InsertRect (inferred): inserts a_branch at a_level below *a_root; true when the root split (a new root).
    bool fn_7100B11FA0(const Branch& a_branch, Node** a_root, int a_level, AKRESULT& io_res);
    // InsertRectRec (inferred): true when a_node split (*a_newNode is the other half).
    bool fn_7100B123C0(const Branch& a_branch, Node* a_node, Node** a_newNode, int a_level, AKRESULT& io_res);
    // AddBranch (inferred): adds a_branch to a_node, splitting it into *a_newNode when full (true then).
    bool fn_7100B127C0(const Branch* a_branch, Node* a_node, Node** a_newNode, AKRESULT& io_res);
    // PickBranch (inferred): the branch of a_node whose box grows least to hold a_rect.
    int fn_7100B12B80(const Box* a_rect, Node* a_node);
    // GetBranches (inferred): loads a full node and the extra branch into the split's working set.
    void fn_7100B12D00(Node* a_node, const Branch* a_branch, PartitionVars* a_parVars);
    // ChoosePartition (inferred): splits the working set into two groups.
    void fn_7100B13420(PartitionVars* a_parVars, int a_minFill);
    // PickSeeds (inferred): the two branches that would waste most in one box start the two groups.
    void fn_7100B138C0(PartitionVars* a_parVars);
    // RemoveAllRec (inferred): frees a_node and its subtree.
    void fn_7100B11540(Node* a_node);
    // Search (inferred): hands every leaf item whose box overlaps a_rect to a_query (fn_7100B10080); false once a
    // subtree search stopped. Defined in AkGeometrySet.cpp (the shape query is declared after the tree).
    bool fn_7100B11DC0(Node* a_node, const Box* a_rect, TUnk_B10080* a_query);
    // The same search for SpatialManager::fn_7100B16B10's owner-key query (0x248 bytes, not written): leaf items whose
    // m_fRoomPriority beats the query's, or ties it with a smaller owner box, have their owner key added to the
    // query's key array (fn_7100B1E2C0). Roles read from the code.
    bool fn_7100B1E060(Node* a_node, const Box* a_rect, TUnk_B1E060* a_query);
    // Overlap (inferred): whether the boxes overlap on every axis.
    static AkForceInline bool Overlap(const Box* a_rectA, const Box* a_rectB) {
        for (int index = 0; index < 3; ++index) {
            if (a_rectA->m_min[index] > a_rectB->m_max[index] || a_rectB->m_min[index] > a_rectA->m_max[index]) {
                return false;
            }
        }
        return true;
    }

    // AllocNode (inferred): a fresh node (no branches, level -1), or null with io_res = AK_InsufficientMemory.
    AkForceInline Node* AllocNode(AKRESULT& io_res) {
        void* pMem = m_pool.Alloc();
        if (!pMem) {
            io_res = AK_InsufficientMemory;
            return NULL;
        }
        return AkPlacementNew(pMem) Node();
    }
    AkForceInline void FreeNode(Node* a_node) { m_pool.Free(a_node); }

    static AkForceInline Box CombineRect(const Box* a_rectA, const Box* a_rectB) {
        Box newRect;
        for (int index = 0; index < 3; ++index) {
            newRect.m_min[index] = fmin(a_rectA->m_min[index], a_rectB->m_min[index]);
        }
        for (int index = 0; index < 3; ++index) {
            newRect.m_max[index] = fmax(a_rectA->m_max[index], a_rectB->m_max[index]);
        }
        return newRect;
    }
    static AkForceInline Box NodeCover(Node* a_node) {
        Box rect = a_node->m_rect[0];
        for (int index = 1; index < a_node->m_count; ++index) {
            rect = CombineRect(&rect, &a_node->m_rect[index]);
        }
        return rect;
    }
    // The volume of the sphere around the box (inferred: the RTree's RectSphericalVolume, 4/3 pi r^3).
    static AkForceInline double CalcRectVolume(const Box* a_rect) {
        double sumOfSquares = 0.0;
        for (int index = 0; index < 3; ++index) {
            double halfExtent = (a_rect->m_max[index] - a_rect->m_min[index]) * 0.5;
            sumOfSquares += halfExtent * halfExtent;
        }
        return sumOfSquares * 4.188790204786391 * sqrt(sumOfSquares);
    }
    static AkForceInline void Classify(int a_index, int a_group, PartitionVars* a_parVars) {
        a_parVars->m_partition[a_index] = a_group;
        if (a_parVars->m_count[a_group] == 0) {
            a_parVars->m_cover[a_group] = a_parVars->m_branchBuf[a_index].m_rect;
        } else {
            a_parVars->m_cover[a_group] =
                CombineRect(&a_parVars->m_branchBuf[a_index].m_rect, &a_parVars->m_cover[a_group]);
        }
        a_parVars->m_area[a_group] = CalcRectVolume(&a_parVars->m_cover[a_group]);
        ++a_parVars->m_count[a_group];
    }

    Node* m_root;  // the name is not the original's
    SpatialBlockPool<Node, BLOCK_COUNT, 10> m_pool;  // the name is not the original's
    unsigned long long m_uSpare;  // only cleared by the constructor in the code read so far (role unproven)
};

template <typename T, int TCount, int TPool>
void SpatialBlockPool<T, TCount, TPool>::fn_7100B14160(T* in_pItem) {
    in_pItem->~T();
    Free(in_pItem);
}

template <typename DATATYPE>
void SpatialBoxTree<DATATYPE>::fn_7100B11540(Node* a_node) {
    if (a_node->IsInternalNode()) {
        for (int index = 0; index < a_node->m_count; ++index) {
            fn_7100B11540(a_node->m_branch[index].m_child);
        }
    }
    FreeNode(a_node);
}

template <typename DATATYPE>
AKRESULT SpatialBoxTree<DATATYPE>::fn_7100B111E0() {
    if (m_root) {
        fn_7100B11540(m_root);
        m_root = NULL;
    }
    AKRESULT res = AK_Success;
    m_root = AllocNode(res);
    if (m_root) {
        m_root->m_level = 0;
    }
    return res;
}

template <typename DATATYPE>
AKRESULT SpatialBoxTree<DATATYPE>::Insert(const Box& a_rect, DATATYPE a_data) {
    if (!m_root) {
        return AK_Fail;
    }
    Branch branch;
    branch.m_rect = a_rect;
    branch.m_child = NULL;
    branch.m_data = a_data;
    AKRESULT res = AK_Success;
    fn_7100B11FA0(branch, &m_root, 0, res);
    return res;
}

template <typename DATATYPE>
bool SpatialBoxTree<DATATYPE>::fn_7100B11FA0(const Branch& a_branch, Node** a_root, int a_level, AKRESULT& io_res) {
    Node* newNode;
    if (fn_7100B123C0(a_branch, *a_root, &newNode, a_level, io_res)) {
        Node* newRoot = AllocNode(io_res);
        if (io_res != AK_Success) {
            return false;
        }
        newRoot->m_level = (*a_root)->m_level + 1;
        Branch branch;
        branch.m_rect = NodeCover(*a_root);
        branch.m_child = *a_root;
        fn_7100B127C0(&branch, newRoot, NULL, io_res);
        branch.m_rect = NodeCover(newNode);
        branch.m_child = newNode;
        fn_7100B127C0(&branch, newRoot, NULL, io_res);
        *a_root = newRoot;
        return true;
    }
    return false;
}

template <typename DATATYPE>
bool SpatialBoxTree<DATATYPE>::fn_7100B123C0(const Branch& a_branch, Node* a_node, Node** a_newNode, int a_level,
                                             AKRESULT& io_res) {
    if (a_node->m_level > a_level) {
        Node* otherNode;
        int index = fn_7100B12B80(&a_branch.m_rect, a_node);
        bool childWasSplit = fn_7100B123C0(a_branch, a_node->m_branch[index].m_child, &otherNode, a_level, io_res);
        if (!childWasSplit) {
            a_node->m_rect[index] = CombineRect(&a_branch.m_rect, &a_node->m_rect[index]);
            return false;
        }
        a_node->m_rect[index] = NodeCover(a_node->m_branch[index].m_child);
        Branch branch;
        branch.m_child = otherNode;
        branch.m_rect = NodeCover(otherNode);
        return fn_7100B127C0(&branch, a_node, a_newNode, io_res);
    } else if (a_node->m_level == a_level) {
        return fn_7100B127C0(&a_branch, a_node, a_newNode, io_res);
    }
    return false;
}

template <typename DATATYPE>
bool SpatialBoxTree<DATATYPE>::fn_7100B127C0(const Branch* a_branch, Node* a_node, Node** a_newNode,
                                             AKRESULT& io_res) {
    if (a_node->m_count < MAXNODES) {
        a_node->m_rect[a_node->m_count] = a_branch->m_rect;
        if (a_node->IsInternalNode()) {
            a_node->m_branch[a_node->m_count].m_child = a_branch->m_child;
        } else {
            a_node->m_branch[a_node->m_count].m_data = a_branch->m_data;
        }
        ++a_node->m_count;
        return false;
    }
    // SplitNode (inferred), inlined
    PartitionVars parVars;
    fn_7100B12D00(a_node, a_branch, &parVars);
    fn_7100B13420(&parVars, MINNODES);
    *a_newNode = AllocNode(io_res);
    if (io_res == AK_Success) {
        (*a_newNode)->m_level = a_node->m_level;
        a_node->m_count = 0;
        // LoadNodes (inferred), inlined
        for (int index = 0; index < parVars.m_total; ++index) {
            Node* targetNodes[] = {a_node, *a_newNode};
            fn_7100B127C0(&parVars.m_branchBuf[index], targetNodes[parVars.m_partition[index]], NULL, io_res);
        }
    }
    return io_res == AK_Success;
}

template <typename DATATYPE>
int SpatialBoxTree<DATATYPE>::fn_7100B12B80(const Box* a_rect, Node* a_node) {
    bool firstTime = true;
    double increase;
    double bestIncr = -1.0;
    double area;
    double bestArea;
    int best = 0;
    Box tempRect;

    for (int index = 0; index < a_node->m_count; ++index) {
        Box* curRect = &a_node->m_rect[index];
        area = CalcRectVolume(curRect);
        tempRect = CombineRect(a_rect, curRect);
        increase = CalcRectVolume(&tempRect) - area;
        if ((increase < bestIncr) || firstTime) {
            best = index;
            bestArea = area;
            bestIncr = increase;
            firstTime = false;
        } else if ((increase == bestIncr) && (area < bestArea)) {
            best = index;
            bestArea = area;
            bestIncr = increase;
        }
    }
    return best;
}

template <typename DATATYPE>
void SpatialBoxTree<DATATYPE>::fn_7100B12D00(Node* a_node, const Branch* a_branch, PartitionVars* a_parVars) {
    for (int index = 0; index < MAXNODES; ++index) {
        a_parVars->m_branchBuf[index].m_rect = a_node->m_rect[index];
        if (a_node->IsInternalNode()) {
            a_parVars->m_branchBuf[index].m_child = a_node->m_branch[index].m_child;
        } else {
            a_parVars->m_branchBuf[index].m_data = a_node->m_branch[index].m_data;
        }
    }
    a_parVars->m_branchBuf[MAXNODES] = *a_branch;
    a_parVars->m_branchCount = MAXNODES + 1;

    a_parVars->m_coverSplit = a_parVars->m_branchBuf[0].m_rect;
    for (int index = 1; index < MAXNODES + 1; ++index) {
        a_parVars->m_coverSplit = CombineRect(&a_parVars->m_coverSplit, &a_parVars->m_branchBuf[index].m_rect);
    }
    a_parVars->m_coverSplitArea = CalcRectVolume(&a_parVars->m_coverSplit);
}

template <typename DATATYPE>
void SpatialBoxTree<DATATYPE>::fn_7100B13420(PartitionVars* a_parVars, int a_minFill) {
    double biggestDiff;
    int group, chosen = 0, betterGroup = 0;

    // InitParVars (inferred), inlined
    a_parVars->m_count[0] = a_parVars->m_count[1] = 0;
    a_parVars->m_area[0] = a_parVars->m_area[1] = 0.0;
    a_parVars->m_total = a_parVars->m_branchCount;
    a_parVars->m_minFill = a_minFill;
    for (int index = 0; index < a_parVars->m_branchCount; ++index) {
        a_parVars->m_partition[index] = PartitionVars::NOT_TAKEN;
    }
    fn_7100B138C0(a_parVars);

    while (((a_parVars->m_count[0] + a_parVars->m_count[1]) < a_parVars->m_total) &&
           (a_parVars->m_count[0] < (a_parVars->m_total - a_parVars->m_minFill)) &&
           (a_parVars->m_count[1] < (a_parVars->m_total - a_parVars->m_minFill))) {
        biggestDiff = -1.0;
        for (int index = 0; index < a_parVars->m_total; ++index) {
            if (PartitionVars::NOT_TAKEN == a_parVars->m_partition[index]) {
                SpatialBox* curRect = &a_parVars->m_branchBuf[index].m_rect;
                SpatialBox rect0 = CombineRect(curRect, &a_parVars->m_cover[0]);
                SpatialBox rect1 = CombineRect(curRect, &a_parVars->m_cover[1]);
                double growth0 = CalcRectVolume(&rect0) - a_parVars->m_area[0];
                double growth1 = CalcRectVolume(&rect1) - a_parVars->m_area[1];
                double diff = growth1 - growth0;
                if (diff >= 0) {
                    group = 0;
                } else {
                    group = 1;
                    diff = -diff;
                }
                if (diff > biggestDiff) {
                    biggestDiff = diff;
                    chosen = index;
                    betterGroup = group;
                } else if ((diff == biggestDiff) && (a_parVars->m_count[group] < a_parVars->m_count[betterGroup])) {
                    chosen = index;
                    betterGroup = group;
                }
            }
        }
        Classify(chosen, betterGroup, a_parVars);
    }

    if ((a_parVars->m_count[0] + a_parVars->m_count[1]) < a_parVars->m_total) {
        if (a_parVars->m_count[0] >= a_parVars->m_total - a_parVars->m_minFill) {
            group = 1;
        } else {
            group = 0;
        }
        for (int index = 0; index < a_parVars->m_total; ++index) {
            if (PartitionVars::NOT_TAKEN == a_parVars->m_partition[index]) {
                Classify(index, group, a_parVars);
            }
        }
    }
}

template <typename DATATYPE>
void SpatialBoxTree<DATATYPE>::fn_7100B138C0(PartitionVars* a_parVars) {
    int seed0 = 0, seed1 = 0;
    double worst, waste;
    double area[MAXNODES + 1];

    for (int index = 0; index < a_parVars->m_total; ++index) {
        area[index] = CalcRectVolume(&a_parVars->m_branchBuf[index].m_rect);
    }

    worst = -a_parVars->m_coverSplitArea - 1;
    for (int indexA = 0; indexA < a_parVars->m_total - 1; ++indexA) {
        for (int indexB = indexA + 1; indexB < a_parVars->m_total; ++indexB) {
            SpatialBox oneRect =
                CombineRect(&a_parVars->m_branchBuf[indexA].m_rect, &a_parVars->m_branchBuf[indexB].m_rect);
            waste = CalcRectVolume(&oneRect) - area[indexA] - area[indexB];
            if (waste > worst) {
                worst = waste;
                seed0 = indexA;
                seed1 = indexB;
            }
        }
    }

    Classify(seed0, 0, a_parVars);
    Classify(seed1, 1, a_parVars);
}

// The items of the 0x7100E605B8 / 0x7100E605D8 tree instances (placeholder names after the tables).
// TUnk_E605B8_Item: SpatialItemB8's m_treeA / m_treeB items (fn_7100B2BB30 inserts one with the box fn_7100AE0530
// hands out, when the flag at +0x128 / +0x12B is 1). Only the fields read so far are laid out.
struct TUnk_E605B8_Item {
    // A copy of m_bounds (unit_7100ADFE40).
    SpatialBox fn_7100AE0530() const;
    // Whether in_point is in the item (fn_7100AE37C0 without its second answer; unit_7100ADFE40).
    bool fn_7100AE3790(const SpatialVec3d& in_point);
    // The test fn_7100AE3790 and fn_7100B18460 run: m_bounds first, then the item's shape; out_b is a second
    // answer (role unproven).
    bool fn_7100AE37C0(const SpatialVec3d& in_point, bool& out_b);

    unsigned char pad_0[0xE8];
    SpatialBox m_bounds;  // +0xE8: the box the item is kept under (role read from fn_7100B2BB30; not the original's name)
};
struct TUnk_E605D8_Item;
// The items of the 0x7100E605F8 / 0x7100E60618 tree instances (TUnk_B1F1B0's m_treeA / m_treeB; placeholder names
// after the tables, items not read yet).
struct TUnk_E605F8_Item;
struct TUnk_E60618_Item;

// A SpatialPodArray of pointers kept sorted by the pointer value (role name, not the original's; inferred: the SDK's
// AkSortedKeyArray keyed by the item itself). The search halves an index range; Unset moves the following items down.
template <typename T, int TPool = 0>
struct SpatialSortedPtrArray : public SpatialPodArray<T*, TPool> {
    T*& Last() { return *(this->m_items + this->m_length - 1); }
    T** BinarySearch(T* in_key, bool& out_bFound) const {
        int iBase = 0;
        unsigned int uNumToSearch = this->m_length;
        while (uNumToSearch > 0) {
            int iPivot = iBase + (uNumToSearch >> 1);
            T* pivotKey = this->m_items[iPivot];
            if (pivotKey == in_key) {
                out_bFound = true;
                return this->m_items + iPivot;
            }
            if (pivotKey < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return 0;
    }
    void Erase(T** in_pItem) {
        T** pItemLast = this->m_items + (this->m_length - 1);
        if (in_pItem < pItemLast) {
            AKPLATFORM::AkMemMove(in_pItem, in_pItem + 1, (AkUInt32)(pItemLast - in_pItem) * sizeof(T*));
        }
        --this->m_length;
    }
    // Finds in_key, else inserts it in order (out_bExists says which); null when the array cannot grow (the SDK's
    // AkSortedKeyArray::Set role; out of line at fn_7100B11960 for SpatialGraphNode's children, not written yet).
    T** Set(T* in_key, bool& out_bExists);
    bool Unset(T* in_key) {
        bool bFound;
        T** pItem = BinarySearch(in_key, bFound);
        if (bFound) {
            Erase(pItem);
        }
        return bFound;
    }
};

class SpatialNodeOwner;
class SpatialManager;  // unit_7100AD42F0.h
class TUnk_A70410;

// The axis-aligned box around an oriented box (centre in_center, axes in_axisX..Z scaled by in_halfExtents): every
// corner folded into min/max (fn_7100B112F0; free function, role read from its code).
// (Return type not settled: the caller copies the result as two 0x18-byte halves; see the lane notes.)
SpatialBox fn_7100B112F0(SpatialVec3f in_axisX, SpatialVec3f in_axisY, SpatialVec3f in_axisZ, SpatialVec3d in_center,
                         SpatialVec3f in_halfExtents);

// A pool-11 object a SpatialOwnerEntries lists (declared in TUnk_E60558.h; role name, not the original's).
struct SpatialOwnerEntry;
// Declared in TUnk_E60558.h: the paths an entry holds and their records.
class TUnk_E604D8;
struct SpatialPathA;

// What a SpatialNodeOwner keeps at +0x88 (role name, not the original's; TUnk_E60558.cpp holds its code): an array of
// pointers to pool-11 objects (the array block from pool 9).
// What SpatialNodeOwner::fn_7100B01AC0 fills (0x1C bytes; fn_7100B07E30 builds two on its stack with both keys -1
// and the count and priority zero, then hands them to fn_7100A735E0). Named after its first function; the field
// names are roles, not the original's.
struct TUnk_B01AC0 {
    unsigned long long m_key;       // the owner's m_key
    unsigned long long m_rootKey;   // its graph node's fn_7100B106A0
    unsigned int m_uDepth;          // how many parents its graph node has
    float m_fPriority;              // the owner's m_fPriority
    float m_fMaxPriority;           // the largest m_fPriority of the owner and its parents
};

class SpatialOwnerEntries {
public:
    // Frees every entry's pool-9 array and task slot (+0x50), gives the entry back to pool 11, then frees the array.
    void fn_7100B00140();
    // The paths of the entry of the shape ids (in_firstID, in_secondID), or null (a binary search; defined in
    // TUnk_E60558.h; inferred: the SDK's AkSortedKeyArray::Exists, which hands out the item's value).
    TUnk_E604D8* Exists(unsigned long long in_firstID, unsigned long long in_secondID) const;

    SpatialPodArray<SpatialOwnerEntry*, 9> m_entries;  // the name is not the original's
};

// The path set a SpatialNodeShape holds twice (+0x980, +0xA20) and the pools behind it; moved here from
// unit_7100B49580.h so SpatialNodeShape can hold it (the traced path itself, TUnk_E60BB0, stays there).
class TUnk_E60BB0;

// The block pool the 0x1A8-byte paths come from (35 per block, pool 11), shared by count (role names, not the
// original's). A block holds the items, the next block, the count of free items and the free list, which links
// through an item's first word.
struct SpatialPathFreeItem {
    SpatialPathFreeItem* pNextItem;
};

struct SpatialPathBlock {
    enum { kItems = 35 };

    SpatialPathBlock() : pNextItem(0) {
        SpatialPathFreeItem* pFree = 0;
        for (int index = 0; index < kItems; ++index) {
            SpatialPathFreeItem* pItem = reinterpret_cast<SpatialPathFreeItem*>(m_data + index * 0x1A8);
            pItem->pNextItem = pFree;
            pFree = pItem;
        }
        m_pFree = pFree;
        m_uFree = kItems;
    }

    AkUInt8 m_data[0x1A8 * kItems];
    SpatialPathBlock* pNextItem;   // +0x39F8
    AkUInt32 m_uFree;              // +0x3A00
    SpatialPathFreeItem* m_pFree;  // +0x3A08

    bool Contains(const AkUInt8* in_p) const { return in_p >= m_data && in_p < m_data + sizeof(m_data); }
};

struct SpatialPathPool {
    SpatialPathBlock* m_pFirst;
    AkUInt32 m_uRefCount;

    AkForceInline void AddFirst(SpatialPathBlock* in_pBlock) {
        if (m_pFirst == 0) {
            m_pFirst = in_pBlock;
            in_pBlock->pNextItem = 0;
        } else {
            in_pBlock->pNextItem = m_pFirst;
            m_pFirst = in_pBlock;
        }
    }

    // Allocates an uninitialized 0x1A8-byte path from a block's free list, adding a block from pool 11 when needed
    // (Alloc role inferred, the name is not the original's).
    TUnk_E60BB0* fn_7100B54BE0();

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
    // Holds in_rOther's pool and drops in_rOther's hold (inline in SpatialPathSet::fn_7100B3DE40; role name, not the
    // original's).
    void Transfer(SpatialPathPoolRef& in_rOther) {
        Set(in_rOther.m_pPool);
        in_rOther.Set(0);
    }
    // Holds in_pPool (counted) instead, dropping the pool it held (role name, not the original's).
    void Set(SpatialPathPool* in_pPool) {
        if (in_pPool) {
            ++in_pPool->m_uRefCount;
        }
        SpatialPathPool* pOld = m_pPool;
        m_pPool = in_pPool;
        if (pOld && --pOld->m_uRefCount == 0) {
            fn_710096C3B0(11, pOld);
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
// The entries, sorted by key (pool 10; fn_7100ADE220 searches them by halves). Role name, not the original's.
typedef AkPoolArray<SpatialPairEntry, 10> SpatialPairArray;
struct TUnk_AEDA30;
// A pair array and the number of values in all its entries (role names, not the original's).
struct TUnk_ADE120 {
    TUnk_ADE120() : m_uCount(0) {}
    // The destructor empties it (SpatialPathSet's destructor, inline in fn_7100B3D1E0 / fn_7100ADCB20).
    ~TUnk_ADE120() { fn_7100ADE120(); }
    // Empties every entry, then the array, and clears the count (23 callers).
    void fn_7100ADE120();
    // Removes in_pSide's value from the entry keyed by what its +0x3A0 pointer holds, one less in m_uCount (no
    // callers seen; SpatialPairRecord::fn_7100ADF2D0 runs it on both groups; the argument's type is inferred from its
    // +0x3A0 / +0x8 reads, unproven).
    void fn_7100ADE220(const TUnk_AEDA30* in_pSide);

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
    // Drops every path (the array is kept), empties the table and (in_bPairs) the pair group and starts over as
    // built: no state, held 3 rounds, no rays (inline twice in SpatialNodeShape::fn_7100AED6A0, in
    // TUnk_E606A0::fn_7100ADAE00 without the pairs and fn_7100ADAEE0 with a flag; defined after TUnk_E60BB0 in
    // unit_7100B49580.h; role name, not the original's).
    void Reset(bool in_bPairs = true);
    // Drops what it holds and takes in_rOther's paths, pairs, table and values, leaving in_rOther as built
    // (unit_7100B37200; the SDK's Transfer role, inferred; callers TUnk_B3D920's assignment fn_7100B3DCE0 and
    // fn_7100B4CB20).
    void fn_7100B3DE40(SpatialPathSet& in_rOther);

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

struct SpatialRoomPath;
struct TUnk_AEF020;  // unit_7100B49580.h (SpatialNodeShape::m_seenIDs' items)

// What an edge's two faces point at (fn_7100AEF480 stores one pointer in both, fn_7100AEF8A0 two; type not laid out,
// TUnk_<user>; the name is not the original's).
struct TUnk_AEF480Surface;

// table 0x7100E604B8 (no RTTI; slots fn_7100AEEC70, fn_7100AEEC80): an edge, 0x68 bytes; its destructor does nothing.
// A segment (start, unit direction, length) between two faces with their normals; a path node bends around it
// (unit_7100B49580's SpatialPathNode::m_pEdge, fn_7100B49800) and a side of a SpatialNodeShape holds four
// (TUnk_AEDA30, whose fn_7100AEAD30 averages their midpoints m_start + m_direction * m_fLength / 2). Roles read from
// the code (fn_7100AEF480 builds one from two points, fn_7100AEF610 hashes it); the names are not the original's.
class TUnk_E604B8 {
public:
    TUnk_E604B8()
        : m_start(), m_direction(), m_normalA(), m_normalB(), m_geometryID(0), m_pSurfaceA(0), m_pSurfaceB(0),
          m_fLength(0.0f), m_fShapeValue(0.0f), m_bFixedId(false) {}
    virtual ~TUnk_E604B8() {}

    // Sets m_hash to the FNV-1 hash of in_key, in_value and in_index (fn_7100AEABD0 calls it on its four items
    // with indices 0..3; argument roles inferred).
    void fn_7100AF0020(AkUInt64 in_key, AkUInt32 in_value, AkUInt32 in_index);
    // Unless m_bFixedId, the id becomes the FNV-1 hash of the segment and the two normals (start, direction,
    // length, normal A, normal B; role inferred from the code).
    void fn_7100AEF610();
    // Builds the edge from in_start to in_end with one face (both normals perpendicular to the edge, away from and
    // towards in_point's side): AK_Fail when the ends meet or in_point lies on the line (roles read from the code).
    AKRESULT fn_7100AEF480(const SpatialVec3f& in_start, const SpatialVec3f& in_end, const SpatialVec3f& in_point,
                           const TUnk_AEF480Surface* in_pSurface);
    // The point of the edge a path from in_from to in_to bends around, kept 0.0001 inside the ends; whether the
    // bend lies on the edge (role inferred from the code).
    bool fn_7100AEFDD0(const SpatialVec3f& in_from, const SpatialVec3f& in_to, SpatialVec3f& out_point) const;
    // Which side of the edge in_point lies on from its offsets along m_normalA / m_normalB, within a tolerance
    // scaled by the point's size: 0, 1, -1 (both or neither within it) or -2 (role inferred from the code).
    int fn_7100AEFB60(const SpatialVec3f& in_point) const;
    // The FNV-1 64-bit hash of in_flag, in_key and the id (fn_7100AF0CB0 looks it up in a bucket table; argument
    // roles inferred).
    AkUInt64 fn_7100AF02B0(const AkUInt64& in_key, AkUInt8 in_flag) const;
    // The FNV-1 32-bit hash of the id and in_key: what fn_7100B49580 (unit_7100B49580) hashes per edge node of a
    // path; SpatialPathA's points keep it (fn_7100AF87C0). Owner class inferred from the id at +0x8 and that pattern.
    AkUInt32 fn_7100AF00F0(const AkUInt64& in_key) const;
    // in_point pushed off the edge by twice a tolerance scaled by its size, along the two faces' in-plane
    // directions (m_direction x m_normalA, m_normalB x m_direction) or their normals (role inferred from the code).
    SpatialVec3f fn_7100AF0190(SpatialVec3f in_point) const;
    // Compares the angles of in_a and in_b about the edge (their offsets square to m_direction) against the
    // m_normalA x m_direction axis (role inferred from the code).
    bool fn_7100AEFC30(const SpatialVec3f& in_a, const SpatialVec3f& in_b) const;
    // The same test for two directions, in_b taken reversed (role inferred from the code).
    bool fn_7100AEFD10(const SpatialVec3f& in_a, const SpatialVec3f& in_b) const;

    SpatialFnvHash32 m_hash;      // +0x8: the edge's id (the builder stores the offset basis; role unproven)
    SpatialVec3f m_start;         // +0xC: the segment's first end (role unproven)
    SpatialVec3f m_direction;     // +0x18: unit direction from m_start (role unproven)
    SpatialVec3f m_normalA;       // +0x24: dotted with a point's offset from m_start (role unproven)
    SpatialVec3f m_normalB;       // +0x30 (role unproven)
    // +0x40: fn_7100AEABD0 copies its side's m_pTransform +0x8 into it, cleared on detach (inferred: the side's
    // transform is a SpatialItemEntry, whose +0x8 is m_geometryID; fn_7100AE1F80 hands the side to
    // SpatialItemB8::fn_7100B2D420. Role unproven, the name is not the original's)
    AkUInt64 m_geometryID;
    const TUnk_AEF480Surface* m_pSurfaceA;  // +0x48: the face of m_normalA (role unproven)
    const TUnk_AEF480Surface* m_pSurfaceB;  // +0x50: the face of m_normalB (role unproven)
    AkReal32 m_fLength;           // +0x58: the segment's length along m_direction (role unproven)
    // +0x5C: a float (ldr/str s): fn_7100AEABD0 copies its shape's m_fEdgeValue into it, message 6 (fn_7100AD7990)
    // sets both (role unproven; the name is not the original's)
    AkReal32 m_fShapeValue;
    bool m_bFixedId;              // +0x60: set, fn_7100AEF610 keeps m_hash (role read from the code)
};

// The out-of-line constructed 0x38-byte object a side keeps per edge face (fn_7100B28E90, unit_7100B28E90:
// identity quaternion (0,0,0,1), then the unit axes (0,0,1), (0,1,0), (1,0,0) and -1.0; fn_7100B1F6A0 builds
// arrays of the 0x40-byte holder). TUnk_<constructor>; the name is not the original's.
class TUnk_B28E90 {
public:
    TUnk_B28E90();

private:
    // The names are not the original's (roles read from the constructor's values only).
    AkReal32 m_orientation[4];  // +0x0: (0, 0, 0, 1), an identity quaternion
    SpatialVec3f m_axes[3];     // +0x10: (0, 0, 1), (0, 1, 0), (1, 0, 0)
    AkReal32 m_fValue;          // +0x34: -1.0
};

// A TUnk_B28E90 tied to the edge it belongs to (0x40; TUnk_AEDA30 holds two per edge, fn_7100AEABD0 sets m_pEdge).
// Role name, not the original's.
struct SpatialEdgeFrame {
    SpatialEdgeFrame() : m_pEdge(0) {}

    TUnk_B28E90 m_frame;
    TUnk_E604B8* m_pEdge;  // +0x38 (role read from fn_7100AEABD0)
};

// One side of a SpatialNodeShape (0x3B8 bytes; TUnk_<constructor>: no table, role unknown, the names are not the
// original's). fn_7100AEDA30 builds it: four edges (TUnk_E604B8, their ids fixed), eight SpatialEdgeFrame from
// +0x1A0, then pointers at +0x3A0 / +0x3A8 / +0x3B0.
// A rotation as a quaternion: the scalar part first (fn_7100ADF6D0 computes W*W - (X*X + Y*Y + Z*Z); role name,
// not the original's; inferred: the SDK's AkQuaternion).
struct SpatialQuat {
    AkReal32 W;
    AkReal32 X;
    AkReal32 Y;
    AkReal32 Z;
};
// A placement: rotation, 64-bit position and per-axis scale (role names, not the original's; read by the helpers of
// TUnk_ADF580 and fn_7100B00860, and SpatialItemEntry::m_transform).
struct SpatialTransform {
    SpatialQuat m_rotation;
    SpatialVec3d m_position;
    SpatialVec3f m_scale;
};

struct SpatialItemEntry;
struct SpatialNodeShape;
struct TUnk_AEDA30 {
    // fn_7100AEDA30 (SpatialNodeShape::fn_7100AEDBD0 also rebuilds a detached side with it).
    TUnk_AEDA30();
    // A point of the side in world space (fn_7100AEAD30, unit_7100ADFE40: the four corners' mean through the
    // transform at +0x3A0; roles read from the code).
    SpatialVec3d fn_7100AEAD30();
    // The side's two in-plane directions in world space (unit_7100ADFE40: its axes rotated by m_pTransform; roles
    // read from SpatialNodeShape::fn_7100AEBD50, which projects onto them).
    SpatialVec3d fn_7100AEAEB0();
    SpatialVec3d fn_7100AEB000();
    // Attaches the side to in_pEntry for in_pShape (fn_7100AE1480); on success ids its edges from in_pShape's m_id
    // with in_value and the edge index and hands them in_pShape's m_fEdgeValue, else detaches the side again
    // (SpatialNodeShape::fn_7100AEDBD0 calls it; roles read from the code).
    AKRESULT fn_7100AEABD0(SpatialNodeShape* in_pShape, AkUInt32 in_value, SpatialItemEntry* in_pEntry,
                           const void* in_pSource);

    TUnk_E604B8 m_edges[4];           // +0x0 (role read from fn_7100AEAD30)
    SpatialEdgeFrame m_frames[8];     // +0x1A0: two per edge (fn_7100AEABD0; role unproven)
    // +0x3A0: the item entry the side belongs to (fn_7100AEABD0 passes it as this to SpatialItemEntry::fn_7100AE1480 /
    // fn_7100AE1BC0 / fn_7100AE1F80 and copies its m_geometryID to the edges); fn_7100AEAD30 / fn_7100AEAEB0 apply its
    // transform (rotation floats +0x10, position doubles +0x20, scale floats +0x38); the side is unused while it is
    // null (role read from the code, not the original's name)
    SpatialItemEntry* m_pTransform;
    // +0x3A8: what the side belongs to (only compared: fn_7100AEEC30 against TUnk_B29510::m_pSource; type unknown,
    // role unproven, the name is not the original's)
    const void* m_pSource;
    // +0x3B0, +0x3B4: the half extents along fn_7100AEAEB0's and fn_7100AEB000's directions (fn_7100AEBD50 clamps
    // to them; roles unproven, the names are not the original's)
    float m_halfWidth;
    float m_halfHeight;
};

// A 0x70-byte item fn_7100AF36C0 makes for fn_7100AF0CB0 (from a pool, freed by fn_7100AF2020), kept in a
// TUnk_AE3D00<TUnk_AF36C0> (fn_7100AF0CB0's first argument +0x10; its Insert is fn_7100AF38B0, its resize
// fn_7100AF7880) by its 32-bit key (fn_7100AF02B0's hash). TUnk_<function>; the name is not the original's.
struct TUnk_AF36C0 {
    AkUInt8 pad_0[0x48];
    TUnk_AF36C0* pNextItem;  // +0x48: the next item of its bucket
    AkUInt32 m_key;          // +0x50 (role unproven)
    AkUInt8 pad_54[0x1C];
};


class TUnk_E60718;

// The slot a task is scheduled through (fn_7100B3E0F0 fills it in; the task points back at it through m_slot).
// m_value is set through the task's slot 5. (role name, not the original's). Moved here from unit_7100B28E90.h:
// SpatialNodeShape holds one per side (fn_7100AEE2F0 starts a TUnk_E60B10 through the side's slot at +0xAC0).
struct SpatialTaskSlot {
    SpatialTaskSlot() : m_task(0), m_value(0) {}

    TUnk_E60718* m_task;
    AkUInt32 m_value;  // (role unproven; not the original's name)

    void fn_7100B3E0C0();                   // marks the task 4 (cancelled, inferred) and detaches it
    void fn_7100B3E0F0(TUnk_E60718* task);  // m_task = task

    // Builds a T (pool 9) from in_args into this slot and queues it on in_pManager (SpatialManager::fn_7100B3F550)
    // with its slot-6 priority plus ten times the manager's m_iTaskBias when m_value is set (priority 0 when the task's
    // flag bit 0 is set); deletes it again when it cannot be queued. With a task already in the slot it only makes a
    // waiting one (state 2) scheduled again. Answers whether a task was queued. Defined in unit_7100AD42F0.h (needs
    // the manager). Its instances: fn_7100ADB1E0 (TUnk_E60970), fn_7100ADC2B0 (TUnk_E60838), fn_7100ADC3F0
    // (TUnk_E607D0), fn_7100ADC530 (TUnk_E608A0), fn_7100ADC670 (TUnk_E60908), fn_7100AEE3C0
    // (TUnk_E60B10), fn_7100B08B30 (TUnk_E60AA8); one template is inferred from their identical code. Roles read
    // from its code; the name is not the original's.
    template <class T, class... A>
    bool fn_7100ADB1E0(SpatialManager* in_pManager, const A&... in_args);
};

// Something that joins owners (role name, not the original's): m_owners (+0x58, length +0x60) lists them; an owner
// keeps the ones it is in at its own +0x58.
// What SpatialNodeShape::fn_7100AEB290 takes (0x3C+ bytes; laid out like the SDK's AkPortalParams: transform
// front/top/position, extent, enabled; inferred, so TUnk_<function>, the names are not the original's).
struct TUnk_AEB290Params {
    // The position by value (the doubles are copied as doubles, all read before the shape's are written).
    SpatialVec3d GetPosition() const { return m_position; }

    SpatialVec3f m_front;     // +0x0: m_axes[2] once normalized
    SpatialVec3f m_top;       // +0xC: m_axes[1] once normalized
    SpatialVec3d m_position;  // +0x18: m_center
    SpatialVec3f m_extent;    // +0x30: m_halfExtents
    bool m_bEnabled;          // +0x3C: m_bEnabled
};

// Moved from TUnk_E60558.h so SpatialNodeShape can hold m_pathsA / m_pathsB.
struct SpatialNodeShape;

// A path record of 0x138 bytes (role name, not the original's; inferred: the SDK's diffraction path info). Its
// default state (fn_7100AFE870's AddLast) is all zero with m_fValue134 100.0f; fields not read yet.
struct SpatialPathA {
    // Everything zero but m_fLimit 100.0f; m_hashes is left as it is (TUnk_E604D8::fn_7100AFE870's AddLast).
    // Keeps in_pEdge's hash of in_key for point in_uIndex (m_hashes; fn_7100AF2BC0 calls it).
    void fn_7100AF87C0(unsigned int in_uIndex, const TUnk_E604B8* in_pEdge, const AkUInt64& in_key);

    SpatialPathA()
        : m_uKind(0), m_from(), m_points(), m_to(), m_uPointCount(0), m_fSpread(0), m_fLength(0), m_fExtra(0),
          m_fFirstValue(0), m_fSecondValue(0), m_uState(0), m_fLimit(100.0f) {}

    unsigned int m_uKind;          // +0x0: zero by default (role unproven; the name is not the original's)
    SpatialVec3d m_from;           // +0x8: TUnk_E604D8::fn_7100AF84E0's second point (role unproven; not the original's)
    // +0x20: the points between m_from and m_to (fn_7100AFB3C0 reverses the first m_uPointCount; role unproven, the
    // name is not the original's)
    SpatialVec3d m_points[8];
    SpatialVec3d m_to;             // +0xE0: TUnk_E604D8::fn_7100AF84E0's first point (role unproven; not the original's)
    // +0xF8: a hash per point (fn_7100AF87C0 stores fn_7100AF00F0's; role unproven, the name is not the original's)
    unsigned int m_hashes[8];
    unsigned int m_uPointCount;    // +0x118: 0 on a direct path (role unproven; the name is not the original's)
    // +0x11C: from 0.001 up TUnk_E60518::fn_7100AFA600 keys only the first point (role unproven; not the original's)
    float m_fSpread;
    float m_fLength;  // +0x120: TUnk_E604D8::fn_7100AFB1E0 picks the smallest (role unproven; not the original's name)
    float m_fExtra;                // +0x124: zero by default (role unproven; the name is not the original's)
    float m_fFirstValue;           // +0x128 (role unproven; the name is not the original's)
    float m_fSecondValue;          // +0x12C (role unproven; the name is not the original's)
    unsigned int m_uState;         // +0x130: 0 by default (role unproven; the name is not the original's)
    float m_fLimit;                // +0x134: 100.0f by default (role unproven; the name is not the original's)
};

// table 0x7100E604D8 (no RTTI, no destructor slots; set up by fn_7100B02120): a list of SpatialPathA behind six
// virtual functions (roles read from their code; the names stay fn_<addr>).
class TUnk_E604D8 {
public:
    virtual SpatialPathA* fn_7100AFE870();  // appends a default path (AddLast role)
    virtual unsigned int fn_7100AFE940();   // the path count
    virtual void fn_7100AFE950();           // forgets every path (the block stays)
    virtual SpatialPathA* fn_7100AFB4A0();  // inserts a default path first
    virtual SpatialPathA* fn_7100AFB780();  // the paths
    virtual void fn_7100AFB790();           // removes the first path (moves the others down)

    // Reverses every path: its points, and m_from with m_to.
    void fn_7100AFB3C0();

    // Appends a default path, growing the block out of line; null when it cannot grow (the SDK's AkArray::AddLast
    // role; fn_7100AFE870 and fn_7100AFB4A0 inline it; the name is not the original's).
    SpatialPathA* AddPath() {
        unsigned int cItems = m_paths.m_length;
        if (cItems >= m_paths.m_capacity &&
            !m_paths.fn_7100AFF200(m_paths.m_capacity == 0 ? 1 : m_paths.m_capacity + (m_paths.m_capacity >> 1))) {
            return 0;
        }
        if (cItems < m_paths.m_capacity) {
            SpatialPathA* pEnd = m_paths.m_items + m_paths.m_length++;
            AkPlacementNew(pEnd) SpatialPathA;
            return pEnd;
        }
        return 0;
    }

    // The path with the smallest m_fLength (the first of equals), or null.
    SpatialPathA* fn_7100AFB1E0();
    // Makes the first path the direct one from in_to to in_from (reusing it when m_bDirect, else inserting one
    // first) and sets m_bDirect; false when there is no path. Argument roles unproven.
    bool fn_7100AF84E0(const SpatialVec3d& in_to, const SpatialVec3d& in_from, float in_fFirst, float in_fSecond);
    // Removes the direct path (the first one) if there is one.
    void fn_7100AF8590();
    // Re-aims every path at the shapes that moved: with in_pFrom, each path's start is that shape's fn_7100AEBC30 of
    // its first point; with in_pTo, its end; then fn_7100AF85E0 on it (null: unchanged side). Read from its code; the
    // tasks' slot 3 (fn_7100B406C0, fn_7100B408F0, fn_7100B40B40) call it (not written yet; roles unproven).
    void fn_7100AFAFC0(SpatialNodeShape* in_pFrom, SpatialNodeShape* in_pTo);

    // Resets the paths before the tasks' slot 2 recompute them (inline in TUnk_E609D8's, TUnk_E60A40's and
    // TUnk_E60AA8's slot 2): the state cleared, then slot 2 (the name is not the original's).
    void Reset() {
        m_uState = 0;
        m_bPending = false;
        m_bDirect = false;
        m_bDirectChanged = false;
        m_bReserved = false;
        fn_7100AFE950();
    }

    unsigned char pad_8[0x18];
    // +0x20 / +0x28 / +0x2B: cleared with m_bDirect and m_bDirectChanged before the paths are recomputed (Reset;
    // roles unproven, the names are not the original's)
    AkUInt64 m_uState;
    bool m_bPending;
    // +0x29: the first path is the direct one (fn_7100AF84E0); SpatialNodeOwner::fn_7100B01E20 then measures
    // straight to the shape (role unproven; the name is not the original's)
    bool m_bDirect;
    bool m_bDirectChanged;  // +0x2A: cleared with m_bDirect set (role unproven; the name is not the original's)
    bool m_bReserved;       // +0x2B (role unproven; the name is not the original's)
    unsigned char pad_2C[0x4];
    // +0x30: the block from pool 9 (SpatialOwnerEntries::fn_7100B00140 frees it; the name is not the original's)
    SpatialPodArray<SpatialPathA, 9> m_paths;
};

// Moved here from unit_7100B49580.h / TUnk_E60558.h: SpatialNodeShape holds two TUnk_E60518 (its constructor
// fn_7100B1D680 installs table 0x7100E60518 at +0xA0 and +0xE0).
class TUnk_E5E048;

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

// Two SpatialVec3d (role name, not the original's): SpatialPathB::fn_7100AFF050 copies them as one 0x30-byte struct.
struct SpatialVec3dPair {
    SpatialVec3d m_first;
    SpatialVec3d m_second;
};

// A path record of 0x268 bytes that starts with a SpatialPathA (role name, not the original's; inferred: the SDK's
// reflection/image-source path info). Its default state (fn_7100AFE960's AddLast) is all zero but m_firstKeys /
// m_secondKeys (-1) and the inherited 100.0f; m_ends is left as it is.
struct SpatialPathB : public SpatialPathA {
    // Takes in_other's values and moves its array over (in_other's array is left empty).
    void fn_7100AFF050(SpatialPathB& in_other);
    // Starts the path at in_from with no length or weight, order in_uOrder and the default limit.
    void fn_7100AF7C70(SpatialVec3d in_from, unsigned int in_uOrder);
    // The first of m_secondKeys[0..m_uPointCount) that is not -1, else -1.
    unsigned long long fn_7100AF8800() const;
    // The first of m_secondKeys from m_uPointCount - 1 on that is not -1 (the scan goes up: see the definition).
    unsigned long long fn_7100AF8840() const;
    void fn_7100AF96F0(TUnk_E5E048* in_pListenerTracker, TUnk_E5E048* in_pEmitterTracker);
    // m_ends is left as it is (TUnk_E60518::fn_7100AFE960's AddLast).
    SpatialPathB() : m_fWeight(0), m_uFirstKeyCount(0), m_uOrder(0) {
        for (int i = 0; i < 8; ++i) {
            m_fPointValues[i] = 0;
            m_firstKeys[i] = (unsigned long long)-1;
            m_secondKeys[i] = (unsigned long long)-1;
        }
        m_array.m_items = 0;
        m_array.m_length = 0;
        m_array.m_reserved = 0;
    }
    ~SpatialPathB() { m_array.Term(); }

    float m_fPointValues[8];                // +0x138 (role unproven; the name is not the original's)
    unsigned long long m_firstKeys[8];      // +0x158: -1 by default (role unproven; the name is not the original's)
    unsigned long long m_secondKeys[8];     // +0x198: -1 by default (role unproven; the name is not the original's)
    SpatialVec3dPair m_ends;                // +0x1D8: not set by the default state (role unproven; not the original's)
    float m_fWeight;                        // +0x208 (role unproven; the name is not the original's)
    // +0x20C: how many of m_firstKeys fn_7100AFA600 set (role unproven; the name is not the original's)
    unsigned int m_uFirstKeyCount;
    unsigned int m_uOrder;                  // +0x210: fn_7100AF7C70's second argument (role unproven; not the original's)
    unsigned char pad_214[0x4];
    // +0x218 (item type unproven; the name is not the original's)
    SpatialHybridArray<unsigned long long, 8, 11> m_array;
};

// table 0x7100E60518 (no RTTI, no destructor slots; set up by fn_7100B14800): the same list of SpatialPathB.
// The values a TUnk_E60518 holds before its paths (role name, not the original's; TUnk_E604D8 has the same fields at
// the same offsets, unproven as a shared base there). A base of its own: TUnk_E60518::Transfer copies them as one
// 0x24-byte block (8, 8, 8, 8 and 4 bytes, without the tail padding), which is how a base subobject is assigned.
struct SpatialPathListState {
    SpatialPathListState()
        : m_uValues(), m_uState(0), m_bPending(false), m_bDirect(false), m_bDirectChanged(false), m_bReserved(false) {}

    AkUInt64 m_uValues[3];  // +0x8 in TUnk_E60518 (role unknown)
    AkUInt64 m_uState;      // +0x20 (role unproven)
    bool m_bPending;        // +0x28 (role unproven)
    bool m_bDirect;  // +0x29: as TUnk_E604D8's (fn_7100AFA120 keeps the first path) (role unproven; not the original's)
    bool m_bDirectChanged;  // +0x2A (role unproven)
    bool m_bReserved;       // +0x2B (role unproven)
};

class TUnk_E60518 : public SpatialPathListState {
public:
    // Inline where a TUnk_B3D920 is built (its pool array's GrowArray fn_7100B3DBA0 and Resize fn_7100B3C580): every
    // value 0, no paths.
    TUnk_E60518() : m_paths() {}
    virtual SpatialPathB* fn_7100AFE960();  // appends a default path (AddLast role)
    virtual unsigned int fn_7100AFEA70();   // the path count
    virtual void fn_7100AFEA80();           // destroys every path (the block stays): RemoveAll
    virtual SpatialPathB* fn_7100AFACE0();  // inserts a default path first (0x22C bytes, not written yet)
    virtual SpatialPathB* fn_7100AFAF10();  // the paths
    virtual void fn_7100AFAF20();           // removes the first path (assigns the others down, destroys the last)

    // Drops every path but the direct one when m_bDirect, else every path.
    void fn_7100AFA120();
    // Sets each path's first keys to in_key: only the first when its m_fSpread is 0.001 or more, else one per point.
    void fn_7100AFA600(unsigned long long in_key);
    void fn_7100AFA6E0(TUnk_E5E048* in_pListenerTracker, TUnk_E5E048* in_pEmitterTracker);
    // Destroys every path, keeping the block (the SDK's AkArray::RemoveAll role; slot 2, fn_7100AFEA80, and inline in
    // SpatialNodeShape::fn_7100AEE1E0; the name is not the original's).
    void RemoveAll() {
        SpatialPathB* pEnd = m_paths.m_items + m_paths.m_length;
        for (SpatialPathB* it = m_paths.m_items; it != pEnd; ++it) {
            it->~SpatialPathB();
        }
        m_paths.m_length = 0;
    }
    // Destroys every path and gives the block back (inline in TUnk_B3D920::fn_7100B3D9E0, which holds one at +0x20;
    // role name, not the original's).
    void Term() { m_paths.Term(); }
    // Takes in_rOther's values and paths (its paths are left empty; inline in TUnk_B3D920's assignment fn_7100B3DCE0;
    // the SDK's Transfer role, inferred).
    inline void Transfer(TUnk_E60518& in_rOther) {
        static_cast<SpatialPathListState&>(*this) = in_rOther;
        m_paths.Transfer(in_rOther.m_paths);
    }


private:
    // +0x30: pool 9 (fn_7100AFEEC0 frees the old block there; TUnk_B3D920::fn_7100B3D9E0 terms it; the name is not the
    // original's)
    SpatialPodArray<SpatialPathB, 9> m_paths;
};


// A shape id in SpatialNodeShape::m_linkedIDs: a 64-bit id built as -1 (none) by default (fn_7100AEECA0 and its
// GrowArray fn_7100AEEE80 store -1 into every item they add before setting it). Inferred: the SDK's AkSpatialAudioID
// (AkPortalID); the name is not the original's.
struct TUnk_AEECA0 {
    TUnk_AEECA0() : m_id((AkUInt64)-1) {}
    TUnk_AEECA0(AkUInt64 in_id) : m_id(in_id) {}
    bool operator==(const TUnk_AEECA0& in_rOther) const { return m_id == in_rOther.m_id; }
    bool operator<(const TUnk_AEECA0& in_rOther) const { return m_id < in_rOther.m_id; }

    AkUInt64 m_id;
};

struct SpatialItemEntry;
struct SpatialNodeShape {
    // The functions below are in unit_7100ADFE40. An owner's "root id" is fn_7100B01120 (its tree root's key).
    // True when it has two owners whose trees' roots differ (compares their roots' ids).
    bool fn_7100AECBA0();
    // Whether an owner's m_key is in_key.
    bool fn_7100AEC640(unsigned long long in_key);
    // The first and second owners (null where there is none).
    void fn_7100AECAA0(SpatialNodeOwner*& out_pFirst, SpatialNodeOwner*& out_pSecond);
    // The owner on the other side of the one whose root id is in_rootKey, or null.
    SpatialNodeOwner* fn_7100AEC6A0(unsigned long long in_rootKey);
    // 0 when the first owner's root id is in_pOwner's, 1 when the second's is, else 0 (out of line: GetOwnerSide).
    int fn_7100AEC9F0(SpatialNodeOwner* in_pOwner);
    // The side of in_pOwner: 0 when the first owner's root id is in_pOwner's, 1 when the second's is, else 0 (inline in
    // fn_7100AEE1E0; the name is not the original's).
    // Defined after SpatialNodeOwner.
    int GetOwnerSide(SpatialNodeOwner* in_pOwner);
    // Destroys the paths of in_pOwner's side (roles read from the code; caller fn_7100AEDF30; not identical yet, the
    // body is in the lane's wip).
    void fn_7100AEE1E0(SpatialNodeOwner* in_pOwner);
    // The owner whose root id is in_rootKey, or null.
    SpatialNodeOwner* fn_7100AECAF0(unsigned long long in_rootKey);
    // Whether any owner has in_pOwner's root id.
    bool fn_7100AECC00(SpatialNodeOwner* in_pOwner);
    SpatialVec3d fn_7100AED190(unsigned int in_uSide);
    SpatialVec3f fn_7100AED2B0(unsigned int in_uSide);
    // The point of m_openingBox's face (its first two axes, within the half extents) closest to in_point.
    SpatialVec3d fn_7100AEBC30(const SpatialVec3d& in_point) const;
    // The distance from in_point to that closest point.
    float fn_7100AEBD00(const SpatialVec3d& in_point) const;
    // The closest point moved 0.01 along m_openingBox's normal: back when in_key is the first owner's m_key
    // (-1 without owners), else forward.
    SpatialVec3d fn_7100AECD00(SpatialVec3d in_point, unsigned long long in_key) const;
    // in_point moved 0.01 further from the closest point (in_point itself when it is on the face).
    SpatialVec3d fn_7100AECDB0(SpatialVec3d in_point) const;
    // Whether in_a and in_b are on the same side of m_openingBox's plane (its m_axes[2] normal; roles read from the
    // code).
    bool fn_7100AED570(const SpatialVec3d& in_a, const SpatialVec3d& in_b) const;
    // Whether in_point is inside the box (|offset . m_axes[i]| within each half extent).
    bool fn_7100AED600(SpatialVec3d in_point) const;
    // Takes a point and a side (fn_7100AEC9F0's answer); unit_7100B37200's fn_7100B3BE30 snaps the point to side
    // in_iSide (fn_7100AEBD50) only when this answers false (not read yet; parameter order unproven).
    bool fn_7100AED400(SpatialVec3d in_point, int in_iSide);
    // The angle (acosf) between m_axes[2] and the way from in_point to its closest point, the normal flipped unless
    // in_pOwner is in the second owner's tree; 0 when in_point is on the face (roles read from the code).
    float fn_7100AEC8D0(const SpatialVec3d& in_point, SpatialNodeOwner* in_pOwner) const;
    // With two owners: whether in_point is within the box grown by twice its depth half extent (false without);
    // out_bInside tells whether it is also within the face's own extents.
    bool fn_7100AED090(const SpatialVec3d& in_point, bool& out_bInside) const;
    // m_bOpen, else whether any owner is active (SpatialNodeOwner::fn_7100B01110).
    bool fn_7100AEB7E0();
    // in_point in the box's frame: its offset from m_center projected on each of m_axes.
    SpatialVec3f fn_7100AECC90(const SpatialVec3d& in_point) const;
    // Resets both path sets (SpatialPathSet::Reset; fn_7100B19220 runs it).
    void fn_7100AED6A0();
    // The angle the box's face (as a disc of its area: radius sqrt(4 * hx * hy / pi)) spans seen from in_point,
    // scaled by how squarely m_axes[2] faces it: pi when in_point is on the face (roles read from the code).
    float fn_7100AEC800(const SpatialVec3d& in_point) const;
    // 0.5 - 0.5 * cos of half that angle (0.5 when in_point is on the face).
    float fn_7100AEC730(const SpatialVec3d& in_point) const;
    // Takes the box (centre, normalized front/top axes and their cross product, half extents) and the enabled flag
    // from in_params, sets m_bOpen and runs fn_7100AEB370 (roles read from the code).
    void fn_7100AEB290(const TUnk_AEB290Params& in_params);
    // Recomputes the sides from the box (calls fn_7100AEB150 / fn_7100AEAEB0 / fn_7100AEB000 / fn_7100AEAD30; not
    // read yet).
    void fn_7100AEB370();
    // in_point projected onto side in_uSide (0: m_sideA, 1: m_sideB; the other side when that one has no transform)
    // and clamped to its half extents, in out_point; false when neither side has a transform (roles read from the
    // code).
    bool fn_7100AEBD50(AkUInt32 in_uSide, const SpatialVec3d& in_point, SpatialVec3d& out_point);
    // With fn_7100AED090's answer (or when in_bForce): fn_7100AEBEC0; false otherwise. out_bHit starts false.
    bool fn_7100AECFD0(const SpatialVec3d& in_point, SpatialNodeOwner* in_pOwner, SpatialNodeOwner*& out_pFirst,
                       SpatialNodeOwner*& out_pSecond, float& out_fA, float& out_fB, bool& out_bHit,
                       bool in_bForce) const;
    // Detaches the shape from in_pEntry (TUnk_E604B8.cpp's unit; caller SpatialItemEntry::fn_7100AE2160).
    void fn_7100AED780(SpatialItemEntry* in_pEntry);
    // The owners in_point goes between and two distances (sets out_bHit; not read in full yet). in_bInside is
    // fn_7100AED090's second answer.
    bool fn_7100AEBEC0(const SpatialVec3d& in_point, SpatialNodeOwner* in_pOwner, SpatialNodeOwner*& out_pFirst,
                       SpatialNodeOwner*& out_pSecond, float& out_fA, float& out_fB, bool in_bInside,
                       bool& out_bHit) const;
    // The functions below are in TUnk_E604B8.cpp's unit (roles read from their code and callers).
    // The item of side in_uSide (0 or 1, fn_7100AEC9F0).
    SpatialTaskSlot* fn_7100AEE500(unsigned int in_uSide);
    // When side in_uSide's path set is done holding (SpatialPathSet::fn_7100B49870): marks the side's owner's entries
    // of this shape (SpatialNodeOwner::fn_7100B08D80) and starts a TUnk_E60B10 task for the side in its slot, or, when
    // one is there already, raises its values to in_uFirst / in_uSecond; answers the path set's test (roles read
    // from the code).
    bool fn_7100AEE2F0(AkUInt32 in_uSide, AkUInt32 in_uFirst, AkUInt32 in_uSecond, SpatialManager* in_pManager);
    // Adds in_id to m_linkedIDs (kept sorted; fn_7100AEECA0).
    TUnk_AEECA0* fn_7100AEE510(AkUInt64 in_id);
    // Removes in_id from m_linkedIDs.
    void fn_7100AEE540(AkUInt64 in_id);
    SpatialPodArray<TUnk_AEECA0, 9>* fn_7100AEE5E0();  // m_linkedIDs
    void fn_7100AEE5F0();                                    // empties m_linkedIDs
    // Adds in_id to m_seenIDs.
    TUnk_AEF020* fn_7100AEE600(AkUInt64 in_id);
    AkPoolSortedKeyArray<AkUInt64, TUnk_AEF020, 9>* fn_7100AEE630();  // m_seenIDs
    void fn_7100AEE640();                                                        // empties m_seenIDs
    // Marks both owners' trees dirty (SpatialNodeOwner::fn_7100B09120).
    void fn_7100AEE650();
    // Whether one of its sides has in_pItem's source (TUnk_AEDA30::m_pSource against TUnk_B29510::m_pSource):
    // out_uSide gets 0 for m_sideA, 1 for m_sideB (caller fn_7100AE11A0; role read from the code).
    bool fn_7100AEEC30(const TUnk_B29510* in_pItem, AkUInt32& out_uSide) const;
    // Whether both sides have a source, different ones, and their points (TUnk_AEDA30::fn_7100AEAD30) are more than
    // FLT_EPSILON (squared) apart.
    bool fn_7100AEEB90();

    // The first and second owners (null where there is none; inline helpers, roles read from the callers).
    SpatialNodeOwner* GetFirstOwner() const { return m_owners.m_length != 0 ? m_owners.m_items[0] : NULL; }
    SpatialNodeOwner* GetSecondOwner() const { return m_owners.m_length > 1 ? m_owners.m_items[1] : NULL; }

    // Read by SpatialGraphNode::fn_7100B10840, which hands them to fn_7100B112F0 for the shape's box: an
    // oriented box (centre, three axes, half extents; roles unproven, the names are not the original's).
    SpatialVec3d m_center;
    SpatialVec3f m_axes[3];
    SpatialVec3f m_halfExtents;
    unsigned char pad_48[0x10];
    SpatialPodArray<SpatialNodeOwner*> m_owners;  // +0x58 (the name is not the original's)
    bool m_bOpen;  // +0x68: fn_7100AEB7E0 answers true when it is set (role unproven; not the original's name)
    unsigned char pad_69[0x7];
    unsigned long long m_id;  // +0x70: the id fn_7100B044A0 looks shapes up by (role unproven; not the original's name)
    SpatialNodeShape* m_pNextItem;  // +0x78: the hash list link (fn_7100B19220 walks shapes by it; not the original's name)
    // +0x80: the paths through the shape (SpatialNodeOwner::fn_7100B01E20 picks the shortest; the name is not the
    // original's)
    SpatialPodArray<SpatialRoomPath> m_paths;
    unsigned char pad_90[0x10];
    // +0xA0, +0xE0: a path list per side (fn_7100B1D680 installs table 0x7100E60518 in both; fn_7100AEE1E0 empties the
    // one of an owner's side; role unproven, the name is not the original's)
    TUnk_E60518 m_sidePaths[2];
    unsigned char pad_120[0xC];
    // +0x12C, +0x130: set by message 6 (fn_7100AD7990); fn_7100AEABD0 copies m_fEdgeValue to its sides' edges
    // (roles unproven; the names are not the original's)
    AkReal32 m_fValueA;
    AkReal32 m_fEdgeValue;
    unsigned char pad_134[0x4];
    // +0x138, +0x4F0: its two sides (fn_7100AEEB90 compares their points; roles unproven, the names are not the
    // original's)
    TUnk_AEDA30 m_sideA;
    TUnk_AEDA30 m_sideB;
    unsigned char pad_8A8[0xD8];
    // +0x980, +0xA20: a path set per side (fn_7100AED6A0 resets both; fn_7100AEE2F0 indexes them by side; roles
    // unproven, the name is not the original's)
    SpatialPathSet m_pathSets[2];
    // +0xAC0: a task slot per side (fn_7100AEE500 hands one out, fn_7100AEE2F0 starts a TUnk_E60B10 in it; the name
    // is not the original's)
    SpatialTaskSlot m_sideTasks[2];
    bool m_bEnabled;  // +0xAE0: a path passes only while every shape on it has it (fn_7100AFBA00; role unproven)
    unsigned char pad_AE1[0x7];
    // +0xAE8: the ids of the shapes message 8 links it to (SpatialManager::fn_7100B198E0 adds the other shape's id
    // with fn_7100AEE510 and removes it with fn_7100AEE540; role read from that caller, not the original's name)
    SpatialPodArray<TUnk_AEECA0, 9> m_linkedIDs;
    // +0xAF8: object ids set by fn_7100AD7A10 (fn_7100AEE600) and cleared by SpatialManager::fn_7100B18B00 (role
    // unproven; the name is not the original's)
    AkPoolSortedKeyArray<AkUInt64, TUnk_AEF020, 9> m_seenIDs;
    unsigned char pad_B08[0x8];
    // +0xB10: a second box of the same shape (fn_7100AEBC30 takes closest points on it; m_axes[2] is the normal
    // fn_7100AECD00 / fn_7100AED570 use). Role unproven; the name is not the original's.
    SpatialOrientedBox m_openingBox;
};

// What fn_7100B01C40 / fn_7100B01E20 work for (not read yet; role name, not the original's).
struct SpatialVisitContext;

// A path through up to eight shapes and the owners after them (role name, not the original's; inferred: a
// portal/room path): m_owners[m_uCount - 1] is where it ends. TUnk_E60558.cpp's unit holds its functions.
struct SpatialRoomPath {
    // Whether the path ends in the tree whose root owner has id in_rootKey.
    bool fn_7100AFB9B0(unsigned long long in_rootKey);
    // Whether every shape on the path has m_bEnabled (true for an empty path).
    bool fn_7100AFBA00();

    SpatialNodeShape* m_shapes[8];
    SpatialNodeOwner* m_owners[8];
    unsigned int m_uCount;
    float m_fLength;  // +0x84: added to the distance to its first shape (role unproven; the name is not the original's)
    unsigned char pad_88[0x8];
};

// A hit of a shape query: the shape and its squared distance to the query's position (0x10 bytes; the names are not
// the original's).
struct TUnk_B10080Item {
    double GetKey() const { return m_fDistSq; }

    SpatialNodeShape* m_pShape;
    double m_fDistSq;  // the key the hits are sorted by
};
// The hits kept sorted by distance (pool 9; TUnk_<function>: the class of its out-of-line Set). Inferred: the SDK's
// AkSortedKeyArray of an AkArray version whose Set appends while the array has no block; Insert is out of line
// (fn_7100B10160, called by fn_7100B10080 and Set).
struct TUnk_B116E0 : public SpatialPodArray<TUnk_B10080Item, 9> {
    // Inserts a default item at in_uIndex, moving the following ones up (the SDK's AkArray::Insert role; out of line
    // at fn_7100B10160).
    TUnk_B10080Item* Insert(unsigned int in_uIndex) {
        unsigned int cItems = m_length;
        if (cItems >= m_capacity && !GrowArray()) {
            return 0;
        }
        if (cItems < m_capacity) {
            TUnk_B10080Item* pItem = m_items + in_uIndex;
            if (in_uIndex < m_length) {
                AKPLATFORM::AkMemMove(pItem + 1, pItem, (AkUInt32)(m_length - in_uIndex) * sizeof(TUnk_B10080Item));
            }
            AkPlacementNew(pItem) TUnk_B10080Item;
            ++m_length;
            return m_items + in_uIndex;
        }
        return 0;
    }
    // The item of in_key, or where it would go (the SDK's AkSortedKeyArray search role).
    TUnk_B10080Item* BinarySearch(double in_key, bool& out_bFound) const {
        int iBase = 0;
        unsigned int uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            int iPivot = iBase + (uNumToSearch >> 1);
            double pivotKey = m_items[iPivot].GetKey();
            if (pivotKey == in_key) {
                out_bFound = true;
                return m_items + iPivot;
            }
            if (pivotKey < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return m_items + iBase;
    }
    // The item of in_key, inserted with that key when missing; appended while the array has no block
    // (fn_7100B116E0).
    TUnk_B10080Item* Set(double in_key, bool& out_bExists);
    TUnk_B10080Item* Set(double in_key) {
        bool bExists;
        return Set(in_key, bExists);
    }
    // A new item placed after the items with smaller keys (equal keys kept; the search has no equality exit). The
    // original hands an array with no block to Set (fn_7100B10080).
    AkForceInline TUnk_B10080Item* Add(double in_key) {
        TUnk_B10080Item* pItems = m_items;
        unsigned int iBase = 0;
        unsigned long uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            unsigned int iPivot = iBase + (unsigned int)(uNumToSearch >> 1);
            if (pItems[iPivot].GetKey() < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        TUnk_B10080Item* pItem = pItems ? pItems + iBase : 0;
        if (pItem) {
            return Insert((unsigned int)(pItem - m_items));
        }
        return Set(in_key);
    }
};
// What SpatialGraphNode::fn_7100B10E80 fills: the shapes near m_pos sorted by distance, the root key it was built
// for and whether it is valid (no table; role names, not the original's).
// What SpatialManager::fn_7100B16B10 hands to SpatialBoxTree<TUnk_E605B8_Item*>::fn_7100B1E060 (0x18 bytes on its
// stack; roles read from both, the names are not the original's).
struct TUnk_B1E060 {
    AkPoolArray<AkUInt64, 9>* m_pKeys;  // +0x0: the owner's m_relatedKeys
    float m_fVolume;                     // +0x8: the owner's half extents multiplied
    float m_fRoomPriority;               // +0xC: the owner's m_fRoomPriority
    SpatialManager* m_pManager;          // +0x10: looks the item's owner key up
};

class TUnk_B10080 {
public:
    // Adds in_pShape with its squared distance to m_pos (from the shape's closest point fn_7100AEBC30); true.
    bool fn_7100B10080(SpatialNodeShape* in_pShape);

    TUnk_B116E0 m_hits;
    SpatialVec3d m_pos;              // +0x10
    unsigned long long m_rootKey;    // +0x28: SpatialGraphNode::fn_7100B106A0 of the tree searched
    bool m_bValid;                   // +0x30
};

// A 4-byte value fn_7100B09140 hands down a subtree by value (a one-field struct: passed as one, it keeps the node
// in x19 and the value in w20 where a plain integer swaps them). Role name, not the original's.
struct SpatialTreeValue {
    unsigned int m_uValue;
};

// A node of a tree of SpatialNodeOwner objects, held at +0xB0 of its owner (role name, not the original's; no table,
// no RTTI). m_parent's m_children holds it sorted by address; a change anywhere marks the root's m_dirty, and the
// root rebuilds (fn_7100B10840) before its shapes are read. The functions keep their fn_<addr> names.
class SpatialGraphNode {
public:
    ~SpatialGraphNode();  // fn_7100B10360: detaches itself and its children, frees its arrays

    // The id (hash key) of the root's owner.
    unsigned long long fn_7100B106A0();
    // The root of the tree (the node with no parent); B106E0 is the const twin (same bytes).
    SpatialGraphNode* fn_7100B106C0();
    const SpatialGraphNode* fn_7100B106E0() const;
    SpatialGraphNode* fn_7100B10700();  // the parent
    const SpatialGraphNode* fn_7100B10710() const;  // the parent (const twin, same bytes)
    // Whether in_key is the id of this node's owner or of any owner below it.
    bool fn_7100B10720(unsigned long long in_key);
    void fn_7100B10760(bool& io_bFound, const unsigned long long& in_key);
    SpatialNodeOwner* fn_7100B107E0() const;  // the owner
    // The shapes to read: the owner's when the node has no children, else the node's own (rebuilt first if dirty).
    SpatialPodArray<SpatialNodeShape*, 9>* fn_7100B107F0();
    void fn_7100B10840();  // rebuilds the node's shapes and tree
    // Appends to io_shapes the owner's shapes that join two trees, then its children's.
    void fn_7100B10FA0(SpatialPodArray<SpatialNodeShape*, 9>& io_shapes);
    // Depth-first path search over children and parent to the owner with id in_key: io_path[0..io_uCount) holds the
    // owners on the way; true when found.
    bool fn_7100B10990(unsigned long long in_key, SpatialNodeOwner** out_path, unsigned int& out_uCount);
    bool fn_7100B109A0(unsigned long long in_key, SpatialNodeOwner** io_path, unsigned int& io_uCount);
    // The same search to the owner whose shapes hold in_pShape.
    bool fn_7100B10B30(SpatialNodeShape* in_pShape, SpatialNodeOwner** out_path, unsigned int& out_uCount);
    bool fn_7100B10B40(SpatialNodeShape* in_pShape, SpatialNodeOwner** io_path, unsigned int& io_uCount);
    // Makes in_pParent's node the parent: AK_Fail when that would close a loop or the children cannot grow.
    AKRESULT fn_7100B10CE0(SpatialNodeOwner* in_pParent);
    // Takes the node out of its parent's children and marks the tree dirty.
    void fn_7100B10580();
    // Marks the root dirty.
    void fn_7100B10E60();
    // Fills io_pQuery with the shapes whose boxes overlap the cube of half side in_fRadius around in_pos, nearest
    // first, and marks it valid for this tree's root key (callers fn_7100B01580 / fn_7100B02C20 skip it while the
    // query is valid for the same key and position; role read from the code).
    void fn_7100B10E80(SpatialVec3d in_pos, float in_fRadius, TUnk_B10080* io_pQuery);
    // The functions below are in TUnk_E60558.cpp's unit (recursive walks over the subtree; roles read from their code).
    // io_bFound |= whether in_key is an owner's m_key or an id one of its shapes knows (fn_7100AEC640).
    void fn_7100B04560(bool& io_bFound, const unsigned long long& in_key);
    // io_fSpan = the largest of io_fSpan and every owner's m_fSpan.
    void fn_7100B088C0(float& io_fSpan);
    // Sets every owner's m_treeValue to in_value.
    void fn_7100B09140(SpatialTreeValue in_value);
    // Visits (fn_7100B01C40) every owner of the subtree but in_pSkip.
    void fn_7100B01DA0(SpatialVisitContext* io_pCtx, const SpatialNodeOwner* in_pSkip) const;
    // Visits (fn_7100B01C40) every owner of the subtree.
    void fn_7100B020A0(SpatialVisitContext* io_pCtx) const;

    SpatialNodeOwner* m_owner;
    SpatialGraphNode* m_parent;
    SpatialSortedPtrArray<SpatialGraphNode> m_children;
    SpatialPodArray<SpatialNodeShape*, 9> m_shapes;  // the name is not the original's
    SpatialBoxTree<SpatialNodeShape*> m_tree;          // table 0x7100E60598 (the name is not the original's)
    bool m_dirty;                                     // the name is not the original's
};

// What TUnk_E60678 keeps at +0xE0 and SpatialNodeOwner at +0x160 (TUnk_<function>: the class has no table; role name,
// not the original's): a pool-0
// array of 0x10-byte entries, each owning a pool-11 block at +0x8. fn_7100B0EA20 (AkGeometrySet.cpp's unit, also
// called by fn_7100B00200) frees the blocks, then the array.
// Roles below read from fn_7100B0F1A0 (once per audio frame: eases each block's values towards their targets with
// 1 - exp(-dt / time constant), drops blocks that are done; names are not the original's).
struct TUnk_B0F1A0Record;  // the pool-11 block of an entry (+0x50.. values, +0x84 level, +0x94 state; not typed yet)
class TUnk_B0EA20 {
public:
    struct Item {
        AkUInt64 m_key;                // role unproven
        TUnk_B0F1A0Record* m_pRecord;  // freed to pool 11
    };

    TUnk_B0EA20();  // fn_7100B0E9F0 (run by fn_7100ADAA20 when it builds a TUnk_E60678)
    void fn_7100B0EA20();
    // One update (fn_7100B0F1A0; the spatial job fn_7100AD69B0 runs it on every TUnk_E60678 and room owner): true
    // when a value changed (m_bChanged); the same answer again within one audio frame.
    bool fn_7100B0F1A0();
    // Gives the blocks a time constant of their own (message fn_7100ADA760; role name, not the original's).
    void SetTimeConstant(AkReal32 in_fTimeConstant) {
        m_fTimeConstant = in_fTimeConstant;
        m_bOwnTimeConstant = true;
    }

    AkPoolArray<Item, 0> m_items;  // +0x0
    AkUInt64 m_uReserved;          // +0x10: only cleared by the constructor in the code read so far (role unproven)
    AkReal32 m_fTimeConstant;      // +0x18: used instead of g_spatialSettings' when m_bOwnTimeConstant
    AkReal32 m_fLastTime;          // +0x1C: the time (ms) of the last update
    AkUInt32 m_uCleared;           // +0x20: only cleared by the constructor in the code read so far (role unproven)
    AkUInt32 m_uLastFrame;         // +0x24: g_pAudioMgr's frame count at the last update
    AkUInt32 m_uSpare;             // +0x28: only cleared by the constructor in the code read so far (role unproven)
    bool m_bChanged;               // +0x2C: the last update's answer
    bool m_bFirst;                 // +0x2D: set by the constructor, cleared by an update (role unproven)
    bool m_bOwnTimeConstant;       // +0x2E
};

// What SpatialNodeOwner::fn_7100B00700 takes (0x3C bytes). Inferred: the SDK's AkRoomParams (Front (0,0,1), Up
// (0,1,0), ReverbAuxBus, ReverbLevel 1, TransmissionLoss 1, RoomGameObj_AuxSendLevelToSelf, RoomGameObj_KeepRegistered,
// GeometryID -1, RoomPriority 100), from SpatialManager::fn_7100B19090's defaults with the room name "Outdoors" (it
// sets m_fTransmissionLoss to 0 after construction: the store order shows it). The field names follow those roles and
// are not the original's.
struct TUnk_B00700 {
    TUnk_B00700()
        : m_uAuxBus(0), m_fLevel(1.0f), m_fTransmissionLoss(1.0f), m_fSelfSendLevel(0.0f), m_bKeepRegistered(false),
          m_geometryID((unsigned long long)-1), m_fPriority(100.0f) {
        m_up.X = 0.0f;
        m_up.Y = 1.0f;
        m_up.Z = 0.0f;
        m_front.X = 0.0f;
        m_front.Y = 0.0f;
        m_front.Z = 1.0f;
    }

    SpatialVec3f m_front;                // +0x0
    SpatialVec3f m_up;                   // +0xC
    unsigned int m_uAuxBus;              // +0x18: the owner's m_uQueryArg
    float m_fLevel;                      // +0x1C
    float m_fTransmissionLoss;           // +0x20: the owner's m_fPriority
    float m_fSelfSendLevel;              // +0x24
    bool m_bKeepRegistered;              // +0x28: handed to fn_7100B00470
    unsigned long long m_geometryID;     // +0x30: the owner's m_itemID
    float m_fPriority;                   // +0x38
};

// The object a SpatialGraphNode belongs to (role name, not the original's): kept in a hash list by m_key
// (fn_7100B15380 finds it; next item at +0x80), its node at +0xB0.
class SpatialNodeOwner {
public:
    // Takes over in_params, in_id and the name in_pName (TUnk_E60558.cpp's unit; roles read from its code and from
    // fn_7100B19090's call).
    void fn_7100B00700(const TUnk_B00700& in_params, unsigned long long in_id, const char* in_pName);
    // The key of its node's root owner (TUnk_E60558.cpp's unit; 8 bytes: a tail call to m_node.fn_7100B106A0()).
    unsigned long long fn_7100B01120();
    // in_fDefault adjusted for this owner (TUnk_E60558.cpp's unit, 0xB8 bytes, not written yet; the tasks' slot 2
    // (fn_7100B405B0, fn_7100B40D60) hand its result to the SpatialItemProcessor constructor; role unproven).
    float fn_7100B08DE0(SpatialManager* in_pManager, float in_fDefault);
    // The functions below are in TUnk_E60558.cpp's unit (roles read from their code; the names stay fn_<addr>).
    bool fn_7100B01110();  // m_bActive
    // The shape with m_id in_id among the shapes its root reads (fn_7100B107F0), or null.
    SpatialNodeShape* fn_7100B044A0(unsigned long long in_id);
    // Whether in_key is the id of an owner (or of an owner a shape joins) in its root's tree.
    bool fn_7100B04520(unsigned long long in_key);
    // The largest m_fSpan of its parent and of every owner in its node's subtree (at least 0).
    float fn_7100B08850();
    // Marks its tree's root dirty (through the const root getter).
    void fn_7100B09120();
    // Adds its game object to io_pCtx's visited objects: false when its id is there already or there is no object.
    bool fn_7100B01C40(SpatialVisitContext* io_pCtx);
    // Its game object with a reference added (m_pGameObj, else one registered for in_id with in_uArg and the
    // listener in_listenerID; 0x580 bytes, not written yet; argument roles from fn_7100B01C40 and the registry calls).
    TUnk_A70410* fn_7100AFFB40(unsigned long long in_id, unsigned int in_uArg, unsigned long long in_listenerID);
    // m_key as a game object id: -1 (none) reads as -4 (inferred: the SDK's AkRoomID::AsGameObjectID, where -4 is
    // the outdoors room's object).
    unsigned long long GetGameObjectID() const {
        return m_key == (unsigned long long)-1 ? (unsigned long long)-4 : m_key;
    }
    // The shortest path (m_fLength plus the distance to its first shape) through the shapes of its root
    // (in_bFromRoot; none when io_pCtx's room is in its tree) or its own shapes, that leaves its tree; with
    // in_uAll set closed paths too (fn_7100AFBA00), else only open ones. Argument roles read from the code; the
    // code tests in_uAll's bit 0 like a bool (kept unsigned int while the body is not written: the symbol is
    // ...jb).
    SpatialRoomPath* fn_7100B01E20(SpatialVisitContext* io_pCtx, bool in_bAll, bool in_bFromRoot);
    // Adds itself, the rest of its tree and the trees along its path (fn_7100B01E20) to io_pCtx.
    void fn_7100B01BA0(SpatialVisitContext* io_pCtx);
    // The largest m_fPriority along the tree path to the owner keyed in_key (fn_7100B10990): of each step, the
    // owner that is the child of the other (0 for a path of fewer than two owners).
    float fn_7100B07A60(unsigned long long in_key);
    // The m_bEnabled of the SpatialManager item entry keyed m_itemID (fn_7100ADABB0()->fn_7100B186C0), false
    // when it has none.
    bool fn_7100B01820();
    // The paths between the shapes in_pA and in_pB (the entry of their ids, smaller first), or null.
    TUnk_E604D8* fn_7100B08C80(SpatialNodeShape* in_pA, SpatialNodeShape* in_pB);
    // The shortest of those paths (TUnk_E604D8::fn_7100AFB1E0), or null.
    SpatialPathA* fn_7100B08D00(SpatialNodeShape* in_pA, SpatialNodeShape* in_pB);
    // Marks every entry of a pair holding the shape id in_shapeID (m_bDirty).
    void fn_7100B08D80(unsigned long long in_shapeID);
    // Describes this owner into out_pInfo: its key, its root's key, how many parents it has, its m_fPriority and the
    // largest m_fPriority of it and its parents (TUnk_E60558.cpp; roles read from the code).
    void fn_7100B01AC0(TUnk_B01AC0* out_pInfo);
    void fn_7100B00830(SpatialScaledTransform* in_pTransform);
    void fn_7100B00860(TUnk_B1F1B0* in_pGeometry, const SpatialTransform* in_pTransform);
    void fn_7100B00B60();
    // Whether one of its shapes joins it to the owner keyed in_key (inlined into fn_7100B04560).
    bool IsJoinedTo(unsigned long long in_key) {
        for (SpatialNodeShape** it = m_shapes.m_items; it != m_shapes.m_items + m_shapes.m_length; ++it) {
            if ((*it)->fn_7100AEC640(in_key)) {
                return true;
            }
        }
        return false;
    }

    // An oriented box laid out like SpatialNodeShape's first 0x48 bytes: fn_7100B00700 sets the axes from its
    // parameters' front and up vectors, SpatialManager::fn_7100B16B10 hands all four to fn_7100B112F0 for its box
    // (roles read from the code; the names are not the original's).
    SpatialVec3d m_center;
    SpatialVec3f m_axes[3];
    SpatialVec3f m_halfExtents;
    unsigned char pad_48[0x10];
    SpatialPodArray<SpatialNodeShape*, 9> m_shapes;  // read when its node has no children (role unproven)
    bool m_bActive;  // +0x68: fn_7100B01110 reads it, fn_7100B19220 clears it (role unproven; not the original's name)
    unsigned char pad_69[0x7];
    TUnk_A70410* m_pGameObj;  // +0x70: fn_7100AFFB40 hands it out with a reference added (not the original's name)
    unsigned long long m_key;           // the hash list key (an object id; the name is not the original's)
    SpatialNodeOwner* m_pNextItem;      // the hash list link
    SpatialOwnerEntries m_entries;      // the name is not the original's
    unsigned int m_uQueryArg;   // +0x98: handed to fn_7100AFFB40 by fn_7100B01C40 (role unproven; not the original's name)
    unsigned char pad_9C[0x8];
    float m_fPriority;  // +0xA4: fn_7100B01AC0 takes the largest over its parents (role unproven; not the original's name)
    SpatialTreeValue m_treeValue;  // +0xA8: fn_7100B09140 sets it over a subtree (role unproven; not the original's name)
    unsigned char pad_AC[0x4];
    SpatialGraphNode m_node;
    // +0x108: the id of its SpatialManager item entry, -1 for none (fn_7100B01820; role unproven, not the original's
    // name)
    unsigned long long m_itemID;
    // +0x110: fn_7100B00700 copies its parameters' last float here (100 by default); SpatialManager::fn_7100B18320
    // and fn_7100B14540 compare it between owners (role unproven; inferred: the SDK's RoomPriority; not the
    // original's name)
    float m_fRoomPriority;
    // +0x114: set by the same message as TUnk_E60678::m_iLimit (fn_7100ADA550; role unproven, not the original's name)
    int m_iLimit;
    float m_fSpan;  // +0x118: fn_7100B08850 takes the largest over a subtree (role unproven; not the original's name)
    unsigned char pad_11C[0x44];
    // +0x160: built by SpatialManager::fn_7100B14B40 with the owner (TUnk_B0EA20's constructor on +0x160); the
    // spatial job fn_7100AD69B0 updates it (role name, not the original's)
    TUnk_B0EA20 m_blocks;
    // up to 0x1A8 bytes: the owners' block pool (fn_7100B1B3C0) steps by 0x1A8
    // +0x190: owner keys (fn_7100B19220 hands it to TUnk_B383E0::fn_7100B385E0 as its key array, empties it and
    // refills it through fn_7100B16B10; SpatialManager::fn_7100B18320 walks it). Role unproven; not the original's name.
    AkPoolArray<AkUInt64, 9> m_relatedKeys;
    unsigned char pad_1A0[0x8];
};

inline int SpatialNodeShape::GetOwnerSide(SpatialNodeOwner* in_pOwner) {
    SpatialNodeOwner* pFirst = GetFirstOwner();
    SpatialNodeOwner* pSecond = GetSecondOwner();
    if (pFirst && pFirst->fn_7100B01120() == in_pOwner->fn_7100B01120()) {
        return 0;
    }
    if (pSecond && pSecond->fn_7100B01120() == in_pOwner->fn_7100B01120()) {
        return 1;
    }
    return 0;
}

// A 0xB8-byte object from pool 9 holding two SpatialBoxTree<TUnk_E605B8_Item*> and one
// SpatialBoxTree<TUnk_E605D8_Item*> and a double-precision box that
// starts empty (min DBL_MAX, max -DBL_MAX). fn_7100B2B720 sets it up (1 = AK_Success), fn_7100B2BAB0 releases what
// it holds (its destructor calls it). Owners chain them through m_next. (role name, not the original's)
// What SpatialItemB8::fn_7100B2C160 finds: a hash list entry keyed at +0 and linked at +0x130 (role name, not the
// original's; only these fields read).
// Its first 0x60 bytes are a SpatialPairStore (unit_7100AD42F0.h; fn_7100B2DFB0 runs SpatialPairStore::fn_7100AE0720
// on it): the two are one class, to be unified (the helpers below are in that store's unit, unit_7100ADFE40).
// TUnk_AE3D00 (role: SpatialHashList), a chained hash list keyed by 32-bit ids, the next item inside the item (inferred the SDK's AkHashListBare: buckets
// from pool 0, the bucket the key modulo the bucket count). The names are not the original's.
template <typename T_ITEM>
struct TUnk_AE3D00 {
    AkUInt32 HashSize() const { return m_table.m_length; }
    // The item of in_key, or null (inferred AkHashListBare::FindOne).
    T_ITEM* FindOne(AkUInt32 in_key) {
        if (HashSize() > 0) {
            AkUInt32 uiTable = in_key % HashSize();
            T_ITEM* pItem = m_table.m_items[uiTable];
            while (pItem) {
                if (pItem->m_key == in_key) {
                    break;
                }
                pItem = pItem->pNextItem;
            }
            return pItem;
        }
        return NULL;
    }

    // Walks the items so that the current one can be erased (inferred AkHashListBare::IteratorEx).
    struct IteratorEx {
        AkNodeArray<T_ITEM*>* pTable;
        AkUInt32 uiTable;
        T_ITEM* pItem;
        T_ITEM* pPrevItem;

        // The next item, the first of the following buckets after the last of one (inferred
        // AkHashListBare::IteratorEx::operator++).
        IteratorEx& operator++() {
            pPrevItem = pItem;
            pItem = pItem->pNextItem;
            while (pItem == NULL && ++uiTable < pTable->m_length) {
                pPrevItem = NULL;
                pItem = pTable->m_items[uiTable];
            }
            return *this;
        }
    };
    IteratorEx BeginEx() {
        IteratorEx returnedIt;
        if (HashSize() > 0) {
            returnedIt.pTable = &m_table;
            returnedIt.uiTable = 0;
            returnedIt.pItem = m_table.m_items[0];
            returnedIt.pPrevItem = NULL;
            while (returnedIt.pItem == NULL && ++returnedIt.uiTable < HashSize()) {
                returnedIt.pItem = m_table.m_items[returnedIt.uiTable];
            }
        } else {
            returnedIt.pTable = NULL;
            returnedIt.uiTable = 0;
            returnedIt.pItem = NULL;
            returnedIt.pPrevItem = NULL;
        }
        return returnedIt;
    }
    // Unlinks the iterator's item and returns the iterator of the next one (inferred AkHashListBare::Erase).
    IteratorEx Erase(const IteratorEx& in_rIter) {
        IteratorEx returnedIt;
        returnedIt.pTable = in_rIter.pTable;
        returnedIt.uiTable = in_rIter.uiTable;
        returnedIt.pItem = in_rIter.pItem->pNextItem;
        returnedIt.pPrevItem = in_rIter.pPrevItem;
        while (returnedIt.pItem == NULL && ++returnedIt.uiTable < HashSize()) {
            returnedIt.pPrevItem = NULL;
            returnedIt.pItem = returnedIt.pTable->m_items[returnedIt.uiTable];
        }
        if (in_rIter.pPrevItem) {
            in_rIter.pPrevItem->pNextItem = in_rIter.pItem->pNextItem;
        } else {
            m_table.m_items[in_rIter.uiTable] = in_rIter.pItem->pNextItem;
        }
        --m_uiSize;
        return returnedIt;
    }
    // Grows the buckets to the first of g_akHashPrimes above in_uCurrentSize and rehashes the items (the
    // TUnk_AE05C0Item instance is fn_7100AE3D00; fn_7100AE4100 / fn_7100AE47E0 are the same code over 0x18-byte
    // items; inferred AkHashListBare::Resize); AK_Fail when none is bigger or out of memory.
    AKRESULT fn_7100AE3D00(AkUInt32 in_uCurrentSize);
    // Links in in_pItem; false when there are no buckets (inferred AkHashListBare::Insert with its size check:
    // grown past 0.9 items per bucket).
    bool Insert(T_ITEM* in_pItem) {
        AkUInt32 uiSize = HashSize();
        if (uiSize == 0 || (float)m_uiSize / (float)uiSize > 0.9f) {
            fn_7100AE3D00(uiSize);
            if (HashSize() == 0) {
                return false;
            }
        }
        AkUInt32 uiTable = in_pItem->m_key % HashSize();
        in_pItem->pNextItem = m_table.m_items[uiTable];
        m_table.m_items[uiTable] = in_pItem;
        ++m_uiSize;
        return true;
    }

    AkNodeArray<T_ITEM*> m_table;  // +0x0: the buckets
    AkUInt32 m_uiSize;             // +0x10: the number of items
};
// An item of SpatialItemEntry::m_shapeMap (0x20 bytes; TUnk_<function>: named after its Insert/Build,
// fn_7100AE1480). The names are not the original's.
struct TUnk_AE1480Item {
    ~TUnk_AE1480Item() { m_items.Term(); }

    AkPoolArray<TUnk_AE00C0, 9> m_items;  // +0x0
    TUnk_AE1480Item* pNextItem;           // +0x10
    AkUInt32 m_key;                       // +0x18
};

// A point of SpatialItemEntry::m_points (fn_7100AE2EA0 fills the array) (0x18 bytes: three doubles it stores together;
// built as three zeros when fn_7100AE9200 grows the array, unlike SpatialVec3d members, which constructors leave
// alone: TUnk_E606A0::m_position). Named after that function; the names are not the original's.
struct TUnk_AE9200Point {
    TUnk_AE9200Point() : X(0.0), Y(0.0), Z(0.0) {}

    double X;
    double Y;
    double Z;
};

struct SpatialItemEntry {
    void fn_7100AE0320();  // unit_7100ADFE40 (0x208 bytes, not written; fn_7100B2D340 runs it on every entry)
    // unit_7100ADFE40 (0x44C bytes, not written; fn_7100B2D420 runs it on every entry for a side with a transform)
    void fn_7100AE0A20(const TUnk_AEDA30* in_pSide);
    void fn_7100AE2160();  // unit_7100ADFE40 (0x174 bytes; fn_7100B2D840 runs it on the entries of an id)
    // Adds in_pSide of in_pShape to the entry (m_shapeMap; TUnk_AEDA30::fn_7100AEABD0 detaches the side again unless
    // it answers AK_Success); unit_7100ADFE40, not written.
    AKRESULT fn_7100AE1480(SpatialNodeShape* in_pShape, TUnk_AEDA30* in_pSide);
    // Removes in_pSide of in_pShape (TUnk_AEDA30::fn_7100AEABD0's detach, before fn_7100AE1F80); unit_7100ADFE40, not
    // written.
    void fn_7100AE1BC0(SpatialNodeShape* in_pShape, TUnk_AEDA30* in_pSide);
    // The detach's second step: takes in_pSide out of the entry (fn_7100AE6620 / fn_7100AE7080 on its tree) and hands
    // it to SpatialItemB8::fn_7100B2D420 and TUnk_ADE120::fn_7100ADE220; unit_7100ADFE40, not written.
    void fn_7100AE1F80(TUnk_AEDA30* in_pSide);
    // The mean direction from in_point to m_points, each weighted by 1 / max(distance, the point radius) and
    // shortened inside that radius (out_dir), and 1 - |sum|^2 / (sum of weights)^2 as its spread (out_spread);
    // false without points or weight (fn_7100B05720 calls it; roles read from its code, unit_7100ADFE40).
    bool fn_7100AE3600(SpatialVec3d in_point, SpatialVec3f& out_dir, float& out_spread);

    unsigned long long m_key;  // the hash list key (the name is not the original's)
    // +0x8: the id fn_7100B2D220 / fn_7100B2D340 / fn_7100B2D840 select entries by: the SpatialManager::fn_7100B13DA0
    // id (message 9; inferred the geometry set the entry uses, the name is not the original's)
    unsigned long long m_geometryID;
    // +0x10: where the entry is placed (TUnk_AEDA30::fn_7100AEAD30 maps its side's points with it; the name is not
    // the original's)
    SpatialTransform m_transform;
    unsigned char pad_48[0x18];
    TUnk_AE3D00<TUnk_AE1480Item> m_shapeMap;   // +0x60 (the name is not the original's)
    unsigned char pad_78[0x18];
    AkPoolArray<SpatialNodeShape*, 9> m_shapes;  // +0x90 (the name is not the original's)
    unsigned char pad_A0[0x30];
    // +0xD0: points fn_7100AE2EA0 adds and fn_7100AE3600 averages directions to (the name is not the original's)
    AkPoolArray<TUnk_AE9200Point, 10> m_points;
    // +0xE0: fn_7100AE3600 shares it over the points as the volume of one sphere per point (cbrtf of
    // m_volume / count * 3 / (4 pi)); role unproven, the name is not the original's
    double m_volume;
    unsigned char pad_E8[0x40];
    bool m_bEnabled;  // +0x128: SpatialNodeOwner::fn_7100B01820 answers it (role unproven; not the original's name)
    unsigned char pad_129[0x7];
    SpatialItemEntry* m_pNextItem;  // +0x130: the hash list link (the name is not the original's)
};

class TUnk_B1F1B0;

class SpatialItemB8 {
public:
    // SpatialManager::fn_7100B16B10's search of m_treeB between in_min and in_max (inline there, its box a local
    // of its own; inferred: RTree::Search(a_min, a_max, ...). Role name, not the original's).
    void QueryOwnerKeys(const double in_min[3], const double in_max[3], TUnk_B1E060* io_pQuery) {
        SpatialBox rect;
        for (int axis = 0; axis < 3; ++axis) {
            rect.m_min[axis] = in_min[axis];
            rect.m_max[axis] = in_max[axis];
        }
        if (m_treeB.m_root) {
            m_treeB.fn_7100B1E060(m_treeB.m_root, &rect, io_pQuery);
        }
    }

    // Walks the entries so that the current one can be erased (inferred AkHashListBare::IteratorEx; fn_7100B2D180
    // builds one on its stack for fn_7100B2CFA0).
    struct IteratorEx {
        AkPoolArray<SpatialItemEntry*, 10>* pTable;
        AkUInt32 uiTable;
        SpatialItemEntry* pItem;
        SpatialItemEntry* pPrevItem;

        // The next entry, the first of the following buckets after the last of one (inferred
        // AkHashListBare::IteratorEx::operator++).
        IteratorEx& operator++() {
            pPrevItem = pItem;
            pItem = pItem->m_pNextItem;
            while (pItem == NULL && ++uiTable < pTable->m_uLength) {
                pPrevItem = NULL;
                pItem = pTable->m_pItems[uiTable];
            }
            return *this;
        }
    };
    IteratorEx BeginEx() {
        IteratorEx returnedIt;
        if (HashSize() > 0) {
            returnedIt.pTable = &m_buckets;
            returnedIt.uiTable = 0;
            returnedIt.pItem = m_buckets.m_pItems[0];
            returnedIt.pPrevItem = NULL;
            while (returnedIt.pItem == NULL && ++returnedIt.uiTable < HashSize()) {
                returnedIt.pItem = m_buckets.m_pItems[returnedIt.uiTable];
            }
        } else {
            returnedIt.pTable = NULL;
            returnedIt.uiTable = 0;
            returnedIt.pItem = NULL;
            returnedIt.pPrevItem = NULL;
        }
        return returnedIt;
    }
    // Walks the entries (inferred AkHashListBare::Iterator).
    struct Iterator {
        AkPoolArray<SpatialItemEntry*, 10>* pTable;
        AkUInt32 uiTable;
        SpatialItemEntry* pItem;

        Iterator& operator++() {
            pItem = pItem->m_pNextItem;
            while (pItem == NULL && ++uiTable < pTable->m_uLength) {
                pItem = pTable->m_pItems[uiTable];
            }
            return *this;
        }
        SpatialItemEntry* operator*() { return pItem; }
        bool operator!=(const Iterator& in_rOp) const { return pItem != in_rOp.pItem; }
    };
    Iterator Begin() {
        Iterator returnedIt;
        if (HashSize() > 0) {
            returnedIt.pTable = &m_buckets;
            returnedIt.uiTable = 0;
            returnedIt.pItem = m_buckets.m_pItems[0];
            while (returnedIt.pItem == NULL && ++returnedIt.uiTable < HashSize()) {
                returnedIt.pItem = m_buckets.m_pItems[returnedIt.uiTable];
            }
        } else {
            returnedIt.pTable = NULL;
            returnedIt.uiTable = 0;
            returnedIt.pItem = NULL;
        }
        return returnedIt;
    }
    Iterator End() {
        Iterator returnedIt;
        returnedIt.pItem = NULL;
        return returnedIt;
    }

    SpatialItemB8()
        : m_buckets(), m_uNumEntries(0), m_uFlags(16) {
        m_boxMin[0] = m_boxMin[1] = m_boxMin[2] = 1.7976931348623157e308;
        m_boxMax[0] = m_boxMax[1] = m_boxMax[2] = -1.7976931348623157e308;
    }
    ~SpatialItemB8() { fn_7100B2BAB0(); }
    int fn_7100B2B720();   // unit_7100B2A640: sets the trees up (each terms everything on failure), returns an AKRESULT
    void fn_7100B2BAB0();  // unit_7100B2A640: terms the buckets and the trees
    // unit_7100B2A640: the entry keyed in_id in its hash (+0x68 buckets, +0x70 count; entries keyed at +0x0, linked
    // at +0x130), or null.
    SpatialItemEntry* fn_7100B2C160(unsigned long in_id);
    // unit_7100B2A640: erases the entry keyed in_id (fn_7100B2CFA0): AK_Success, or AK_IDNotFound without one
    // (inferred AkHashListBare::RemoveKey; SpatialManager::fn_7100B14780 returns it).
    AKRESULT fn_7100B2D180(unsigned long in_id);
    // Whether it holds entries (caller fn_7100AFB7E0 on the manager's m_lastItem; the name is not the original's).
    bool fn_7100B2C140() const;
    // Takes in_iter's entry out of the trees and the other entries' pair stores, unlinks, destroys (fn_7100B2DFB0)
    // and frees it; the iterator of the next entry (inferred: AkHashListBare::Erase around the item's own removal).
    // By value: fn_7100B2D220 hands it a copy on its stack.
    IteratorEx fn_7100B2CFA0(IteratorEx in_iter);
    // Takes in_pEntry out of the trees (5 callers; role read from fn_7100B2CFA0, not written yet).
    void fn_7100B2BB30(SpatialItemEntry* in_pEntry);
    // Puts in_pEntry back into the trees (not written yet; fn_7100B2D340 runs it on the entries of the id, role unproven).
    void fn_7100B2BE40(SpatialItemEntry* in_pEntry);
    // Erases every entry of in_geometry (fn_7100B2CFA0; callers SpatialManager::fn_7100B13DA0 / fn_7100B14680).
    void fn_7100B2D220(TUnk_B1F1B0* in_geometry);
    // Runs each entry's fn_7100AE0320, and fn_7100B2BE40 on the entries of in_geometryID (SpatialManager::fn_7100B13DA0).
    void fn_7100B2D340(AkUInt64 in_geometryID);
    // Runs each entry's fn_7100AE0A20 with in_pSide when the side has a transform (caller fn_7100AE1F80).
    void fn_7100B2D420(const TUnk_AEDA30* in_pSide);
    // Runs fn_7100AE2160 on the entries of in_geometryID (SpatialManager::fn_7100B13DA0).
    void fn_7100B2D840(AkUInt64 in_geometryID);

    AkUInt32 HashSize() const { return m_buckets.m_uLength; }
    // The iterator of the entry keyed in_key (null pItem without one; inferred AkHashListBare::FindEx).
    IteratorEx FindEx(AkUInt64 in_key) {
        AkPoolArray<SpatialItemEntry*, 10>* pTable = &m_buckets;
        AkUInt32 uiTable = (AkUInt32)in_key % pTable->m_uLength;
        SpatialItemEntry* pItem = pTable->m_pItems[uiTable];
        SpatialItemEntry* pPrevItem = 0;
        while (pItem) {
            if (pItem->m_key == in_key) {
                break;
            }
            pPrevItem = pItem;
            pItem = pItem->m_pNextItem;
        }
        IteratorEx iter;
        iter.pTable = pTable;
        iter.uiTable = uiTable;
        iter.pItem = pItem;
        iter.pPrevItem = pPrevItem;
        return iter;
    }

    SpatialItemB8* m_next;  // the owner's chain (the name is not the original's)

private:
    SpatialBoxTree<TUnk_E605B8_Item*> m_treeA;  // table 0x7100E605B8 (the name is not the original's)
    SpatialBoxTree<TUnk_E605B8_Item*> m_treeB;  // table 0x7100E605B8 (the name is not the original's)
    SpatialBoxTree<TUnk_E605D8_Item*> m_treeC;  // table 0x7100E605D8 (the name is not the original's)
    // +0x68: the entries by m_key, hashed as SpatialManager's owners (fn_7100B2C160; fn_7100B2BAB0 terms it as an
    // AkPoolArray; inferred AkHashListBare's m_table and m_uiSize; the names are not the original's)
    AkPoolArray<SpatialItemEntry*, 10> m_buckets;
    AkUInt32 m_uNumEntries;  // +0x78: fn_7100B2CFA0 counts it down
    unsigned char pad_7C[4];
    unsigned char m_uFlags;  // +0x80: bits, 0x10 from the constructor, 4 set by fn_7100B2CFA0 (roles unproven; not the original's name)
    double m_boxMin[3];
    double m_boxMax[3];
};

// table 0x7100E60638 (no RTTI; slots fn_7100B1BF60, fn_7100B1BF50). fn_7100B14FA0 keeps one on its stack;
// 0x180 bytes, its destructor does nothing.
class TUnk_E60638 {
public:
    virtual ~TUnk_E60638() {}

private:
    unsigned char pad_8[0x178];
};

#endif
