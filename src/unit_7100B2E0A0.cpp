#include "unit_7100B2E0A0.h"

// Wwise (Audiokinetic) 2024.1 spatial audio: geometry helpers (unit_7100B2E0A0). No symbols, RTTI or donor: names
// are placeholders.

bool fn_7100B34120(const SpatialVec3f& in_rAxis, const SpatialVec3f& in_rVertexA, const SpatialVec3f& in_rVertexB,
                   const SpatialVec3f& in_rVertexC, const SpatialVec3f& in_rHalf) {
    float fProj0 = in_rAxis.Dot(in_rVertexA);
    float fProj1 = in_rAxis.Dot(in_rVertexB);
    float fProj2 = in_rAxis.Dot(in_rVertexC);
    float fAbsX = fabsf(in_rAxis.X);
    float fAbsY = fabsf(in_rAxis.Y);
    float fAbsZ = fabsf(in_rAxis.Z);
    float fMin = fminf(fProj0, fminf(fProj1, fProj2));
    float fMax = fmaxf(fProj0, fmaxf(fProj1, fProj2));
    // The box radius on the axis (the original takes it after the extremes).
    float fRadius = fAbsX * in_rHalf.X + fAbsY * in_rHalf.Y + fAbsZ * in_rHalf.Z;
    bool bBelow = fMin <= fRadius;
    bool bAbove = fMax >= -fRadius;
    return bBelow && bAbove;
}

void TUnk_B35500::fn_7100B35500() {
    m_items.m_items = 0;
    m_items.m_length = 0;
    m_items.m_capacity = 0;
    m_pLinks[0] = 0;
    m_pLinks[1] = 0;
    m_pOwner = 0;
}

void TUnk_B35500::fn_7100B35510(TUnk_B1D680* in_pOwner) {
    m_pOwner = in_pOwner;
    fn_7100B35520();
}

void TUnk_B35500::fn_7100B35A60() {
    m_items.term();
}
