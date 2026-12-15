#include "unit_7100A48490.h"
#include "unit_71009F6DB0.h"  // TUnk_E5BF98 (base of TUnk_E5C650)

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

TUnk_E5C650::~TUnk_E5C650() {
    AkUInt64 uMask = 1ULL << 0x35;
    fn_7100A47790(&uMask, true);
}

AkNodeAuxList::AkNodeAuxList() : m_iPriority(0), m_iOffset(0) {}

AkNodeAuxList::~AkNodeAuxList() {}
