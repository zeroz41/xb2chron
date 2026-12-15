#include "unit_7100A3BD60.h"
#include "unit_71009F7060.h"  // TUnk_E59980 (the bus of a node's output)
#include "unit_7100ABA820.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100A3AE50 (no symbols, no RTTI): the device's plug-in context
// TUnk_E5BD60 (its table is this unit's .data) and output-device code.

TUnk_E5BD60::TUnk_E5BD60(TUnk_A3FA40* in_pDevice) : TUnk_A3FA40PluginContext<AK::IAkPluginContextBase>(in_pDevice) {}

AKRESULT TUnk_E5BD60::fn_7100A3AE70(void* in_pData, AkUInt32 in_uDataSize) {
    return AK_Fail;
}

AKRESULT TUnk_E5BD60::fn_7100A3AE80(const char* in_pszError, AkUInt32 in_eErrorLevel) {
    return AK_Fail;
}

void TUnk_A3FA40::fn_7100A3B730(bool in_bFlag) {
    m_bFlag = in_bFlag;
}

void TUnk_A3FA40::fn_7100A3B590() {
    m_bCaptureDone = false;
    m_pCaptureNode = NULL;
}

void TUnk_A3FA40::fn_7100A3B450(int in_poolId, TUnk_E5F5A8* in_pNode) {
    if (in_pNode) {
        if (!in_pNode->m_pInputs) {
            const TUnk_A2AB10& output = in_pNode->m_output;
            if (output.m_pDevice ? !output.m_pDevice->m_pOutputBus : output.m_idDevice != 0) {
                TUnk_A3FA40* pDevice = in_pNode->m_output.fn_7100A3FA40();
                if (pDevice && (pDevice->m_pCaptureNode == in_pNode || !pDevice->m_pCaptureNode)) {
                    pDevice->fn_7100A3B590();
                }
            }
        }
        AkDelete(in_poolId, in_pNode);
    }
}

void TUnk_A3FA40::fn_7100A3B4F0() {
    if (m_pCaptureNode) {
        fn_7100A3B450(5, static_cast<TUnk_E5F5A8*>(m_pCaptureNode));
        m_pCaptureNode = NULL;
    }
    m_bCaptureDone = true;
}

void TUnk_A3B740::fn_7100A3B740() {
    m_firstBuffer.fn_7100A04380();
    m_firstBuffer.Clear();
    m_secondBuffer.fn_7100A04380();
    m_secondBuffer.Clear();
    if (m_pFirstBlock) {
        fn_710096C3B0(5, m_pFirstBlock);
        m_pFirstBlock = NULL;
    }
    if (m_pSecondBlock) {
        fn_710096C3B0(5, m_pSecondBlock);
        m_pSecondBlock = NULL;
    }
}

void TUnk_A3FA40::fn_7100A3B5A0(AkIndexablePtr<TUnk_E5A830>& io_pEffectSet) {
    m_pEffectSet.Attach(io_pEffectSet.Detach());
    TUnk_A0B8D0* pList = m_pEffectSet ? m_pEffectSet->fn_7100A10460() : NULL;
    m_bFlag = pList ? pList->m_bFlag : false;
    if (m_pEffectSet) {
        if (TUnk_A0B8D0* pEffects = m_pEffectSet->fn_7100A10460()) {
            for (AkUInt32 i = 0; i < pEffects->m_entries.m_length; ++i) {
                TUnk_A0B8D0Entry* pEntry = pEffects->fn_7100A0B8D0(i);
                bool bExists;
                TUnk_A3D560Item* pItem = m_effects.Set(pEntry->m_index, bExists);
                if (pItem) {
                    pItem->m_bEnabled = pEntry->m_value;
                    fn_7100A3D840(pItem);
                }
            }
        }
    }
    for (AkUInt32 i = 0; i < m_effects.m_uLength;) {
        if (m_effects.m_pItems[i].IsUnused()) {
            m_effects.Erase(i);
        } else {
            ++i;
        }
    }
}
