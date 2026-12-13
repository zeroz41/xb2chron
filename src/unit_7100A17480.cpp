#include "unit_7100A17480.h"
#include "classes/TUnk_A17B50.h"
#include "unit_71009F6DB0.h"  // TUnk_9DA4A0

TUnk_A1ECE0::TUnk_A1ECE0() : m_pAttenuation(NULL) {}

TUnk_A1ECE0::~TUnk_A1ECE0() {
    fn_7100A1ED50();
}

void TUnk_A1ECE0::fn_7100A1ED50() {
    if (m_pAttenuation) {
        m_pAttenuation->Release();
        m_pAttenuation = NULL;
    }
}

AKRESULT TUnk_A17B50::fn_7100A17E80(TUnk_SwitchAware* in_pSubscriber) {
    TUnk_SwitchRtpcKey key = *in_pSubscriber->fn_710097F0C0();
    AkUInt16* pIndex = m_values.m_tree.Get(key);
    if (pIndex && m_values.m_values.m_items) {
        return m_values.m_values.m_items[*pIndex].m_subscribers.Add(in_pSubscriber);
    }
    return m_listA.Add(in_pSubscriber);
}

AKRESULT TUnk_A17B50::fn_7100A18060(TUnk_SwitchAware* in_pSubscriber) {
    TUnk_SwitchRtpcKey key = *in_pSubscriber->fn_710097F0C0();
    AkUInt16* pIndex = m_values.m_tree.Get(key);
    if (pIndex && m_values.m_values.m_items) {
        m_values.m_values.m_items[*pIndex].m_subscribers.Remove(in_pSubscriber);
    } else {
        m_listA.Remove(in_pSubscriber);
    }
    return AK_Success;
}

bool TUnk_A17B50::fn_7100A182F0(TUnk_SwitchRtpcKey& io_key, AkUInt32& out_uValue) {
    AkUInt16* pIndex = m_values.m_tree.Get(io_key);
    if (pIndex && m_values.m_values.m_items) {
        out_uValue = m_values.m_values.m_items[*pIndex].m_uValue;
        return true;
    }
    out_uValue = m_uDefault;
    return false;
}

TUnk_A17B50Value::~TUnk_A17B50Value() {
    ReleaseFade();
}

void TUnk_A17B50Values::fn_7100A17D20() {
    m_tree.Term();
    Clear();
}

AKRESULT TUnk_A17B50::fn_7100A185F0(TUnk_SwitchRtpcKey& in_key, const void* in_pArg, bool in_bNotify) {
    if (in_bNotify) {
        AkUInt16* pParentIndex = 0;
        AkUInt16* pIndex = m_values.m_tree.GetExact(in_key, &pParentIndex, 0);
        TUnk_A17B50Value* pValue = pIndex ? &m_values.At(*pIndex) : 0;
        TUnk_A17B50Value* pParent = pParentIndex ? &m_values.At(*pParentIndex) : 0;
        if (!pValue) {
            return AK_Fail;
        }
        if (!fn_7100A18360(in_key, pValue, pParent, in_pArg)) {
            return AK_Success;
        }
    }
    if (!m_values.m_tree.fn_7100A1A640(m_values, in_key)) {
        return AK_Fail;
    }
    if (!m_values.m_tree.m_bValueSet && m_values.m_tree.m_children.m_length == 0) {
        m_values.fn_7100A17D20();
    }
    return AK_Success;
}

TUnk_A17B50::~TUnk_A17B50() {
    TUnk_E5ACE0* pWatcher = m_pWatcher;
    if (pWatcher) {
        g_pSwitchMgr->fn_7100A14680(pWatcher->m_arg, pWatcher);
        // No destructor runs (the original does not store the table again): the curve is emptied, the block given back.
        pWatcher->m_curve.Unset();
        fn_710096C3B0(16, pWatcher);
    }
    m_values.fn_7100A17D20();
}
