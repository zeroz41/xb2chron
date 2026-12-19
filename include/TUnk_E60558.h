#ifndef TUNK_E60558_H
#define TUNK_E60558_H

#include "source/SpatialAudio/Common/AkGeometrySet.h"
#include "AK/SoundEngine/unit_7100B28E90.h"
#include "unit_71009CF7B0.h"  // g_initSettings

// Wwise (Audiokinetic) spatial-audio code after AkGeometrySet.cpp's unit (0x7100AF71C0..0x7100B0E1C0), with no
// symbols, RTTI or donor: the unit is named after its first table it owns (0x7100E60558). Type names are roles (the
// names are not the original's) and the functions stay fn_<addr>. Inferred (SDK, unproven): the code walks rooms and
// portals (SpatialNodeOwner / SpatialNodeShape) for paths and image sources.

// SpatialPathA, TUnk_E604D8, SpatialPathB and TUnk_E60518 are declared in source/SpatialAudio/Common/AkGeometrySet.h so
// SpatialNodeShape can hold them (its two TUnk_E60518 at +0xA0).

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

// The items of TUnk_E606A0::m_children (TUnk_<destructor>: no table; role unknown, the name is not the original's).
// fn_7100ADCB20 (AkSink.cpp's unit) is its destructor: it terms both arrays, empties the paths, terms the slot, then
// the members' destructors run. At least 0x110 bytes. Defined here, after TUnk_E604D8, which it holds.
class TUnk_ADCB20 {
public:
    ~TUnk_ADCB20();

    // Empties m_second and resets the paths before a trace (inline in TUnk_E609D8's and TUnk_E60A40's slot 2, which
    // load the item once for both; the name is not the original's).
    void ResetPaths() {
        m_second.RemoveAll();
        m_shapePaths.Reset();
    }

    // +0x0: the shape the paths lead to (the tasks' slot 3 look it up with SpatialManager::fn_7100B16820)
    AkUInt64 m_key;
    // +0x8: the paths to that shape (as SpatialShapePaths::m_paths; its array at +0x38 is the destructor's first term)
    TUnk_E604D8 m_shapePaths;
    AkPoolArray<AkUInt64, 9> m_second;  // +0x48: item type unknown
    SpatialPathPoolRef m_poolRef;       // +0x58
    SpatialPathSet m_paths;             // +0x60
    SpatialTaskSlot m_slot;             // +0x100
    AkUInt8 pad_110[0x4];
    // +0x114: how far the paths reach past the shape (SpatialItemProcessor::fn_7100B4F250 adds it to the shape's
    // extent; fn_7100B3FB20 drops the paths when the emitter is at least this far) (role unproven; not the original's)
    AkReal32 m_fRange;
    // +0x118: m_fRange as of the last trace (TUnk_E609D8's / TUnk_E60A40's slot 2 copy it after tracing) (role
    // unproven; not the original's)
    AkReal32 m_fTracedRange;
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

// Scoped reference holder for TUnk_A70410 (role name, not the original's).
struct SpatialGameObjRef {
    TUnk_A70410* m_pObj;
    SpatialGameObjRef(TUnk_A70410* in_pObj) : m_pObj(in_pObj) {}
    ~SpatialGameObjRef() {
        if (m_pObj) {
            m_pObj->release();
        }
    }
};

#endif
