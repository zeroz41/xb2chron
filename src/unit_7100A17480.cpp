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

TUnk_A1EDB0::TUnk_A1EDB0()
    : m_uOwnerID(0), m_uWordB(0), m_uWordC(0), m_uCount(0), m_uStamp(0), m_pItems(0), m_uNumItems(0), m_pLists(0),
      m_uNumLists(0), m_bListsFlag(0) {}

TUnk_A1EDB0::~TUnk_A1EDB0() {}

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

TUnk_A17B50::TUnk_A17B50(TUnk_SwitchArg in_arg)
    : m_pNext(0), m_arg(in_arg), m_uSpare(), m_pWatcher(0), m_uDefault(0) {}

void TUnk_A17B50::fn_7100A186E0(TUnk_SwitchRtpcKey& in_key) {
    TUnk_SwitchRtpcKey key;
    m_values.m_tree.fn_7100A1B1A0(m_values, in_key, key, key);
    if (!m_values.m_tree.m_bValueSet && m_values.m_tree.m_children.m_length == 0) {
        m_values.fn_7100A17D20();
    }
}

TUnk_A17B50Value* TUnk_A17B50Values::fn_7100A18760(TUnk_SwitchRtpcKey& in_key, bool* out_pbExists,
                                                   TUnk_A17B50Value** out_ppParent) {
    AkUInt16* pParentIndex = 0;
    TUnk_A17B50Value* pValue = 0;
    AkUInt16* pIndex = m_tree.Set(in_key, out_pbExists, &pParentIndex);
    if (*out_pbExists) {
        pValue = &At(*pIndex);
    } else if (pIndex) {
        AkUInt16 uIndex = m_uFreeHead;
        if (uIndex != 0xFFFF) {
            TUnk_A17B50Value& rFree = At(uIndex);
            m_uFreeHead = rFree.m_uNextFree;
            rFree.m_uNextFree = 0xFFFF;
        } else if (m_values.AddLast()) {
            uIndex = (AkUInt16)(m_values.m_length - 1);
        }
        if (uIndex != 0xFFFF) {
            *pIndex = uIndex;
            pValue = &At(uIndex);
        } else {
            m_tree.Unset(in_key);
        }
    }
    if (pParentIndex) {
        *out_ppParent = &At(*pParentIndex);
    }
    return pValue;
}

// Out of line here for the tree's unsets that are not written yet: the target level's term (fn_7100A19A80, called by
// fn_7100A1AA20, fn_7100A1B480, fn_7100A1B900 and fn_7100A1E580) and the MIDI channel level's unset (fn_7100A1E880,
// called by fn_7100A1E700).
template void TUnk_A17B50TargetNode::Term();
template bool TUnk_A17B50MidiChannelNode::Unset(TUnk_A17B50MidiChannelNode::SearchKey&);

// The value tree's sorted Sets (the children arrays of the object, playing id, target id, channel and note levels:
// fn_7100A1C6E0, fn_7100A1CC00, fn_7100A1CFE0, fn_7100A1D540, fn_7100A1D920), each with its array's GrowArray
// (fn_7100A1CA20, fn_7100A1CE00, fn_7100A1D360, fn_7100A1D740, fn_7100A1DB20), called by the tree's Set chain from
// fn_7100A18760.
template TUnk_A17B50ObjectNode* AkNodeSortedKeyArray<TUnk_A17B50ObjectNode, TUnk_A70410*>::Set(TUnk_A70410*, bool*);
template TUnk_A17B50PlayingNode* AkNodeSortedKeyArray<TUnk_A17B50PlayingNode, AkUInt32>::Set(AkUInt32, bool*);
template TUnk_A17B50TargetNode* AkNodeSortedKeyArray<TUnk_A17B50TargetNode, AkUInt32>::Set(AkUInt32, bool*);
template TUnk_A17B50MidiChannelNode* AkNodeSortedKeyArray<TUnk_A17B50MidiChannelNode, AkUInt8>::Set(AkUInt8, bool*);
template TUnk_A17B50NoteNode* AkNodeSortedKeyArray<TUnk_A17B50NoteNode, AkUInt8>::Set(AkUInt8, bool*);

// fn_7100A194E0: the subscriber move fn_7100A17480 and fn_7100A2C4C0 (unit_7100A2B760) call, out of line here.
template void TUnk_E5B5A0List<TUnk_SwitchAware>::fn_7100A194E0(TUnk_E5B5A0List&, TUnk_SwitchRtpcKey);
