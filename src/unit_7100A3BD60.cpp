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

void TUnk_E5BE48::fn_7100A3C5E0() {
    AkUInt32 uSize = m_buffer.MaxFrames() * m_buffer.channelConfig.uNumChannels * sizeof(AkInt16);
    m_pCaptureFile->fn_7100A03DB0(m_buffer.pData, uSize);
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

AKRESULT fn_7100A3F260(const TUnk_A22960& in_settings) {
    AkNodePool4HybridArray<AkUInt64, 0x10> listeners;  // declared first: the original's frame has it above settings
    TUnk_A22960 settings = in_settings;
    // As in fn_7100A3F600: the device id from in_settings, the share set from the copy.
    bool bDefault = in_settings.m_uDeviceID == 0 || settings.m_uShareSetID == 0;
    if (bDefault) {
        fn_7100A3E000(settings.m_uShareSetID, settings.m_uDeviceID);
    }
    AkUInt64 deviceID = ((AkUInt64)settings.m_uDeviceID << 32) | settings.m_uShareSetID;
    TUnk_A3FA40* pPrimary = fn_7100A3F360();
    if (pPrimary) {
        if (pPrimary->GetOutputDeviceID() == deviceID && pPrimary->m_eDeviceState != 0 &&
            pPrimary->m_uDevicePluginID != 0xB50007) {
            return AK_Success;
        }
        fn_7100A3F3A0(0, pPrimary->m_eDeviceState != 0 && pPrimary->m_uDevicePluginID != 0xB50007);
    }
    return fn_7100A3EA80(deviceID, settings, listeners, true, bDefault);
}

AKRESULT fn_7100A3F600(const TUnk_A22960& in_settings, AkNodePool4HybridArray<AkUInt64, 0x10>& io_listeners) {
    TUnk_A22960 settings = in_settings;
    // The device id from in_settings, the share set from the copy: the original reloads only the device id.
    bool bDefault = in_settings.m_uDeviceID == 0 || settings.m_uShareSetID == 0;
    AKRESULT eResult = fn_7100A3EA80(((AkUInt64)settings.m_uDeviceID << 32) | settings.m_uShareSetID, settings,
                                     io_listeners, false, bDefault);
    if (eResult == AK_PartialSuccess) {
        eResult = AK_Success;
    }
    return eResult;
}

TUnk_A3FA40* fn_7100A3FC40(AkUInt64 in_deviceID) {
    AkUInt32 uDeviceID = (AkUInt32)(in_deviceID >> 32);
    AkUInt32 uShareSet = (AkUInt32)in_deviceID;
    if (uDeviceID == 0 && uShareSet == 0) {
        TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst;
        while (pDevice && !pDevice->m_bPrimary) {
            pDevice = pDevice->m_pNextItem;
        }
        return pDevice;
    }
    if (uShareSet != 0) {
        for (TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst; pDevice; pDevice = pDevice->m_pNextItem) {
            if (pDevice->GetOutputDeviceID() == in_deviceID) {
                return pDevice;
            }
        }
        if (uDeviceID != 0) {
            return 0;
        }
    }
    fn_7100A3E000(uShareSet, uDeviceID);
    AkUInt64 deviceID = ((AkUInt64)uDeviceID << 32) | uShareSet;
    for (TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst; pDevice; pDevice = pDevice->m_pNextItem) {
        if (pDevice->GetOutputDeviceID() == deviceID) {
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

void fn_7100A400A0(const char* in_pszLabel, AkUInt32 in_uSize) {
    char* pszLabel = static_cast<char*>(__builtin_alloca(in_uSize + 1));
    memcpy(pszLabel, in_pszLabel, in_uSize);
    pszLabel[in_uSize] = 0;
    for (TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst; pDevice; pDevice = pDevice->m_pNextItem) {
        if (pDevice->m_pCapture && pDevice->m_pCapture->m_pCaptureFile) {
            pDevice->m_pCapture->m_pCaptureFile->fn_7100A03E10(pszLabel, in_uSize);
        }
    }
}

void TUnk_A3FA40::fn_7100A3BD60(const char* in_pszFile) {
    if (!in_pszFile) {
        return;
    }
    TUnk_E5BE48* pOld = m_pCapture;
    if (pOld) {
        TUnk_E5BE10* pPrev = 0;
        for (TUnk_E5BE10* pItem = m_pCapturesFirst; pItem; pPrev = pItem, pItem = pItem->m_pNextItem) {
            if (pOld == pItem) {
                if (pOld == m_pCapturesFirst) {
                    m_pCapturesFirst = pItem->m_pNextItem;
                } else {
                    pPrev->m_pNextItem = pItem->m_pNextItem;
                }
                if (m_pCapturesLast == pOld) {
                    m_pCapturesLast = pPrev;
                }
                AkDelete(5, pItem);
                break;
            }
        }
        m_pCapture = 0;
    }
    TUnk_E5BE48* pCapture = AkNew(5, TUnk_E5BE48(in_pszFile, this));
    m_pCapture = pCapture;
    if (pCapture) {
        pCapture->m_pNextItem = 0;
        if (m_pCapturesFirst) {
            m_pCapturesLast->m_pNextItem = pCapture;
        } else {
            m_pCapturesFirst = pCapture;
        }
        m_pCapturesLast = pCapture;
    }
}

AKRESULT TUnk_A3FA40::fn_7100A3CB80() {
    AKRESULT eResult;
    if (g_bOfflineRendering) {
        eResult = fn_7100A3B7E0(true);
    } else {
        eResult = fn_7100A3CCA0();
    }
    if (eResult == AK_Success) {
        if (g_pfnDeviceStatusCallback) {
            g_pfnDeviceStatusCallback(fn_71009D2040(), m_settings.m_uShareSetID, m_settings.m_uDeviceID, 0, AK_Success);
        }
        g_pAudioMgr->fn_71009DC2F0();
        return AK_Success;
    }
    for (AkUInt32 i = 0; i < m_effects.m_uLength; ++i) {
        if (m_effects.m_pItems[i].m_pContext) {
            m_effects.m_pItems[i].m_pContext->fn_7100A126C0();
        }
    }
    if (eResult == 0x5A) {
        fn_7100A3B7E0(true);
    } else {
        fn_7100A3B7E0(false);
    }
    return AK_Fail;
}

void fn_7100A3FFA0() {
    for (TUnk_A3FA40* pDevice = g_outputDevices.m_pFirst; pDevice; pDevice = pDevice->m_pNextItem) {
        TUnk_E5BE48* pOld = pDevice->m_pCapture;
        if (pOld) {
            TUnk_E5BE10* pPrev = 0;
            for (TUnk_E5BE10* pItem = pDevice->m_pCapturesFirst; pItem; pPrev = pItem, pItem = pItem->m_pNextItem) {
                if (pOld == pItem) {
                    if (pOld == pDevice->m_pCapturesFirst) {
                        pDevice->m_pCapturesFirst = pItem->m_pNextItem;
                    } else {
                        pPrev->m_pNextItem = pItem->m_pNextItem;
                    }
                    if (pDevice->m_pCapturesLast == pOld) {
                        pDevice->m_pCapturesLast = pPrev;
                    }
                    AkDelete(5, pItem);
                    break;
                }
            }
            pDevice->m_pCapture = 0;
        }
    }
    if (g_pszCaptureFile) {
        fn_710096C3B0(0, g_pszCaptureFile);
        g_pszCaptureFile = 0;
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

AKRESULT TUnk_E5BCB0::fn_7100A40600(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) {
    out_uValue = m_pDevice->m_uValue;
    out_rRecord = m_pDevice->GetRecord();
    return AK_Success;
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

AKRESULT TUnk_E5BD60::fn_7100A40730(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) {
    out_uValue = m_pDevice->m_uValue;
    out_rRecord = m_pDevice->GetRecord();
    return AK_Success;
}


AKRESULT TUnk_E5BD60::fn_7100A40760(const void* in_pSource, AkChannelConfig in_inputConfig,
                                    AkChannelConfig in_outputConfig, AkReal32* out_pVolumes) {
    return fn_7100A76BC0(in_pSource, in_inputConfig, in_outputConfig, 0, &m_pDevice->m_panner, out_pVolumes);
}

void TUnk_ABF600Record::fn_7100A40A90() {
    fn_7100A40B10();
    TermItems();
    TermBuffer();
}

void TUnk_ABF600Record::fn_7100A40B10() {
    fn_710096C3B0(16, m_pScratch);
    m_pScratch = 0;
}

void TUnk_ABF600Record::fn_7100A40B40(AkUInt32 in_uSize) {
    m_pScratch = fn_710096C370(16, in_uSize);
}

TUnk_A3D560Item::~TUnk_A3D560Item() {
    if (m_pContext) {
        m_pContext->fn_7100A126C0();
        if (m_pContext) {
            AkDelete(0, m_pContext);
        }
        m_pContext = 0;
    }
    if (m_pPluginContext) {
        AkDelete(0, m_pPluginContext);
        m_pPluginContext = 0;
    }
}

AKRESULT TUnk_A3FA40::fn_7100A3D760(AkUInt8 in_index, AkUInt32 in_uUsers) {
    TUnk_A3D560Item* pItem;
    if (in_uUsers) {
        bool bExists;
        pItem = m_effects.Set(in_index, bExists);
        if (!pItem) {
            return AK_InsufficientMemory;
        }
    } else {
        pItem = m_effects.Exists(in_index);
        if (!pItem) {
            return AK_Success;
        }
    }
    pItem->m_uUsers = in_uUsers;
    return fn_7100A3D840(pItem);
}

AKRESULT TUnk_A3FA40::fn_7100A3DCA0(AkUInt8 in_index) {
    bool bExists;
    TUnk_A3D560Item* pItem = m_effects.Set(in_index, bExists);
    if (!pItem) {
        return AK_InsufficientMemory;
    }
    AKRESULT eResult = fn_7100A3D840(pItem);
    if (pItem->IsUnused()) {
        m_effects.Unset(in_index);
    }
    return eResult;
}

void TUnk_A3FA40::fn_7100A3DDE0(AkUInt8 in_index, bool in_bValue) {
    TUnk_A3D560Item* pItem;
    if (in_bValue) {
        bool bExists;
        pItem = m_effects.Set(in_index, bExists);
    } else {
        pItem = m_effects.Exists(in_index);
    }
    if (pItem) {
        pItem->m_bEnabled = in_bValue;
    }
}
