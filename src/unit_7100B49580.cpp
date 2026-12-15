#include "unit_7100B49580.h"

#include "AK/SoundEngine/unit_7100B28E90.h"
#include "unit_71009F6DB0.h"

AkUInt32 TUnk_E60BB0::fn_7100B49580() {
    if (m_uHash != 0)
        return m_uHash;

    SpatialFnvHash32 hash;
    for (SpatialPathNode* it = m_nodes.Begin(); it != m_nodes.End(); ++it) {
        AkUInt32 uId = it->m_pEdge ? it->m_pEdge->m_hash.Get() : it->m_pSurface->m_pPlane->m_uId;
        hash.Compute(&uId, sizeof(uId));
        AkUInt64 uKey = *it->m_pKey;
        hash.Compute(&uKey, sizeof(uKey));
    }
    if (m_nodes.Length() != 0 && !m_nodes.Last().m_pEdge) {
        bool bKind = m_nodes.Last().m_eKind == 1;
        hash.Compute(&bKind, sizeof(bKind));
    }
    m_uHash = hash.Get();
    return m_uHash;
}

bool SpatialPathNode::fn_7100B49800(const SpatialVec3f& in_from, const SpatialVec3f& in_to,
                                    const SpatialVec3f& in_point, SpatialVec3f& out_point) const {
    if (m_pSurface) {
        const TUnk_B49800* pPlane = m_pSurface->m_pPlane;
        SpatialVec3f normal = pPlane->m_normal;
        SpatialVec3f toPlane = normal * pPlane->m_fDist - in_point;
        AkReal32 fDot = normal.Dot(toPlane);
        out_point = normal * (fDot + fDot) + in_point;
        return true;
    }
    return m_pEdge->fn_7100AEFDD0(in_to, in_from, out_point);
}

SpatialTraceScratch::~SpatialTraceScratch() {}

bool SpatialPathSet::fn_7100B49870() {
    AkInt32 iHold = m_iHold;
    if (iHold > 0)
        m_iHold = iHold - 1;
    return iHold > 0;
}

bool SpatialPathSet::fn_7100B49890() { return m_iHold > 0; }

AkReal32 SpatialPathSet::fn_7100B498A0() {
    if (m_uRays == 0)
        return 1.0f;
    return (AkReal32)m_uHits / (AkReal32)m_uRays;
}

SpatialItemProcessor::SpatialItemProcessor(AkUInt32 in_uValue, AkUInt32 in_uFirst, AkUInt32 in_uSecond,
                                           SpatialItemB8* in_pData, AkReal32 in_fFirst, AkReal32 in_fSecond,
                                           AkReal32 in_fThird)
    : m_pData(in_pData),
      m_uOrderA(in_uFirst < 4 ? in_uFirst : 4),
      m_uOrderB(in_uSecond < 8 ? in_uSecond : 8),
      m_uLimit(g_spatialSettings.m_uDefaultLimit < 31 ? g_spatialSettings.m_uDefaultLimit : 31),
      m_uMaxDistance(100000),
      m_fLength(in_fFirst),
      m_uId(in_uValue),
      m_uMode(0),
      m_bOption(false),
      m_fRadius(in_fSecond),
      m_fSpread(in_fThird),
      m_uFound(0) {}

SpatialItemProcessor::~SpatialItemProcessor() {}

void SpatialItemProcessor::fn_7100B509F0(AkUInt32 in_uValue) { m_uMode = in_uValue; }

void SpatialItemProcessor::fn_7100B50A00(bool in_bValue) { m_bOption = in_bValue; }

void SpatialItemProcessor::fn_7100B50A10(AkUInt32 in_uValue) { m_uMaxDistance = in_uValue; }

void SpatialItemProcessor::fn_7100B50A20(AkUInt32 in_uValue) { m_uLimit = in_uValue; }

SpatialQueueItem::~SpatialQueueItem() {
    if (m_pSource)
        m_pSource->release();
}

void SpatialQueueItem::operator=(const SpatialQueueItem& in_rOther) {
    m_path.fn_7100B49F20(in_rOther.m_path.m_pPath, true);
    m_fKey = in_rOther.m_fKey;
    if (m_pSource)
        m_pSource->release();
    m_pSource = in_rOther.m_pSource;
    if (m_pSource)
        m_pSource->addRef();
    m_uValue = in_rOther.m_uValue;
}

AkReal32 SpatialItemProcessor::fn_7100B4DBA0(TUnk_E606A0* in_pComp, TUnk_E60B78* in_pSampler) {
    // Copied field by field (the original moves the doubles through d registers, not as a block).
    SpatialVec3d from;
    from.X = in_pComp->m_position.X;
    from.Y = in_pComp->m_position.Y;
    from.Z = in_pComp->m_position.Z;
    fn_7100B4DC40(from, &in_pComp->m_paths, in_pComp->fn_7100B3D790(), m_uId, in_pSampler, true);
    if (m_uFound)
        in_pComp->m_paths.m_iHold = 3;
    return 0.0f;
}

SpatialQueueItem* SpatialItemQueue::fn_7100B49DA0() {
    if (m_items.m_uLength == 0)
        return 0;
    AkUInt32 uSize = m_uHeapSize;
    if (uSize >= 2 && uSize <= m_items.m_uLength) {
        SwapItems(m_items.m_pItems[0], m_items.m_pItems[uSize - 1]);
        AkUInt32 uParent = 0;
        for (;;) {
            AkUInt32 uChild = uParent * 2 + 1;
            if (uChild < uSize - 2) {
                SpatialQueueItem* pLeft = m_items.m_pItems + uChild;
                if (pLeft[0].m_fKey >= pLeft[1].m_fKey)
                    uChild = uParent * 2 + 2;
            }
            if (uChild >= uSize - 1)
                break;
            SpatialQueueItem& rParent = m_items.m_pItems[uParent];
            SpatialQueueItem& rChild = m_items.m_pItems[uChild];
            if (rParent.m_fKey >= rChild.m_fKey)
                SwapItems(rParent, rChild);
            uParent = uChild;
        }
        --m_uHeapSize;
        return &m_items.m_pItems[m_uHeapSize];
    }
    if (uSize == 1) {
        m_uHeapSize = 0;
        return m_items.m_pItems;
    }
    return 0;
}
