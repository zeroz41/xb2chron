#include "unit_7100A3BD60.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A66EA0.h"
#include "unit_7100ABA820.h"

AKRESULT TUnk_A3FA40::fn_7100A3CA00(AkReal32* io_pfSpeakerAngles, AkUInt32& io_uNumAngles,
                                    AkReal32& out_fHeightAngle) {
    if (m_pSink) {
        m_panner.fn_7100A82C10(io_pfSpeakerAngles, io_uNumAngles, out_fHeightAngle);
        return AK_Success;
    }
    return AK_Fail;
}

AK::IAkGlobalPluginContext* TUnk_E5BCB0::GlobalContext() const {
    return fn_71009D2040();
}

TUnk_E60148* TUnk_E5BCB0::fn_7100A40550() {
    return 0;
}

AKRESULT TUnk_E5BCB0::fn_7100A40560(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) {
    out_uOutputID = m_uOutputID;
    out_uDevicePlugin = m_uDeviceID;
    return AK_Success;
}

void TUnk_E5BCB0::fn_7100A40580(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) {
    out_rpData = 0;
    out_rDataSize = 0;
}

void TUnk_E5BCB0::fn_7100A40590(void*& out_rpData, AkUInt32& out_rDataSize) {
    out_rpData = 0;
    out_rDataSize = 0;
}

bool TUnk_E5BCB0::fn_7100A405A0() {
    return false;
}

AkReal32 TUnk_E5BCB0::fn_7100A405B0() {
    return 1.0f;
}

AKRESULT TUnk_E5BCB0::fn_7100A405C0(AkUInt32& out_uValue) {
    out_uValue = m_pDevice->m_uValue;
    return AK_Success;
}

TUnk_A6C1C0* TUnk_E5BCB0::fn_7100A405E0() {
    return fn_7100A6C150();
}

AkUInt32 TUnk_E5BCB0::fn_7100A405F0() {
    return 0;
}


AK::IAkGlobalPluginContext* TUnk_E5BD60::GlobalContext() const {
    return fn_71009D2040();
}

TUnk_E60148* TUnk_E5BD60::fn_7100A40680() {
    return 0;
}

AKRESULT TUnk_E5BD60::fn_7100A40690(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) {
    out_uOutputID = m_uOutputID;
    out_uDevicePlugin = m_uDeviceID;
    return AK_Success;
}

void TUnk_E5BD60::fn_7100A406B0(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) {
    out_rpData = 0;
    out_rDataSize = 0;
}

void TUnk_E5BD60::fn_7100A406C0(void*& out_rpData, AkUInt32& out_rDataSize) {
    out_rpData = 0;
    out_rDataSize = 0;
}

bool TUnk_E5BD60::fn_7100A406D0() {
    return false;
}

AkReal32 TUnk_E5BD60::fn_7100A406E0() {
    return 1.0f;
}

AKRESULT TUnk_E5BD60::fn_7100A406F0(AkUInt32& out_uValue) {
    out_uValue = m_pDevice->m_uValue;
    return AK_Success;
}

TUnk_A6C1C0* TUnk_E5BD60::fn_7100A40710() {
    return fn_7100A6C150();
}

AkUInt32 TUnk_E5BD60::fn_7100A40720() {
    return 0;
}
