#include "unit_71009827E0.h"

#include <new>

// lbl_71011CA2D8: a rule TUnk_E56158's fn_7100985C60, fn_7100985D80, fn_7100985F40 and fn_71009861E0 use (file
// static: the original reaches it with adrp/add; role name, not the original's).
static AkNodeTransitionRule s_defaultRule;

TUnk_E56158::TUnk_E56158() {}

TUnk_E56158::~TUnk_E56158() {
    m_rules.term();
}

const AkNodeTransitionRule* TUnk_E56158::fn_7100985C60(AkUInt32 in_srcID, AkUInt32 in_destID) {
    if (m_rules.m_length == 0) {
        fn_7100985D80();
        return &s_defaultRule;
    }
    AkInt32 iRule = m_rules.m_length;
    while (iRule > 0) {
        --iRule;
        const AkNodeTransitionRule& rule = m_rules.m_items[iRule];
        if (rule.m_srcIDs.m_length != 0 &&
            (rule.m_srcIDs.m_items[0] == 0xFFFFFFFF || rule.m_srcIDs.BinarySearch(in_srcID) != rule.m_srcIDs.EndIt()) &&
            rule.m_destIDs.m_length != 0 &&
            (rule.m_destIDs.m_items[0] == 0xFFFFFFFF ||
             rule.m_destIDs.BinarySearch(in_destID) != rule.m_destIDs.EndIt())) {
            return &rule;
        }
    }
    return m_rules.m_items;
}

AKRESULT TUnk_E56158::fn_7100A4CE60(TUnk_E5CD48Visitor* in_pWalker) {
    AKRESULT eResult = TUnk_E54108::fn_7100A4CE60(in_pWalker);
    for (AkUInt32 i = 0; i < m_rules.m_length && eResult == AK_Success; ++i) {
        AkNodeTransObject* pTransObj = m_rules.m_items[i].m_pTransObj;
        if (pTransObj) {
            TUnk_A1F340* pItem = g_pIndex->m_items[0].fn_71009E04C0<TUnk_A1F340>(pTransObj->m_segmentID);
            if (!pItem) {
                return AK_IDNotFound;
            }
            eResult = in_pWalker->fn_7100A5E290(static_cast<TUnk_A4BE10*>(pItem));
            pItem->Release();
        }
    }
    return eResult;
}

void TUnk_E56158::fn_71009861E0() {
    s_defaultRule.m_srcIDs.term();
    s_defaultRule.m_destIDs.term();
}

TUnk_E55D50::TUnk_E55D50()
    : m_uCount(0), m_uPrevious(0), m_eMode(0), m_uIndex(0xFFFF), m_pInfo(0), m_bOwnProp49(false), m_bOwnProp48(false), m_pChained(0) {}

TUnk_E55D50::~TUnk_E55D50() {
    m_pChained = 0;
    m_uCount = 0;
    m_ids.m_length = 0;
    for (AkStateMap<AkUInt32, TUnk_9832C0Source*>::Iterator it = m_sources.Begin(); it != m_sources.End(); ++it) {
        TUnk_A6F9E0* pSource = (*it).item;
        if (pSource) {
            pSource->fn_7100A6FA10();
            fn_710096C3B0(2, pSource);
        }
    }
    m_sources.RemoveAll();
    m_sources.Term();
    m_ids.term();
    if (m_entries.m_items) {
        for (TUnk_E55D50Entry* it = m_entries.m_items, *end = it + m_entries.m_length; it != end; ++it) {
            it->reset();
        }
        fn_710096C3B0(0, m_entries.m_items);
        m_entries.m_items = 0;
        m_entries.m_length = 0;
        m_entries.m_reserved = 0;
    }
    TUnk_E55D50Info* pInfo = m_pInfo;
    if (pInfo) {
        pInfo->m_list.term();
        fn_710096C3B0(2, pInfo);
    }
}

TUnk_E55D50* TUnk_E55D50::fn_7100982BC0() {
    void* block = fn_710096C370(2, sizeof(TUnk_E55D50));
    if (!block) {
        return 0;
    }
    return new (block) TUnk_E55D50;
}

void TUnk_E55D50::fn_7100A4CC40(TUnk_A4C490Change* io_pChange) {}

void TUnk_E55D50::fn_7100A4CC50(TUnk_A4C490Change* io_pChange) {}

AKRESULT TUnk_E55D50::fn_71009F7400(TUnk_97A5F0Params& in_rParams) {
    return AK_NotImplemented;
}

AKRESULT TUnk_E55D50::fn_7100983440(AkUInt32 in_srcID) {
    TUnk_9832C0Source** ppSource = m_sources.Set(in_srcID);
    if (!ppSource) {
        return AK_InsufficientMemory;
    }
    *ppSource = AkNew(2, TUnk_9832C0Source());
    if (*ppSource) {
        (*ppSource)->fn_7100A6FE30(in_srcID);
    } else {
        m_sources.Unset(in_srcID);
    }
    return *ppSource ? AK_Success : AK_InsufficientMemory;
}

TUnk_A6F9E0* TUnk_E55D50::fn_7100984180(AkUInt32 in_uKey) {
    TUnk_9832C0Source** ppSource = m_sources.Exists(in_uKey);
    return ppSource ? *ppSource : 0;
}

AkUInt16 TUnk_E55D50::fn_71009841E0() {
    switch (m_eMode) {
    case 1:
        if (m_uCount) {
            g_akRandomSeed = g_akRandomSeed * 6364136223846793005UL + 1;
            return (AkUInt32)(g_akRandomSeed >> 33) % m_uCount;
        }
        break;
    case 2:
        ++m_uIndex;
        if (m_uIndex >= m_uCount) {
            m_uIndex = 0;
        }
        return m_uIndex;
    }
    return 0;
}

void TUnk_E55D50::fn_7100984340(bool& out_bOwn, AkInt32& out_value, bool& out_bExtra) {
    out_bOwn = m_bOwnProp49;
    AkInt32* pValue = m_props.FindProp<AkInt32>(0x49);
    out_value = pValue ? *pValue : 0;
    out_bExtra = m_bProp49Extra;
}

void TUnk_E55D50::fn_71009843E0(bool& out_bOwn, AkInt32& out_value) {
    out_bOwn = m_bOwnProp48;
    AkInt32* pValue = m_props.FindProp<AkInt32>(0x48);
    out_value = pValue ? *pValue : 0;
}

AkUInt32 TUnk_E55D50::fn_7100984450() {
    if (m_pInfo) {
        return m_pInfo->m_uId;
    }
    return 0;
}

AkUInt32 TUnk_E55D50::fn_7100A083C0() {
    return 0;
}

AkUInt32 TUnk_E55D50::fn_7100A083D0() {
    return 9;
}
