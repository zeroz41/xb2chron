#include "unit_71009743E0.h"
#include "unit_7100979E10.h"
#include "unit_71009CF7B0.h"
#include "unit_7100971C80.h"  // TUnk_971F40
#include "unit_71009827E0.h"  // TUnk_E55D50 (the bank reader's chunk type 11)
#include "unit_710096F2D0.h"  // fn_7100970840 / fn_71009708C0 (the music engine)

// Wwise (Audiokinetic) 2024.1 interactive music: the child/music context bases and the music node base
// (TUnk_E54108), plus the out-of-line copies of the node bases' inline members this unit emits. No symbols, RTTI or
// donor: names are placeholders.

TUnk_E54098::TUnk_E54098(TUnk_E53FC0* in_pParent) : m_pParent(in_pParent) {}

TUnk_E54098::~TUnk_E54098() {}

void TUnk_E54098::fn_7100974420() {
    m_pParent->fn_7100973690(this);
}

void TUnk_E54098::fn_7100974430() {
    m_pParent->fn_71009736E0(this);
}

TUnk_E54108::TUnk_E54108()
    : m_bOwnProp48(0), m_bOwnProp49(0), m_bOwnTiming(0), m_bProp49Extra(0), m_pEntries(0) {}

TUnk_E54108::~TUnk_E54108() {
    releaseEntries();
}

void TUnk_E54108::fn_7100975980(AkNodeEntryList* io_pList) {
    if (fn_7100975EB0()) {
        static_cast<TUnk_E54108*>(fn_7100975EB0())->fn_7100975980(io_pList);
    }
    AkNodeEntryList* pEntries = m_pEntries;
    if (pEntries) {
        for (AkNodeListEntry* it = pEntries->m_items; it != pEntries->m_items + pEntries->m_length; ++it) {
            AkNodeListEntry* pItem = io_pList->m_items;
            while (pItem != io_pList->m_items + io_pList->m_length) {
                if (pItem->m_uKey == it->m_uKey) {
                    AkNodeListEntry* pLast = io_pList->m_items + io_pList->m_length - 1;
                    if (pItem < pLast) {
                        *pItem = *pLast;
                    }
                    --io_pList->m_length;
                } else {
                    ++pItem;
                }
            }
            io_pList->AddLast(*it);
        }
    }
}

void TUnk_E54108::fn_7100A4CC40(TUnk_A4C490Change* io_pChange) {}

void TUnk_E54108::fn_7100A4CC50(TUnk_A4C490Change* io_pChange) {}

AKRESULT TUnk_E54108::fn_7100A4CE60(TUnk_E5CD48Visitor* in_pWalker) {
    AKRESULT eResult = TUnk_A4BE10::fn_7100A4CE60(in_pWalker);
    if (eResult == AK_Success && m_pEntries) {
        AkNodeEntryList* pList = m_pEntries;
        // A while loop, the step before the result test: the original keeps the end test at the loop's top.
        AkNodeListEntry* it = pList->m_items;
        while (it != pList->m_items + pList->m_length) {
            // Looked up as the indexable (the null test is on it, not on a cast node).
            TUnk_A1F340* pItem = g_pIndex->m_items[0].fn_71009E04C0<TUnk_A1F340>(it->m_uNodeId);
            if (!pItem) {
                return AK_IDNotFound;
            }
            eResult = in_pWalker->fn_7100A5E290(static_cast<TUnk_A4BE10*>(pItem));
            pItem->Release();
            ++it;
            if (eResult != AK_Success) {
                return eResult;
            }
        }
    }
    return eResult;
}

const TUnk_NodeTiming* TUnk_E54108::fn_7100974E80() {
    if (m_bOwnTiming || !fn_7100975EB0()) {
        return &m_timing;
    }
    return static_cast<TUnk_E54108*>(fn_7100975EB0())->fn_7100974E80();
}

bool TUnk_E54108::fn_7100977330(AkNodeActionParams& io_params) {
    AddRef();
    bool bResult = RendererAction(io_params);
    bool bChildren = false;
    // The counts tested in line (IsInUse() merges the two tests into one ccmp).
    if (m_pChildData && (m_pChildData->m_iActiveCount > 0 || m_pChildData->m_iUserCount > 0)) {
        for (AkUInt32 i = m_children.m_length; i > 0; --i) {
            TUnk_A4BE10* pChild = m_children[i - 1];
            if (!io_params.m_bIsFromBus || !pChild->m_pOutputBus) {
                if (pChild->fn_7100977330(io_params)) {
                    bChildren = true;
                }
            }
        }
    }
    Release();
    return bResult || bChildren;
}

bool TUnk_E54108::fn_71009772D0(AkNodeActionParams& io_params) {
    AddRef();
    bool bResult = RendererAction(io_params);
    Release();
    return bResult;
}

void TUnk_E54108::fn_7100975180(TUnk_975C60Params& in_rParams) {
    if (in_rParams.m_eType == 1) {
        return;
    }
    TUnk_975C60::fn_7100975180(in_rParams);
}

void TUnk_E54108::fn_7100975AE0(bool& out_bOwn, AkInt32& out_value, bool& out_bExtra) {
    out_bOwn = m_bOwnProp49;
    AkInt32* pValue = m_props.FindProp<AkInt32>(0x49);
    out_value = pValue ? *pValue : 0;
    out_bExtra = m_bProp49Extra;
}

void TUnk_E54108::fn_7100975B80(bool& out_bOwn, AkInt32& out_value) {
    out_bOwn = m_bOwnProp48;
    AkInt32* pValue = m_props.FindProp<AkInt32>(0x48);
    out_value = pValue ? *pValue : 0;
}

void TUnk_E54108::fn_7100975C20() {}

void TUnk_E54108::fn_7100975C30() {}

AkUInt32 TUnk_E54108::fn_7100975C40() {
    return 0;
}

AKRESULT TUnk_E54528::fn_7100A4CB50(TUnk_A4BE10* in_pChild) {
    AKRESULT eResult = fn_71009F7340(in_pChild);
    if (eResult == AK_Success) {
        bool bExists;
        TUnk_A4BE10** ppChild = m_children.fn_71009780C0(in_pChild->m_key, bExists);
        if (!ppChild) {
            return AK_Fail;
        }
        *ppChild = in_pChild;
        in_pChild->fn_7100A4C490(this);
        AddRef();
    }
    return eResult;
}

AKRESULT TUnk_E54528::fn_7100A4CB60(AkNodeObjectKey in_id) {
    if (!in_id.m_id) {
        return AK_InvalidID;
    }
    TUnk_A4BE10* pChild = fn_7100978260(in_id);
    if (!pChild) {
        return AK_IDNotFound;
    }
    AKRESULT eResult = fn_7100A4CB50(pChild);
    pChild->Release();
    return eResult;
}

void TUnk_E54528::fn_7100A4CB70(TUnk_A4BE10* in_pChild) {
    if (in_pChild->fn_7100975EB0()) {
        in_pChild->fn_7100A4C490(0);
        m_children.Unset(in_pChild->m_key);
        fn_7100A4CBA0(in_pChild);
        Release();
    }
}

void TUnk_E54528::fn_7100A4CB80(AkNodeObjectKey in_id) {
    TUnk_A4BE10** ppChild = m_children.Exists(in_id.m_id);
    if (ppChild) {
        fn_7100A4CB70(*ppChild);
    }
}

void TUnk_E54528::fn_7100A4CC30(const AkNodeObjectKey* in_pKeys, AkUInt32 in_uCount) {
    for (AkUInt32 i = 0; i < in_uCount; ++i) {
        fn_7100A4CB60(in_pKeys[i]);
    }
    if (m_children.m_length > in_uCount) {
        TUnk_A4BE10** it = m_children.m_items;
        while (it != m_children.m_items + m_children.m_length) {
            bool bFound = false;
            for (AkUInt32 i = 0; i < in_uCount; ++i) {
                if ((*it)->m_key == in_pKeys[i].m_id) {
                    bFound = true;
                    break;
                }
            }
            if (bFound) {
                ++it;
            } else {
                fn_7100A4CB70(*it);
            }
        }
    }
}

void TUnk_E54528::fn_7100A4CC80(AkUInt32& io_uNumItems, TUnk_A4CC80Info* out_pInfos, AkUInt32& io_uIndex,
                                AkUInt32 in_iDepth) {
    for (TUnk_A4BE10** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        if (io_uIndex < io_uNumItems) {
            out_pInfos[io_uIndex].m_id = (*it)->m_key;
            out_pInfos[io_uIndex].m_parentId = (*it)->fn_7100975EB0()->m_key;
            out_pInfos[io_uIndex].m_iDepth = in_iDepth;
        }
        ++io_uIndex;
        if (io_uIndex == io_uNumItems) {
            break;
        }
        (*it)->fn_7100A4CC80(io_uNumItems, out_pInfos, io_uIndex, in_iDepth + 1);
        if (io_uIndex == io_uNumItems) {
            break;
        }
    }
}

template <typename T, AkUInt32 N>
T* AkNodeHybridArray<T, N>::fn_71009780C0(AkUInt32 in_key, bool& out_bExists) {
    T* pItem = BinarySearchAdd(in_key, out_bExists);
    if (pItem) {
        return Insert((AkUInt32)(pItem - m_items));
    }
    return AddLast();
}

void TUnk_E54528::fn_7100A4B310(AkNodeArray<TUnk_A6F9E0*>& io_active, AkNodeArray<TUnk_A6F9E0*>& io_inactive,
                                AkNodeArray<TUnk_SwitchArg>& io_gameSyncs, bool in_bIsActive,
                                TUnk_A70410* in_pGameObj, AkUInt32 in_uUpdateGameSync,
                                AkUInt32 in_uNewGameSyncValue) {
    for (TUnk_A4BE10** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        (*it)->fn_7100A4B310(io_active, io_inactive, io_gameSyncs, in_bIsActive, in_pGameObj, in_uUpdateGameSync,
                             in_uNewGameSyncValue);
    }
}

AKRESULT TUnk_E54528::fn_7100A4CE70(TUnk_E5CD48Visitor* in_pWalker) {
    // A while loop with the step in the call: the original keeps the end test at the loop's top (not rotated).
    TUnk_A4BE10** it = m_children.m_items;
    while (it != m_children.m_items + m_children.m_length) {
        AKRESULT eResult = in_pWalker->fn_7100A5E250(*it++);
        if (eResult != AK_Success)
            return eResult;
    }
    return AK_Success;
}

void TUnk_975C60::fn_71009764A0(TUnk_A70410* in_pGameObj, TUnk_A4BE10* in_pNode, AkUInt32 in_playingID) {
    for (TUnk_A4BE10** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        (*it)->fn_71009764A0(in_pGameObj, in_pNode, in_playingID);
    }
}

void TUnk_E54108::fn_7100A48740(AkUInt32 in_id, AkUInt8 in_value) {
    TUnk_E5C258::fn_7100A48740(in_id, in_value);
}

void TUnk_E54108::fn_7100A4F200(AkUInt32 in_id, AkNodeParamTarget* io_pTarget, AkReal32 in_fValue,
                                AkReal32 in_fDelta) {
    if (in_id == 0x21) {
        fn_7100970940(false);
        return;
    }
    TUnk_E5C258::fn_7100A4F200(in_id, io_pTarget, in_fValue, in_fDelta);
}

void TUnk_E54108::fn_71009772E0(AkUInt32 in_id) {
    if (in_id == 0x21) {
        fn_7100970940(false);
    }
}

void TUnk_E54108::fn_7100A4F2E0(bool in_bFlag, AkUInt32 in_uValue) {
    fn_71009772F0(in_bFlag, in_uValue);
}

void TUnk_E54108::fn_7100A4F380(bool in_bFlag, const AkUInt64& in_uMask) {
    fn_7100977300(in_bFlag, in_uMask);
}

AkUInt32 TUnk_E54108::fn_7100A083C0() {
    return 3;
}

// The node bases' inline members, emitted in this unit.

bool TUnk_E5C258::fn_7100976FC0(AkUInt32 in_id) {
    switch (in_id) {
    case 8:
    case 9:
    case 10:
    case 11:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        return (m_props.m_uMask & 0xFF0F00) || !m_pParent;
    case 12:
    case 24:
    case 25:
        return (m_props.m_uMask & 0x3001000) || !m_pParent;
    case 13:
    case 14:
    case 15:
        return m_pOutputBus != 0;
    case 26:
        return (m_props.m_uMask & 0x4000000) || !m_pParent;
    }
    return false;
}

bool TUnk_E5C258::fn_7100977080(AkUInt32 in_id) {
    switch (in_id) {
    case 8:
    case 9:
    case 10:
    case 11:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
        return (m_props.m_uMask & 0xFF0F00) || !m_pParent;
    case 12:
    case 24:
    case 25:
        return (m_props.m_uMask & 0x3001000) || !m_pParent;
    case 13:
    case 14:
    case 15:
        return m_pOutputBus != 0;
    }
    return true;
}

AkUInt16 TUnk_E54528::fn_71009771A0() {
    return m_children.m_length;
}

void TUnk_E54428::fn_7100A08420() {
    fn_7100A1F340(this, 0);
}

AkNodeArray<TUnk_A13410Entry>* TUnk_E54470::fn_7100A12E20() {
    return m_pBlock ? &m_pBlock->m_entries : 0;
}

AkNodeArray<TUnk_A13410Entry>* TUnk_E54470::fn_7100A12E40() {
    return m_pBlock ? &m_pBlock->m_entries : 0;
}

bool TUnk_E54470::fn_7100A12E60() {
    return m_pBlock != 0;
}

TUnk_NodeStateBlock* TUnk_E54470::fn_7100A12E70() {
    return m_pBlock;
}

TUnk_NodeStateBlock* TUnk_E54470::fn_7100A12E80() {
    return m_pBlock;
}

void TUnk_A4BE10::fn_71009772E0(AkUInt32 in_id) {}

void TUnk_A4BE10::fn_71009772F0(bool in_bFlag, AkUInt32 in_uValue) {}

void TUnk_A4BE10::fn_7100977300(bool in_bFlag, const AkUInt64& in_uMask) {}

void TUnk_A4BE10::fn_7100977340(bool in_bA, bool in_bB) {}

TUnk_E54930::TUnk_E54930(TUnk_E565A0* in_pParent) : TUnk_E53FC0(in_pParent), m_pShared(0), m_uOffset(0) {}

TUnk_E54930::~TUnk_E54930() {}

void TUnk_E54930::fn_7100973B40() {
    TUnk_E53FC0::fn_7100973B40();
    if (!m_pParent && m_pShared) {
        m_pShared->fn_71009723C0();
    }
}

TUnk_A4BE10* fn_7100978260(const AkNodeObjectKey& in_key) {
    TUnk_A1F340* pItem;
    if (!in_key.m_bIsBus) {
        pItem = g_pIndex->m_items[0].fn_71009E04C0<TUnk_A1F340>(in_key.m_id);
    } else {
        pItem = g_pIndex->m_items[1].fn_71009E04C0<TUnk_A1F340>(in_key.m_id);
    }
    return static_cast<TUnk_A4BE10*>(pItem);
}

AKRESULT TUnk_E54930::fn_7100978530(TUnk_A70410* in_pGameObj, TUnk_E57C70Source& in_rParams) {
    fn_7100973680();
    if (m_pParent) {
        m_pShared = static_cast<TUnk_E54930*>(m_pParent)->m_pShared;
        return AK_Success;
    }
    return fn_7100970960(this, in_rParams, in_pGameObj);
}

void TUnk_E54930::fn_71009785A0(TUnk_971F40* in_pShared) {
    m_pShared = in_pShared;
}

void TUnk_E54930::fn_71009785B0() {}

AkInt32 TUnk_E54930::fn_71009785C0() {
    AkUInt64 uFirst;
    AkUInt64 uSecond;
    fn_710098B800(&uFirst, &uSecond);
    return static_cast<AkInt32>(uSecond - uFirst);
}

AKRESULT TUnk_E54930::fn_7100978600(AkInt32& io_iSeekTime, bool in_bSnap) {
    return AK_Fail;
}

AKRESULT TUnk_E54930::fn_7100978610(AkReal32& io_fSeekPercent, bool in_bSnap) {
    return AK_Fail;
}

AKRESULT TUnk_E54930::fn_7100978620(TUnk_A56450::SegmentInfo* out_pInfo) {
    TUnk_989F50 window(this, false);
    AKRESULT eResult;
    TUnk_ChainItem* pItem = window.m_iter.m_pItem;
    if (pItem) {
        AkInt64 iNow = m_pShared->m_iTime;
        AkInt64 iOffset = globalOffset();
        AkInt32 iPosition = 0;
        if (pItem->m_pCtx) {
            iPosition = window.m_iter.fn_710098AD40(iNow - window.fn_710098AC20(0) - iOffset);
        }
        eResult = pItem->fn_7100971620(iPosition, m_pShared->m_fSpeed, out_pInfo);
    } else {
        eResult = AK_Fail;
    }
    return eResult;
}

TUnk_E551D8* TUnk_E54930::fn_7100978760(TUnk_E54108** out_ppParentNode) {
    TUnk_989F50 window(this, true);
    TUnk_E551D8* pNode;
    if (window.m_iter.m_pItem) {
        pNode = window.fn_710098A000(out_ppParentNode);
    } else {
        pNode = 0;
        if (out_ppParentNode) {
            *out_ppParentNode = 0;
        }
    }
    return pNode;
}

void TUnk_E54930::fn_71009787E0(AkUInt32 in_uValue) {
    m_uValue = in_uValue;
}

void TUnk_E54930::fn_71009787F0(AkInt64 in_iTime, AkUInt32 in_uFrames) {
    if (!m_pParent) {
        m_pShared->fn_7100972460(in_iTime, in_uFrames);
    }
    fn_7100973740();
}

bool TUnk_E54930::fn_7100978830() {
    return false;
}

bool TUnk_E54930::fn_7100978840(AkUInt32 in_key, AkUInt32 in_uA, AkUInt32 in_uB) {
    return false;
}

bool TUnk_E54930::fn_7100978850(AkUInt32 in_key, const TUnk_CtxBlock* in_pBlock) {
    return false;
}

TUnk_CtxValue* TUnk_E54930::fn_7100978860(AkUInt32 in_key) {
    return 0;
}

AKRESULT fn_7100978870(const TUnk_9EE920Section& in_rSection, TUnk_9EB7D0* in_pSlot, AkUInt32* out_pResult,
                       TUnk_A1F340*& out_pObject) {
    switch (in_rSection.m_eHircType) {
    case 10:
        *out_pResult = 0;
        return g_pBankManager->fn_71009F0760<TUnk_E551D8>(in_rSection, in_pSlot, out_pObject);
    case 11:
        *out_pResult = 0;
        return g_pBankManager->fn_71009F09C0<TUnk_E55D50>(in_rSection, in_pSlot);
    case 12:
        *out_pResult = 0;
        return g_pBankManager->fn_71009F0760<TUnk_E55600>(in_rSection, in_pSlot, out_pObject);
    case 13:
        *out_pResult = 0;
        return g_pBankManager->fn_71009F0760<TUnk_E54A90>(in_rSection, in_pSlot, out_pObject);
    }
    return AK_PartialSuccess;
}

void fn_7100979270(TUnk_9EB7D0* in_pSlot) {
    fn_7100970840(in_pSlot, true);
}

void fn_7100979280(const AkUInt8* in_pData, bool in_bArg2, bool in_bArg3) {
    fn_71009708C0(in_pData, true, in_bArg3);
}

void TUnk_A4BE10::fn_7100A12F10() {
    fn_7100977340(false, false);
}

bool TUnk_A4BE10::fn_7100976490() {
    return true;
}

bool TUnk_A4BE10::fn_7100977330(AkNodeActionParams& io_params) {
    return false;
}

bool TUnk_A4BE10::fn_71009772D0(AkNodeActionParams& io_params) {
    return false;
}

TUnk_A4BE10* TUnk_A4BE10::fn_7100975EB0() {
    return m_pParent;
}

void TUnk_A4BE10::fn_7100977110(AkUInt32 in_id, TUnk_A70410* in_pGameObj, AkReal32 in_fValue) {
    if (m_props.m_uMask & 0x0100FFF800000000ull) {
        fn_7100976840(in_id, in_pGameObj, in_fValue);
    }
}
