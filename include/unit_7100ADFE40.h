#ifndef UNIT_7100ADFE40_H
#define UNIT_7100ADFE40_H

#include "source/SpatialAudio/Common/AkGeometrySet.h"
#include "unit_7100B49580.h"  // TUnk_E60BB0 (SpatialPathSet::Reset)
#include "unit_7100AD42F0.h"  // SpatialPairStore

// Wwise (Audiokinetic) spatial-audio code between unit_7100ADA550 and TUnk_E604B8.cpp, with no symbols, RTTI or
// donor: the SpatialNodeShape queries (fn_7100AEC640..fn_7100AECC90), the 0x7100E60618 box tree's out-of-line
// members and other spatial helpers. Type names are roles (the names are not the original's) and the functions stay
// fn_<addr>.

// An object that names its SpatialNodeOwner by key at +0xA0 (fn_7100B1E650, AkGeometrySet.cpp's unit, compares the
// owner's root id with its own and reads +0x8 / +0x10 of it; no table, role unknown). Named after the function; the
// names are not the original's.
class TUnk_AE2330 {
public:
    // The root id (SpatialNodeOwner::fn_7100B01120) of the manager's owner keyed m_ownerKey, ~0 when there is none.
    AkUInt64 fn_7100AE2330();

private:
    AkUInt8 pad_0[0xA0];
    AkUInt64 m_ownerKey;  // +0xA0: a SpatialNodeOwner's m_key (role unproven)
};

// A point of the array fn_7100AE2EA0 fills at +0xD0 of its object (0x18 bytes: three doubles it stores together;
// built as three zeros when fn_7100AE9200 grows the array, unlike SpatialVec3d members, which constructors leave
// alone: TUnk_E606A0::m_position). Named after that function; the names are not the original's.
struct TUnk_AE9200Point {
    TUnk_AE9200Point() : X(0.0), Y(0.0), Z(0.0) {}

    double X;
    double Y;
    double Z;
};

// An item of TUnk_AE22E0's id table (0x20 bytes): a pointer and a count stored for an id, the next item before the id
// (fn_7100AE22E0 reads them). The names are not the original's.
struct TUnk_AE22E0Item {
    void* m_pData;                 // +0x0: what fn_7100AE22E0 returns (type unknown)
    AkUInt32 m_count;              // +0x8: stored to its out-param
    TUnk_AE22E0Item* pNextItem;    // +0x10
    AkUInt32 m_key;                // +0x18
};
// An object holding, at +0x78, a hash list of TUnk_AE22E0Item by 32-bit id (fn_7100AF4300 passes its +0x1C0, the
// callers in unit_7100B49580 / unit_7100B599E0 other ones; class unknown). Named after the function; the names are not
// the original's.
class TUnk_AE22E0 {
public:
    // The data and count stored for in_key, null and 0 when there are none.
    void* fn_7100AE22E0(const AkUInt32& in_key, AkUInt32& out_count);

private:
    AkUInt8 pad_0[0x78];
    TUnk_AE3D00<TUnk_AE22E0Item> m_items;  // +0x78
};

// An item of the sorted key arrays (0x7100AE8A60 Set, 0x7100AE8C40 GrowArray; pool 9) in unit_7100ADFE40: 8-byte key
// initialized to ~0ULL when constructed (observed in fn_7100AE8C40 / fn_7100AE8A60). Named after Set; the names are
// not the original's.
struct TUnk_AE8A60Item {
    TUnk_AE8A60Item() : m_uKey(~0ULL) {}
    AkUInt64 GetKey() const { return m_uKey; }

    AkUInt64 m_uKey;
};

#endif
