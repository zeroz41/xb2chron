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

#endif
