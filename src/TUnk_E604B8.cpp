// Wwise (Audiokinetic) spatial-audio file between unit_7100ADFE40 and TUnk_E60558.cpp, with no symbols, RTTI or
// donor: SpatialNodeShape members (its sides, the linked shape ids, the seen object ids) and further spatial helpers;
// TUnk_E604B8's table (0x7100E604B8) is this unit's .data, its inline destructors come with the side constructor
// fn_7100AEDA30. Type names are roles (the names are not the original's) and the functions stay
// fn_<addr>.

#include "source/SpatialAudio/Common/AkGeometrySet.h"
#include "unit_7100AD42F0.h"  // TUnk_AE3D00
#include "unit_7100B49580.h"  // TUnk_AEF020
#include <float.h>

// Not identical: 2 words (the last edge's three zero stp pairs come out in ascending order, the original's descend;
// member forms, body assignments and separate edge members give the same code). Kept as the only function of this
// unit that constructs a TUnk_E604B8, so the one that emits its table and inline destructors (both identical).
TUnk_AEDA30::TUnk_AEDA30() : m_pTransform(0), m_pSource(0), m_halfWidth(0.0f), m_halfHeight(0.0f) {
    for (int i = 0; i < 4; ++i) {
        m_edges[i].m_bFixedId = true;
    }
}

TUnk_AEE500* SpatialNodeShape::fn_7100AEE500(unsigned int in_uSide) {
    return &m_sideItems[in_uSide];
}

AkUInt64* SpatialNodeShape::fn_7100AEE510(AkUInt64 in_id) {
    bool bExists;
    return m_linkedIDs.fn_7100AEECA0(in_id, bExists);
}

void SpatialNodeShape::fn_7100AEE540(AkUInt64 in_id) {
    SpatialPodArray<AkUInt64, 9>::Iterator it = m_linkedIDs.FindEx(in_id);
    if (it != m_linkedIDs.End()) {
        m_linkedIDs.Erase(it);
    }
}

SpatialPodArray<AkUInt64, 9>* SpatialNodeShape::fn_7100AEE5E0() {
    return &m_linkedIDs;
}

void SpatialNodeShape::fn_7100AEE5F0() {
    m_linkedIDs.RemoveAll();
}

TUnk_AEF020* SpatialNodeShape::fn_7100AEE600(AkUInt64 in_id) {
    bool bExists;
    return m_seenIDs.Set(in_id, bExists);
}

AkPoolSortedKeyArray<AkUInt64, TUnk_AEF020, 9>* SpatialNodeShape::fn_7100AEE630() {
    return &m_seenIDs;
}

void SpatialNodeShape::fn_7100AEE640() {
    m_seenIDs.RemoveAll();
}

void SpatialNodeShape::fn_7100AEE650() {
    SpatialNodeOwner* pFirst = GetFirstOwner();
    SpatialNodeOwner* pSecond = GetSecondOwner();
    if (pFirst) {
        pFirst->fn_7100B09120();
    }
    if (pSecond) {
        pSecond->fn_7100B09120();
    }
}

bool SpatialNodeShape::fn_7100AEEC30(const TUnk_B29510* in_pItem, AkUInt32& out_uSide) const {
    if (m_sideA.m_pSource == in_pItem->m_pSource) {
        out_uSide = 0;
        return true;
    }
    if (m_sideB.m_pSource == in_pItem->m_pSource) {
        out_uSide = 1;
        return true;
    }
    return false;
}

// fn_7100AEE2F0 (not written yet) starts a shape side's task through SpatialTaskSlot::fn_7100ADB1E0: the instance
// (fn_7100AEE3C0) is spelled out here until its caller is.
template bool SpatialTaskSlot::fn_7100ADB1E0<TUnk_E60B10>(SpatialManager* in_pManager, const AkUInt64& in_shapeID,
                                                          const AkUInt32& in_uSide, const AkUInt32& in_uFirst,
                                                          const AkUInt32& in_uSecond);

void TUnk_E604B8::fn_7100AEF610() {
    if (!m_bFixedId) {
        SpatialFnvHash32 hash;
        hash.Compute(&m_start, sizeof(m_start));
        hash.Compute(&m_direction, sizeof(m_direction));
        hash.Compute(&m_fLength, sizeof(m_fLength));
        hash.Compute(&m_normalA, sizeof(m_normalA));
        m_hash.m_uHash = hash.Compute(&m_normalB, sizeof(m_normalB));
    }
}

void TUnk_E604B8::fn_7100AF0020(AkUInt64 in_key, AkUInt32 in_value, AkUInt32 in_index) {
    SpatialFnvHash32 hash;
    hash.Compute(&in_key, sizeof(in_key));
    hash.Compute(&in_value, sizeof(in_value));
    m_hash.m_uHash = hash.Compute(&in_index, sizeof(in_index));
}

AkUInt32 TUnk_E604B8::fn_7100AF00F0(const AkUInt64& in_key) const {
    SpatialFnvHash32 hash;
    AkUInt32 id = m_hash.Get();
    hash.Compute(&id, sizeof(id));
    AkUInt64 key = in_key;
    return hash.Compute(&key, sizeof(key));
}

AkUInt64 TUnk_E604B8::fn_7100AF02B0(const AkUInt64& in_key, AkUInt8 in_flag) const {
    SpatialFnvHash64 hash;
    hash.Compute(&in_flag, sizeof(in_flag));
    // hashed from copies: the original reads the key and the id with one load each, after the flag's step
    AkUInt64 key = in_key;
    hash.Compute(&key, sizeof(key));
    AkUInt32 id = m_hash.Get();
    return hash.Compute(&id, sizeof(id));
}

// fn_7100AF0CB0 calls the hash list's Insert out of line; the instance lives here (fn_7100AF38B0).
template bool TUnk_AE3D00<TUnk_AF36C0>::Insert(TUnk_AF36C0* in_pItem);
