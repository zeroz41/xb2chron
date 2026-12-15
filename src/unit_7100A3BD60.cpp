#include "unit_7100A3BD60.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A66EA0.h"
#include "unit_7100ABA820.h"
#include "unit_71009DB180.h"
#include "unit_7100A70AE0.h"
#include "unit_71009CCCF0.h"
#include "unit_7100A987D0.h"

TUnk_E5BE48::~TUnk_E5BE48() {
    if (m_pCaptureFile) {
        m_pCaptureFile->fn_7100A039A0();
    }
}

void TUnk_E5BE48::fn_7100A3C5B0(AkAudioBuffer* in_pBuffer) {
    fn_7100AA1810(in_pBuffer, &m_buffer, 1);
}

bool TUnk_E5BE48::fn_7100A3C5D0() {
    return m_pCaptureFile != 0;
}

AKRESULT TUnk_A3FA40::fn_7100A3C9B0(const AkReal32* in_pfSpeakerAngles, AkUInt32 in_uNumAngles,
                                    AkReal32 in_fHeightAngle) {
    if ((m_uValue & 0xFF9C0000) && in_fHeightAngle < 1e-38f && in_fHeightAngle > -1e-38f) {
        return AK_InvalidParameter;
    }
    return m_panner.fn_7100A82CC0(in_pfSpeakerAngles, in_uNumAngles, in_fHeightAngle);
}

AKRESULT TUnk_A3FA40::fn_7100A3CA00(AkReal32* io_pfSpeakerAngles, AkUInt32& io_uNumAngles,
                                    AkReal32& out_fHeightAngle) {
    if (m_pSink) {
        m_panner.fn_7100A82C10(io_pfSpeakerAngles, io_uNumAngles, out_fHeightAngle);
        return AK_Success;
    }
    return AK_Fail;
}

AKRESULT TUnk_A3FA40::fn_7100A3CA30(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) {
    out_uDevicePlugin = m_uDevicePluginID;
    out_uOutputID = m_bNoOutputID ? 0 : m_uOutputID;
    return AK_Success;
}

void TUnk_A3FA40::fn_7100A3D320() {
    if (m_pSink && m_bSinkRecord) {
        m_pSink->fn_7100A6D7D0(m_record);
    }
}

void fn_7100A3ED70() {
    fn_7100A3ED80(false);
}

TUnk_A3FA40* fn_7100A3F360() {
    for (TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst; pDevice; pDevice = pDevice->m_pNextItem) {
        if (pDevice->m_bPrimary) {
            return pDevice;
        }
    }
    return 0;
}

AKRESULT fn_7100A40360(bool in_bSignaled, bool in_bArg1) {
    AKRESULT eResult = AK_Success;
    for (TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst; pDevice; pDevice = pDevice->m_pNextItem) {
        AKRESULT eDeviceResult = pDevice->fn_7100A3B7E0(false);
        if (eResult == AK_Success && eDeviceResult != AK_Success) {
            eResult = eDeviceResult;
        }
    }
    fn_7100A9A6F0(false);
    g_bOutputDevicesOk = eResult == AK_Success;
    g_bOutputSignaled = in_bSignaled;
    nn::os::SignalEvent(&g_outputEvent);
    return eResult;
}

bool fn_7100A40400() {
    for (TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst; pDevice; pDevice = pDevice->m_pNextItem) {
        if (pDevice->m_eDeviceState != 2) {
            pDevice->m_eDeviceState = 2;
            if (fn_71009CF670()) {
                g_pAudioMgr->WakeupEventsConsumer();
            }
        }
    }
    fn_7100A3ED80(false);
    return !g_bOutputDevicesOk;
}

void fn_7100A404A0() {
    if (!g_bOfflineRendering) {
        __atomic_fetch_add(&g_uOutputRequests, 1, __ATOMIC_SEQ_CST);
        if (g_pAudioMgr) {
            g_pAudioMgr->WakeupEventsConsumer();
        }
    }
}

void fn_7100A404E0() {
    for (TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst; pDevice; pDevice = pDevice->m_pNextItem) {
        pDevice->fn_7100A3C7A0();
    }
    g_outputGains.m_fCurrent = g_outputGains.m_fNext;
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


AKRESULT TUnk_E5BCB0::fn_7100A40630(const void* in_pSource, AkChannelConfig in_inputConfig,
                                    AkChannelConfig in_outputConfig, AkReal32* out_pVolumes) {
    return fn_7100A76BC0(in_pSource, in_inputConfig, in_outputConfig, 0, &m_pDevice->m_panner, out_pVolumes);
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


AKRESULT TUnk_E5BD60::fn_7100A40760(const void* in_pSource, AkChannelConfig in_inputConfig,
                                    AkChannelConfig in_outputConfig, AkReal32* out_pVolumes) {
    return fn_7100A76BC0(in_pSource, in_inputConfig, in_outputConfig, 0, &m_pDevice->m_panner, out_pVolumes);
}
