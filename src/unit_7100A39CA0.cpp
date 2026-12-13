// Wwise (Audiokinetic) 2024.1 code with no symbols: TUnk_E5B8A0 (AkAudiolib/Common/TUnk_E5B198.h) and the device's
// plug-in context TUnk_E5BCB0 (unit_7100A3BD60.h). The names are not the original's.
#include "AkAudiolib/Common/TUnk_E5B198.h"
#include "unit_71009CF7B0.h"
#include "unit_71009DB180.h"
#include "unit_7100A3BD60.h"
#include "unit_7100ABA820.h"

TUnk_E5B8A0::TUnk_E5B8A0() {}

TUnk_E5B8A0::~TUnk_E5B8A0() {
    m_playbacks.term();
}

bool TUnk_E5B8A0::fn_7100A3A190() {
    return false;
}

TUnk_E5BCB0::TUnk_E5BCB0(TUnk_A3FA40* in_pDevice) : TUnk_A3FA40PluginContext<AK::IAkEffectPluginContext>(in_pDevice) {}

AKRESULT TUnk_E5BCB0::fn_7100A3ADB0(void* in_pData, AkUInt32 in_uDataSize) {
    return AK_Fail;
}

AKRESULT TUnk_E5BCB0::fn_7100A3ADC0(const char* in_pszError, AkUInt32 in_eErrorLevel) {
    return AK_Fail;
}

bool TUnk_E5BCB0::fn_7100A3ADD0() {
    return m_pDevice->m_bPrimary;
}

AKRESULT TUnk_E5BCB0::fn_7100A3ADE0() {
    if (m_pDevice->m_bPrimary) {
        g_pAudioMgr->WakeupEventsConsumer();
        return AK_Success;
    }
    return AK_Fail;
}

AkUInt16 TUnk_E5BCB0::fn_7100A3AE30() {
    return g_platformInitSettings.uMaxBuffersPerPerform;
}

AkUInt8 TUnk_E5BCB0::fn_7100A3AE40() {
    return m_pDevice->m_panner.m_ePanningRule;
}
