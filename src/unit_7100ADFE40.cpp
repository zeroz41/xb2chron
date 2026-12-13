#include "unit_7100ADFE40.h"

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
