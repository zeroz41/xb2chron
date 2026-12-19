#ifndef TUNK_E60558_H
#define TUNK_E60558_H

#include "source/SpatialAudio/Common/AkGeometrySet.h"
#include "AK/SoundEngine/unit_7100B28E90.h"
#include "unit_71009CF7B0.h"  // g_initSettings

// Wwise (Audiokinetic) spatial-audio code after AkGeometrySet.cpp's unit (0x7100AF71C0..0x7100B0E1C0), with no
// symbols, RTTI or donor: the unit is named after its first table it owns (0x7100E60558). Type names are roles (the
// names are not the original's) and the functions stay fn_<addr>. Inferred (SDK, unproven): the code walks rooms and
// portals (SpatialNodeOwner / SpatialNodeShape) for paths and image sources.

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

// A sort key of a distance and an id (no table; named after its constructor, the field names are roles, not the
// original's): fn_7100AF9D20 keeps its items sorted by m_uDistance, then m_id.
struct TUnk_AFBA60 {
    // m_uDistance is in_fDistance in centimetres (game units over g_initSettings.fGameUnitsToMeters, times 100).
    TUnk_AFBA60(float in_fDistance, unsigned long long in_id);

    unsigned int m_uDistance;
    unsigned long long m_id;
};

// A path's cost from its log10-scaled first value and two weighted counts (role read from its code; fn_7100B091C0
// calls it; the argument roles are unproven).
float fn_7100AFB940(float in_fA, float in_fB, float in_fC);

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

// The items of TUnk_E606A0::m_children (TUnk_<destructor>: no table; role unknown, the name is not the original's).
// fn_7100ADCB20 (AkSink.cpp's unit) is its destructor: it terms both arrays, empties the paths, terms the slot, then
// the members' destructors run. At least 0x110 bytes. Defined here, after TUnk_E604D8, which it holds.
class TUnk_ADCB20 {
public:
    ~TUnk_ADCB20();

    // +0x0: the shape the paths lead to (the tasks' slot 3 look it up with SpatialManager::fn_7100B16820)
    AkUInt64 m_key;
    // +0x8: the paths to that shape (as SpatialShapePaths::m_paths; its array at +0x38 is the destructor's first term)
    TUnk_E604D8 m_shapePaths;
    AkPoolArray<AkUInt64, 9> m_second;  // +0x48: item type unknown
    SpatialPathPoolRef m_poolRef;       // +0x58
    SpatialPathSet m_paths;             // +0x60
    SpatialTaskSlot m_slot;             // +0x100
};

// A pool-11 object a SpatialNodeOwner's m_entries lists, kept sorted by its two shape ids (role name, not the
// original's): the paths between the two shapes. fn_7100B00140 releases its paths' array (pool 9) and its task slot
// before giving it back.
struct SpatialOwnerEntry {
    // Sorted by m_firstID, then m_secondID.
    bool IsBefore(unsigned long long in_firstID, unsigned long long in_secondID) const {
        return m_firstID == in_firstID ? m_secondID < in_secondID : m_firstID < in_firstID;
    }

    unsigned long long m_firstID;   // the smaller shape id (fn_7100B08C80; the name is not the original's)
    unsigned long long m_secondID;  // the larger shape id (the name is not the original's)
    TUnk_E604D8 m_paths;            // +0x10 (the name is not the original's)
    SpatialTaskSlot m_task;         // +0x50 (the name is not the original's)
    // +0x60: set by fn_7100B08D80 when either shape is in_shapeID (role unproven; the name is not the original's)
    bool m_bDirty;
};

inline TUnk_E604D8* SpatialOwnerEntries::Exists(unsigned long long in_firstID, unsigned long long in_secondID) const {
    int iBase = 0;
    unsigned int uNumToSearch = m_entries.m_length;
    while (uNumToSearch > 0) {
        int iPivot = iBase + (uNumToSearch >> 1);
        SpatialOwnerEntry* pPivot = m_entries.m_items[iPivot];
        if (pPivot->m_firstID == in_firstID && pPivot->m_secondID == in_secondID) {
            return &pPivot->m_paths;
        }
        if (pPivot->IsBefore(in_firstID, in_secondID)) {
            iBase = iPivot + 1;
            uNumToSearch--;
        }
        uNumToSearch >>= 1;
    }
    return 0;
}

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
    virtual void fn_7100AFEA80();           // destroys every path (the block stays)
    virtual SpatialPathB* fn_7100AFACE0();  // inserts a default path first (0x22C bytes, not written yet)
    virtual SpatialPathB* fn_7100AFAF10();  // the paths
    virtual void fn_7100AFAF20();           // removes the first path (assigns the others down, destroys the last)

    // Drops every path but the direct one when m_bDirect, else every path.
    void fn_7100AFA120();
    // Sets each path's first keys to in_key: only the first when its m_fSpread is 0.001 or more, else one per point.
    void fn_7100AFA600(unsigned long long in_key);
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

// A game object a SpatialVisitContext has visited, kept sorted by m_key (role name, not the original's): the object
// with the reference fn_7100B01C40 added, and its id (m_pObj->m_id).
struct SpatialVisitedObject {
    TUnk_A70410* m_pObj;
    unsigned long long m_key;
};

// SpatialVisitedObject items sorted by m_key, the block from pool 9 (role name, not the original's; inferred: the
// SDK's AkSortedKeyArray). The search halves an index range.
struct SpatialVisitedObjects : public SpatialPodArray<SpatialVisitedObject, 9> {
    SpatialVisitedObject* BinarySearch(unsigned long long in_key, bool& out_bFound) const {
        int iBase = 0;
        unsigned int uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            int iPivot = iBase + (uNumToSearch >> 1);
            unsigned long long pivotKey = m_items[iPivot].m_key;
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
    SpatialVisitedObject* Exists(unsigned long long in_key) const {
        bool bFound;
        SpatialVisitedObject* pItem = BinarySearch(in_key, bFound);
        return bFound ? pItem : 0;
    }
    // Inserts a default item at in_uIndex, moving the following ones up; null when the array cannot grow (the SDK's
    // AkArray::Insert role, as TUnk_B116E0::Insert; out of line at fn_7100B0AB40, called by fn_7100B0A8C0).
    SpatialVisitedObject* fn_7100B0AB40(unsigned int in_uIndex) {
        unsigned int cItems = m_length;
        if (cItems >= m_capacity && !GrowArray()) {
            return 0;
        }
        if (cItems < m_capacity) {
            SpatialVisitedObject* pItem = m_items + in_uIndex;
            if (in_uIndex < m_length) {
                AKPLATFORM::AkMemMove(pItem + 1, pItem, (AkUInt32)(m_length - in_uIndex) * sizeof(SpatialVisitedObject));
            }
            AkPlacementNew(pItem) SpatialVisitedObject;
            ++m_length;
            return m_items + in_uIndex;
        }
        return 0;
    }
    // The item of in_key, inserted with that key when missing; null when the array cannot grow (the SDK's
    // AkSortedKeyArray::Set role, as TUnk_B116E0::Set).
    SpatialVisitedObject* fn_7100B0A8C0(unsigned long long in_key, bool& out_bExists);
};

// Where a SpatialVisitSource is (role name, not the original's; only its position is read).
struct SpatialVisitPoint {
    SpatialVec3d GetPosition() const { return m_position; }

    unsigned char pad_0[0x78];
    SpatialVec3d m_position;  // +0x78 (role unproven; the name is not the original's)
};

// What a SpatialVisitContext visits from (role name, not the original's; fields read by fn_7100B01C40 /
// fn_7100B01E20, nothing else known).
struct SpatialVisitSource {
    unsigned char pad_0[0x20];
    SpatialVisitPoint* m_pPoint;      // +0x20 (role unproven; the name is not the original's)
    unsigned char pad_28[0x10];
    SpatialNodeOwner* m_pRoom;        // +0x38: the owner it is in (role unproven; the name is not the original's)
    unsigned char pad_40[0x18];
    unsigned long long m_listenerID;  // +0x58: handed to fn_7100AFFB40 (role unproven; not the original's name)
};

// What a SpatialVisitContext keeps per shape id (role name, not the original's): the paths found to the shape.
struct SpatialShapePaths {
    unsigned long long m_key;  // the shape's m_id
    TUnk_E604D8 m_paths;
};

// Pointers to SpatialShapePaths sorted by m_key (role name, not the original's; inferred: the SDK's
// AkSortedKeyArray of pointers). The search halves an index range.
struct SpatialShapePathsArray : public SpatialPodArray<SpatialShapePaths*> {
    SpatialShapePaths* Exists(unsigned long long in_key) const {
        int iBase = 0;
        unsigned int uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            int iPivot = iBase + (uNumToSearch >> 1);
            SpatialShapePaths* pPivot = m_items[iPivot];
            if (pPivot->m_key == in_key) {
                return pPivot;
            }
            if (pPivot->m_key < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        return 0;
    }
};

// A length kept per owner id (role name, not the original's): fn_7100B03240 subtracts m_fLength from its budget.
struct SpatialKeyedLength {
    unsigned long long m_key;  // an owner's m_key
    float m_fLength;           // (role unproven; the name is not the original's)
};

// SpatialKeyedLength items sorted by m_key, the block from pool 9 (role name, not the original's; inferred: the
// SDK's AkSortedKeyArray). The search halves an index range.
struct TUnk_AFF5A0 : public SpatialPodArray<SpatialKeyedLength, 9> {
    SpatialKeyedLength* Exists(unsigned long long in_key) const {
        int iBase = 0;
        unsigned int uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            int iPivot = iBase + (uNumToSearch >> 1);
            SpatialKeyedLength* pPivot = m_items + iPivot;
            if (pPivot->m_key == in_key) {
                return pPivot;
            }
            if (pPivot->m_key < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        return 0;
    }
    // The item of in_key, inserted with that key when missing (the SDK's AkSortedKeyArray::Set role; 0x1D8 bytes,
    // not written yet).
    SpatialKeyedLength* fn_7100AFF5A0(unsigned long long in_key, bool& out_bExists);
};

// What fn_7100B03380 collects for fn_7100B02C20 / fn_7100B03240 on their stacks (no table; role name, not the
// original's, named after its first function): room paths and a length per owner the paths lead to.
struct TUnk_AFE2A0 {
    // The length item of the owner in_pPath leads to (its second owner, else in_pOwner), inserted when missing.
    SpatialKeyedLength* fn_7100AFE2A0(const SpatialRoomPath& in_path, SpatialNodeOwner* in_pOwner);
    // The same item, or null when it is missing.
    SpatialKeyedLength* fn_7100AFE2E0(const SpatialRoomPath& in_path, SpatialNodeOwner* in_pOwner);

    SpatialPodArray<SpatialRoomPath, 9> m_paths;  // (the name is not the original's)
    TUnk_AFF5A0 m_lengths;                // +0x10 (the name is not the original's)
};

// What SpatialNodeOwner::fn_7100B01BA0 / fn_7100B01C40 / fn_7100B01E20 fill (role name, not the original's).
struct SpatialVisitContext {
    unsigned char pad_0[0x8];
    SpatialVisitSource* m_pSource;     // +0x8 (the name is not the original's)
    unsigned char pad_10[0x10];
    SpatialVisitedObjects m_visited;   // +0x20: the game objects added so far (the name is not the original's)
    unsigned char pad_30[0x18];
    float m_fDefaultDistance;  // +0x48: the distance to a shape it has no paths for (role unproven; not the original's)
    unsigned char pad_4C[0xC4];
    SpatialShapePathsArray m_shapePaths;  // +0x110 (the name is not the original's)
};

#endif
