#include "TUnk_E60558.h"

#include "unit_710096A780.h"
#include "unit_7100AD42F0.h"
#include "unit_71009D4A80.h"

#include <math.h>

void SpatialOwnerEntries::fn_7100B00140() {
    for (SpatialOwnerEntry** it = m_entries.m_items; it != m_entries.m_items + m_entries.m_length; ++it) {
        SpatialOwnerEntry* pEntry = *it;
        if (pEntry) {
            pEntry->m_paths.m_paths.term();
            pEntry->m_task.fn_7100B3E0C0();
            fn_710096C3B0(11, pEntry);
        }
    }
    m_entries.term();
}

bool SpatialNodeOwner::fn_7100B01110() {
    return m_bActive;
}

unsigned long long SpatialNodeOwner::fn_7100B01120() {
    return m_node.fn_7100B106A0();
}

SpatialNodeShape* SpatialNodeOwner::fn_7100B044A0(unsigned long long in_id) {
    SpatialPodArray<SpatialNodeShape*, 9>* pShapes = m_node.fn_7100B106C0()->fn_7100B107F0();
    for (SpatialNodeShape** it = pShapes->m_items; it != pShapes->m_items + pShapes->m_length; ++it) {
        if ((*it)->m_id == in_id) {
            return *it;
        }
    }
    return 0;
}

bool SpatialNodeOwner::fn_7100B04520(unsigned long long in_key) {
    bool bFound = false;
    m_node.fn_7100B106C0()->fn_7100B04560(bFound, in_key);
    return bFound;
}

void SpatialGraphNode::fn_7100B04560(bool& io_bFound, const unsigned long long& in_key) {
    // its own key does not count: only owners its shapes join it to (the conditional keeps the two false paths apart)
    io_bFound |= m_owner->m_key == in_key ? false : m_owner->IsJoinedTo(in_key);
    for (SpatialGraphNode** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        (*it)->fn_7100B04560(io_bFound, in_key);
    }
}

float SpatialNodeOwner::fn_7100B08850() {
    float fSpan = 0.0f;
    if (SpatialGraphNode* pParent = m_node.fn_7100B10700()) {
        if (SpatialNodeOwner* pOwner = pParent->fn_7100B107E0()) {
            fSpan = fmaxf(pOwner->m_fSpan, 0.0f);
        }
    }
    m_node.fn_7100B088C0(fSpan);
    return fSpan;
}

float SpatialNodeOwner::fn_7100B07A60(unsigned long long in_key) {
    SpatialNodeOwner* path[8];
    unsigned int uCount = 0;
    m_node.fn_7100B10990(in_key, path, uCount);
    float fMax = 0.0f;
    if (uCount < 2) {
        return fMax;
    }
    for (unsigned int i = 0; i < uCount - 1; i++) {
        const SpatialGraphNode* pParent = path[i]->m_node.fn_7100B10710();
        SpatialNodeOwner* pParentOwner = pParent ? pParent->fn_7100B107E0() : 0;
        SpatialNodeOwner* pChild = pParentOwner == path[i + 1] ? path[i] : path[i + 1];
        fMax = fmaxf(fMax, pChild->m_fPriority);
    }
    return fMax;
}

// fn_7100B08940 (not written yet) starts its owner entries' tasks through SpatialTaskSlot::fn_7100ADB1E0: the
// instance (fn_7100B08B30) is spelled out here until its caller is.
template bool SpatialTaskSlot::fn_7100ADB1E0<TUnk_E60AA8>(SpatialManager* in_pManager, const SpatialShapeIDs& in_ids,
                                                          const AkUInt64& in_ownerKey, TUnk_E604D8* const& in_pPaths,
                                                          TUnk_AEE500* const& in_pSideItem);

void SpatialNodeOwner::fn_7100B08D80(unsigned long long in_shapeID) {
    for (SpatialOwnerEntry** it = m_entries.m_entries.m_items;
         it != m_entries.m_entries.m_items + m_entries.m_entries.m_length; ++it) {
        if ((*it)->m_firstID == in_shapeID || (*it)->m_secondID == in_shapeID) {
            (*it)->m_bDirty = true;
        }
    }
}

void SpatialGraphNode::fn_7100B088C0(float& io_fSpan) {
    float fSpan = m_owner->m_fSpan;
    io_fSpan = fmaxf(io_fSpan, fSpan);
    for (SpatialGraphNode** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        (*it)->fn_7100B088C0(io_fSpan);
    }
}

void SpatialNodeOwner::fn_7100B09120() {
    // The original reaches the root through the const getter (fn_7100B106E0), then marks it dirty.
    const_cast<SpatialGraphNode*>(m_node.fn_7100B106E0())->fn_7100B10E60();
}

void SpatialGraphNode::fn_7100B09140(SpatialTreeValue in_value) {
    m_owner->m_treeValue = in_value;
    for (SpatialGraphNode** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        (*it)->fn_7100B09140(in_value);
    }
}

void SpatialNodeOwner::fn_7100B01BA0(SpatialVisitContext* io_pCtx) {
    if (!fn_7100B01C40(io_pCtx)) {
        return;
    }
    m_node.fn_7100B106E0()->fn_7100B01DA0(io_pCtx, this);
    SpatialRoomPath* pPath = fn_7100B01E20(io_pCtx, 0, true);
    if (pPath) {
        for (unsigned int i = 0; i < pPath->m_uCount; ++i) {
            pPath->m_owners[i]->m_node.fn_7100B106E0()->fn_7100B020A0(io_pCtx);
        }
    }
}

void SpatialGraphNode::fn_7100B01DA0(SpatialVisitContext* io_pCtx, const SpatialNodeOwner* in_pSkip) const {
    if (m_owner != in_pSkip) {
        m_owner->fn_7100B01C40(io_pCtx);
    }
    for (SpatialGraphNode** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        (*it)->fn_7100B01DA0(io_pCtx, in_pSkip);
    }
}

void SpatialGraphNode::fn_7100B020A0(SpatialVisitContext* io_pCtx) const {
    m_owner->fn_7100B01C40(io_pCtx);
    for (SpatialGraphNode** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        (*it)->fn_7100B020A0(io_pCtx);
    }
}

unsigned int TUnk_E604D8::fn_7100AFE940() {
    return m_paths.m_length;
}

void TUnk_E604D8::fn_7100AFE950() {
    m_paths.m_length = 0;
}

SpatialPathA* TUnk_E604D8::fn_7100AFB780() {
    return m_paths.m_items;
}

void TUnk_E604D8::fn_7100AFB790() {
    if (m_paths.m_length > 1) {
        AKPLATFORM::AkMemMove(m_paths.m_items, m_paths.m_items + 1, (m_paths.m_length - 1) * sizeof(SpatialPathA));
    }
    m_paths.m_length--;
}

unsigned int TUnk_E60518::fn_7100AFEA70() {
    return m_paths.m_length;
}

void TUnk_E60518::fn_7100AFEA80() {
    SpatialPathB* pEnd = m_paths.m_items + m_paths.m_length;
    for (SpatialPathB* it = m_paths.m_items; it != pEnd; ++it) {
        it->~SpatialPathB();
    }
    m_paths.m_length = 0;
}

SpatialPathB* TUnk_E60518::fn_7100AFAF10() {
    return m_paths.m_items;
}

void TUnk_E60518::fn_7100AFAF20() {
    SpatialPathB* pItemLast = m_paths.m_items + m_paths.m_length - 1;
    for (SpatialPathB* pItem = m_paths.m_items; pItem < pItemLast; pItem++) {
        pItem->fn_7100AFF050(pItem[1]);
    }
    pItemLast->~SpatialPathB();
    m_paths.m_length--;
}


void SpatialPathB::fn_7100AFF050(SpatialPathB& in_other) {
    static_cast<SpatialPathA&>(*this) = in_other;
    for (int i = 0; i < 8; ++i) {
        m_fPointValues[i] = in_other.m_fPointValues[i];
        m_firstKeys[i] = in_other.m_firstKeys[i];
        m_secondKeys[i] = in_other.m_secondKeys[i];
    }
    m_ends = in_other.m_ends;
    m_fWeight = in_other.m_fWeight;
    m_uFirstKeyCount = in_other.m_uFirstKeyCount;
    m_uOrder = in_other.m_uOrder;
    m_array.Transfer(in_other.m_array);
}


bool TUnk_E604D8::fn_7100AF84E0(const SpatialVec3d& in_to, const SpatialVec3d& in_from, float in_fFirst,
                                float in_fSecond) {
    SpatialPathA* pPath = m_bDirect ? fn_7100AFB780() : fn_7100AFB4A0();
    if (pPath) {
        pPath->m_uPointCount = 0;
        pPath->m_to = in_to;
        pPath->m_from = in_from;
        pPath->m_fFirstValue = in_fFirst;
        pPath->m_fSecondValue = in_fSecond;
        pPath->m_uState = 0;
        pPath->m_fLimit = 100.0f;
        m_bDirect = true;
        m_bDirectChanged = false;
    }
    return pPath != 0;
}

void TUnk_E604D8::fn_7100AF8590() {
    if (m_bDirect) {
        fn_7100AFB790();
        m_bDirect = false;
    }
}

unsigned long long SpatialPathB::fn_7100AF8800() const {
    for (unsigned int i = 0; i < m_uPointCount; i++) {
        if (m_secondKeys[i] != (unsigned long long)-1) {
            return m_secondKeys[i];
        }
    }
    return (unsigned long long)-1;
}

// Forced form: the original's loop counts up from the last point with no lower bound (an unsigned i >= 0 test,
// always true), so it has no exit but a key that is not -1.
unsigned long long SpatialPathB::fn_7100AF8840() const {
    for (unsigned int i = m_uPointCount - 1; i >= 0; i++) {
        if (m_secondKeys[i] != (unsigned long long)-1) {
            return m_secondKeys[i];
        }
    }
    return (unsigned long long)-1;
}

void TUnk_E60518::fn_7100AFA120() {
    if (m_bDirect) {
        m_paths.fn_7100AFA1E0(1);
        return;
    }
    SpatialPathB* pEnd = m_paths.m_items + m_paths.m_length;
    for (SpatialPathB* it = m_paths.m_items; it != pEnd; ++it) {
        it->~SpatialPathB();
    }
    m_paths.m_length = 0;
}

// cr1 experiment: natural form (needs nnan: fminnm in the remainder loop).
SpatialPathA* TUnk_E604D8::fn_7100AFB1E0() {
    SpatialPathA* pBest = 0;
    float fBest = 3.40282347e+38f;
    for (SpatialPathA* it = m_paths.m_items; it != m_paths.m_items + m_paths.m_length; ++it) {
        float f = it->m_fLength;
        if (f < fBest) {
            fBest = f;
            pBest = it;
        }
    }
    return pBest;
}

SpatialRoomPath* SpatialNodeOwner::fn_7100B01E20(SpatialVisitContext* io_pCtx, bool in_bAll, bool in_bFromRoot) {
    SpatialPodArray<SpatialNodeShape*, 9>* pShapes;
    if (in_bFromRoot) {
        if (io_pCtx->m_pSource->m_pRoom->m_key == m_node.fn_7100B106A0()) {
            return 0;
        }
        pShapes = m_node.fn_7100B106C0()->fn_7100B107F0();
    } else {
        pShapes = &m_shapes;
    }
    float fBest = 3.40282347e+38f;
    float fBestAll = 3.40282347e+38f;
    SpatialRoomPath* pBest = 0;
    SpatialRoomPath* pBestAll = 0;
    for (SpatialNodeShape** it = pShapes->m_items; it != pShapes->m_items + pShapes->m_length; ++it) {
        SpatialNodeShape* pShape = *it;
        for (SpatialRoomPath* pPath = pShape->m_paths.m_items; pPath != pShape->m_paths.m_items + pShape->m_paths.m_length;
             ++pPath) {
            if (pPath->m_owners[pPath->m_uCount - 1]->m_node.fn_7100B106A0() == m_node.fn_7100B106A0()) {
                continue;
            }
            if (!in_bAll && !pPath->fn_7100AFBA00()) {
                continue;
            }
            SpatialNodeShape* pFirst = pPath->m_shapes[0];
            SpatialShapePaths* pEntry = io_pCtx->m_shapePaths.Exists(pFirst->m_id);
            float fDistance;
            SpatialPathA* pShortest;
            if (pEntry && pEntry->m_paths.m_bDirect) {
                SpatialVec3d point = pFirst->fn_7100AEBC30(io_pCtx->m_pSource->m_pPoint->GetPosition());
                SpatialVec3d from = io_pCtx->m_pSource->m_pPoint->GetPosition();
                double dX = point.X - from.X;
                double dY = point.Y - from.Y;
                double dZ = point.Z - from.Z;
                fDistance = (float)sqrt(dX * dX + dY * dY + dZ * dZ);
            } else if (pEntry && (pShortest = pEntry->m_paths.fn_7100AFB1E0()) != 0) {
                fDistance = pShortest->m_fLength;
            } else {
                fDistance = io_pCtx->m_fDefaultDistance;
            }
            float fLength = pPath->m_fLength + fDistance;
            if (fLength < fBest) {
                fBest = fLength;
                pBest = pPath;
            }
            if (in_bAll && fLength < fBestAll) {
                fBestAll = fLength;
                pBestAll = pPath;
            }
        }
    }
    return pBest ? pBest : pBestAll;
}

bool SpatialRoomPath::fn_7100AFBA00() {
    for (unsigned int i = 0; i < m_uCount; i++) {
        if (!m_shapes[i]->m_bEnabled) {
            return false;
        }
    }
    return true;
}

bool SpatialNodeOwner::fn_7100B01820() {
    if (m_itemID == (unsigned long long)-1) {
        return false;
    }
    SpatialItemEntry* pEntry = fn_7100ADABB0()->fn_7100B186C0(m_itemID);
    return pEntry ? pEntry->m_bEnabled : false;
}

SpatialKeyedLength* TUnk_AFE2A0::fn_7100AFE2A0(const SpatialRoomPath& in_path, SpatialNodeOwner* in_pOwner) {
    bool bExists;
    return m_lengths.fn_7100AFF5A0((in_path.m_uCount > 1 ? in_path.m_owners[1] : in_pOwner)->m_key, bExists);
}

SpatialKeyedLength* TUnk_AFE2A0::fn_7100AFE2E0(const SpatialRoomPath& in_path, SpatialNodeOwner* in_pOwner) {
    return m_lengths.Exists((in_path.m_uCount > 1 ? in_path.m_owners[1] : in_pOwner)->m_key);
}

SpatialPathA* TUnk_E604D8::fn_7100AFE870() {
    return AddPath();
}

void TUnk_E60518::fn_7100AFA600(unsigned long long in_key) {
    for (SpatialPathB* it = m_paths.m_items; it != m_paths.m_items + m_paths.m_length; ++it) {
        unsigned int uCount;
        if (it->m_fSpread >= 0.001f) {
            it->m_firstKeys[0] = in_key;
            uCount = 1;
        } else {
            uCount = it->m_uPointCount;
            for (unsigned int i = 0; i < uCount; i++) {
                it->m_firstKeys[i] = in_key;
            }
        }
        it->m_uFirstKeyCount = uCount;
    }
}

void SpatialNodeOwner::fn_7100B01AC0(TUnk_B01AC0* out_pInfo) {
    out_pInfo->m_key = m_key;
    out_pInfo->m_rootKey = m_node.fn_7100B106A0();
    unsigned int uDepth = 0;
    SpatialGraphNode* pNode = m_node.fn_7100B10700();
    while (pNode) {
        pNode = pNode->fn_7100B10700();
        uDepth++;
    }
    out_pInfo->m_uDepth = uDepth;
    float fMax = m_fPriority;
    out_pInfo->m_fPriority = fMax;
    for (SpatialGraphNode* pParent = m_node.fn_7100B10700(); pParent; pParent = pParent->fn_7100B10700()) {
        if (fMax <= pParent->fn_7100B107E0()->m_fPriority) {
            fMax = pParent->fn_7100B107E0()->m_fPriority;
        }
    }
    out_pInfo->m_fMaxPriority = fMax;
}

// The original stores m_id's default -1 before the id: the settings read in between may alias it (no strict aliasing).
TUnk_AFBA60::TUnk_AFBA60(float in_fDistance, unsigned long long in_id) : m_id((unsigned long long)-1) {
    float fUnitsToMeters = g_initSettings.fGameUnitsToMeters;
    m_id = in_id;
    m_uDistance = (unsigned int)(in_fDistance * 100.0f / fUnitsToMeters);
}

void SpatialPathA::fn_7100AF87C0(unsigned int in_uIndex, const TUnk_E604B8* in_pEdge,
                                 const AkUInt64& in_key) {
    m_hashes[in_uIndex] = in_pEdge->fn_7100AF00F0(in_key);
}

// noinline: fn_7100B01C40 calls it out of line (as TUnk_B116E0::Set).
__attribute__((noinline)) SpatialVisitedObject* SpatialVisitedObjects::fn_7100B0A8C0(unsigned long long in_key,
                                                                                     bool& out_bExists) {
    SpatialVisitedObject* pItem = BinarySearch(in_key, out_bExists);
    if (!out_bExists) {
        pItem = pItem ? fn_7100B0AB40((unsigned int)(pItem - m_items)) : AddLast();
        if (pItem) {
            pItem->m_key = in_key;
        }
    }
    return pItem;
}

void TUnk_E60518::fn_7100AFA6E0(TUnk_E5E048* in_pListenerTracker, TUnk_E5E048* in_pEmitterTracker) {
    for (SpatialPathB* it = m_paths.m_items; it != m_paths.m_items + m_paths.m_length; ++it) {
        it->fn_7100AF96F0(in_pListenerTracker, in_pEmitterTracker);
    }
}

void SpatialNodeOwner::fn_7100B00830(SpatialScaledTransform* in_pTransform) {
    if (in_pTransform && in_pTransform->m_pGeometry && in_pTransform->m_pGeometry->m_uNumVertices) {
        fn_7100B00860(in_pTransform->m_pGeometry, static_cast<const SpatialTransform*>(in_pTransform));
    } else {
        fn_7100B00B60();
    }
}

bool SpatialNodeOwner::fn_7100B01C40(SpatialVisitContext* io_pCtx) {
    if (io_pCtx->m_visited.Exists(GetGameObjectID())) {
        return false;
    }
    SpatialGameObjRef pObj(fn_7100AFFB40(GetGameObjectID(), m_uQueryArg, io_pCtx->m_pSource->m_listenerID));
    if (!pObj.m_pObj) {
        return false;
    }
    bool bExists;
    SpatialVisitedObject* pItem = io_pCtx->m_visited.fn_7100B0A8C0(pObj.m_pObj->m_id, bExists);
    if (pItem) {
        pItem->m_pObj = pObj.m_pObj;
        pObj.m_pObj->addRef();
    }
    return true;
}

AkUInt64 TUnk_E606A0::fn_7100B07D70() {
    TUnk_A70410* pFollowed = static_cast<TUnk_E58100*>(m_pGameObj->m_pMidComponents[0])->fn_71009D5120();
    if (pFollowed) {
        TUnk_E5E048* pTracker = pFollowed->m_pTracker;
        if (pTracker) {
            return pTracker->m_stateBlock.m_state.m_uOwnerKey;
        }
        pTracker = AkNew(4, TUnk_E5E048);
        if (pTracker) {
            pFollowed->m_pTracker = pTracker;
            pTracker->m_pGameObj = pFollowed;
            if (pTracker->fn_71009DA480(pFollowed->m_id) == AK_Success) {
                return pTracker->m_stateBlock.m_state.m_uOwnerKey;
            }
            AkDelete(4, pTracker);
            pFollowed->m_pTracker = 0;
        }
    }
    return m_pGameObj->m_pTracker->m_stateBlock.m_state.m_uOwnerKey;
}

TUnk_E60558::~TUnk_E60558() {
    m_array.term();
}

TUnk_E60578::~TUnk_E60578() {
    m_array.term();
}
