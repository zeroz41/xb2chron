// Wwise (Audiokinetic) 2024.1 code with no symbols: the sequence play list and the classes after it (see
// unit_7100A61E00.h; the names are not the original's).
#include "unit_7100A64F90.h"
#include "classes/TUnk_E59930.h"
#include "unit_7100A96F30.h"  // TUnk_E5E978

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

TUnk_E59930* TUnk_A70410::fn_7100A654D0() {
    return m_pOtherComponent ? m_pOtherComponent : TUnk_E59930::GetShared();
}

TUnk_A65590* TUnk_A70410::fn_7100A65590() {
    return &fn_7100A654D0()->m_listC;
}

AkUInt32 TUnk_A70410::fn_7100A65650() {
    TUnk_E5D3F0* pPositions = m_pPositions;
    if (!pPositions) {
        return 0;
    }
    return fn_7100A65590()->m_listeners.m_length * pPositions->m_set.m_uNumPositions;
}

void TUnk_A659C0::fn_7100A659C0() {
    while (m_pFirst) {
        TUnk_A659C0Node* pNode = m_pFirst;
        m_pFirst = pNode->m_pNext;
        if (m_pLast == pNode) {
            m_pLast = NULL;
        }
        if (InPool(pNode)) {
            pNode->m_pNext = m_pFree;
            m_pFree = pNode;
        } else {
            fn_710096C3B0(0, pNode);
        }
        --m_uCount;
    }
    TUnk_A659C0Node* pNode = m_pFree;
    while (pNode) {
        TUnk_A659C0Node* pNext = pNode->m_pNext;
        if (!InPool(pNode)) {
            fn_710096C3B0(0, pNode);
        }
        pNode = pNext;
    }
    if (m_pBlock) {
        fn_710096C3B0(0, m_pBlock);
        m_pBlock = NULL;
    }
    m_uBlockCount = 0;
    m_pFirst = NULL;
    m_pLast = NULL;
    m_pFree = NULL;
}

// The +0x40 array is termed first, then the members' destructors run.
TUnk_E5D3F0::~TUnk_E5D3F0() {
    m_aux.term();
    m_ids.Term();
}

AKRESULT TUnk_E5D3F0::fn_7100A666F0(AkUInt64 in_listenerId, const TUnk_A66440Pair* in_pPairs, AkUInt32 in_uNumPairs) {
    m_bFlag = true;
    return m_set.fn_7100A66440(in_listenerId, in_pPairs, in_uNumPairs);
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

AKRESULT TUnk_E5D3F0::fn_7100A66760(AkUInt64 in_id) {
    return m_ids.Unset(in_id) ? AK_Success : AK_Fail;
}

AKRESULT TUnk_E5D3C8::fn_7100A65B00(TUnk_A4BE10* in_pNode) {
    AkNodeObjectKey key;
    key.m_id = in_pNode->m_key;
    key.m_bIsBus = in_pNode->fn_7100A083C0() == 4;
    for (TUnk_A659C0Node* it = m_entries.m_pFirst; it; it = it->m_pNext) {
        if (it->m_key == key) {
            return AK_Success;
        }
    }
    AkNodeObjectKey* pKey = m_entries.AddLast();
    if (!pKey) {
        return AK_Fail;
    }
    *pKey = key;
    return AK_Success;
}

TUnk_E5D3C8::TUnk_E5D3C8() {}

TUnk_E5D418::~TUnk_E5D418() {
    TUnk_SwitchRtpcKey key;
    key.GameObj() = this;
    m_modifiedNodes.fn_7100A1EBE0(key);
    m_modifiedNodes.term();
}

void TUnk_A70410::fn_7100A65720(AkUInt32 in_uBit) {
    TUnk_E5D3F0* pPositions = m_pPositions;
    if (!pPositions) {
        return;
    }
    TUnk_E5E978* pComp = m_pLinkedComp;
    if (!pComp) {
        pComp = CreateComponent(m_pLinkedComp);
        if (!pComp) {
            return;
        }
    }
    AkUInt16 uBit = 1 << (in_uBit - 1);
    AkUInt16 uOld = pComp->m_uBitMask;
    pComp->m_uBitMask = uOld | uBit;
    if (!(uBit & uOld) || pPositions->m_bFlag) {
        pComp->fn_7100A97DF0();
        pPositions->m_bFlag = false;
    }
}

void TUnk_E5D3F0::fn_7100A66110() {
    if (!m_bFlag) {
        return;
    }
    TUnk_A70410* pGameObj = m_pGameObj;
    TUnk_E5E978* pComp = pGameObj->m_pLinkedComp;
    if (!pComp) {
        pComp = pGameObj->CreateComponent(pGameObj->m_pLinkedComp);
    }
    if (pComp) {
        pComp->fn_7100A97DF0();
    }
    m_bFlag = false;
}

void TUnk_E5D3F0::fn_7100A65E20(const TUnk_A70410PositionEntry* in_pPositions, AkUInt32 in_uNumPositions,
                                AkUInt8 in_eMultiPositionType) {
    m_set.SetPositions(in_pPositions, in_uNumPositions);
    m_set.m_eMultiPositionType = in_eMultiPositionType;
    if (m_ids.m_length) {
        fn_7100A65F60(m_ids);
    }
    m_bFlag = true;
}
