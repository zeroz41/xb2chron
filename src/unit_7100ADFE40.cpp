#include "unit_7100ADFE40.h"

SpatialVec3d TUnk_AE00C0::fn_7100AE00C0(SpatialVec3d in_point) const {
    SpatialVec3d center = m_center;
    double dX = in_point.X - center.X;
    double dY = in_point.Y - center.Y;
    double dZ = in_point.Z - center.Z;
    double x = dX * m_axisX.X;
    x += dY * m_axisX.Y;
    x += dZ * m_axisX.Z;
    double cx;
    if (x < -m_fHalfX) {
        cx = -m_fHalfX;
    } else {
        cx = m_fHalfX;
        if (x <= m_fHalfX) {
            cx = x;
        }
    }
    double y = dX * m_axisY.X;
    y += dY * m_axisY.Y;
    y += dZ * m_axisY.Z;
    double cy;
    if (y < -m_fHalfY) {
        cy = -m_fHalfY;
    } else {
        cy = m_fHalfY;
        if (y <= m_fHalfY) {
            cy = y;
        }
    }
    // Z first: this order gives the original's fmadd order on the first axis
    SpatialVec3d closest;
    closest.Z = center.Z + cx * m_axisX.Z;
    closest.Y = center.Y + cx * m_axisX.Y;
    closest.X = center.X + cx * m_axisX.X;
    closest.X += cy * m_axisY.X;
    closest.Y += cy * m_axisY.Y;
    closest.Z += cy * m_axisY.Z;
    return closest;
}

SpatialBox TUnk_E605B8_Item::fn_7100AE0530() const {
    return m_bounds;
}

SpatialPairRecord* SpatialPairStore::fn_7100AE0560(const TUnk_AE0560* in_pKey) {
    TUnk_AE05C0Item* pItem = m_records.FindOne(in_pKey->m_uId);
    return pItem ? &pItem->m_record : NULL;
}

SpatialPairRecord* SpatialPairStore::fn_7100AE05C0(const TUnk_AE0560* in_pKey) {
    AkUInt32 key = in_pKey->m_uId;
    TUnk_AE05C0Item* pItem = m_records.FindOne(key);
    if (pItem) {
        return &pItem->m_record;
    }
    pItem = AkNew(10, TUnk_AE05C0Item());
    if (!pItem) {
        return NULL;
    }
    pItem->m_key = key;
    if (!m_records.Insert(pItem)) {
        AkDelete(10, pItem);
        return NULL;
    }
    return &pItem->m_record;
}

void SpatialPairStore::fn_7100AE0720() {
    for (TUnk_AE3D00<TUnk_AE05C0Item>::IteratorEx it = m_records.BeginEx(); it.pItem != NULL;) {
        TUnk_AE05C0Item* pItem = it.pItem;
        it = m_records.Erase(it);
        AkDelete(10, pItem);
    }
}

void SpatialPairStore::fn_7100AE0840(AkUInt64 in_key) {
    for (TUnk_AE3D00<TUnk_AE05C0Item>::IteratorEx it = m_records.BeginEx(); it.pItem != NULL;) {
        it.pItem->m_record.fn_7100ADF180(in_key);
        if (it.pItem->m_record.IsEmpty()) {
            TUnk_AE05C0Item* pItem = it.pItem;
            it = m_records.Erase(it);
            AkDelete(10, pItem);
        } else {
            ++it;
        }
    }
}

void SpatialItemEntry::fn_7100AE2160() {
    for (TUnk_AE3D00<TUnk_AE1480Item>::IteratorEx it = m_shapeMap.BeginEx(); it.pItem != NULL;) {
        while (it.pItem->m_items.m_uLength != 0) {
            SpatialNodeShape* pShape = (SpatialNodeShape*)it.pItem->m_items.m_pItems[0].m_pOwner;
            pShape->fn_7100AED780(this);
        }
        TUnk_AE1480Item* pItem = it.pItem;
        it = m_shapeMap.Erase(it);
        AkDelete(10, pItem);
    }
    while (m_shapes.m_uLength != 0) {
        m_shapes.m_pItems[0]->fn_7100AED780(this);
    }
    m_shapes.Term();
}

void* TUnk_AE22E0::fn_7100AE22E0(const AkUInt32& in_key, AkUInt32& out_count) {
    TUnk_AE22E0Item* pItem = m_items.FindOne(in_key);
    if (pItem) {
        out_count = pItem->m_count;
        return pItem->m_pData;
    }
    out_count = 0;
    return NULL;
}

AkUInt64 TUnk_AE2330::fn_7100AE2330() {
    SpatialNodeOwner* pOwner = fn_7100ADABB0()->fn_7100B16860(m_ownerKey);
    if (pOwner) {
        return pOwner->fn_7100B01120();
    }
    return ~0ULL;
}

bool SpatialNodeShape::fn_7100AEB7E0() {
    if (m_bOpen) {
        return true;
    }
    for (SpatialNodeOwner** it = m_owners.m_items; it != m_owners.m_items + m_owners.m_length; ++it) {
        if ((*it)->fn_7100B01110()) {
            return true;
        }
    }
    return false;
}

SpatialVec3d SpatialNodeShape::fn_7100AEBC30(const SpatialVec3d& in_point) const {
    const SpatialOrientedBox& box = m_openingBox;
    double dX = in_point.X - box.m_center.X;
    double dY = in_point.Y - box.m_center.Y;
    double dZ = in_point.Z - box.m_center.Z;
    double uX = box.m_axes[0].X;
    double uY = box.m_axes[0].Y;
    double uZ = box.m_axes[0].Z;
    double u = dX * uX;
    u += dY * uY;
    u += dZ * uZ;
    double cu;
    if (u < -box.m_halfExtents.X) {
        cu = -box.m_halfExtents.X;
    } else {
        cu = box.m_halfExtents.X;
        if (u <= box.m_halfExtents.X) {
            cu = u;
        }
    }
    double vX = box.m_axes[1].X;
    double vY = box.m_axes[1].Y;
    double vZ = box.m_axes[1].Z;
    double v = dX * vX;
    v += dY * vY;
    v += dZ * vZ;
    double cv;
    if (v < -box.m_halfExtents.Y) {
        cv = -box.m_halfExtents.Y;
    } else {
        cv = box.m_halfExtents.Y;
        if (v <= box.m_halfExtents.Y) {
            cv = v;
        }
    }
    // Z first: this order gives the original's fmadd order on the first axis
    SpatialVec3d closest;
    closest.Z = box.m_center.Z + cu * uZ;
    closest.Y = box.m_center.Y + cu * uY;
    closest.X = box.m_center.X + cu * uX;
    closest.X += cv * vX;
    closest.Y += cv * vY;
    closest.Z += cv * vZ;
    return closest;
}

bool SpatialNodeShape::fn_7100AEC640(unsigned long long in_key) {
    SpatialNodeOwner* pFound = NULL;
    for (SpatialNodeOwner** it = m_owners.m_items; it != m_owners.m_items + m_owners.m_length; ++it) {
        SpatialNodeOwner* pOwner = *it;
        if (pOwner->m_key == in_key) {
            pFound = pOwner;
            break;
        }
    }
    if (pFound) {
        return true;
    }
    return false;
}

SpatialNodeOwner* SpatialNodeShape::fn_7100AEC6A0(unsigned long long in_rootKey) {
    SpatialNodeOwner* pFirst = GetFirstOwner();
    SpatialNodeOwner* pSecond = GetSecondOwner();
    SpatialNodeOwner* pOther = NULL;
    if (pFirst && pFirst->fn_7100B01120() == in_rootKey) {
        pOther = pSecond;
    } else if (pSecond && pSecond->fn_7100B01120() == in_rootKey) {
        pOther = pFirst;
    }
    return pOther;
}

int SpatialNodeShape::fn_7100AEC9F0(SpatialNodeOwner* in_pOwner) {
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

void SpatialNodeShape::fn_7100AECAA0(SpatialNodeOwner*& out_pFirst, SpatialNodeOwner*& out_pSecond) {
    out_pFirst = GetFirstOwner();
    out_pSecond = GetSecondOwner();
}

SpatialNodeOwner* SpatialNodeShape::fn_7100AECAF0(unsigned long long in_rootKey) {
    SpatialNodeOwner* pFirst = GetFirstOwner();
    SpatialNodeOwner* pSecond = GetSecondOwner();
    SpatialNodeOwner* pOwner = NULL;
    if (pFirst && pFirst->fn_7100B01120() == in_rootKey) {
        pOwner = pFirst;
    } else if (pSecond && pSecond->fn_7100B01120() == in_rootKey) {
        pOwner = pSecond;
    }
    return pOwner;
}

bool SpatialNodeShape::fn_7100AECBA0() {
    if (m_owners.m_length < 2) {
        return false;
    }
    return m_owners.m_items[0]->fn_7100B01120() != m_owners.m_items[1]->fn_7100B01120();
}

bool SpatialNodeShape::fn_7100AECC00(SpatialNodeOwner* in_pOwner) {
    unsigned long long rootKey = in_pOwner->fn_7100B01120();
    for (SpatialNodeOwner** it = m_owners.m_items; it != m_owners.m_items + m_owners.m_length; ++it) {
        if ((*it)->fn_7100B01120() == rootKey) {
            return true;
        }
    }
    return false;
}

bool SpatialNodeShape::fn_7100AED570(const SpatialVec3d& in_a, const SpatialVec3d& in_b) const {
    const SpatialOrientedBox& box = m_openingBox;
    SpatialVec3f toA;
    toA.X = (float)(box.m_center.X - in_a.X);
    toA.Y = (float)(box.m_center.Y - in_a.Y);
    toA.Z = (float)(box.m_center.Z - in_a.Z);
    SpatialVec3f toB;
    toB.X = (float)(box.m_center.X - in_b.X);
    toB.Y = (float)(box.m_center.Y - in_b.Y);
    toB.Z = (float)(box.m_center.Z - in_b.Z);
    float sideA = box.m_axes[2].X * toA.X + box.m_axes[2].Y * toA.Y + box.m_axes[2].Z * toA.Z;
    float sideB = box.m_axes[2].X * toB.X + box.m_axes[2].Y * toB.Y + box.m_axes[2].Z * toB.Z;
    // the compares in this order and `!=` with B first: the original's compare order and eor operands
    bool bBehindA = sideA <= 0.0f;
    bool bFrontB = sideB > 0.0f;
    return bFrontB != bBehindA;
}

bool SpatialNodeShape::fn_7100AED600(SpatialVec3d in_point) const {
    double dX = in_point.X - m_center.X;
    double dY = in_point.Y - m_center.Y;
    double dZ = in_point.Z - m_center.Z;
    float fX = (float)dX;
    float fY = (float)dY;
    float fZ = (float)dZ;
    if (fabsf(m_axes[0].X * fX + m_axes[0].Y * fY + m_axes[0].Z * fZ) > m_halfExtents.X) {
        return false;
    }
    if (fabsf(m_axes[1].X * fX + m_axes[1].Y * fY + m_axes[1].Z * fZ) > m_halfExtents.Y) {
        return false;
    }
    return fabsf(m_axes[2].X * fX + m_axes[2].Y * fY + m_axes[2].Z * fZ) <= m_halfExtents.Z;
}

void SpatialNodeShape::fn_7100AED6A0() {
    m_pathSetA.Reset();
    m_pathSetB.Reset();
}

bool TUnk_E605B8_Item::fn_7100AE3790(const SpatialVec3d& in_point) {
    bool bUnused;
    return fn_7100AE37C0(in_point, bUnused);
}

AKRESULT TUnk_AEDA30::fn_7100AEABD0(SpatialNodeShape* in_pShape, AkUInt32 in_value, SpatialItemEntry* in_pEntry,
                                    const void* in_pSource) {
    m_pTransform = in_pEntry;
    m_pSource = in_pSource;
    AKRESULT res = in_pEntry->fn_7100AE1480(in_pShape, this);
    if (res == AK_Success) {
        for (AkUInt32 i = 0; i < 4; ++i) {
            TUnk_E604B8& edge = m_edges[i];
            edge.fn_7100AF0020(in_pShape->m_id, in_value, i);
            AkUInt64 geometryID = m_pTransform->m_geometryID;
            m_frames[i * 2].m_pEdge = &edge;
            m_frames[i * 2 + 1].m_pEdge = &edge;
            edge.m_geometryID = geometryID;
        }
        AkReal32 fEdgeValue = in_pShape->m_fEdgeValue;
        for (AkUInt32 i = 0; i < 4; ++i) {
            m_edges[i].m_fShapeValue = fEdgeValue;
        }
    } else if (m_pTransform) {
        m_pTransform->fn_7100AE1BC0(in_pShape, this);
        m_pTransform->fn_7100AE1F80(this);
        for (AkUInt32 i = 0; i < 4; ++i) {
            m_edges[i].m_geometryID = 0;
        }
        m_pTransform = NULL;
        m_pSource = NULL;
    }
    return res;
}

void SpatialNodeShape::fn_7100AEB290(const TUnk_AEB290Params& in_params) {
    m_center = in_params.GetPosition();
    SpatialVec3f front = in_params.m_front;
    front.Normalize();
    m_axes[2] = front;
    SpatialVec3f top = in_params.m_top;
    top.Normalize();
    m_axes[1] = top;
    m_axes[0] = m_axes[1].Cross(m_axes[2]);
    m_halfExtents = in_params.m_extent;
    m_bEnabled = in_params.m_bEnabled;
    m_bOpen = true;
    fn_7100AEB370();
}

// fn_7100AE4500: TUnk_AE1480Item's TUnk_AE00C0 array (pool 9), out of line.
template bool AkPoolArray<TUnk_AE00C0, 9>::GrowArray();

// fn_7100AE8A60 / fn_7100AE8C40: sorted key array of 8-byte ~0ULL-initialized keys (pool 9), out of line.
template TUnk_AE8A60Item* AkPoolSortedKeyArray<AkUInt64, TUnk_AE8A60Item, 9>::Set(AkUInt64 in_key, bool& out_bExists);
template bool AkPoolArray<TUnk_AE8A60Item, 9>::GrowArray();

// fn_7100AE9200: the point array fn_7100AE2EA0 grows at +0xD0 (pool 10), out of line.
template bool AkPoolArray<TUnk_AE9200Point, 10>::GrowArray();
