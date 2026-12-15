// Wwise (Audiokinetic) 2024.1 code with no symbols: members of the node root TUnk_A4BE10 (see unit_7100A48490.h; the
// names are not the original's).
#include "unit_7100A48490.h"
#include "unit_71009F6DB0.h"
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew
#include "unit_7100A924E0.h"  // TUnk_1CBA30 (the renderer's node list)

AKRESULT TUnk_A4BE10::fn_7100A4D340() {
    if (m_pChildData && !m_pChildData->m_bInRendererList) {
        AKRESULT eResult = TUnk_1CBA30::fn_7100A92740(this);
        if (eResult == AK_Success) {
            m_pChildData->m_bInRendererList = 1;
        }
        return eResult;
    }
    return AK_Success;
}

void TUnk_A4BE10::fn_7100A4D3B0() {
    if (m_pChildData && m_pChildData->m_bInRendererList && m_pChildData->m_iUserCount == 0) {
        TUnk_1CBA30::fn_7100A92920(this);
        m_pChildData->m_bInRendererList = 0;
    }
}

TUnk_A6C680* TUnk_A4BE10::fn_7100A4E110(const void* in_pKey, bool in_bCreate) {
    return m_childIndex.fn_7100A6C680(in_pKey, this, in_bCreate);
}

bool TUnk_A4BE10::fn_7100A4EF90(const AkUInt8* in_pId) {
    AkNodeAuxData* pAux = fn_7100A4F060();
    if (!pAux) {
        return false;
    }
    AkUInt8 id = *in_pId;
    AkUInt64 uOld = pAux->m_uIdMask;
    AkUInt64 uBit = 1ULL << id;
    pAux->m_uIdMask = uOld | uBit;
    if (uOld & uBit) {
        return false;
    }
    // The counts are tested in place: through IsInUse() the original's two branches become a ccmp.
    if (m_pChildData && (m_pChildData->m_iActiveCount > 0 || m_pChildData->m_iUserCount > 0)) {
        fn_7100A47D00(true);
    }
    return true;
}

AkNodeAuxData* TUnk_A4BE10::fn_7100A4F060() {
    if (!m_pAuxData) {
        m_pAuxData = AkNew(2, AkNodeAuxData());
    }
    return m_pAuxData;
}

void TUnk_A4BE10::fn_7100A4F410() {
    if (m_pAuxData) {
        AkDelete(2, m_pAuxData);
    }
    m_pAuxData = 0;
}

void TUnk_A4BE10::fn_7100A4F0C0(AkUInt32 in_id, AkNodeParamTarget* io_pTarget, TUnk_A70410* in_pGameObj,
                                AkReal32 in_fValue, AkReal32 in_fDelta) {
    io_pTarget->m_nodeKey = m_key;
    io_pTarget->m_bKindIs4 = fn_7100A083C0() == 4;
    AkUInt64 uBit = 1ULL << in_id;
    AkNodeAuxEntry* it = m_pAuxData->m_entries.fn_7100A46E00(in_pGameObj);
    AkNodeAuxEntry* end = m_pAuxData->m_entries.End();
    if (in_pGameObj) {
        for (; it != end && it->m_pContext->m_rtpcKey.GameObj() == in_pGameObj; ++it) {
            if (it->m_uIdMask & uBit) {
                it->m_pContext->fn_7100A47350(io_pTarget, in_id, in_fValue, in_fDelta);
            }
        }
    } else {
        // end first: the original compares end with the found entry (cmp end, it) before both loops.
        for (; end != it; ++it) {
            if (it->m_uIdMask & uBit) {
                it->m_pContext->fn_7100A47350(io_pTarget, in_id, in_fValue, in_fDelta);
            }
        }
    }
}

void TUnk_A4BE10::fn_7100A4F200(AkUInt32 in_id, AkNodeParamTarget* io_pTarget, AkReal32 in_fValue,
                                AkReal32 in_fDelta) {
    io_pTarget->m_nodeKey = m_key;
    io_pTarget->m_bKindIs4 = fn_7100A083C0() == 4;
    AkUInt64 uBit = 1ULL << in_id;
    for (AkNodeAuxEntry *it = m_pAuxData->m_entries.Begin(), *end = m_pAuxData->m_entries.End(); it != end; ++it) {
        if (it->m_uIdMask & uBit) {
            it->m_pContext->fn_7100A47350(io_pTarget, in_id, in_fValue, in_fDelta);
        }
    }
}

void TUnk_A4BE10::fn_7100A4F2E0(bool in_bFlag, AkUInt32 in_uValue) {
    if (m_pAuxData) {
        for (AkNodeAuxEntry* it = m_pAuxData->m_entries.Begin(); it != m_pAuxData->m_entries.End(); ++it) {
            it->m_pContext->fn_710097BCA0(in_bFlag, in_uValue);
        }
    }
}

void TUnk_A4BE10::fn_7100A4F380(bool in_bFlag, const AkUInt64& in_uMask) {
    if (m_pAuxData) {
        for (AkNodeAuxEntry* it = m_pAuxData->m_entries.Begin(); it != m_pAuxData->m_entries.End(); ++it) {
            it->m_pContext->fn_710097BCB0(in_bFlag, in_uMask);
        }
    }
}

AKRESULT TUnk_A4BE10::fn_7100A4D780(AkUInt32 in_uCount, AkInt32 in_iPriority) {
    if (!m_pAuxList) {
        m_pAuxList = AkPlacementNew(fn_710096C370(2, sizeof(AkNodeAuxList))) AkNodeAuxList;
        if (!m_pAuxList) {
            return AK_InsufficientMemory;
        }
    }
    if (m_pAuxList->m_iPriority <= in_iPriority) {
        m_pAuxList->m_iPriority = in_iPriority;
        m_pAuxList->m_pItems = static_cast<AkNodeAuxListItem*>(fn_710096C370(2, in_uCount * (AkUInt32)sizeof(AkNodeAuxListItem)));
        if (!m_pAuxList->m_pItems) {
            return AK_InsufficientMemory;
        }
        m_pAuxList->m_iOffset = in_uCount;
    }
    return AK_Success;
}

AKRESULT TUnk_A4BE10::fn_7100A4D850(AkUInt32 in_uIndex, AkUInt32 in_id, bool in_bFlag, AkInt32 in_iPriority) {
    if (m_pAuxList->m_iPriority <= in_iPriority) {
        m_pAuxList->m_iPriority = in_iPriority;
        AkNodeAuxListItem& item = m_pAuxList->m_pItems[in_uIndex];
        if (item.m_bFlag != in_bFlag || item.m_id != in_id) {
            item.m_bFlag = in_bFlag;
            item.m_id = in_id;
        }
    }
    return AK_Success;
}

AkInt32 TUnk_A4BE10::fn_7100A4D8A0() {
    AkInt32 iTotal = 0;
    fn_7100A4D8E0(iTotal);
    return iTotal;
}

void TUnk_A4BE10::fn_7100A4E2E0(const void* in_pKey) {
    fn_7100A4DFA0(m_childList.fn_7100A0B7D0(), in_pKey, false);
}

AkInt32 TUnk_A4BE10::fn_7100A4EF80(TUnk_A70410* in_pGameObj) {
    return m_childIndex.fn_7100A6CD20(in_pGameObj, this);
}
