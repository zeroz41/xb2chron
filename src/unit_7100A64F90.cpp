// Wwise (Audiokinetic) 2024.1 code with no symbols: the sequence play list and the classes after it (see
// unit_7100A61E00.h; the names are not the original's).
#include "unit_7100A64F90.h"

TUnk_E5D350::TUnk_E5D350() {}

// The items are given back by slot 3 before the destructor runs.
TUnk_E5D350::~TUnk_E5D350() {
    AKASSERT(m_items.m_items == 0);
}

AKRESULT TUnk_E5D350::fn_7100A64A90() {
    return AK_Success;
}

void TUnk_E5D350::fn_7100A64AA0() {
    m_items.term();
    AkDelete(2, this);
}

AkUInt32 TUnk_E5D350::fn_7100A64B00() {
    return m_items.m_length;
}

AkUInt32 TUnk_E5D350::fn_7100A64B10(AkUInt16 in_uIndex) {
    return m_items.m_items[in_uIndex];
}

void TUnk_E5D350::fn_7100A64D20(AkUInt32 in_uId) {
    AkNodeGrowArray<AkUInt32>::Iterator it = m_items.FindEx(in_uId);
    if (it != m_items.End()) {
        m_items.Erase(it);
    }
}

void TUnk_E5D350::fn_7100A64DF0() {
    m_items.m_length = 0;
}

void TUnk_E5D350::fn_7100A64E00(AkUInt16 in_uIndex, AkUInt32 in_uWeight) {}

bool TUnk_E5D350::fn_7100A64EE0(AkUInt32 in_uId) {
    return m_items.FindEx(in_uId) != m_items.End();
}

bool TUnk_E5D350::fn_7100A64F40(AkUInt32 in_uId, AkUInt16& out_uIndex) {
    AkNodeGrowArray<AkUInt32>::Iterator it = m_items.FindEx(in_uId);
    if (it != m_items.End()) {
        out_uIndex = static_cast<AkUInt16>(it.pItem - m_items.m_items);
        return true;
    }
    return false;
}

AkUInt32 TUnk_E5D350::fn_7100A64E10(AkUInt16 in_uIndex) {
    return 50000;
}

// The +0x40 array is termed first, then the members' destructors run.
TUnk_E5D3F0::~TUnk_E5D3F0() {
    m_aux.term();
}

void TUnk_E5D3F0::fn_7100A666F0() {
    m_bFlag = true;
    m_set.fn_7100A66440();
}

AKRESULT TUnk_E5D3F0::fn_7100A66710(AkUInt64 in_id) {
    bool bExists;
    return m_ids.fn_71009DA1E0(in_id, bExists) ? AK_Success : AK_Fail;
}

TUnk_E5D3C8::~TUnk_E5D3C8() {
    for (TUnk_A659C0Node* it = m_entries.m_pFirst; it; it = it->m_pNext) {
        TUnk_A4BE10* pNode = fn_7100978260(it->m_key);
        if (pNode) {
            pNode->fn_7100A4CA80(m_pGameObj);
            pNode->Release();
        }
    }
    m_entries.fn_7100A659C0();
}
