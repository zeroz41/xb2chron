// Wwise (Audiokinetic) spatial-audio file with no symbols or donor: the structors of TUnk_B36E50 and TUnk_B36EE0 (type
// names are roles, not the original's). Not yet written: fn_7100B36F80 (TUnk_B36F80's destructor, wip: 5 instructions
// apart) and fn_7100B370A0.
#include "unit_7100AD42F0.h"  // TUnk_B36E50, TUnk_B36EE0

TUnk_B36E50::TUnk_B36E50() : m_direction(), m_origin(), m_fLength(0), m_bFirst(false), m_bSecond(false) {}

TUnk_B36E50::TUnk_B36E50(const SpatialVec3d& in_origin, const SpatialVec3d& in_direction)
    : m_direction(in_direction), m_origin(in_origin), m_fLength(0), m_bFirst(true), m_bSecond(false) {}

TUnk_B36EE0::TUnk_B36EE0() : m_uOwnerKey((AkUInt64)-1), m_pEntry(0), m_bSet(false) {}

TUnk_B36EE0::~TUnk_B36EE0() { m_entries.Term(); }
