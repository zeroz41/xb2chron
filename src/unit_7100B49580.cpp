#include "unit_7100B49580.h"

#include <math.h>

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

// The queue's AddLast, out of line (fn_7100B49BC0; TUnk_E608A0::fn_7100B403A0 appends through it).
template SpatialQueueItem* AkPoolArray<SpatialQueueItem, 9>::AddLast();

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

SpatialTraceScratch::~SpatialTraceScratch() {}

template <typename T, int TPool>
bool AkPoolArrayAligned<T, TPool>::fn_7100B543C0(AkUInt32 in_uGrowBy) {
    AkUInt32 uNewReserve = m_uReserved + in_uGrowBy;
    size_t uNewSize = sizeof(T) * uNewReserve;
    T* pNewItems;
    if (m_pItems) {
        pNewItems = static_cast<T*>(fn_710096C3A0(TPool, m_pItems, uNewSize, 16));
        if (!pNewItems) {
            return false;
        }
    } else {
        size_t cItems = m_uLength;
        pNewItems = static_cast<T*>(fn_710096C380(TPool, uNewSize, 16));
        if (!pNewItems) {
            return false;
        }
        if (m_pItems && m_pItems != pNewItems) {
            for (size_t i = 0; i < cItems; ++i) {
                AkPlacementNew(pNewItems + i) T;
                pNewItems[i] = m_pItems[i];
                m_pItems[i].~T();
            }
            fn_710096C3B0(TPool, m_pItems);
        }
    }
    m_pItems = pNewItems;
    m_uReserved = uNewReserve;
    return true;
}

template <typename T, int TPool>
void AkPoolArrayAligned<T, TPool>::fn_7100B4CEF0(const T& in_rItem) {
    T* pEnd = AddLast();
    if (pEnd) {
        *pEnd = in_rItem;
    }
}

template void AkPoolArrayAligned<TUnk_B4CEF0Item, 9>::fn_7100B4CEF0(const TUnk_B4CEF0Item&);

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

void SpatialCandidateArray::fn_7100B50880() {
    AkUInt32 uLength = m_uLength;
    if (uLength != 0) {
        if (uLength != 1) {
            for (AkUInt32 i = 1; i < uLength; ++i) {
                AkUInt32 j = i;
                do {
                    AkUInt32 uParent = j >> 1;
                    if (m_pItems[j].m_fKey >= m_pItems[uParent].m_fKey)
                        break;
                    fn_7100B58E90(m_pItems[j], m_pItems[uParent]);
                    j = uParent;
                } while (j != 0);
            }
        }
        m_uSortedCount = uLength;
        for (AkUInt32 uEnd = m_uLength - 1; uEnd != 0; --uEnd) {
            fn_7100B58E90(m_pItems[0], m_pItems[uEnd]);
            AkUInt32 uParent = 0;
            for (;;) {
                AkUInt32 uChild = uParent * 2 + 1;
                if (uChild < uEnd - 1) {
                    TUnk_B4D8B0Item* pLeft = m_pItems + uChild;
                    if (pLeft[0].m_fKey >= pLeft[1].m_fKey)
                        uChild = uParent * 2 + 2;
                }
                if (uChild >= uEnd)
                    break;
                TUnk_B4D8B0Item& rParent = m_pItems[uParent];
                TUnk_B4D8B0Item& rChild = m_pItems[uChild];
                if (rParent.m_fKey >= rChild.m_fKey)
                    fn_7100B58E90(rParent, rChild);
                uParent = uChild;
            }
        }
    }
}

void SpatialItemProcessor::fn_7100B509F0(AkUInt32 in_uValue) { m_uMode = in_uValue; }

void SpatialItemProcessor::fn_7100B50A00(bool in_bValue) { m_bOption = in_bValue; }

void SpatialItemProcessor::fn_7100B50A10(AkUInt32 in_uValue) { m_uMaxDistance = in_uValue; }

void SpatialItemProcessor::fn_7100B50A20(AkUInt32 in_uValue) { m_uLimit = in_uValue; }

TUnk_E60BB0* SpatialPathPool::fn_7100B54BE0() {
    SpatialPathBlock* pBlock = m_pFirst;
    while (pBlock && !pBlock->m_pFree) {
        pBlock = pBlock->pNextItem;
    }
    if (!pBlock) {
        void* pMem = fn_710096C370(11, sizeof(SpatialPathBlock));
        if (!pMem) {
            return NULL;
        }
        pBlock = AkPlacementNew(pMem) SpatialPathBlock();
        AddFirst(pBlock);
    }
    SpatialPathFreeItem* pItem = pBlock->m_pFree;
    if (!pItem) {
        return NULL;
    }
    pBlock->m_pFree = pItem->pNextItem;
    pItem->pNextItem = NULL;
    --pBlock->m_uFree;
    return reinterpret_cast<TUnk_E60BB0*>(pItem);
}

SpatialVec3f TUnk_E60BD0::fn_7100B49480() {
    AkReal32 fZ = NextRandom(m_pRandom->m_uFirst) * m_fHeightRange * 4.656613e-10f - 1.0f;
    AkReal32 fAngle = NextRandom(m_pRandom->m_uSecond) * m_fAngleRange * 4.656613e-10f;
    AkReal32 fRadius = sqrtf(1.0f - fZ * fZ);
    AkReal32 fX = cosf(fAngle) * fRadius;
    AkReal32 fY = sinf(fAngle) * fRadius;
    m_pRandom->m_uThird = m_pRandom->m_uFirst ^ m_pRandom->m_uSecond;

    SpatialVec3f dir;
    dir.X = fX * m_axisU.X + fY * m_axisV.X - fZ * m_axisW.X;
    dir.Y = fX * m_axisU.Y + fY * m_axisV.Y - fZ * m_axisW.Y;
    dir.Z = fX * m_axisU.Z + fY * m_axisV.Z - fZ * m_axisW.Z;
    return dir;
}
