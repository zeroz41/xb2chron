#include "source/SpatialAudio/Common/AkGeometrySet.h"

#include "unit_710096A780.h"
#include "unit_7100AD42F0.h"

#include <algorithm>
#include <float.h>
#include <new>

SpatialGraphNode::~SpatialGraphNode() {
    fn_7100B10580();
    while (m_children.m_length) {
        m_children.Last()->fn_7100B10580();
    }
    m_children.term();
    m_shapes.term();
}

void SpatialGraphNode::fn_7100B10580() {
    if (m_parent) {
        m_parent->m_children.Unset(this);
        fn_7100B10E60();
        m_parent = 0;
        m_dirty = true;
    }
}

unsigned long long SpatialGraphNode::fn_7100B106A0() {
    return fn_7100B106C0()->m_owner->m_key;
}

SpatialGraphNode* SpatialGraphNode::fn_7100B106C0() {
    return m_parent ? m_parent->fn_7100B106C0() : this;
}

const SpatialGraphNode* SpatialGraphNode::fn_7100B106E0() const {
    return m_parent ? m_parent->fn_7100B106E0() : this;
}

SpatialGraphNode* SpatialGraphNode::fn_7100B10700() {
    return m_parent;
}

const SpatialGraphNode* SpatialGraphNode::fn_7100B10710() const {
    return m_parent;
}

bool SpatialGraphNode::fn_7100B10720(unsigned long long in_key) {
    bool bFound = false;
    fn_7100B10760(bFound, in_key);
    return bFound;
}

void SpatialGraphNode::fn_7100B10760(bool& io_bFound, const unsigned long long& in_key) {
    io_bFound |= m_owner->m_key == in_key;
    for (SpatialGraphNode** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        (*it)->fn_7100B10760(io_bFound, in_key);
    }
}

SpatialNodeOwner* SpatialGraphNode::fn_7100B107E0() const {
    return m_owner;
}

// Not identical: 2 words (the order of the two loads of m_halfExtents for the stack argument); kept as the only
// emitter of SpatialBoxTree<SpatialNodeShape*>::fn_7100B111E0 (identical) and fn_7100B11FA0 / fn_7100B123C0.
void SpatialGraphNode::fn_7100B10840() {
    m_shapes.m_length = 0;
    m_owner->m_entries.fn_7100B00140();
    fn_7100B10FA0(m_shapes);
    m_tree.fn_7100B111E0();
    for (SpatialNodeShape** it = m_shapes.m_items; it != m_shapes.m_items + m_shapes.m_length; ++it) {
        SpatialNodeShape* pShape = *it;
        SpatialBox box = fn_7100B112F0(pShape->m_axes[0], pShape->m_axes[1], pShape->m_axes[2], pShape->m_center,
                                       pShape->m_halfExtents);
        SpatialBox rect;
        for (int axis = 0; axis < 3; ++axis) {
            rect.m_min[axis] = box.m_min[axis];
            rect.m_max[axis] = box.m_max[axis];
        }
        m_tree.Insert(rect, pShape);
    }
    m_dirty = false;
}

SpatialPodArray<SpatialNodeShape*, 9>* SpatialGraphNode::fn_7100B107F0() {
    if (m_dirty) {
        fn_7100B10840();
    }
    return m_children.m_length == 0 ? &m_owner->m_shapes : &m_shapes;
}

bool SpatialGraphNode::fn_7100B10990(unsigned long long in_key, SpatialNodeOwner** out_path,
                                     unsigned int& out_uCount) {
    out_uCount = 0;
    return fn_7100B109A0(in_key, out_path, out_uCount);
}

// Whether in_pOwner is among the first in_uCount entries of in_path (inlined into fn_7100B109A0; role name).
static bool IsInPath(SpatialNodeOwner** in_path, unsigned int in_uCount, SpatialNodeOwner* in_pOwner) {
    for (unsigned int i = 0; i < in_uCount; ++i) {
        if (in_path[i] == in_pOwner) {
            return true;
        }
    }
    return false;
}

bool SpatialGraphNode::fn_7100B109A0(unsigned long long in_key, SpatialNodeOwner** io_path,
                                     unsigned int& io_uCount) {
    unsigned int uIndex = io_uCount;
    io_path[uIndex] = m_owner;
    io_uCount++;
    if (m_owner->m_key == in_key) {
        return true;
    }
    for (SpatialGraphNode** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        SpatialGraphNode* pChild = *it;
        if (!IsInPath(io_path, io_uCount, pChild->m_owner) && pChild->fn_7100B109A0(in_key, io_path, io_uCount)) {
            return true;
        }
    }
    if (m_parent && !IsInPath(io_path, io_uCount, m_parent->m_owner) &&
        m_parent->fn_7100B109A0(in_key, io_path, io_uCount)) {
        return true;
    }
    --io_uCount;
    return false;
}

bool SpatialGraphNode::fn_7100B10B30(SpatialNodeShape* in_pShape, SpatialNodeOwner** out_path,
                                     unsigned int& out_uCount) {
    out_uCount = 0;
    return fn_7100B10B40(in_pShape, out_path, out_uCount);
}

bool SpatialGraphNode::fn_7100B10B40(SpatialNodeShape* in_pShape, SpatialNodeOwner** io_path,
                                     unsigned int& io_uCount) {
    unsigned int uIndex = io_uCount;
    io_path[uIndex] = m_owner;
    io_uCount++;
    SpatialPodArray<SpatialNodeShape*, 9>& shapes = m_owner->m_shapes;
    for (SpatialNodeShape** it = shapes.m_items; it != shapes.m_items + shapes.m_length; ++it) {
        if (*it == in_pShape) {
            return true;
        }
    }
    for (SpatialGraphNode** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        SpatialGraphNode* pChild = *it;
        if (!IsInPath(io_path, io_uCount, pChild->m_owner) && pChild->fn_7100B10B40(in_pShape, io_path, io_uCount)) {
            return true;
        }
    }
    if (m_parent && !IsInPath(io_path, io_uCount, m_parent->m_owner) &&
        m_parent->fn_7100B10B40(in_pShape, io_path, io_uCount)) {
        return true;
    }
    --io_uCount;
    return false;
}

AKRESULT SpatialGraphNode::fn_7100B10CE0(SpatialNodeOwner* in_pParent) {
    SpatialGraphNode* pParent = &in_pParent->m_node;
    for (SpatialGraphNode* pNode = pParent; pNode; pNode = pNode->m_parent) {
        if (pNode == this) {
            return AK_Fail;
        }
    }
    fn_7100B10580();
    bool bExists;
    if (!pParent->m_children.Set(this, bExists)) {
        return AK_Fail;
    }
    m_parent = pParent;
    fn_7100B10E60();
    m_shapes.term();
    m_dirty = false;
    return AK_Success;
}

void SpatialGraphNode::fn_7100B10E60() {
    fn_7100B106C0()->m_dirty = true;
}

// Not identical (20 words: the box's min/max and stores schedule differently; sweep 57 variants nothing). Kept as
// the only emitter of SpatialBoxTree<SpatialNodeShape*>::fn_7100B11DC0 (identical).
void SpatialGraphNode::fn_7100B10E80(SpatialVec3d in_pos, float in_fRadius, TUnk_B10080* io_pQuery) {
    if (m_dirty) {
        fn_7100B10840();
    }
    io_pQuery->m_hits.RemoveAll();
    io_pQuery->m_pos = in_pos;
    double fRadius = in_fRadius;
    SpatialBox box;
    for (int index = 0; index < 3; ++index) {
        box.m_min[index] = DBL_MAX;
        box.m_max[index] = -DBL_MAX;
    }
    double far[3] = {in_pos.X + fRadius, in_pos.Y + fRadius, in_pos.Z + fRadius};
    for (int index = 0; index < 3; ++index) {
        box.m_min[index] = std::min(far[index], box.m_min[index]);
    }
    for (int index = 0; index < 3; ++index) {
        box.m_max[index] = std::max(box.m_max[index], far[index]);
    }
    double near[3] = {in_pos.X - fRadius, in_pos.Y - fRadius, in_pos.Z - fRadius};
    for (int index = 0; index < 3; ++index) {
        box.m_min[index] = std::min(near[index], box.m_min[index]);
    }
    for (int index = 0; index < 3; ++index) {
        box.m_max[index] = std::max(box.m_max[index], near[index]);
    }
    if (m_tree.m_root) {
        m_tree.fn_7100B11DC0(m_tree.m_root, &box, io_pQuery);
    }
    io_pQuery->m_rootKey = fn_7100B106A0();
    io_pQuery->m_bValid = true;
}

void SpatialGraphNode::fn_7100B10FA0(SpatialPodArray<SpatialNodeShape*, 9>& io_shapes) {
    SpatialPodArray<SpatialNodeShape*, 9>& shapes = m_owner->m_shapes;
    for (SpatialNodeShape** it = shapes.m_items; it != shapes.m_items + shapes.m_length; ++it) {
        SpatialNodeShape* pShape = *it;
        if (pShape->fn_7100AECBA0()) {
            io_shapes.AddLast(pShape);
        }
    }
    for (SpatialGraphNode** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        (*it)->fn_7100B10FA0(io_shapes);
    }
}

SpatialItemEntry* SpatialManager::fn_7100B144E0(AkUInt64 in_id) {
    for (SpatialItemB8* pItem = m_items; pItem; pItem = pItem->m_next) {
        SpatialItemEntry* pEntry = pItem->fn_7100B2C160(in_id);
        if (pEntry) {
            return pEntry;
        }
    }
    return 0;
}

AKRESULT SpatialManager::fn_7100B14680(AkUInt64 in_id) {
    AKRESULT eResult = AK_IDNotFound;
    if (m_geoBuckets.m_uLength > 0) {
        AkUInt32 uiTable = (AkUInt32)in_id % m_geoBuckets.m_uLength;
        TUnk_B1F1B0* pPrev = NULL;
        TUnk_B1F1B0* pItem = m_geoBuckets.m_pItems[uiTable];
        while (pItem) {
            if (pItem->m_key == in_id) {
                break;
            }
            pPrev = pItem;
            pItem = pItem->m_pNextItem;
        }
        if (pItem) {
            for (SpatialItemB8* pSpatialItem = m_items; pSpatialItem; pSpatialItem = pSpatialItem->m_next) {
                pSpatialItem->fn_7100B2D220(pItem);
            }
            fn_7100B24600(pItem, &m_pPoolB0);
            if (pPrev) {
                pPrev->m_pNextItem = pItem->m_pNextItem;
            } else {
                m_geoBuckets.m_pItems[uiTable] = pItem->m_pNextItem;
            }
            --m_uNumGeos;
            m_geoPool.fn_7100B14160(pItem);
            eResult = AK_Success;
        }
    }
    m_bDirty = true;
    return eResult;
}

AKRESULT SpatialManager::fn_7100B14780(AkUInt64 in_id) {
    if (!fn_7100B186C0(in_id)) {
        return AK_Fail;
    }
    AKRESULT eResult = m_lastItem->fn_7100B2D180(in_id);
    m_bDirty = true;
    return eResult;
}

SpatialNodeOwner* SpatialManager::fn_7100B15380(AkUInt64 in_key) {
    if (m_ownerBuckets.m_uLength > 0) {
        AkUInt32 uiTable = (AkUInt32)in_key % m_ownerBuckets.m_uLength;
        SpatialNodeOwner* pItem = m_ownerBuckets.m_pItems[uiTable];
        while (pItem) {
            if (pItem->m_key == in_key) {
                return pItem;
            }
            pItem = pItem->m_pNextItem;
        }
    }
    return 0;
}

AKRESULT SpatialManager::fn_7100B15950(AkUInt64 in_idA, AkUInt64 in_idB, AkReal32 in_fValue) {
    SpatialNodeOwner* pParent = fn_7100B14B40(in_idB);
    if (!pParent) {
        return AK_Fail;
    }
    if (pParent->fn_7100B04520(in_idA)) {
        return AK_InvalidParameter;
    }
    SpatialNodeOwner* pOwner = fn_7100B14B40(in_idA);
    if (!pOwner) {
        return AK_Fail;
    }
    AKRESULT eResult = pOwner->m_node.fn_7100B10CE0(pParent);
    if (eResult == AK_Success) {
        pOwner->m_fSpan = in_fValue;
        pOwner->m_bActive = true;
    }
    m_bDirty = true;
    return eResult;
}

TUnk_B15AA0::TUnk_B15AA0()
    : m_ownerBuckets(), m_uNumOwners(0), m_shapeBuckets(), m_uNumShapes(0), m_geoBuckets(), m_uNumGeos(0),
      m_pairValues(), m_recordBuckets(), m_uNumRecords(0), m_values(), m_objects(), m_ownerPool(), m_pPoolA0(NULL),
      m_geoPool(), m_pPoolB0(NULL), m_lastItem(NULL), m_items(NULL), m_uSpare(0), m_bDirty(false) {}

TUnk_B15AA0::~TUnk_B15AA0() {
    fn_7100B15B20();
}

AKRESULT SpatialManager::fn_7100B15DB0() {
    m_lastItem = fn_7100B15DF0();
    return m_lastItem ? AK_Success : AK_InsufficientMemory;
}

SpatialItemB8* SpatialManager::fn_7100B15DF0() {
    void* block = fn_710096C370(9, sizeof(SpatialItemB8));
    SpatialItemB8* item = 0;
    if (block) {
        item = new (block) SpatialItemB8;
        if (item->fn_7100B2B720() == 1) {
            if (m_items) {
                item->m_next = m_items;
                m_items = item;
            } else {
                m_items = item;
                item->m_next = 0;
            }
        } else {
            item->~SpatialItemB8();
            fn_710096C3B0(9, item);
            item = 0;
        }
    }
    return item;
}

void SpatialManager::fn_7100B16480(SpatialItemB8* item) {
    item->fn_7100B2BAB0();
    SpatialItemB8* prev = 0;
    SpatialItemB8* it = m_items;
    while (it) {
        if (it == item)
            break;
        prev = it;
        it = it->m_next;
    }
    if (it) {
        SpatialItemB8* next = it->m_next;
        if (m_items == it)
            m_items = next;
        else
            prev->m_next = next;
    }
    item->~SpatialItemB8();
    fn_710096C3B0(9, item);
}

SpatialNodeShape* SpatialManager::fn_7100B16820(AkUInt64 in_id) {
    if (m_shapeBuckets.m_uLength > 0) {
        AkUInt32 uiTable = (AkUInt32)in_id % m_shapeBuckets.m_uLength;
        SpatialNodeShape* pItem = m_shapeBuckets.m_pItems[uiTable];
        while (pItem) {
            if (pItem->m_id == in_id) {
                return pItem;
            }
            pItem = pItem->m_pNextItem;
        }
    }
    return 0;
}

SpatialNodeOwner* SpatialManager::fn_7100B16860(AkUInt64 in_key) {
    if (m_ownerBuckets.m_uLength > 0) {
        AkUInt32 uiTable = (AkUInt32)in_key % m_ownerBuckets.m_uLength;
        SpatialNodeOwner* pItem = m_ownerBuckets.m_pItems[uiTable];
        while (pItem) {
            if (pItem->m_key == in_key) {
                return pItem;
            }
            pItem = pItem->m_pNextItem;
        }
    }
    return 0;
}

SpatialNodeShape* SpatialManager::fn_7100B168A0(AkUInt64 in_id) {
    if (m_shapeBuckets.m_uLength > 0) {
        AkUInt32 uiTable = (AkUInt32)in_id % m_shapeBuckets.m_uLength;
        SpatialNodeShape* pItem = m_shapeBuckets.m_pItems[uiTable];
        while (pItem) {
            if (pItem->m_id == in_id) {
                return pItem;
            }
            pItem = pItem->m_pNextItem;
        }
    }
    return 0;
}

SpatialItemEntry* SpatialManager::fn_7100B186C0(AkUInt64 in_id) {
    for (SpatialItemB8* pItem = m_items; pItem; pItem = pItem->m_next) {
        SpatialItemEntry* pEntry = pItem->fn_7100B2C160(in_id);
        if (pEntry) {
            return pEntry;
        }
    }
    return 0;
}

AKRESULT SpatialManager::fn_7100B19090() {
    SpatialNodeOwner* pOwner = fn_7100B14B40((AkUInt64)-1);
    if (!pOwner) {
        return AK_Fail;
    }
    TUnk_B00700 params;
    params.m_fTransmissionLoss = 0.0f;
    pOwner->fn_7100B00700(params, (unsigned long long)-1, "Outdoors");
    return AK_Success;
}

TUnk_B0EA20::TUnk_B0EA20()
    : m_uReserved(0), m_fTimeConstant(0.0f), m_fLastTime(0.0f), m_uCleared(0), m_uLastFrame(0), m_uSpare(0),
      m_bChanged(false), m_bFirst(true), m_bOwnTimeConstant(false) {}

void TUnk_B0EA20::fn_7100B0EA20() {
    for (Item* it = m_items.m_pItems; it != m_items.m_pItems + m_items.m_uLength; ++it) {
        if (it->m_pRecord) {
            fn_710096C3B0(11, it->m_pRecord);
            it->m_pRecord = NULL;
        }
    }
    m_items.Term();
}

AkReal32 SpatialManager::fn_7100B19B40(AkUInt64 in_idA, AkUInt64 in_idB) {
    SpatialShapePairValue* pItem = m_pairValues.Exists(SpatialShapePairKey(in_idA, in_idB));
    return pItem ? pItem->m_fValue : 0.0f;
}

void SpatialManager::fn_7100B14EE0() {
    for (AkUInt32 i = 0; i < m_recordBuckets.m_uLength; ++i) {
        TUnk_B14EE0Item* pItem = m_recordBuckets.m_pItems[i];
        while (pItem) {
            TUnk_B14EE0Item* pNextItem = pItem->pNextItem;
            pItem->~TUnk_B14EE0Item();
            fn_710096C3B0(9, pItem);
            pItem = pNextItem;
        }
        m_recordBuckets.m_pItems[i] = NULL;
    }
    m_uNumRecords = 0;
}

SpatialSurface g_spatialDefaultSurface;

const SpatialSurface* TUnk_B1F1B0::fn_7100B1F1B0(const TUnk_B29510* in_pItem) const {
    AkUInt16 uSurface = fn_7100B1F200(in_pItem);
    if (m_uNumSurfaces > uSurface) {
        return &m_pSurfaces[uSurface];
    }
    return &g_spatialDefaultSurface;
}

AKRESULT TUnk_B1F1B0::fn_7100B1F060(TUnk_B13DA0* in_pParams) {
    m_pTriangles = in_pParams->m_pTriangles;
    m_uNumTriangles = in_pParams->m_uNumTriangles;
    m_pVertices = in_pParams->m_pVertices;
    m_uNumVertices = in_pParams->m_uNumVertices;
    m_pSurfaces = static_cast<SpatialSurface*>(fn_710096C370(10, in_pParams->m_uNumSurfaces * sizeof(SpatialSurface)));
    if (m_pSurfaces) {
        for (AkUInt32 i = 0; i < in_pParams->m_uNumSurfaces; ++i) {
            AkPlacementNew(&m_pSurfaces[i]) SpatialSurface();
            SpatialSurface& surface = m_pSurfaces[i];
            const SpatialSurfaceEntry& entry = in_pParams->m_pSurfaces[i];
            surface.m_uTextureID = entry.m_uTextureID;
            surface.m_fTransmissionLoss = entry.m_fTransmissionLoss;
            surface.m_name = entry.m_pName;
        }
        m_uNumSurfaces = in_pParams->m_uNumSurfaces;
    }
    m_bSet = true;
    m_bEnableDiffraction = in_pParams->m_bEnableDiffraction;
    m_bEnableDiffractionOnBoundaryEdges = in_pParams->m_bEnableDiffractionOnBoundaryEdges;
    m_bBuilt = false;
    in_pParams->m_pTriangles = NULL;
    in_pParams->m_uNumTriangles = 0;
    in_pParams->m_pVertices = NULL;
    in_pParams->m_uNumVertices = 0;
    return AK_Success;
}

AkUInt16 TUnk_B1F1B0::fn_7100B1F200(const TUnk_B29510* in_pItem) const {
    AkUInt16 uTriangle = fn_7100B1F230(in_pItem);
    return m_pTriangles[uTriangle].m_uSurface;
}

AkUInt32 TUnk_B1F1B0::fn_7100B1F230(const TUnk_B29510* in_pItem) const {
    return in_pItem - m_pItems;
}

void SpatialManager::fn_7100B163A0() {
    for (TUnk_B163A0Ref* it = m_objects.m_pItems; it != m_objects.m_pItems + m_objects.m_uLength; ++it) {
        if (it->m_pObject) {
            AkDelete(10, it->m_pObject);
        }
    }
    m_objects.Term();
    m_values.Term();
}

template <typename DATATYPE>
bool SpatialBoxTree<DATATYPE>::fn_7100B11DC0(Node* a_node, const Box* a_rect, TUnk_B10080* a_query) {
    if (a_node->IsInternalNode()) {
        for (int index = 0; index < a_node->m_count; ++index) {
            if (Overlap(a_rect, &a_node->m_rect[index])) {
                if (!fn_7100B11DC0(a_node->m_branch[index].m_child, a_rect, a_query)) {
                    return false;
                }
            }
        }
    } else {
        for (int index = 0; index < a_node->m_count; ++index) {
            if (Overlap(a_rect, &a_node->m_rect[index])) {
                a_query->fn_7100B10080(a_node->m_branch[index].m_data);
            }
        }
    }
    return true;
}

__attribute__((noinline)) TUnk_B10080Item* TUnk_B116E0::Set(double in_key, bool& out_bExists) {
    TUnk_B10080Item* pItem = BinarySearch(in_key, out_bExists);
    if (!out_bExists) {
        pItem = pItem ? Insert((unsigned int)(pItem - m_items)) : AddLast();
        if (pItem) {
            pItem->m_fDistSq = in_key;
        }
    }
    return pItem;
}

// SpatialManager's +0x78 array grows out of line (fn_7100B1EAC0) for fn_7100B19220, which is not written yet: the
// instance is spelled out here until its caller is.
template bool AkPoolArray<TUnk_B163A0Item, 0>::GrowArray(AkUInt32 in_uGrowBy);
// SpatialManager's geometry pool (+0xA8, blocks of 64 from pool 10): its out-of-line delete. Not identical yet
// (54 words: the original tail-duplicates the free-list test into the block search's exits; every loop form tried
// compiles the same), kept as the only emitter of the identical inline destructors of
// SpatialBoxTree<TUnk_E605F8_Item*> and SpatialBoxTree<TUnk_E60618_Item*> (its callers are not written yet).
template void SpatialBlockPool<TUnk_B1F1B0, 64, 10>::fn_7100B14160(TUnk_B1F1B0* in_pItem);

static inline AkUInt64* FindKey(const AkPoolArray<AkUInt64, 9>& in_array, AkUInt64 in_key) {
    AkUInt64* it = in_array.m_pItems;
    for (AkUInt64* end = it + in_array.m_uLength; it != end; ++it) {
        if (*it == in_key) {
            break;
        }
    }
    return it;
}

AKRESULT fn_7100B23300(AkPoolArray<AkUInt64, 9>& io_array, AkUInt64 in_key) {
    AkUInt64* it = FindKey(io_array, in_key);
    if (it == io_array.m_pItems + io_array.m_uLength) {
        return AK_Fail;
    }
    AkUInt64* pLast = io_array.m_pItems + (io_array.m_uLength - 1);
    if (it < pLast) {
        AKPLATFORM::AkMemMove(it, it + 1, (AkUInt32)(pLast - it) * sizeof(AkUInt64));
    }
    --io_array.m_uLength;
    return AK_Success;
}

template void AkPluginArray<TUnk_B23FC0Item>::Term();
template bool AkPluginArray<TUnk_B27320Item>::GrowArray(AkUInt32 in_uGrowBy);
template bool AkPluginArray<TUnk_B23FC0Item>::GrowArray();
