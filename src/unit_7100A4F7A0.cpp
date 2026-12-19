#include "unit_7100A48490.h"
#include "unit_71009F7060.h"  // TUnk_E59980

#include "unit_7100A02D00.h"  // TUnk_A0B320
#include "unit_71009F6DB0.h"  // TUnk_E5C650

// Wwise (Audiokinetic) 2024.1 sound engine: more of the node hierarchy's root TUnk_A4BE10 (it reads like the SDK's
// CAkParameterNodeBase; inferred). No symbols, RTTI or donor: names are placeholders.

void TUnk_A4BE10::fn_7100A4F7A0(bool in_bOverride) {
    m_bOverrideParent = in_bOverride;
}

bool TUnk_A4BE10::fn_7100A503D0() const {
    return m_bStateBit1;
}

AKRESULT TUnk_A4BE10::fn_7100A4A890(AkUInt8*& io_pData) {
    return AK_NotImplemented;
}

AkInt32 TUnk_A4BE10::fn_7100A51290(AkUInt8 in_index, TUnk_A70410* in_pGameObj) {
    return m_childIndex.fn_7100A6CE60(in_index, in_pGameObj, this);
}

bool TUnk_A4BE10::fn_7100A520F0(bool in_bBoth) {
    bool bResult = fn_7100A4D000();
    AkNodeChildData* pChildData = m_pChildData;
    if (pChildData) {
        ++pChildData->m_iUserCount;
        if (in_bBoth)
            ++pChildData->m_iUserCount2;
    }
    return bResult;
}

bool TUnk_A4BE10::fn_7100A530C0() {
    TUnk_A4BE10* pNode = this;
    TUnk_A4BE10* pParent;
    while ((pParent = pNode->fn_7100975EB0()) != 0 && !pNode->m_bOverrideInherited)
        pNode = pParent;
    return pNode->m_bInherited;
}

bool TUnk_A4BE10::fn_7100A51F40(AkUInt32 in_id, AkNodeArray<AkUInt32>& io_ids, bool in_bBusChecked) {
    if (fn_7100A88260(in_id, io_ids)) {
        return true;
    }
    if (!in_bBusChecked && m_pOutputBus) {
        if (static_cast<TUnk_E59980*>(m_pOutputBus)->fn_7100A01D20(in_id, io_ids)) {
            return true;
        }
        in_bBusChecked = true;
    }
    if (fn_7100975EB0()) {
        return fn_7100975EB0()->fn_7100A51F40(in_id, io_ids, in_bBusChecked);
    }
    return false;
}

bool TUnk_A4BE10::fn_7100A53120(TUnk_E54428* in_pNode) {
    if (in_pNode == this)
        return false;
    if (m_pParent)
        return m_pParent->fn_7100A53120(in_pNode);
    return false;
}

void TUnk_A4BE10::fn_7100A4FFA0(AkUInt8 in_id, AkInt32& out_value) {
    AkInt32* pValue = m_props.FindProp<AkInt32>(in_id);
    out_value = pValue ? *pValue : 0;
}

void TUnk_A4BE10::fn_7100A50000(AkUInt8 in_id, AkInt32& out_value) {
    AkInt32* pValue = m_props.FindProp<AkInt32>(in_id);
    out_value = pValue ? *pValue : 0;
}

AkReal32* TUnk_A4BE10::fn_7100A50220(AkUInt32 in_index) {
    return m_props.FindProp<AkReal32>(in_index + 0x4C);
}

// Reads like the SDK's IncrementActivityCount(in_flagForwardToBus) (inferred): bit 0 forwards the count to the output
// bus, which then takes it off for the parents.
bool TUnk_A4BE10::fn_7100A52050(AkUInt16 in_uForwardFlags) {
    bool bResult = fn_7100A520F0(in_uForwardFlags & 1);
    if ((in_uForwardFlags & 1) && m_pOutputBus) {
        in_uForwardFlags &= ~1;
        bResult &= m_pOutputBus->fn_7100A52050(1);
    }
    if (m_pParent)
        bResult &= m_pParent->fn_7100A52050(in_uForwardFlags);
    return bResult;
}

void TUnk_A4BE10::fn_7100A51820(AkUInt32 in_id) {
    if (!m_pAuxData)
        return;
    TUnk_A6AAE0Item* pTaken;
    if (m_ownedEntries.fn_7100A6B120(in_id, pTaken)) {
        fn_7100A518C0(pTaken);
        // A copy: the taken pointer escaped to fn_7100A6B120, and the original does not reload it after the frees.
        TUnk_A6AAE0Item* pItem = pTaken;
        if (pItem) {
            pItem->reset();
            AkDelete(2, pItem);
        }
    }
}

void TUnk_A4BE10::fn_7100A51C60(TUnk_E5BF98* in_pContext, const AkUInt64* in_pMask) {
    if (!m_pAuxData)
        return;
    AkUInt64 uBlockMask = m_pBlock ? m_pBlock->m_uMask : 0;
    AkUInt64 uNodeMask = m_pAuxData->m_uFlags | uBlockMask | m_pAuxData->m_uIdMask;
    AkUInt64 uMask = *in_pMask & uNodeMask;
    if (!uMask) {
        fn_7100A46F40(&m_pAuxData->m_entries, in_pContext);
        return;
    }
    AkNodeAuxEntry entry;
    entry.m_uIdMask = uMask;
    entry.m_pContext = in_pContext;
    m_pAuxData->m_entries.fn_7100A46E80(entry);
    for (TUnk_A6AAE0Item** it = m_ownedEntries.m_items; it != m_ownedEntries.m_items + m_ownedEntries.m_length; ++it) {
        // The value is the item's bit index here: the original reads only its low byte.
        if ((uMask >> static_cast<AkUInt8>((*it)->m_uValue)) & 1)
            in_pContext->fn_7100A47A00(*it);
    }
}

void TUnk_A4BE10::fn_7100A51EC0(TUnk_E5BF98* in_pTarget) {
    if (!m_pAuxData)
        return;
    fn_7100A46F40(&m_pAuxData->m_entries, in_pTarget);
    for (TUnk_A6AAE0Item** it = m_ownedEntries.m_items; it != m_ownedEntries.m_items + m_ownedEntries.m_length; ++it)
        in_pTarget->fn_7100A47A80(*it);
}

void TUnk_E5C258::fn_7100A537B0() {
    if (m_pSubscriber)
        m_pSubscriber->fn_7100A1F070();
}

TUnk_A1EFB0Ref* TUnk_A4BE10::fn_7100A537C0() {
    TUnk_A4BE10* pNode = this;
    while (!pNode->m_pSubscriber) {
        if (!pNode->fn_7100975EB0())
            return 0;
        pNode = pNode->fn_7100975EB0();
    }
    return &pNode->m_pSubscriber->m_ref;
}

AKRESULT TUnk_A4BE10::fn_7100A50270(AkUInt8 in_index, AkUInt32 in_id, bool in_bFlag, AkInt32 in_iLevel) {
    AKRESULT eResult = m_childList.fn_7100A0BF40(in_index);
    if (eResult != AK_Success)
        return eResult;
    TUnk_A0B320* pBlock = m_childList.m_pBlock;
    AkInt32 iLevel = pBlock ? pBlock->m_header : 0;
    if (iLevel <= in_iLevel)
        m_childIndex.fn_7100A6D120(in_index, in_id, in_bFlag);
    return m_childList.fn_7100A0B4A0(in_index, in_id, in_bFlag, in_iLevel);
}

bool TUnk_A4BE10::fn_7100A53000(AkInt32& out_value) {
    TUnk_A4BE10* pNode = this;
    for (;;) {
        TUnk_A4BE10* pParent = pNode->fn_7100975EB0();
        // The flag is tested first: the original reads it whether or not there is a parent (one ccmp).
        if (pNode->m_bOverrideProp41 || !pParent)
            break;
        pNode = pParent;
    }
    AkInt32* pValue = pNode->m_props.FindProp<AkInt32>(0x41);
    out_value = pValue ? *pValue : 60;
    return pNode->m_bProp41Flag;
}

// Slot 37's first call (inferred the SDK's play-count increment): counts the instance in the child data and the child
// node it came through (a key/count list; a new key starts at 1).
AKRESULT TUnk_A4BE10::fn_7100A52D80(bool in_bBoth, TUnk_A4BE10* in_pFromNode) {
    AKRESULT eResult = fn_7100A4D000() ? AK_Success : AK_Fail;
    AkNodeChildData* pChildData = m_pChildData;
    if (pChildData) {
        ++pChildData->m_iActiveCount;
        if (in_bBoth)
            ++pChildData->m_iActiveCount2;
        eResult = AK_Success;
        if (in_pFromNode) {
            AkNodeArray<AkNodeActiveChild>& children = pChildData->m_activeChildren;
            AkNodeActiveChild child;
            child.m_pNode = in_pFromNode;
            AkNodeArray<AkNodeActiveChild>::Iterator it = children.FindEx(child);
            if (it == children.EndIt()) {
                child.m_uCount = 1;
                if (!children.AddLast(child))
                    eResult = AK_InsufficientMemory;
            } else {
                ++(*it).m_uCount;
            }
        }
    }
    return eResult;
}

AkUInt64 TUnk_E5C650::fn_71009FD660() const {
    return 1ULL << 0x35;
}

void TUnk_E5C650::fn_7100A43800(AkNodeParamTarget* io_pTarget, AkUInt32 in_paramID, AkUInt32 in_uArg2, AkReal32 in_fValue,
                                AkReal32 in_fArg) {
    if (in_paramID == 0x35)
        m_iProp35Value = (AkInt16)in_fValue;
}

void TUnk_A4BE10::fn_7100A518C0(TUnk_A6AAE0Item* in_pItem) {
    // The value is the item's bit index here: the original reads only its low byte.
    AkUInt8 uBit = static_cast<AkUInt8>(in_pItem->m_uValue);
    if (uBit == 0x30) {
        for (TUnk_A6AAE0Item** it = m_ownedEntries.m_items; it != m_ownedEntries.m_items + m_ownedEntries.m_length;
             ++it) {
            if (static_cast<AkUInt8>((*it)->m_uValue) == 0x30)
                return;
        }
    } else {
        TUnk_A6AAE0Item** ppEntry = m_ownedEntries.fn_7100A6B1E0(uBit);
        if (m_ownedEntries.m_items + m_ownedEntries.m_length != ppEntry)
            return;
    }
    AkNodeAuxData* pAuxData = m_pAuxData;
    pAuxData->m_uFlags &= ~(1ULL << uBit);
    if (pAuxData->m_uFlags == 0 && m_pAuxData->m_uIdMask == 0 && !m_pBlock) {
        AkDelete(2, m_pAuxData);
        m_pAuxData = 0;
    }
}

// fn_7100A52800's per-game-object context map (AkNodeChildData's first member): its out-of-line Set.
template TUnk_E5C650** AkStateMap<TUnk_A70410*, TUnk_E5C650*>::Set(TUnk_A70410* in_key, TUnk_E5C650* const& in_item);

AKRESULT TUnk_A4BE10::fn_7100A515A0(AkUInt32 in_uCount) {
    return m_ownedEntries.Reserve(in_uCount);
}

AkNodePriority TUnk_A4BE10::fn_7100A4F7C0(TUnk_A70410* in_pGameObj) {
    if (fn_7100975EB0() && !(m_props.m_uMask & (1ULL << 6)))
        return fn_7100975EB0()->fn_7100A4F7C0(in_pGameObj);
    AkNodePriority priority;
    TUnk_SwitchRtpcKey key;
    key.GameObj() = in_pGameObj;
    AkReal32* pPriority = m_props.FindProp<AkReal32>(6);
    AkReal32 fPriority = pPriority ? *pPriority : 50.0f;
    fPriority = fn_7100A4B320(TUnk_StateKey(6), key) + fPriority;
    priority.m_fPriority = AkNodeIsFinite(fPriority) ? fPriority : 50.0f;
    AkReal32 fOffset = 0.0f;
    if (m_bPending) {
        AkReal32* pOffset = m_props.FindProp<AkReal32>(0x39);
        fOffset = pOffset ? *pOffset : -10.0f;
    }
    priority.m_fDistanceOffset = AkNodeIsFinite(fOffset) ? fOffset : 0.0f;
    return priority;
}

// fn_7100A4FE80: m_props' out-of-line SetProp (its caller fn_7100A4F940 is not written yet; the values are the
// 4-byte property values, passed in x2 as the union).
template AKRESULT AkNodePropBlock::SetProp<TUnk_C44958Value>(AkUInt8 in_id, TUnk_C44958Value in_value);
