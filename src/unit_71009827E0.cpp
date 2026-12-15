#include "unit_71009827E0.h"

#include <new>

// lbl_71011CA2D8: a rule TUnk_E56158's fn_7100985C60, fn_7100985D80, fn_7100985F40 and fn_71009861E0 use (file
// static: the original reaches it with adrp/add; role name, not the original's).
static AkNodeTransitionRule s_defaultRule;

TUnk_E56158::TUnk_E56158() {}

TUnk_E56158::~TUnk_E56158() {
    m_rules.term();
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
    for (TUnk_E55D50Source* it = m_sources.m_items; it != m_sources.m_items + m_sources.m_length; ++it) {
        TUnk_A6F9E0* pSource = it->m_pSource;
        if (pSource) {
            pSource->fn_7100A6FA10();
            fn_710096C3B0(2, pSource);
        }
    }
    m_sources.removeAll();
    m_sources.term();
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
