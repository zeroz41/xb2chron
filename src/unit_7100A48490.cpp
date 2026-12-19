#include "unit_7100A48490.h"
#include "unit_71009F6DB0.h"  // TUnk_E5BF98 (base of TUnk_E5C650)
#include "unit_7100979E10.h"  // g_uLEngineSyncCount
#include "unit_7100A02D00.h"  // TUnk_A6C680 (the child index's objects)

// Wwise (Audiokinetic) 2024.1 sound engine: the node level TUnk_E5C258 (and, later in the unit, the node root
// TUnk_A4BE10). No symbols, RTTI or donor: names are placeholders.

TUnk_E5C258::TUnk_E5C258() : m_pPropBundle(0), m_uBelowThresholdMode(0), m_uVirtualQueueMode(0), m_uOtherMode(0) {}

TUnk_E5C258::~TUnk_E5C258() {
    fn_7100A537B0();
    if (m_pPropBundle) {
        fn_710096C3B0(2, m_pPropBundle);
    }
    m_pPropBundle = 0;
}


// slot 49
void TUnk_E5C258::fn_7100A49250(AkUInt32 in_propID, TUnk_A70410* in_pGameObj, AkUInt32 in_eValueMeaning,
                                AkReal32 in_fTargetValue, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) {
    TUnk_A6C680* pEntry = fn_7100A4E110(in_pGameObj, true);
    if (pEntry) {
        fn_7100A4D400(pEntry, in_propID, in_fTargetValue, in_eValueMeaning, in_eFadeCurve, in_transitionTime);
    }
}

// slot 51
void TUnk_E5C258::fn_7100A492F0(TUnk_A70410* in_pGameObj, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) {
    TUnk_A6C680* pEntry = fn_7100A4E110(in_pGameObj, true);
    if (pEntry) {
        fn_7100A4D670(pEntry, 0.0f, in_eFadeCurve, in_transitionTime);
    }
}

// slot 53
void TUnk_E5C258::fn_7100A49450(AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) {
    fn_7100A51460(NULL, in_eFadeCurve, in_transitionTime);
    fn_7100A49360(in_eFadeCurve, in_transitionTime);
}

void TUnk_E5C258::fn_7100A49360(AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) {
    TUnk_A6C5A0Map* pMap = m_childIndex.m_pMap;
    if (pMap) {
        for (AkNodeArray<TUnk_A6C5A0Item>::Iterator it = pMap->BeginIt(); it != pMap->EndIt(); ++it) {
            TUnk_A6C680* pObject = (*it).m_pObject;
            TUnk_A6C680Value* pValue = pObject->m_values.FindProp(7);
            if (pValue && pValue->m_fValue != 1.0f) {
                fn_7100A51460(pObject->m_pGameObj, in_eFadeCurve, in_transitionTime);
            }
        }
    }
}

AkUInt32 TUnk_A4BE10::fn_7100A49800() {
    TUnk_A4BE10* pNode = this;
    while (pNode->fn_7100975EB0() && !pNode->m_bOverrideInherited) {
        pNode = pNode->fn_7100975EB0();
    }
    AkInt32 iValue = g_akPropDefaults[0x42].iValue;
    AkInt32* pValue = pNode->m_props.FindProp<AkInt32>(0x42);
    if (pValue) {
        iValue = *pValue;
    }
    if (iValue == 2) {
        return 1;
    }
    return fn_7100A530C0() ? 2 : 0;
}

bool TUnk_A4BE10::fn_7100A49A80() {
    TUnk_A4BE10* pNode = this;
    while (pNode->fn_7100975EB0() && !pNode->m_bOverrideInherited) {
        pNode = pNode->fn_7100975EB0();
    }
    AkInt32 iValue = g_akPropDefaults[0x42].iValue;
    AkInt32* pValue = pNode->m_props.FindProp<AkInt32>(0x42);
    if (pValue) {
        iValue = *pValue;
    }
    return iValue == 1;
}

AKRESULT TUnk_E5C258::fn_7100A4ACF0(TUnk_A4ACF0Params& io_params, bool in_bNewInstance, bool in_bSwitchingBus) {
    AKRESULT eResult = AK_Success;
    if (in_bNewInstance) {
        eResult = fn_7100A52D80(io_params.m_uForwardFlags & 1, io_params.m_pFromNode);
    }
    if (eResult == AK_Success && !io_params.m_bMaxConsidered) {
        if (m_pChildData && !m_pChildData->m_bGlobalLimit) {
            eResult = fn_7100A524C0(io_params, in_bNewInstance);
        } else if (!in_bSwitchingBus) {
            eResult = fn_7100A522A0(io_params, in_bNewInstance);
        }
        io_params.m_bMaxConsidered = m_bStateBit9;
    }
    bool bMaxConsidered = io_params.m_bMaxConsidered;
    if ((io_params.m_uForwardFlags & 1) && m_pOutputBus) {
        io_params.m_bMaxConsidered = false;
        io_params.m_pFromNode = this;
        io_params.m_uForwardFlags &= ~1;
        AKRESULT eBusResult = m_pOutputBus->fn_7100A4ACF0(io_params, in_bNewInstance, in_bSwitchingBus);
        if (eBusResult == AK_MustBeVirtualized) {
            if (eResult == AK_Success) {
                eResult = AK_MustBeVirtualized;
            }
        } else if (eBusResult != AK_Success) {
            eResult = eBusResult;
        }
    }
    if (m_pParent) {
        io_params.m_bMaxConsidered = bMaxConsidered;
        io_params.m_pFromNode = this;
        AKRESULT eParentResult = m_pParent->fn_7100A4ACF0(io_params, in_bNewInstance, in_bSwitchingBus);
        if (eParentResult == AK_MustBeVirtualized) {
            if (eResult == AK_Success) {
                eResult = AK_MustBeVirtualized;
            }
        } else if (eParentResult != AK_Success) {
            eResult = eParentResult;
        }
    }
    return eResult;
}

void TUnk_E5C258::fn_7100A4AE90(TUnk_A4ACF0Params& io_params) {
    fn_7100A52EC0(io_params.m_uForwardFlags & 1, io_params.m_pFromNode);
    if (m_pChildData) {
        if (m_pChildData->m_bGlobalLimit) {
            fn_7100A52470();
        } else {
            fn_7100A52BC0(io_params.m_pGameObj);
        }
    }
    bool bMaxConsidered = io_params.m_bMaxConsidered;
    if ((io_params.m_uForwardFlags & 1) && m_pOutputBus) {
        io_params.m_bMaxConsidered = false;
        io_params.m_pFromNode = this;
        io_params.m_uForwardFlags &= ~1;
        m_pOutputBus->fn_7100A4AE90(io_params);
    }
    if (m_pParent) {
        io_params.m_bMaxConsidered = bMaxConsidered;
        io_params.m_pFromNode = this;
        m_pParent->fn_7100A4AE90(io_params);
    }
}

AkUInt32 TUnk_E5C258::fn_7100A4A820(AkUInt32& out_uMode) {
    TUnk_E5C258* pNode = this;
    while (!pNode->m_bOverrideParent && pNode->fn_7100975EB0()) {
        pNode = static_cast<TUnk_E5C258*>(pNode->fn_7100975EB0());
    }
    out_uMode = pNode->m_uBelowThresholdMode;
    return pNode->m_uVirtualQueueMode;
}

AKRESULT TUnk_E5C258::fn_7100A4A3E0(AkUInt8*& io_pData, AkUInt32& io_ulDataSize) {
    if (AkNodePropBlock::ReadBundle<AkUInt32, 0>(m_props.m_pData, io_pData) != AK_Success) {
        return AK_Fail;
    }
    return AkNodePropBlock::ReadBundle<AkUInt64, 2>(m_pPropBundle, io_pData);
}

AKRESULT TUnk_E5C258::fn_7100A4A720(AkUInt8*& io_pData, AkUInt32& io_ulDataSize) {
    // Bit 54 of the property mask: the first byte (role unproven).
    bool bFlag = AK::ReadBankData<AkUInt8>(io_pData) != 0;
    m_props.m_uMask = (m_props.m_uMask & ~(1ull << 54)) | ((AkUInt64)bFlag << 54);
    AkUInt32 uNumFx = AK::ReadBankData<AkUInt8>(io_pData);
    if (uNumFx) {
        AKRESULT eResult = fn_7100A4D780(uNumFx, 0);
        if (eResult != AK_Success) {
            return eResult;
        }
        for (AkUInt32 i = 0; i < uNumFx; ++i) {
            AkUInt8 uIndex = AK::ReadBankData<AkUInt8>(io_pData);
            AkUInt32 id = AK::ReadBankData<AkUInt32>(io_pData);
            bool bEntryFlag = AK::ReadBankData<AkUInt8>(io_pData) != 0;
            if (id) {
                eResult = fn_7100A4D850(uIndex, id, bEntryFlag, 0);
                if (eResult != AK_Success) {
                    return eResult;
                }
            }
        }
    }
    return AK_Success;
}

TUnk_A0B8D0* TUnk_E5C258::fn_7100A4A9F0(const void* in_pGameObj) {
    // Bits 48..49 of the property mask: the node has its own entry (role unproven); otherwise the parent's answers.
    if (!(m_props.m_uMask & 0x0003000000000000ull) && fn_7100975EB0()) {
        return fn_7100975EB0()->fn_7100A4A9F0(in_pGameObj);
    }
    return m_childIndex.fn_7100A6D000(in_pGameObj);
}

// Slot 66: the bus's body (TUnk_E59980::fn_7100A4ABE0) for a node with its own entry (bits 48..49 of the property
// mask, as slot 65), else the parent's answer.
void TUnk_E5C258::fn_7100A4ABE0(AkUInt32 in_uIndex, AkUInt32 in_uDataIndex, AkUInt32& out_uDataID,
                                const void* in_pGameObj) {
    if (!(m_props.m_uMask & 0x0003000000000000ull) && fn_7100975EB0()) {
        fn_7100975EB0()->fn_7100A4ABE0(in_uIndex, in_uDataIndex, out_uDataID, in_pGameObj);
        return;
    }
    out_uDataID = (AkUInt32)-1;
    TUnk_A0B8D0Entry* pEntry = m_childIndex.fn_7100A6D080(in_uIndex, in_pGameObj);
    if (pEntry) {
        AkIndexablePtr<TUnk_E5A620> pParams = pEntry->fn_7100A0B060();
        if (pParams) {
            out_uDataID =
                in_uDataIndex < pParams->m_mediaIDs.m_length ? pParams->m_mediaIDs.m_items[in_uDataIndex] : (AkUInt32)-1;
        }
    }
}

void TUnk_E5C258::fn_7100A4AF80(AkUInt16 in_uMax) {
    if (m_pChildData) {
        if (m_pChildData->m_bGlobalLimit) {
            m_pChildData->m_uMaxInstances = in_uMax;
        } else {
            for (AkNodeArray<AkNodeObjLimit>::Iterator it = m_pChildData->m_objLimits.BeginIt();
                 it != m_pChildData->m_objLimits.EndIt(); ++it) {
                if ((*it).m_pRecord) {
                    (*it).m_pRecord->m_uMaxInstances = in_uMax;
                }
            }
        }
    }
    m_uMaxInstances = in_uMax;
}

TUnk_E5C650::~TUnk_E5C650() {
    AkUInt64 uMask = 1ULL << 0x35;
    fn_7100A47790(&uMask, true);
}

AkNodeAuxList::AkNodeAuxList() : m_iPriority(0), m_iOffset(0) {}

AkNodeAuxList::~AkNodeAuxList() {}

TUnk_1CBAC8::TUnk_1CBAC8(AkUInt16 in_uMaxVoices, bool in_bKillNewest, bool in_bAllowVirtual)
    : m_uMaxVoices(in_uMaxVoices), m_bKillNewest(in_bKillNewest), m_bAllowVirtual(in_bAllowVirtual),
      m_uVoiceCount(0), m_uCountedVoices(0) {}

void fn_7100A4B2F0() {
    ++g_uLEngineSyncCount;
}

void fn_7100A4B4A0() {}
