#include "TUnk_E60558.h"

#include "unit_710096A780.h"

#include <math.h>

void SpatialOwnerEntries::fn_7100B00140() {
    for (SpatialOwnerEntry** it = m_entries.m_items; it != m_entries.m_items + m_entries.m_length; ++it) {
        SpatialOwnerEntry* pEntry = *it;
        if (pEntry) {
            pEntry->m_items.term();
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
