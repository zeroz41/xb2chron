#ifndef UNIT_7100AD42F0_H
#define UNIT_7100AD42F0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/unit_7100B28E90.h"
#include "AK/Tools/Common/AkLock.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A66EA0.h"
#include "AkAudiolib/Common/AkHashTable.h"  // AkJobResult
#include "source/SpatialAudio/Common/AkGeometrySet.h"  // SpatialVec3f, SpatialVec3d
#include "AkAudiolib/Common/AkPoolKeyArray.h"
#include "TUnk_E60558.h"  // TUnk_E60518 (TUnk_B3D920's +0x20 member)

// Wwise (Audiokinetic) spatial-audio file after the hardware Opus file unit_7100AD1A60 (settings helpers, the manager
// job fn_7100AD43A0, the handlers fn_7100AD6D00 registers, component builders, out-of-line template instances), with
// no symbols, RTTI or donor. One file from fn_7100AD42F0 to fn_7100ADFDC0, its only _GLOBAL__sub_I: the tables of the
// lambda jobs fn_7100AD43A0 / fn_7100AD69B0 make (lbl_7100E60408 / lbl_7100E604A0) hold run slots placed after
// fn_7100ADA550 (fn_7100ADD2A0, fn_7100ADD800), and a table and its slots come from one object. It starts after the
// last in-class virtual of the Opus codec (fn_7100AD42E0, emitted at the end of its file). Type names are roles (the
// names are not the original's) and the functions stay fn_<addr>.

// What fn_7100B13DA0 takes (message 9, fn_7100AD7B70): three arrays with 16-bit counts; fn_7100B13DA0 takes them
// over and clears the fields (it frees each +0x20 entry's +0x8 pointer). The layout reads like Wwise's
// AkGeometryParams (triangles, vertices, surfaces; inferred). The names are not the original's.
// One of TUnk_B13DA0's 0x10-byte surfaces: a name block at +0x8 (pool 10) that message 9's cleanup fn_7100AD7BC0 frees
// (inferred: the SDK's AkAcousticSurface and its strName). The names are not the original's.
struct SpatialSurfaceEntry {
    AkUInt32 m_uTextureID;         // +0x0: TUnk_B1F1B0::fn_7100B1F060 copies it to its SpatialSurface
    AkReal32 m_fTransmissionLoss;  // +0x4: the same
    char* m_pName;  // +0x8
};
struct SpatialTriangle;
struct TUnk_B13DA0 {
    SpatialTriangle* m_pTriangles;  // +0x0
    AkUInt16 m_uNumTriangles;  // +0x8
    void* m_pVertices;         // +0x10
    AkUInt16 m_uNumVertices;   // +0x18
    SpatialSurfaceEntry* m_pSurfaces;  // +0x20
    AkUInt16 m_uNumSurfaces;   // +0x28
    // +0x2A, +0x2B: copied by TUnk_B1F1B0::fn_7100B1F060 (inferred: AkGeometryParams' EnableDiffraction and
    // EnableDiffractionOnBoundaryEdges)
    bool m_bEnableDiffraction;
    bool m_bEnableDiffractionOnBoundaryEdges;
};
// What fn_7100B142C0 takes (message 11, fn_7100AD7CD0): the set id it looks up at +0x40 (-1: none). The layout reads
// like Wwise's AkGeometryInstanceParams (a transform and scale, then the geometry set id; inferred). The names are not
// the original's.
struct TUnk_B142C0 {
    AkUInt8 pad_0[0x40];
    AkUInt64 m_geometrySetID;  // +0x40
};
// What fn_7100B153C0 takes (message 17, fn_7100AD81C0) by address; content not read yet.
struct TUnk_B153C0 {
    AkUInt8 pad_0[0x50];
};
// Messages 9 and 11 (fn_7100AD6D00): an id, then the parameters handed on by address.
struct TUnk_AD7B70 {
    AkUInt64 m_id;
    TUnk_B13DA0 m_params;  // +0x8
};
struct TUnk_AD7CD0 {
    AkUInt64 m_id;
    TUnk_B142C0 m_params;  // +0x8
};

// A key made of two shape ids, the smaller first (SpatialManager::fn_7100B19B40 orders them so; role name, not the
// original's): ordered by the first id, then the second.
struct SpatialShapePairKey {
    SpatialShapePairKey() : m_first((AkUInt64)-1), m_second((AkUInt64)-1) {}
    SpatialShapePairKey(AkUInt64 in_idA, AkUInt64 in_idB)
        : m_first(in_idA < in_idB ? in_idA : in_idB), m_second(in_idA > in_idB ? in_idA : in_idB) {}
    bool operator==(const SpatialShapePairKey& in_rOther) const {
        return m_first == in_rOther.m_first && m_second == in_rOther.m_second;
    }
    bool operator<(const SpatialShapePairKey& in_rOther) const {
        return m_first == in_rOther.m_first ? m_second < in_rOther.m_second : m_first < in_rOther.m_first;
    }

    AkUInt64 m_first;
    AkUInt64 m_second;
};
// The 0x18-byte items of SpatialManager::m_pairValues (role name, not the original's).
struct SpatialShapePairValue {
    const SpatialShapePairKey& GetKey() const { return m_uKey; }

    SpatialShapePairKey m_uKey;
    AkReal32 m_fValue;  // +0x10: what fn_7100B19B40 answers for the pair (role unproven)
};
template <>
struct AkPoolArrayReallocMove<SpatialShapePairValue> {
    enum { value = 0 };
};

// The 0x70-byte items of TUnk_B36EE0::m_entries (TUnk_<destructor>: no table, role unknown; its destructor
// fn_7100B35C00 is unit_7100B35C00's).
class TUnk_B35C00 {
public:
    ~TUnk_B35C00();  // fn_7100B35C00
    // unit_7100B35C00 (not written): what TUnk_B36EE0::fn_7100B370A0 runs on two items that face each other in one
    // plane (fn_7100B362E0, its answer returned) or not (fn_7100B36900); in_pbFlag is fn_7100B37B40's flag. The
    // return types are read from that caller (fn_7100B36900's is unused there).
    AkUInt32 fn_7100B362E0(TUnk_B35C00* in_pOther, bool* io_pbFlag);
    AkUInt32 fn_7100B36900(TUnk_B35C00* in_pOther, bool* io_pbFlag);

    // The names below are not the original's (roles read from fn_7100B370A0, unproven).
    AkUInt8 pad_0[0x8];
    AkUInt64 m_uGroupKey;    // +0x8: two items with the same one are never tested against each other
    AkUInt8 pad_10[0x20];
    SpatialVec3d m_center;   // +0x30: with m_fRadius, the bounding sphere
    SpatialVec3f m_normal;   // +0x48: the plane's normal
    AkUInt8 pad_54[0x4];
    SpatialVec3d* m_pPoints;  // +0x58: the first is on the plane
    // +0x60: cleared by TUnk_B36EE0::fn_7100B37320; fewer than 3 (points, inferred) and fn_7100B370A0 answers 2
    AkUInt32 m_uState;
    AkUInt8 pad_64[0x4];
    double m_fRadius;        // +0x68
};
// A 0x38-byte segment (TUnk_<constructor>, unit_7100B36E50; role inferred from fn_7100B36770, which builds one from a
// start point and the vector to the end, appends it to its +0x40 pool-9 array (GrowArray fn_7100B39720) and adds the
// distance walked to m_fLength). The names are not the original's.
struct TUnk_B36E50 {
    TUnk_B36E50();  // fn_7100B36E50: all zero
    TUnk_B36E50(const SpatialVec3d& in_origin, const SpatialVec3d& in_direction);  // fn_7100B36E70

    SpatialVec3d m_direction;  // +0x0 (role unproven)
    SpatialVec3d m_origin;     // +0x18 (role unproven)
    AkReal32 m_fLength;        // +0x30 (role unproven)
    bool m_bFirst;             // +0x34: true when built from two vectors (role unproven)
    bool m_bSecond;            // +0x35 (role unproven)
};
// The items TUnk_B36F80 chains in its buckets through their first field (role unknown).
struct TUnk_B36F80Item {
    TUnk_B36F80Item* pNextItem;
};
// TUnk_B36EE0's member at +0x28 (TUnk_<destructor>, unit_7100B36E50; role unknown, the names are not the original's): a
// pool-9 array and a chained hash list over pool-9 buckets (inferred: the SDK's AkHashListBare; the items are not
// owned). TUnk_B36EE0's constructor zeroes all but the word at +0x24.
struct TUnk_B36F80 {
    // Walks the chained items (inferred AkHashListBare::IteratorEx, as TUnk_AE3D00's).
    struct IteratorEx {
        AkPoolArray<TUnk_B36F80Item*, 9>* pTable;
        AkUInt32 uiTable;
        TUnk_B36F80Item* pItem;
        TUnk_B36F80Item* pPrevItem;

        IteratorEx& operator++() {
            pPrevItem = pItem;
            pItem = pItem->pNextItem;
            while (pItem == NULL && ++uiTable < pTable->m_uLength) {
                pPrevItem = NULL;
                pItem = pTable->m_pItems[uiTable];
            }
            return *this;
        }
    };

    TUnk_B36F80() : m_uNumItems(0), m_uState(0) {}
    // Unlinks every chained item, then terms the buckets and the array (fn_7100B36F80).
    ~TUnk_B36F80();

    AkPoolArray<AkUInt8, 9> m_values;           // +0x0: item type unknown
    AkPoolArray<TUnk_B36F80Item*, 9> m_buckets;  // +0x10
    AkUInt32 m_uNumItems;  // +0x20: counted down as the destructor unlinks the bucket items
    AkUInt8 pad_24[0x4];
    AkUInt32 m_uState;     // +0x28: cleared last by the destructor (role unproven)
};
// unit_7100B36E50's pool-10 object a SpatialManager keeps at +0x88 (TUnk_<destructor>: no table, role unknown).
// Its destructor terms m_entries, then the member at +0x28 (fn_7100B36F80).
class TUnk_B36EE0 {
public:
    TUnk_B36EE0();   // fn_7100B36EA0 (unit_7100B36E50; 0x58 bytes from pool 10, TUnk_B38480Map::fn_7100B38480)
    ~TUnk_B36EE0();  // fn_7100B36EE0
    // Clears m_bSet and every entry's m_uState (unit_7100B37200; caller fn_7100B19220, AkGeometrySet.cpp's unit).
    void fn_7100B37320();
    // unit_7100B37200 (not written; roles unproven): fn_7100B375C0 sets the object up for in_uOwnerKey's owner in
    // in_pManager; fn_7100B37B40 relates it to in_pOther (in_pManager unused there: its callers leave x1 unset),
    // setting *io_pbFlag. Both answer AK_Success or AK_Fail.
    AKRESULT fn_7100B375C0(SpatialManager* in_pManager, AkUInt64 in_uOwnerKey, AkUInt32 in_uValue);
    AKRESULT fn_7100B37B40(SpatialManager* in_pManager, TUnk_B36EE0* in_pOther, bool* io_pbFlag);
    // fn_7100B370A0 (unit_7100B36E50; this unused, fn_7100B37B40 leaves x0 unset: likely file-static in the original):
    // 1 when the items share m_uGroupKey or their spheres are apart, 2 when either has m_uState below 3; else
    // *out_pbFlag gets whether they lie in one plane, and that pair goes to in_pA->fn_7100B362E0 unless the normals
    // agree (1), any other to fn_7100B36900 (1). Roles read from its code, unproven.
    AkUInt32 fn_7100B370A0(TUnk_B35C00* in_pA, TUnk_B35C00* in_pB, bool* io_pbFlag, bool* out_pbFlag);

    // +0x0: the owner key fn_7100B375C0 stores and looks up with SpatialManager::fn_7100B15380 (-1 when built; the
    // name is not the original's)
    AkUInt64 m_uOwnerKey;
    SpatialItemEntry* m_pEntry;  // +0x8: fn_7100B375C0's SpatialManager::fn_7100B144E0 result for that owner
    AkPoolArray<TUnk_B35C00, 9> m_entries;  // +0x10 (the name is not the original's)
    bool m_bSet;                             // +0x20 (role unproven; not the original's name)
    TUnk_B36F80 m_table;                     // +0x28 (the name is not the original's)
};
// TUnk_B3D920's first member: two pool-9 arrays its destructor terms in this order, after the later members' (so one
// member with a destructor of its own). TUnk_<owner>; item types and roles unknown, the names are not the original's.
struct TUnk_B3D920Lists {
    ~TUnk_B3D920Lists() {
        m_first.Term();
        m_second.Term();
    }

    AkPoolArray<AkUInt64, 9> m_first;   // +0x0: termed by fn_7100B3D9E0 too (item type unknown)
    AkPoolArray<AkUInt64, 9> m_second;  // +0x10 (item type unknown)
};
// The 0x128-byte items of TUnk_E60678::m_records (TUnk_<destructor>: no table; role unknown, the member names are not
// the original's). Laid out from fn_7100B3D9E0, the destructor and the inline construction in the pool array's
// GrowArray (fn_7100B3DBA0): like TUnk_E606A0, a SpatialPathSet pointing at the pool reference before it and an
// array of TUnk_ADCB20 children after it.
class TUnk_B3D920 {
public:
    // Inline in the pool array's GrowArray (fn_7100B3DBA0) and Resize (fn_7100B3C580).
    TUnk_B3D920() : m_pathSet(&m_poolRef) {}
    ~TUnk_B3D920();  // fn_7100B3D920: fn_7100B3D9E0, then the members
    // fn_7100B3DCE0: takes in_rOther's first list, path list, third list and path set, leaving them empty (how the
    // pool array's GrowArray moves the items over; the SDK's Transfer role, inferred). m_lists.m_second stays.
    void operator=(TUnk_B3D920& in_rOther);
    // Terms m_lists.m_first, m_third and the path list, resets m_pathSet, deletes the children and terms their array
    // (role read from its code; the destructor runs it first).
    void fn_7100B3D9E0();

    TUnk_B3D920Lists m_lists;                 // +0x0
    TUnk_E60518 m_pathList;                   // +0x20: its table pointer is set when built
    AkPoolArray<AkUInt64, 9> m_third;         // +0x60 (item type unknown)
    SpatialPathPoolRef m_poolRef;             // +0x70: what m_pathSet.m_pPoolRef points at
    SpatialPathSet m_pathSet;                 // +0x78
    AkPoolArray<TUnk_ADCB20*, 9> m_children;  // +0x118: deleted (pool 11) by fn_7100B3D9E0
};
// m_records builds its items in a new block and assigns them over (fn_7100B3DBA0).
template <>
struct AkPoolArrayReallocMove<TUnk_B3D920> {
    enum { value = 0 };
};
struct TUnk_B38480Map;
// A 0x10-byte value with an out-of-line destructor (TUnk_<destructor>, unit_7100B37200; role unknown): a pool-9 array
// of pool-9 key arrays (key, value: fn_7100B38960 stores an object under its first field as the key; the value's type
// is not recovered); the destructor terms each inner array, then the outer one.
class TUnk_B383E0 {
public:
    TUnk_B383E0();   // fn_7100B383D0: empty (out of line; SpatialManager's +0x78 GrowArray calls it)
    ~TUnk_B383E0();  // fn_7100B383E0
    // Removes the item of in_key from every inner array; whether one was removed (caller fn_7100B16560, which runs it
    // over SpatialManager's +0x78 values; role unproven).
    bool fn_7100B39380(AkUInt64 in_key);
    // For every key of in_pKeys: its object in io_pMap (made when missing), set up and related with the objects of
    // the later keys, then handed to fn_7100B38960 with the last one that set the flag; AK_Fail when an object could
    // not be made or set up (caller fn_7100B19220 with SpatialManager's m_objects; roles unproven).
    AKRESULT fn_7100B385E0(const AkPoolArray<AkUInt64, 9>* in_pKeys, TUnk_B38480Map* io_pMap,
                           SpatialManager* in_pManager, AkUInt32 in_uValue);
    // unit_7100B37200 (0xA14 bytes, not written): files in_pObject (and in_pLinked, may be null) in m_lists.
    void fn_7100B38960(TUnk_B36EE0* in_pObject, TUnk_B36EE0* in_pLinked);

    AkPoolArray<AkPoolKeyArray<AkUInt64, AkUInt64, 9>, 9> m_lists;  // +0x0 (the name is not the original's)
};
// The items of SpatialManager's arrays at +0x78 / +0x88 (fn_7100B163A0 terms both; role names, not the original's).
struct TUnk_B163A0Item {
    // As the array's GrowArray (fn_7100B1EAC0) builds each new item: key -1, then the value's constructor.
    TUnk_B163A0Item() : m_key(-1) {}

    AkUInt64 m_key;       // (role unproven)
    TUnk_B383E0 m_value;  // +0x8
};
struct TUnk_B163A0Ref {
    // As the sorted Set (fn_7100B3B740) and its Insert (fn_7100B3B9C0) build each new item: key -1.
    TUnk_B163A0Ref() : m_uKey((AkUInt64)-1) {}
    AkUInt64 GetKey() const { return m_uKey; }
    // Items compare by key (the linear search of TUnk_B38480Map::Remove; inferred: the SDK's MapStruct operator==).
    bool operator==(const TUnk_B163A0Ref& in_rOther) const { return m_uKey == in_rOther.m_uKey; }

    AkUInt64 m_uKey;          // (role unproven)
    TUnk_B36EE0* m_pObject;   // +0x8: deleted to pool 10
};
// SpatialManager's m_objects: TUnk_B36EE0 objects sorted by key (TUnk_<first member>, role unknown; the name is not the
// original's).
struct TUnk_B38480Map : public AkPoolSortedKeyArray<AkUInt64, TUnk_B163A0Ref, 9> {
    // The object of in_key, made (pool 10) when missing; null when no item or object could be made (unit_7100B37200;
    // callers fn_7100B385E0, which also has it inline).
    TUnk_B36EE0* fn_7100B38480(AkUInt64 in_key);
    // The base's Set without its noinline: fn_7100B385E0 has it inline where it inlines fn_7100B38480, which calls
    // the out-of-line copy fn_7100B3B740 (its Insert fn_7100B3B9C0 stays out of line).
    TUnk_B163A0Ref* Set(AkUInt64 in_key, bool& out_bExists) {
        TUnk_B163A0Ref* pItem = BinarySearchSet(in_key, out_bExists);
        if (!out_bExists) {
            if (pItem) {
                pItem = this->Insert((AkUInt32)(pItem - this->m_pItems));
            } else {
                pItem = this->AddLast();
            }
            if (pItem) {
                pItem->m_uKey = in_key;
            }
        }
        return pItem;
    }
    // The first item equal to in_rItem walking from the start, else the end (inferred: the SDK's AkArray::FindEx;
    // its caller keeps the end compare).
    TUnk_B163A0Ref* FindEx(const TUnk_B163A0Ref& in_rItem) const {
        TUnk_B163A0Ref* it = m_pItems;
        for (TUnk_B163A0Ref* itEnd = m_pItems + m_uLength; it != itEnd; ++it) {
            if (*it == in_rItem) {
                break;
            }
        }
        return it;
    }
    // Removes the first item equal to in_rItem (inferred: the SDK's AkArray::Remove; the later items move down, the
    // item compared with the last one).
    void Remove(const TUnk_B163A0Ref& in_rItem) {
        TUnk_B163A0Ref* it = FindEx(in_rItem);
        if (it != m_pItems + m_uLength) {
            TUnk_B163A0Ref* pLastItem = m_pItems + (m_uLength - 1);
            if (it < pLastItem) {
                AKPLATFORM::AkMemMove(it, it + 1, (AkUInt32)(pLastItem - it) * sizeof(TUnk_B163A0Ref));
            }
            m_uLength--;
        }
    }
};

// The pool-9 items of SpatialManager's hash at +0x60 (TUnk_<function>: no table, role unknown; the names are not the
// original's). fn_7100B14EE0 and fn_7100B15B20 run this destructor before giving an item back.
struct TUnk_B14EE0Item {
    ~TUnk_B14EE0Item() {
        m_values.Term();
        m_bSet = false;
    }

    TUnk_B14EE0Item* pNextItem;  // +0x0: the next item of its bucket
    AkUInt64 m_key;              // +0x8 (role unproven)
    // +0x10: 0x2A0 bytes kept inline (item type and count unknown), items +0x2B0, length +0x2B8
    SpatialHybridArray<AkUInt8, 0x2A0, 9> m_values;
    bool m_bSet;  // +0x2C0: cleared with the array (role unproven)
};

// An entry of SpatialManager's task heap (0x10 bytes; TUnk_<function>: named after the heap's insert, the names are
// not the original's): the priority the heap orders by (compared unsigned) and the queued task.
struct TUnk_B3F5A0Item {
    AkUInt32 m_uPriority;
    TUnk_E60718* m_pTask;
};

// SpatialManager's task heap at +0x1E8 (TUnk_<function>; the name is not the original's): a pool-9 array kept as a
// binary heap, the smallest priority first (fn_7100B3F5A0 adds, fn_7100B3E160 takes them out from the first).
struct TUnk_B3F5A0 {
    // Appends an entry for in_uPriority and sifts it up; the entry (its task still unset), or null without room.
    TUnk_B3F5A0Item* fn_7100B3F5A0(AkUInt32 in_uPriority);

    AkPoolArray<TUnk_B3F5A0Item, 9> m_items;
};

// One of the ten 0x30-byte task groups fn_7100B3E160 terms (TUnk_<function>: named after its add; the names are not
// the original's): the tasks to run and the jobs fn_7100B3E9A0 makes to run them.
struct TUnk_B3E7C0 {
    // Appends in_pTask to m_tasks; false without room.
    bool fn_7100B3E7C0(TUnk_E60718* in_pTask);
    // Splits m_tasks into up to in_uNumJobs even ranges (one range when the first task's slot 10 says no) and makes a
    // pool job per range into m_jobs that runs its tasks' slot 2 on in_pManager (skipping cancelled ones); answers
    // the number of jobs made.
    AkUInt32 fn_7100B3E9A0(AkUInt32 in_uNumJobs, SpatialManager* in_pManager);

    AkUInt8 pad_0[0x4];
    AkUInt32 m_uJobArg;  // +0x4: the slot argument fn_7100B3E9A0 makes its jobs with (role unproven)
    AkUInt8 pad_8[0x8];
    AkPoolArray<TUnk_E60718*, 9> m_tasks;  // +0x10
    AkPoolArray<AkJob*, 9> m_jobs;         // +0x20: pool-9 job handles (fn_7100B3E9A0; role unproven)
};

// First 0xD0 bytes of SpatialManager (TUnk_<ctor>; role unknown, the names are not the original's).
class TUnk_B15AA0 {
public:
    template <typename T_ITEM>
    struct Iterator {
        AkPoolArray<T_ITEM*, 10>* pTable;
        AkUInt32 uiTable;
        T_ITEM* pItem;

        Iterator& operator++() {
            pItem = pItem->m_pNextItem;
            while (pItem == NULL && ++uiTable < pTable->m_uLength) {
                pItem = pTable->m_pItems[uiTable];
            }
            return *this;
        }
    };

    TUnk_B15AA0();   // fn_7100B15AA0
    ~TUnk_B15AA0();  // fn_7100B15AE0
    void fn_7100B15B20();

    // +0x0: the owners by m_key (fn_7100B16860, the same lookup, hands one to SpatialNodeOwner::fn_7100B01120)
    AkPoolArray<SpatialNodeOwner*, 10> m_ownerBuckets;
    AkUInt32 m_uNumOwners;           // +0x10
    AkUInt8 pad_14[0x4];
    // +0x18: the shapes by m_id (fn_7100B16820 / fn_7100B168A0; the names are not the original's)
    AkPoolArray<SpatialNodeShape*, 10> m_shapeBuckets;
    AkUInt32 m_uNumShapes;           // +0x28
    AkUInt8 pad_2C[0x4];
    // +0x30: the geometry sets by m_key (fn_7100B13DA0 / fn_7100B14680; the names are not the original's)
    AkPoolArray<TUnk_B1F1B0*, 10> m_geoBuckets;
    AkUInt32 m_uNumGeos;             // +0x40
    AkUInt8 pad_44[0x4];
    // +0x48: values per shape pair (fn_7100B19B40; fn_7100B15B20 terms it to pool 9; the name is not the original's)
    AkPoolSortedKeyArray<SpatialShapePairKey, SpatialShapePairValue, 9> m_pairValues;
    AkUInt8 pad_58[0x8];
    // +0x60: a hash list's buckets and item count (fn_7100B14EE0; the names are not the original's)
    AkPoolArrayAutoTerm<TUnk_B14EE0Item*, 9> m_recordBuckets;
    AkUInt32 m_uNumRecords;  // +0x70
    AkUInt8 pad_74[0x4];
    AkPoolArray<TUnk_B163A0Item, 0> m_values;  // +0x78 (the name is not the original's)
    TUnk_B38480Map m_objects;  // +0x88 (the name is not the original's)
    SpatialBlockPool<SpatialNodeOwner, 64, 10> m_ownerPool;  // +0x98 (the name is not the original's)
    void* m_pPoolA0;                                         // +0xA0 (role unproven; cleared by ctor)
    SpatialBlockPool<TUnk_B1F1B0, 64, 10> m_geoPool;         // +0xA8 (the name is not the original's)
    void* m_pPoolB0;                                         // +0xB0: handed to fn_7100B24600 (role unproven)
    // +0xB8..+0xC8: the SpatialItemB8 chain (fn_7100B15DB0 / fn_7100B15DF0 / fn_7100B16480; fn_7100B186C0 walks it
    // from fn_7100ADABB0's manager). The names are not the original's.
    SpatialItemB8* m_lastItem;  // the item fn_7100B15DB0 made last
    SpatialItemB8* m_items;
    AkUInt32 m_uSpare;          // +0xC8 (role unproven; not the original's name)
    bool m_bDirty;              // +0xCC: set by the message handlers fn_7100B14780 / fn_7100B15950 (role unproven)
    AkUInt8 pad_CD[0x3];
};

// The spatial-audio manager behind lbl_71011CE678 (AkSink.cpp's unit .bss): 0x2F0 bytes from pool 9, built by
// fn_7100AD6D00 (its first 0xD0 bytes by fn_7100B15AA0). Role name, not the original's.
class SpatialManager : public TUnk_B15AA0 {
public:
    // The owner keyed in_key in the hash at +0x0 (SpatialNodeOwner::m_key / m_pNextItem), or null (fn_7100B15380, AkGeometrySet.cpp's unit; its class there
    // is not known: declared here).
    SpatialNodeOwner* fn_7100B15380(AkUInt64 in_key);
    // The same lookup again (fn_7100B16860, a second member with the same body; AkGeometrySet.cpp's unit).
    SpatialNodeOwner* fn_7100B16860(AkUInt64 in_key);
    // The shape keyed in_id in the hash at +0x18 (SpatialNodeShape::m_id / m_pNextItem), or null; fn_7100B16820 and
    // fn_7100B168A0 have the same body (AkGeometrySet.cpp's unit).
    SpatialNodeShape* fn_7100B16820(AkUInt64 in_id);
    SpatialNodeShape* fn_7100B168A0(AkUInt64 in_id);
    // AkGeometrySet.cpp's unit, called by the message handlers fn_7100AD6D00 registers (roles unproven):
    void fn_7100B198E0(AkUInt64 in_idA, AkUInt64 in_idB, AkReal32 in_fValue);  // message 8: finds both ids
    AKRESULT fn_7100B14680(AkUInt64 in_id);  // message 10: looks in_id up in the hash at +0x30
    AKRESULT fn_7100B14780(AkUInt64 in_id);  // message 12: in_id's item entry (fn_7100B186C0) handed to m_lastItem
    AKRESULT fn_7100B13DA0(AkUInt64 in_id, TUnk_B13DA0* in_pParams);  // message 9 (fn_7100AD7B70)
    AKRESULT fn_7100B142C0(AkUInt64 in_id, TUnk_B142C0* in_pParams);  // message 11 (fn_7100AD7CD0)
    // message 25 (fn_7100AD8120): puts in_idA's owner under in_idB's (both created when missing; AK_InvalidParameter
    // when in_idB's tree has in_idA already).
    AKRESULT fn_7100B15950(AkUInt64 in_idA, AkUInt64 in_idB, AkReal32 in_fValue);
    AKRESULT fn_7100B15A20(AkUInt64 in_id);  // message 16 (fn_7100AD8170): takes in_id's owner out of its tree
    void fn_7100B18B00(AkUInt64 in_id);  // message 18 (fn_7100AD8290)
    // The owner keyed in_id, created (from the pool at +0x98, fn_7100B1B3C0) when missing (0x3A0 bytes, not written).
    SpatialNodeOwner* fn_7100B14B40(AkUInt64 in_id);
    // The first item entry for in_id along the m_items chain (SpatialItemB8::fn_7100B2C160), or null.
    SpatialItemEntry* fn_7100B186C0(AkUInt64 in_id);
    // The same search again (fn_7100B144E0, a second member with the same body; unit_7100B37200's fn_7100B375C0 calls
    // it on this manager with an owner's +0x108 id).
    SpatialItemEntry* fn_7100B144E0(AkUInt64 in_id);
    // Allocates an item from pool 9 and sets it up; on success puts it first in the chain, else deletes it and
    // returns 0.
    SpatialItemB8* fn_7100B15DF0();
    // Creates an item (fn_7100B15DF0) into m_lastItem: AK_Success, or AK_InsufficientMemory when none was made.
    AKRESULT fn_7100B15DB0();
    // Releases item, unchains it and gives it back to pool 9.
    void fn_7100B16480(SpatialItemB8* item);
    // Queues in_pTask (from the queue at +0x1E8) with in_iPriority and marks it scheduled; false when there is no room
    // (fn_7100B3F550, unit_7100B3E0C0's file; that it is this class's is inferred from fn_7100AD43A0 passing the
    // manager).
    bool fn_7100B3F550(AkInt32 in_iPriority, TUnk_E60718* in_pTask);
    // AkGeometrySet.cpp's unit, called by the message handlers (roles unproven):
    void fn_7100B18E40(AkUInt64 in_id);  // message 14 (fn_7100AD7F40) for an id other than -1
    AKRESULT fn_7100B19090();            // message 14 for the id -1
    void fn_7100B19120();                // resets shape paths (called by fn_7100AD43A0)
    // Fills io_pKeys with the keys of the owners whose m_treeB items overlap in_pOwner's box and rank above it
    // (fn_7100B19220 calls it with in_pOwner's m_relatedKeys after emptying them; roles read from the code).
    void fn_7100B16B10(SpatialNodeOwner* in_pOwner, AkPoolArray<AkUInt64, 9>* io_pKeys);
    // The square root of the least fn_7100B18460(in_pos, owner, in_pOwner) over the owners keyed in in_keys that have
    // a root, are not in_pOwner and whose m_fSpan is at least in_pOwner's; FLT_MAX's root when there is none
    // (caller fn_7100B18720 with an owner's m_relatedKeys; roles read from the code).
    AkReal32 fn_7100B18320(const SpatialVec3d& in_pos, SpatialNodeOwner* in_pOwner, const AkPoolArray<AkUInt64, 9>& in_keys);
    // 0x248 bytes, not written: a squared distance from in_pos between in_pFrom and in_pTo (in_pTo may be null; walks
    // the m_items chain; role unproven).
    AkReal32 fn_7100B18460(const SpatialVec3d& in_pos, SpatialNodeOwner* in_pFrom, SpatialNodeOwner* in_pTo);
    // message 17 (fn_7100AD81C0): the id, the message's parameters and its buffer's block
    void fn_7100B153C0(AkUInt64 in_id, TUnk_B153C0* in_pParams, void* in_pData);
    // The value kept for the shapes in_idA and in_idB (in either order), 0 when there is none (caller fn_7100B091C0,
    // TUnk_E60558.cpp's unit).
    AkReal32 fn_7100B19B40(AkUInt64 in_idA, AkUInt64 in_idB);
    // Empties the hash at +0x60 (each item destroyed and given back to pool 9; caller fn_7100AD43A0).
    void fn_7100B14EE0();
    // Terms the arrays at +0x88 (deleting each object) and +0x78 (fn_7100B15B20 runs it first).
    void fn_7100B163A0();

    AkUInt8 pad_D0[0x114];
    // +0x1E4: ten times it is added to the priority of a task started for a slot with a value (the task starters
    // fn_7100ADC2B0 etc.; role unproven, the name is not the original's)
    AkInt32 m_iTaskBias;
    TUnk_B3F5A0 m_tasks;  // +0x1E8: the queued tasks (fn_7100B3F550; the name is not the original's)
    AkUInt8 pad_1F8[0xDC];
    AkUInt8 m_uDirtyFlags;  // +0x2D4: or-ed in by fn_7100ADAB70; any bit makes fn_7100ADACD0 true (role unproven)
    AkUInt8 pad_2D5[0x1B];
};

template <class T, class... A>
bool SpatialTaskSlot::fn_7100ADB1E0(SpatialManager* in_pManager, const A&... in_args) {
    if (!m_task) {
        T* pTask = AkNew(9, T(in_args...));
        if (!pTask) {
            return false;
        }
        fn_7100B3E0F0(pTask);
        pTask->m_slot = this;
        AkInt32 iPriority = 0;
        if (!(pTask->m_flags & 1)) {
            AkInt32 iBias = in_pManager->m_iTaskBias * 10;
            if (!m_value) {
                iBias = 0;
            }
            iPriority = pTask->fn_7100B3F810() + iBias;
        }
        if (!in_pManager->fn_7100B3F550(iPriority, pTask)) {
            AkDelete(9, pTask);
            return false;
        }
        return true;
    } else {
        if (m_task->m_state != 2) {
            return false;
        }
        m_task->m_state = 1;
    }
    return false;
}

// lbl_71011CE678 (AkSink.cpp's unit .bss; proposed name, the name is not the original's).
extern SpatialManager* g_pSpatialManager;

// fn_7100ADABC0: posts the manager's listener (or the meter's first one) to lbl_71011CAA90 (role unproven).
void fn_7100ADABC0();
// The manager after or-ing in_uFlags into its dirty flags and posting it (fn_7100ADABC0).
SpatialManager* fn_7100ADAB70(AkUInt8 in_uFlags);
// The manager (lbl_71011CE678).
SpatialManager* fn_7100ADABB0();
// Whether any of the manager's dirty flags is set.
bool fn_7100ADACD0();

// The component of in_pGameObj, built (pool 9, TUnk_E60678) when it has none; null without a game object
// (fn_7100ADAA20; role inferred from fn_7100ADA550 / fn_7100ADA630).
TUnk_E60678* fn_7100ADAA20(TUnk_A70410* in_pGameObj);
// The same for the second late slot (+0x48, TUnk_E606A0; built in pool 4), written first in this file: its list's
// guarded initializer is the unit's first (fn_7100ADC7C0 before fn_7100ADC800 in .init_array).
TUnk_E606A0* fn_7100ADA8B0(TUnk_A70410* in_pGameObj);

// The message fn_7100ADA550 handles (registered by fn_7100AD6D00): a game object id (-1: the default, -4 stands for
// the hash's -1) and a value. Role name, not the original's.
struct SpatialLimitMsg {
    AkUInt64 m_gameObjID;
    AkInt32 m_iValue;
};
// Message 8 (fn_7100AD6D00 registers fn_7100AD7B20 for it): two ids and a value, handed to the manager's
// fn_7100B198E0 (TUnk_<handler>; role unknown, the names are not the original's).
struct TUnk_AD7B20 {
    AkUInt64 m_idA;
    AkUInt64 m_idB;
    AkReal32 m_fValue;
};
// Handlers of messages 8, 10 and 12 (fn_7100AD6D00): each marks the manager dirty (8, 2, 2), posts it
// (fn_7100ADAB70) and hands it the message.
void fn_7100AD7B20(const TUnk_AD7B20* in_pMsg);
void fn_7100AD7B70(TUnk_AD7B70* in_pMsg);
void fn_7100AD7C80(const AkUInt64* in_pID);
void fn_7100AD7CD0(TUnk_AD7CD0* in_pMsg);
void fn_7100AD7D20(const AkUInt64* in_pID);
// The cleanup of the messages that own nothing (fn_7100AD6D00 registers it for all but 3, 9, 13 and 17): does nothing.
void fn_7100AD6A50(void* in_pMsg);
// Message 9's cleanup (fn_7100AD6D00 registers it with fn_7100AD7B70): frees the parameters' blocks (pool 10: the
// triangles, the vertices, each surface's name, the surfaces) and clears them.
void fn_7100AD7BC0(TUnk_AD7B70* in_pMsg);

// A block a message may carry (pool 9; freed by the message's cleanup when m_bOwned). Role names, not the original's.
struct SpatialMsgBuffer {
    void Term() {
        if (m_pData && m_bOwned) {
            fn_710096C3B0(9, m_pData);
            m_bOwned = false;
        }
        m_pData = NULL;
    }

    void* m_pData;
    bool m_bOwned;
};
// Messages 3, 4 and 5 (fn_7100AD7720 / fn_7100AD7880 / fn_7100AD7900; cleanup of 3 fn_7100AD7830): an image source
// (id, settings, name) set on / removed from a game object's component, or on the shared list when the object is -1
// (fn_7100B2AB60 / fn_7100B2AC60 / fn_7100B2AC80). Role names, not the original's.
struct TUnk_AD7720 {
    const char* GetName() const { return static_cast<const char*>(m_buffer.m_pData); }

    AkUInt32 m_uId;                   // +0x0
    SpatialImageSettings m_settings;  // +0x8
    AkUInt32 m_uKey;                  // +0x50
    AkUInt64 m_gameObjID;             // +0x58: -1 for the shared list
    SpatialMsgBuffer m_buffer;        // +0x60: the name (message 3)
};
void fn_7100AD7720(TUnk_AD7720* in_pMsg);
void fn_7100AD7830(TUnk_AD7720* in_pMsg);
void fn_7100AD7880(const TUnk_AD7720* in_pMsg);
void fn_7100AD7900(const TUnk_AD7720* in_pMsg);
// Message 26 (fn_7100ADA630): a game object and the two values of its component's m_fValueA / m_fOffset; the tracker
// is told (fn_7100A737C0) when they change. Role names, not the original's.
struct TUnk_ADA630 {
    AkUInt64 m_gameObjID;
    AkReal32 m_fValueA;  // +0x8
    AkReal32 m_fOffset;  // +0xC
};
void fn_7100ADA630(const TUnk_ADA630* in_pMsg);
// Message 13 (fn_7100AD7D70, cleanup fn_7100AD7EF0): its buffer at +0x48 (the rest not typed yet).
struct TUnk_AD7D70 {
    AkUInt8 pad_0[0x48];
    SpatialMsgBuffer m_buffer;  // +0x48
};
void fn_7100AD7EF0(TUnk_AD7D70* in_pMsg);
// Message 17 (fn_7100AD81C0, cleanup fn_7100AD8240): an id, parameters by address and a buffer; dirty flag 4.
struct TUnk_AD81C0 {
    AkUInt64 m_id;
    TUnk_B153C0 m_params;       // +0x8
    SpatialMsgBuffer m_buffer;  // +0x58
};
void fn_7100AD81C0(TUnk_AD81C0* in_pMsg);
void fn_7100AD8240(TUnk_AD81C0* in_pMsg);
// Message 6 (fn_7100AD7990): a shape and two values for it; the second also goes to each edge of both its sides
// (roles unproven; the names are not the original's).
struct TUnk_AD7990 {
    AkUInt64 m_shapeID;
    AkReal32 m_fValueA;  // +0x8: SpatialNodeShape::m_fValueA
    AkReal32 m_fValueB;  // +0xC: SpatialNodeShape::m_fEdgeValue and its edges' m_fShapeValue
};
void fn_7100AD7990(const TUnk_AD7990* in_pMsg);
// Message 7 (fn_7100AD7A10): a game object, a shape and a value for the object's tracker (role unproven).
struct TUnk_AD7A10 {
    AkUInt64 m_gameObjID;
    AkUInt64 m_shapeID;  // +0x8
    AkReal32 m_fValue;   // +0x10
};
void fn_7100AD7A10(const TUnk_AD7A10* in_pMsg);
// Message 14 (fn_7100AD7F40): an id (-1: all, fn_7100B19090; role unproven); dirty flag 2.
void fn_7100AD7F40(const AkUInt64* in_pID);
// Messages 15, 24, 19 and 20: a game object, then what its tracker (TUnk_E5E048, built when missing) takes.
struct TUnk_AD7FA0 {
    AkUInt64 m_gameObjID;
    AkUInt64 m_uValue;  // +0x8: the tracker's m_uLastId
};
void fn_7100AD7FA0(const TUnk_AD7FA0* in_pMsg);  // also sets the tracker's m_bFlagD
void fn_7100AD8070(const AkUInt64* in_pGameObjID);  // clears the tracker's m_bFlagD
struct TUnk_AD82E0 {
    AkUInt64 m_gameObjID;
    AkUInt32 m_uKey;  // +0x8: handed to fn_7100A71280
};
void fn_7100AD82E0(const TUnk_AD82E0* in_pMsg);
struct TUnk_AD83C0 {
    AkUInt64 m_gameObjID;
    AkReal32 m_fLevel;  // +0x8: handed to fn_7100A71400
};
void fn_7100AD83C0(const TUnk_AD83C0* in_pMsg);

// Handlers of messages 25, 16 and 18 (fn_7100AD6D00), the same form: dirty flag 2, post, hand over.
void fn_7100AD8120(const TUnk_AD7B20* in_pMsg);
void fn_7100AD8170(const AkUInt64* in_pID);
void fn_7100AD8290(const AkUInt64* in_pID);
// Handlers fn_7100AD6D00 registers (by address): the setting with the message's value.
void fn_7100ADA550(const SpatialLimitMsg* in_pMsg);  // the default limit or one object's limit
void fn_7100ADA610(const AkUInt32* in_pValue);       // g_spatialSettings.m_uBudget
void fn_7100ADA740(const AkUInt8* in_pValue);        // g_spatialSettings.m_uFlag3A
// The message fn_7100ADA760 handles: a game object id (-1: the default, g_spatialSettings.m_fTimeConstant; -4 stands
// for the hash's -1) and the time constant its owner's or component's TUnk_B0EA20 takes instead. Role names, not
// the original's.
struct TUnk_ADA760 {
    AkUInt64 m_gameObjID;
    AkReal32 m_fTimeConstant;  // +0x8
};
void fn_7100ADA760(const TUnk_ADA760* in_pMsg);

// The table behind lbl_71011CE6C0 (0x28 bytes from pool 9, built by fn_7100ADA840; read by AkGeometrySet.cpp's unit:
// fn_7100B24800 finds and releases a counted item by a 32-bit key). Named after its global; the names are not the
// original's. Plain data: fn_7100ADA840 value-initializes it (all 0x28 bytes cleared).
// A counted string of TUnk_1CE6C0 (pool 9; read from fn_7100B1EF60, which releases one; the names are not the
// original's).
struct TUnk_1CE6C0Item {
    // A string and whether it owns its block (inferred: the SDK's AkString; role names, not the original's).
    struct String {
        void Term() {
            if (m_pString && m_bOwns) {
                fn_710096C3B0(9, m_pString);
                m_bOwns = false;
            }
            m_pString = NULL;
        }

        char* m_pString;  // freed to pool 9 when m_bOwns
        bool m_bOwns;     // +0x8
    };

    TUnk_1CE6C0Item* pNextItem;  // +0x0: the next item of its bucket
    AkUInt32 m_uKey;             // +0x8
    String m_string;             // +0x10
    AkInt32 m_iRefCount;         // +0x20
};
struct TUnk_1CE6C0 {
    void* m_pFirst;        // +0x0 (role unproven)
    void* m_pLast;         // +0x8 (role unproven)
    TUnk_1CE6C0Item** m_ppBuckets;  // +0x10
    AkUInt32 m_uNumBuckets;  // +0x18
    AkUInt32 m_uReserved;    // +0x1C
    AkUInt32 m_uCount;       // +0x20: items in the table
};
// lbl_71011CE6C0 (proposed name).
extern TUnk_1CE6C0* g_pSpatialRefTable;
// Builds g_pSpatialRefTable: AK_Success, or AK_Fail when it is there already or the pool has no room.
AKRESULT fn_7100ADA840();

// A reference to a counted string of g_pSpatialRefTable by its key (0: none). The destructor drops the reference: the
// item goes when its count reaches 0 (inferred: the SDK's AkDbString; role names, not the original's).
struct SpatialNameRef {
    SpatialNameRef() : m_uKey(0) {}
    // Drops the reference held, then refers to in_name's string (found, else added with a copy); inferred: the SDK's
    // AkDbString::Set (0x370 bytes, not written; the return value is not read by its caller).
    AKRESULT fn_7100B24800(const SpatialOwnedString& in_name);
    // The assignment from a name (inline in TUnk_B1F1B0::fn_7100B1F060: a temporary string that does not own it).
    SpatialNameRef& operator=(const char* in_pName) {
        fn_7100B24800(in_pName);
        return *this;
    }
    AkForceInline ~SpatialNameRef() {
        if (m_uKey) {
            TUnk_1CE6C0* pTable = g_pSpatialRefTable;
            if (pTable) {
                AkUInt32 uBucket = m_uKey % pTable->m_uNumBuckets;
                TUnk_1CE6C0Item* pPrev = NULL;
                TUnk_1CE6C0Item* pItem = pTable->m_ppBuckets[uBucket];
                while (pItem->m_uKey != m_uKey) {
                    pPrev = pItem;
                    pItem = pItem->pNextItem;
                }
                if (--pItem->m_iRefCount == 0) {
                    if (pPrev) {
                        pPrev->pNextItem = pItem->pNextItem;
                    } else {
                        pTable->m_ppBuckets[uBucket] = pItem->pNextItem;
                    }
                    pItem->m_string.Term();
                    fn_710096C3B0(9, pItem);
                    --pTable->m_uCount;
                }
            }
            m_uKey = 0;
        }
    }

    AkUInt32 m_uKey;
};

// A 12-byte surface of a TUnk_B1F1B0 (inferred: the SDK's AkAcousticSurface as the geometry keeps it: texture id,
// transmission loss, name; role names, not the original's).
struct SpatialSurface {
    SpatialSurface() : m_uTextureID(0), m_fTransmissionLoss(1.0f) {}

    AkUInt32 m_uTextureID;        // +0x0 (role unproven)
    AkReal32 m_fTransmissionLoss;  // +0x4 (role unproven)
    SpatialNameRef m_name;        // +0x8
};
// lbl_71011CE870 (AkGeometrySet.cpp's .bss; proposed name): the surface of triangles that name none (its destructor
// fn_7100B1EF60 is registered by _GLOBAL__sub_I_AkGeometrySet.cpp).
extern SpatialSurface g_spatialDefaultSurface;

// One 8-byte triangle of a TUnk_B1F1B0: three vertex indices and a surface index (inferred: the SDK's AkTriangle;
// role names, not the original's).
struct SpatialTriangle {
    AkUInt16 m_uPoint[3];  // (role unproven)
    AkUInt16 m_uSurface;   // +0x6
};
class TUnk_B1F1B0;
// The 0x50-byte per-triangle objects of a TUnk_B1F1B0 (TUnk_<function>: no table; fn_7100B29510 / fn_7100B29530 in
// unit_7100B28E90 read its geometry; role unknown).
struct TUnk_B29510 {
    // The surface of the triangle (g_spatialDefaultSurface without a geometry; fn_7100B29510, unit_7100B28E90).
    const SpatialSurface* fn_7100B29510() const;
    // The triangle's surface index (0xFFFF without a geometry; fn_7100B29530, unit_7100B28E90).
    AkUInt16 fn_7100B29530() const;

    AkUInt8 pad_0[0x40];
    TUnk_B1F1B0* m_pGeometry;  // +0x40
    // +0x48: what SpatialNodeShape::fn_7100AEEC30 compares with its sides' TUnk_AEDA30::m_pSource (type unknown;
    // role unproven, the name is not the original's)
    const void* m_pSource;
};

// A geometry set as the manager keeps it (TUnk_<function>: no table; inferred: what fn_7100B13DA0 builds from message
// 9's AkGeometryParams-like TUnk_B13DA0; role names, not the original's).
class TUnk_B1F1B0 {
public:
    // The surface of in_pItem's triangle, g_spatialDefaultSurface when its index is out of range.
    const SpatialSurface* fn_7100B1F1B0(const TUnk_B29510* in_pItem) const;
    // The surface index of in_pItem's triangle.
    AkUInt16 fn_7100B1F200(const TUnk_B29510* in_pItem) const;
    // in_pItem's index in m_pItems (callers in unit_7100ADFE40).
    AkUInt32 fn_7100B1F230(const TUnk_B29510* in_pItem) const;
    // Takes in_pParams' triangles and vertices over (clearing them there) and copies its surfaces into a pool-10 block
    // of its own (caller SpatialManager::fn_7100B13DA0); AK_Success.
    AKRESULT fn_7100B1F060(TUnk_B13DA0* in_pParams);
    AKRESULT fn_7100B1F260();
    // Lets the parameters go again when m_bSet (fn_7100B13DA0 runs it before taking new ones; role unproven).
    void fn_7100B1F460();
    // The destructor runs fn_7100B1F460, then the trees' (inline in SpatialBlockPool::fn_7100B14160).
    ~TUnk_B1F1B0() { fn_7100B1F460(); }

    AkUInt64 m_key;                 // +0x0: hash key (role unproven; the name is not the original's)
    SpatialTriangle* m_pTriangles;  // +0x8
    void* m_pVertices;              // +0x10 (taken from TUnk_B13DA0::m_pVertices)
    SpatialSurface* m_pSurfaces;    // +0x18
    TUnk_B29510* m_pItems;          // +0x20: one per triangle
    AkUInt8 pad_28[0x8];
    SpatialBoxTree<TUnk_E605F8_Item*> m_treeA;  // +0x30: table 0x7100E605F8 (the name is not the original's)
    SpatialBoxTree<TUnk_E60618_Item*> m_treeB;  // +0x50: table 0x7100E60618 (the name is not the original's)
    AkUInt16 m_uNumTriangles;       // +0x70
    AkUInt16 m_uNumVertices;        // +0x72
    AkUInt16 m_uNumSurfaces;        // +0x74
    AkUInt8 pad_76[0x2];
    TUnk_B1F1B0* m_pNextItem;       // +0x78: hash list link (the name is not the original's)
    AkUInt8 pad_80[0x40];
    bool m_bSet;                    // +0xC0: true once fn_7100B1F060 took the parameters (role unproven)
    bool m_bEnableDiffraction;      // +0xC1 (from TUnk_B13DA0)
    bool m_bEnableDiffractionOnBoundaryEdges;  // +0xC2 (from TUnk_B13DA0)
    AkUInt8 pad_C3[0x1];
    bool m_bBuilt;                  // +0xC4: cleared by fn_7100B1F060 (role unproven)
};

// Releases a geometry set's built data and frees it to in_pPool (unit_7100AD42F0 / AkGeometrySet).
void fn_7100B24600(TUnk_B1F1B0* in_pGeo, void* in_pPool);

// Growable array backed by AK::IAkPluginMemAlloc* (SDK AkArray over plugin allocator role; names not original's).
template <typename T>
struct AkPluginArrayReallocMove {
    enum { value = 1 };
};

template <typename T>
struct AkPluginArray {
    AK::IAkPluginMemAlloc* m_pAlloc;
    T* m_pItems;
    AkUInt32 m_uLength;
    AkUInt32 m_uReserved;

    void Term() {
        if (m_pItems) {
            for (T *it = m_pItems, *end = m_pItems + m_uLength; it != end; ++it) {
                it->~T();
            }
            m_uLength = 0;
            m_pAlloc->Free(m_pItems);
            m_pItems = NULL;
            m_uReserved = 0;
        }
    }
    bool GrowArray() { return GrowArray(m_uReserved == 0 ? 1 : m_uReserved + (m_uReserved >> 1)); }
    AkForceInline bool GrowArray(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = m_uReserved + in_uGrowBy;
        T* pNewItems;
        size_t cItems = m_uLength;
        if (m_pItems && AkPluginArrayReallocMove<T>::value) {
            pNewItems = static_cast<T*>(m_pAlloc->Realloc(
                m_pItems, sizeof(T) * uNewReserve, "../../../include\\AK/SoundEngine/Common/IAkPluginMemAlloc.h",
                204));
            if (!pNewItems) {
                return false;
            }
        } else {
            pNewItems = static_cast<T*>(m_pAlloc->Malloc(
                sizeof(T) * uNewReserve, "../../../include\\AK/SoundEngine/Common/IAkPluginMemAlloc.h", 203));
            if (!pNewItems) {
                return false;
            }
            if (m_pItems && m_pItems != pNewItems) {
                for (size_t i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) T;
                    pNewItems[i] = m_pItems[i];
                    m_pItems[i].~T();
                }
                m_pAlloc->Free(m_pItems);
            }
        }
        m_pItems = pNewItems;
        m_uReserved = uNewReserve;
        return true;
    }
};

template <typename T>
struct AkPluginArrayAutoTerm : public AkPluginArray<T> {
    ~AkPluginArrayAutoTerm() { this->Term(); }
};

struct TUnk_B23FC0Link {
    AkUInt64 m_key;
    void* m_pFirst;
    void* m_pSecond;
};

struct TUnk_B23FC0Item {
    TUnk_B23FC0Item() : m_pAlloc(NULL), m_uIndex(0xFFFF), m_pInner(NULL) {}
    ~TUnk_B23FC0Item() {
        AkPluginArrayAutoTerm<TUnk_B23FC0Link*>* pInner = m_pInner;
        if (pInner) {
            for (TUnk_B23FC0Link** it = pInner->m_pItems; it != pInner->m_pItems + pInner->m_uLength; ++it) {
                if ((*it)->m_pFirst == pInner) {
                    (*it)->m_pFirst = NULL;
                } else {
                    (*it)->m_pSecond = NULL;
                }
            }
            pInner->Term();
            AkPluginDelete(m_pAlloc, m_pInner);
            m_pInner = NULL;
        }
    }
    TUnk_B23FC0Item& operator=(TUnk_B23FC0Item& in_rOther) {
        m_uIndex = in_rOther.m_uIndex;
        m_pInner = in_rOther.m_pInner;
        m_pAlloc = in_rOther.m_pAlloc;
        in_rOther.m_pInner = NULL;
        return *this;
    }

    AK::IAkPluginMemAlloc* m_pAlloc;
    AkUInt16 m_uIndex;
    AkPluginArrayAutoTerm<TUnk_B23FC0Link*>* m_pInner;
};
template <>
struct AkPluginArrayReallocMove<TUnk_B23FC0Item> {
    enum { value = 0 };
};

struct TUnk_B27320Item {
    TUnk_B27320Item()
        : m_key((AkUInt64)-1), m_uFirst(0), m_uSecond(0), m_bFlagA(false), m_uValue((AkUInt32)-1), m_bFlagB(false),
          m_uIndexA(0xFFFF), m_uIndexB(0xFFFF), m_bFlagC(false) {}

    AkUInt64 m_key;
    AkUInt64 m_uFirst;
    AkUInt64 m_uSecond;
    AkUInt16 m_pad;
    bool m_bFlagA;
    AkUInt32 m_uValue;
    bool m_bFlagB;
    AkUInt16 m_uIndexA;
    AkUInt16 m_uIndexB;
    bool m_bFlagC;
};

// The reader/writer lock lbl_71011CE6C8 (this file's static; proposed name): fn_7100ADDA00 reads under it,
// fn_7100ADDB00 ends the read.
extern TUnk_96A5E0 g_spatialPairLock;
void fn_7100ADDB00();

// SpatialPairEntry, SpatialPairArray and TUnk_ADE120 are declared in unit_7100B49580.h (SpatialPathSet holds one).
// What fn_7100AE0560 (unit_7100ADFE40) finds: two pair groups (role names, not the original's).
struct SpatialPairRecord {
    // The destructor empties both groups first (inline in fn_7100AE05C0 / fn_7100AE0720, then the members' own).
    ~SpatialPairRecord() { fn_7100ADF110(); }
    // Empties both groups under g_spatialPairLock's write lock (callers in unit_7100ADFE40).
    void fn_7100ADF110();
    // Runs TUnk_ADE120::fn_7100ADE220 with in_pSide on both groups (no callers seen).
    void fn_7100ADF2D0(const TUnk_AEDA30* in_pSide);
    // Removes in_key's entries (fn_7100ADF180, unit_7100AD42F0; SpatialPairStore::fn_7100AE0840 runs it on every
    // record, then frees the records left empty).
    void fn_7100ADF180(AkUInt64 in_key);
    // Both groups are empty.
    bool IsEmpty() const { return m_first.m_uCount == 0 && m_second.m_uCount == 0; }

    TUnk_ADE120 m_first;   // +0x0
    TUnk_ADE120 m_second;  // +0x18
};
// What SpatialPairStore keys its records by: an object with a 32-bit id at +0x8 (fn_7100AE0560 / fn_7100AE05C0 read
// it; the callers hold it next to the store). Named after the function; the names are not the original's.
struct TUnk_AE0560 {
    AkUInt8 pad_0[0x8];
    AkUInt32 m_uId;  // +0x8 (role unproven)
};
// TUnk_AE05C0Item (role: SpatialPairItem), an item of SpatialPairStore's table (0x40 bytes from pool 10): the key first, the next item last (role names).
struct TUnk_AE05C0Item {
    AkUInt32 m_key;                // +0x0: the TUnk_AE0560's id
    SpatialPairRecord m_record;    // +0x8
    TUnk_AE05C0Item* pNextItem;    // +0x38
};
class SpatialPairStore {
public:
    // The record of in_pKey, or null (inferred AkHashListBare::Exists).
    SpatialPairRecord* fn_7100AE0560(const TUnk_AE0560* in_pKey);
    // The record of in_pKey, a new empty one when there is none; null when out of memory (callers: fn_7100ADEFE0).
    SpatialPairRecord* fn_7100AE05C0(const TUnk_AE0560* in_pKey);
    // Erases and frees every record (callers in unit_7100B28E90's range: fn_7100B2CFA0, fn_7100B2D500, fn_7100B2DFB0).
    void fn_7100AE0720();
    // Removes in_key from every record (SpatialPairRecord::fn_7100ADF180) and erases and frees the records left
    // empty (callers in unit_7100B2A640: fn_7100B2CFA0, fn_7100B2D500).
    void fn_7100AE0840(AkUInt64 in_key);

private:
    AkUInt8 pad_0[0x48];
    TUnk_AE3D00<TUnk_AE05C0Item> m_records;  // +0x48
};
// A value and its key, as fn_7100ADDC90 answers them.
struct SpatialPair {
    AkUInt64 m_value;
    AkUInt64 m_key;
};

// Walks every value of every entry of a SpatialPairArray (role name, not the original's; called from
// unit_7100AF0380's file and unit_7100B4DC40's).
class SpatialPairIter {
public:
    // Reads in_pStore's record of in_pKey's id under g_spatialPairLock (the first array, or the second when in_bSecond).
    void fn_7100ADDA00(const TUnk_AE0560* in_pKey, SpatialPairStore* in_pStore, AkInt32 in_bSecond);
    void fn_7100ADDB50(SpatialPairArray* in_pArray);  // starts at in_pArray's first value
    bool fn_7100ADDB90();  // past the last entry
    bool fn_7100ADDBC0();  // past the current entry's last value
    void fn_7100ADDBE0();  // the next value, moving on to the next entry at the end of one
    void fn_7100ADDC30();  // the next value of the entry
    void fn_7100ADDC40();  // the next entry
    AkUInt64 fn_7100ADDC70();  // the entry's key
    AkUInt64 fn_7100ADDC80();  // the value
    SpatialPair fn_7100ADDC90();  // the value and its key

    SpatialPairEntry* m_pEntry;   // +0x0
    AkUInt64* m_pValue;           // +0x8
    SpatialPairArray* m_pArray;   // +0x10
};

// What precedes a placement (SpatialTransform, AkGeometrySet.h) in a placed object (role names, not the original's;
// read by the helpers of TUnk_ADF580 and fn_7100B00860; the transform subobject at +0x10 is passed to fn_7100B00860).
struct SpatialTransformHeader {
    AkUInt8 pad_0[0x8];
    TUnk_B1F1B0* m_pGeometry;  // +0x8: checked by fn_7100B00830 (not the original's name)
};
struct SpatialScaledTransform : public SpatialTransformHeader, public SpatialTransform {};
// A 16-byte value passed by value to fn_7100B4BDF0 / fn_7100B51460 (copied whole), whose second word is a placement;
// its helpers map points and directions between the placement's local space and the world (callers in
// unit_7100B49580). Role names, not the original's.
struct TUnk_ADF580 {
    // The world point of local point in_v: scaled, rotated, then moved by the position.
    SpatialVec3d fn_7100ADF580(const SpatialVec3f& in_v) const;
    // The local point of world point in_v: moved back, rotated by the inverse, then divided by the scale.
    SpatialVec3f fn_7100ADF630(const SpatialVec3d& in_v) const;
    // The world direction of local direction in_v: scaled, then rotated.
    SpatialVec3f fn_7100ADF6D0(const SpatialVec3f& in_v) const;
    // The local direction of world direction in_v: rotated by the inverse, then divided by the scale.
    SpatialVec3f fn_7100ADF760(const SpatialVec3f& in_v) const;

    AkUInt64 m_uKey;                      // +0x0 (role unproven)
    SpatialScaledTransform* m_pTransform;  // +0x8
};

// Unreferenced external functions over g_spatialSettings.m_fMaxAngleDegrees (roles inferred):
AkReal32 fn_7100AD42F0();  // the angle in radians
AkReal32 fn_7100AD4310();  // the angle as a fraction of 180 degrees
// A falloff for in_fAngle (same unit as fn_7100AD4310): 1 up to a start point, then 1 - t^2 over a range of at least
// 0.25 (role inferred).
AkReal32 fn_7100AD4330(AkReal32 in_fAngle);
// Runs fn_7100AD43A0 on the spatial manager (fn_7100AD6A60 and fn_7100AD6D00 take its address). Both answer an
// AkJobResult (x8 is passed through; fn_7100AD69B0, the same kind of function, builds one).
AkJobResult fn_7100AD4390();
AkJobResult fn_7100AD43A0(SpatialManager* in_pManager);
// Kicks a job (slot argument 17, no name) that updates every TUnk_E60678's and every room owner's TUnk_B0EA20 under
// the engine lock and, when one changed, posts a TUnk_E60420 action to the audio manager (no callers: its address is
// taken; role read from its code).
AkJobResult fn_7100AD69B0();

// An action (table lbl_7100E60420, 0x38 bytes from pool 1, type 0x4000) whose slot 9 does nothing but answer
// AK_Success: posting it makes the audio manager run once more (fn_7100AD69B0's job; role inferred). Its destructor
// is TUnk_E58508's (slot 0); D0 fn_7100ADD780, slot 9 fn_7100ADD7E0. Named after its table; the name is not the
// original's.
class TUnk_E60420 : public TUnk_E58508 {
public:
    TUnk_E60420() : TUnk_E58508(0x4000) {}
    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override { return AK_Success; }
};

#endif
