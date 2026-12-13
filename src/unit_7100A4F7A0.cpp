#include "unit_7100A48490.h"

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

AkInt32 TUnk_A4BE10::fn_7100A51290(AkUInt8 in_index, const void* in_pKey) {
    return m_childIndex.fn_7100A6CE60(in_index, in_pKey, this);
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
