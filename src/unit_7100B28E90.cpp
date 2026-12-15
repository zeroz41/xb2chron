// Wwise (Audiokinetic) 2024.1 spatial audio (unit_7100B28E90). No symbols, RTTI or donor: names are placeholders.
#include "AK/SoundEngine/unit_7100B28E90.h"
#include "source/SpatialAudio/Common/AkGeometrySet.h"
#include "unit_7100A06DD0.h"  // fn_7100A06F20
#include "unit_7100AD42F0.h"

TUnk_B28E90::TUnk_B28E90() {
    m_orientation[0] = 0.0f;
    m_orientation[1] = 0.0f;
    m_orientation[2] = 0.0f;
    m_orientation[3] = 1.0f;
    m_axes[0].X = 0.0f;
    m_axes[0].Y = 0.0f;
    m_axes[0].Z = 1.0f;
    m_axes[1].X = 0.0f;
    m_axes[1].Y = 1.0f;
    m_axes[1].Z = 0.0f;
    m_axes[2].X = 1.0f;
    m_axes[2].Y = 0.0f;
    m_axes[2].Z = 0.0f;
    m_fValue = -1.0f;
}

const SpatialSurface* TUnk_B29510::fn_7100B29510() const {
    if (m_pGeometry) {
        return m_pGeometry->fn_7100B1F1B0(this);
    }
    return &g_spatialDefaultSurface;
}

AkUInt16 TUnk_B29510::fn_7100B29530() const {
    if (m_pGeometry) {
        return m_pGeometry->fn_7100B1F200(this);
    }
    return 0xFFFF;
}

void TUnk_B2A600::fn_7100B2A520(TUnk_E60678* in_pOwner) {
    fn_7100A06F20(m_uKey, in_pOwner->m_pGameObj->m_id, 3, 0, 0xAB, 0, 0, false);
    if (in_pOwner->m_pGameObj->m_pTracker) {
        in_pOwner->m_pGameObj->m_pTracker->fn_7100A743E0(m_uKey);
    }
    m_items.Term();
}

TUnk_B2A600::~TUnk_B2A600() {
    if (m_pBlock) {
        fn_710096C3B0(9, m_pBlock);
    }
    m_pBlock = 0;
    m_uBlockCount = 0;
}
