// Wwise (Audiokinetic) 2024.1 code of unit_7100A46060 (no symbols, no RTTI): the node root's +0x10 base
// (TUnk_E54428, unit_7100A48490.h). The names are not the original's.
#include "unit_7100A48490.h"
#include "unit_7100979E10.h"  // TUnk_E5BE80
#include "unit_71009F6DB0.h"  // TUnk_E5BF98, TUnk_NodeContextTable
#include "unit_7100A34280.h"  // fn_7100A34A00

TUnk_E5BE80* TUnk_E54428::fn_7100A466E0(AkNodeVoiceSound* in_pSound, TUnk_A6F9E0* in_pSource,
                                       AkNodeVoiceParams& in_rParams, const AkNodeVoicePriority& in_rPriority) {
    return AkNew(0, TUnk_E5BE80(in_rParams, in_pSound, in_pSource, in_rPriority, 0));
}

TUnk_A46230::TUnk_A46230() : m_pData(0), m_pEntriesA(0), m_pEntriesB(0), m_pStates(0), m_pCounters(0) {}

TUnk_A46230::~TUnk_A46230() {
    if (m_pData) {
        fn_710096C3B0(5, m_pData);
    }
    if (m_pStates) {
        fn_710096C3B0(5, m_pStates);
    }
    if (m_pCounters) {
        fn_710096C3B0(5, m_pCounters);
    }
}

bool TUnk_A46230::fn_7100A462A0(const TUnk_A462A0Record* in_pData) {
    // m_uNumA * 16 is a literal: with sizeof on both counts clang folds them into one shift (the original has two).
    size_t uSize = offsetof(TUnk_A462A0Record, m_entries) + in_pData->m_uNumA * 16 +
                   in_pData->m_uNumB * sizeof(TUnk_A462A0Entry) + in_pData->m_uExtraSize;
    m_pData = static_cast<TUnk_A462A0Record*>(fn_710096C370(5, uSize));
    if (!m_pData) {
        return false;
    }
    memcpy(m_pData, in_pData, uSize);
    m_pEntriesA = m_pData->m_entries;
    m_pEntriesB = m_pEntriesA + m_pData->m_uNumA;
    m_pStates = static_cast<TUnk_A46230State*>(fn_710096C370(5, m_pData->m_uNumA * sizeof(TUnk_A46230State)));
    if (!m_pStates) {
        return false;
    }
    m_pCounters = static_cast<AkUInt32*>(fn_710096C370(5, m_pData->m_uNumA * sizeof(AkUInt32)));
    if (!m_pCounters) {
        return false;
    }
    for (AkUInt32 i = 0, n = m_pData->m_uNumA; i < n; ++i) {
        m_pStates[i].Init();
    }
    for (AkUInt32 i = 0, n = m_pData->m_uNumA; i < n; ++i) {
        m_pCounters[i] = 0;
    }
    return true;
}

// fn_7100A466C0 (its D0 fn_7100A466D0 traps: the class is abstract).
TUnk_E54428::~TUnk_E54428() {}

TUnk_E54470::TUnk_E54470() : m_pBlock(0) {}

TUnk_E54470::~TUnk_E54470() {
    if (m_pBlock) {
        fn_7100A86F80();
        TUnk_NodeStateBlock* pBlock = m_pBlock;
        if (pBlock) {
            pBlock->m_pTarget = 0;
            pBlock->m_entries.term();
            fn_710096C3B0(2, pBlock);
        }
        m_pBlock = 0;
    }
}

void TUnk_E54470::fn_7100A13480() {
    m_pBlock->m_uMask = 0;
    AkNodeArray<TUnk_A13410Entry>& entries = m_pBlock->m_entries;
    for (AkUInt32 i = 0; i < entries.m_length; ++i) {
        m_pBlock->m_uMask |= 1ULL << static_cast<AkUInt8>(entries.m_items[i].m_id);
    }
}

bool TUnk_E54470::fn_7100A87700(AkUInt32 in_id) {
    return fn_7100A876F0(TUnk_StateKey(in_id));
}

AKRESULT TUnk_E54470::fn_7100A87D00(AkUInt8*& io_pData) {
    AKRESULT eResult = TUnk_E5E320::fn_7100A87D00(io_pData);
    if (eResult == AK_Success && m_pBlock) {
        TUnk_E54470::fn_7100A13480();
    }
    return eResult;
}

void TUnk_E54470::fn_7100A12E10() {
    GetNode()->fn_7100A52140(true);
    GetNode()->fn_7100A4D3B0();
}

bool TUnk_E54470::fn_7100A13410() {
    if (!m_pBlock) {
        m_pBlock = AkNew(2, TUnk_NodeStateBlock());
    }
    return GetNode()->fn_7100A4F060() && m_pBlock;
}

bool TUnk_E54470::fn_7100A12E00() {
    if (!GetNode()->fn_7100A52050(1)) {
        return false;
    }
    return GetNode()->fn_7100A4D340() == AK_Success;
}

void TUnk_E54470::fn_7100A135A0() {
    fn_7100A135E0();
}

void TUnk_E54470::fn_7100A135E0() {
    if (m_pBlock) {
        GetNode()->fn_7100A4F380(false, m_pBlock->m_uMask);
    }
}

// The node -> listed contexts table (lbl_71011CB4A0; the name is not the original's): internal, the code reaches it
// by adrp/add, not through the GOT. Its static constructor is this unit's _GLOBAL__sub_I_.
static TUnk_NodeContextTable g_akNodeContexts;

TUnk_E5BF98::TUnk_E5BF98(const TUnk_SwitchRtpcKey& in_key) : TUnk_E5ACA8(), m_pNode(0) {
    m_rtpcKey = in_key;
}

TUnk_E5BF98::~TUnk_E5BF98() {
    AkUInt64 uMask = ~0ULL;
    fn_7100A47790(&uMask, true);
    m_entries.term();
}

void TUnk_E5BF98::fn_7100A47160(TUnk_A4BE10* in_pNode) {
    if (m_pNode) {
        return;
    }
    m_pNode = in_pNode;
    g_akNodeContexts.fn_7100A471A0(this);
}

void TUnk_E5BF98::fn_7100A47620(TUnk_A4BE10* in_pNode, const AkUInt64* in_pMask, bool in_bFlag) {
    if (in_pNode) {
        in_pNode->fn_7100A519C0(this, in_pMask, in_bFlag);
        fn_7100A47160(in_pNode);
    }
}

void TUnk_E5BF98::fn_7100A47350(AkNodeParamTarget* io_pTarget, AkUInt32 in_id, AkReal32 in_fValue,
                                AkReal32 in_fDelta) {
    AkUInt32 id = in_id;
    if (in_id == 4 && m_pNode && m_pNode->m_key != io_pTarget->m_nodeKey) {
        id = 13;
    }
    fn_7100A43800(io_pTarget, id, in_id, in_fValue, in_fDelta);
}

void TUnk_E5BF98::fn_7100A47680() {
    for (AkInt32 i = m_entries.m_length - 1; i >= 0; --i) {
        TUnk_A6B620Item entry = m_entries.m_items[i];
        if (entry.m_pItem->m_uUseCount == 0) {
            TUnk_SwitchArg group = entry.m_group;
            bool bGroupUsed = true;
            m_entries.fn_7100A6B7A0(i, &bGroupUsed);
            if (!bGroupUsed) {
                fn_7100A16DE0(group);
            }
        }
    }
    TUnk_A4BE10* pNode = m_pNode;
    AkUInt64 uMask = fn_71009FD660();
    fn_7100A47620(pNode, &uMask, fn_71009CAE10());
}

void TUnk_E5BF98::fn_7100A47790(const AkUInt64* in_pMask, bool in_bFlag) {
    if (m_pNode) {
        g_akNodeContexts.fn_7100A47800(this);
        m_pNode->fn_7100A51D60(this, in_pMask, in_bFlag);
        m_pNode = 0;
    }
}

void TUnk_E5BF98::fn_710097BCA0(bool in_bFlag, AkUInt32 in_uValue) {}

void TUnk_E5BF98::fn_710097BCB0(bool in_bFlag, const AkUInt64& in_uMask) {}

void TUnk_E5BF98::fn_7100A47A80(TUnk_A6AAE0Item* in_pItem) {
    bool bGroupUsed = true;
    if (m_entries.fn_7100A6B620(in_pItem, &bGroupUsed) && !bGroupUsed) {
        TUnk_SwitchArg group;
        group.m_eGroupType = in_pItem->m_eGroupType;
        group.m_groupID = in_pItem->m_groupID;
        fn_7100A16DE0(group);
    }
}

void TUnk_E5BF98::fn_7100A47A00(TUnk_A6AAE0Item* in_pItem) {
    if (in_pItem->m_eGroupType == 4 && (in_pItem->m_uValue == 0 || in_pItem->m_uValue == 5) &&
        fn_7100A34A00(in_pItem->m_groupID)) {
        return;
    }
    if (m_entries.fn_7100A6B5C0(in_pItem) == AK_Success) {
        TUnk_SwitchArg group;
        group.m_eGroupType = in_pItem->m_eGroupType;
        group.m_groupID = in_pItem->m_groupID;
        fn_7100A16B00(group);
    }
}

AkNodeAuxEntry* AkNodeAuxEntries::fn_7100A46E00(TUnk_A70410* in_pGameObj) {
    if (!m_items) {
        return NULL;
    }
    AkInt32 iLow = 0;
    AkInt32 iHigh = m_length;
    while (iLow < iHigh) {
        AkUInt32 uMid = (AkUInt32)(iLow + iHigh) >> 1;
        if (m_items[uMid].m_pContext->m_rtpcKey.GameObj() < in_pGameObj) {
            iLow = uMid + 1;
        } else {
            iHigh = uMid;
        }
    }
    return m_items + iHigh;
}

bool AkNodeAuxEntries::fn_7100A46E80(const AkNodeAuxEntry& in_entry) {
    TUnk_A70410* pGameObj = in_entry.m_pContext->m_rtpcKey.GameObj();
    AkNodeAuxEntry* pFirst = fn_7100A46E00(pGameObj);
    for (AkNodeAuxEntry* it = pFirst; End() != it && it->m_pContext->m_rtpcKey.GameObj() == pGameObj; ++it) {
        if (it->m_pContext == in_entry.m_pContext) {
            it->m_uIdMask = in_entry.m_uIdMask;
            return false;
        }
    }
    return fn_7100A46CA0(in_entry, pFirst);
}

void fn_7100A47AE0() {
    g_akNodeContexts.Term();
}

void TUnk_A4BE10::fn_7100A47B80() {
    if (!m_pAuxData) {
        return;
    }
    for (AkUInt32 i = 0; m_pAuxData->m_uFlags != 0; ++i) {
        AkUInt64 uBit = 1ULL << i;
        if (m_pAuxData->m_uFlags & uBit) {
            m_pAuxData->m_uFlags &= ~uBit;
        }
    }
    fn_7100A4F410();
}
