#include "unit_7100A3BD60.h"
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
