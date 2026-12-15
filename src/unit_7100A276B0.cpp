#include "unit_7100A276B0.h"
#include "AkAudiolib/Common/TUnk_A28B20.h"
#include "AkAudiolib/Common/TUnk_E5B198.h"
#include "AkAudiolib/Common/AkHashTable.h"
#include "unit_7100ABA820.h"

TUnk_E5B138::TUnk_E5B138() {
    m_pOwner = nullptr;
    m_group.m_groupID = 0;
    m_group.m_eGroupType = 8;
}

TUnk_E5B138* TUnk_E5B138::fn_7100A277F0() {
    return AkNew(2, TUnk_E5B138());
}

AKRESULT TUnk_E5B138::fn_7100A4CFA0(AkNodeArray<TUnk_A34BC0Item>* io_pOut, AkUInt32 in_uID) {
    m_rtpcs.fn_7100A34BC0(in_uID, io_pOut);
    return AK_Success;
}

TUnk_E5B138::~TUnk_E5B138() {
    for (AkStateMap<AkUInt32, TUnk_A28420*>::Iterator it = m_children.Begin(); it != m_children.End(); ++it) {
        TUnk_A28420* pEntry = (*it).item;
        if (pEntry) {
            AkDelete(16, pEntry);
        }
    }
    m_children.Term();
    m_rtpcs.fn_7100A6ABC0();
}

void TUnk_E5B138::fn_7100A28200(TUnk_E5ACF8* in_pOwner) {
    m_pOwner = in_pOwner;
}

TUnk_A28420* TUnk_E5B138::fn_7100A28340(AkUInt32 in_childID) {
    TUnk_A28420** ppEntry = m_children.Exists(in_childID);
    return ppEntry ? *ppEntry : nullptr;
}

bool TUnk_A28420::fn_7100A283A0(AkReal32 in_fValue) {
    if (!m_pRanges || m_pRanges->m_length == 0) {
        return false;
    }
    for (TUnk_A28420Range* it = m_pRanges->Begin(); it != m_pRanges->End(); ++it) {
        if (in_fValue < it->m_fMin) {
            continue;
        }
        if (in_fValue <= it->m_fMax) {
            return false;
        }
    }
    return true;
}

AkUInt32 TUnk_E5B138::fn_7100A28400(AkUInt32 in_uIndex, TUnk_A28420** out_ppEntry) {
    AkStateMap<AkUInt32, TUnk_A28420*>::Item& item = m_children.m_items[in_uIndex];
    if (out_ppEntry) {
        *out_ppEntry = item.item;
    }
    return item.key;
}

TUnk_A28420::~TUnk_A28420() {
    if (m_pRanges) {
        m_pRanges->term();
        if (m_pRanges) {
            fn_710096C3B0(2, m_pRanges);
        }
        m_pRanges = nullptr;
    }
    m_curve.Unset();
}

AkUInt32 TUnk_E5B138::fn_7100A083C0() {
    return 0;
}

AkUInt32 TUnk_E5B138::fn_7100A083D0() {
    return 8;
}

void TUnk_E5B138::fn_7100A08420() {
    fn_7100A1F340(this, 4);
}

TUnk_E5B198::TUnk_E5B198() {}

TUnk_E5B198::~TUnk_E5B198() {}

// Whether in_pChild can become a child (inferred: the SDK's CAkParentNode::CanAddChild with the container's category
// check): not past 0xFFFF children, only the categories 3, 5, 6 and 7, not while it has a parent, not when m_children
// already holds its key, not itself.
AKRESULT TUnk_E5B198::fn_71009F7340(TUnk_A4BE10* child) {
    AkUInt32 category = child->fn_7100A083D0();
    if (fn_71009771A0() >= 0xFFFF) {
        return AK_MaxReached;
    }
    switch (category) {
    case 3:
    case 5:
    case 6:
    case 7:
        break;
    default:
        return AK_NotCompatible;
    }
    if (child->fn_7100975EB0()) {
        return AK_ChildAlreadyHasAParent;
    }
    AkUInt32 key = child->m_key;
    bool bFound;
    BinarySearchChild(key, bFound);
    if (bFound) {
        return AK_AlreadyConnected;
    }
    if (m_key == key) {
        return AK_CannotAddItseflAsAChild;
    }
    return AK_Success;
}

TUnk_A28B20::TUnk_A28B20() {
    m_pCues = nullptr;
    m_uCount = 0;
}

TUnk_A28B20::~TUnk_A28B20() {}

AKRESULT TUnk_A28B20::fn_7100A28B40(AkUInt32 in_uCount) {
    m_uCount = in_uCount;
    m_pCues = static_cast<TUnk_A28B20Cue*>(fn_710096C370(5, sizeof(TUnk_A28B20Cue) * in_uCount));
    if (!m_pCues) {
        m_uCount = 0;
        return AK_InsufficientMemory;
    }
    return AK_Success;
}

void TUnk_A28B20::fn_7100A28BA0() {
    if (m_pCues) {
        for (AkUInt32 i = 0; i < m_uCount; i++) {
            if (m_pCues[i].m_pLabel) {
                fn_710096C3B0(5, m_pCues[i].m_pLabel);
                m_pCues[i].m_pLabel = nullptr;
            }
        }
        fn_710096C3B0(5, m_pCues);
        m_pCues = nullptr;
    }
    m_uCount = 0;
}

AkChannelConfig TUnk_A29DC0::fn_7100A29DC0() {
    return m_pTarget->m_channelConfig;
}

TUnk_A2AB10* TUnk_A29DC0::fn_7100A2A380() {
    return &m_pTarget->m_output;
}

TUnk_E5F358* TUnk_A29DC0::fn_7100A2A390() {
    return m_pTarget;
}

TUnk_E601B8* TUnk_A29DC0::fn_7100A2A3A0() {
    return m_pOwner->fn_7100ABA7F0();
}

TUnk_E60148* TUnk_A29DC0::fn_7100A2A3B0() {
    return m_pOwner;
}

AkUInt64 g_uNextEntryID;

void fn_7100A29540() {
    __atomic_store_n(&g_uNextEntryID, 0, __ATOMIC_SEQ_CST);
}

AkUInt64 fn_7100A29550() {
    return (__atomic_fetch_add(&g_uNextEntryID, 1, __ATOMIC_SEQ_CST) + 1) & 0xFFFFFFFFFFFFFFULL;
}
