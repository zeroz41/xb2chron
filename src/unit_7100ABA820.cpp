// Wwise (Audiokinetic) voice pipeline mixing nodes (no symbols, no RTTI): TUnk_E5F2D0 and TUnk_E5F358. The names
// are not the original's.
#include "unit_7100ABA820.h"
#include "unit_71009F7060.h"  // TUnk_E59980 (the bus of m_output)
#include "unit_7100A987D0.h"
#include "AK/Tools/Common/AkMath.h"  // FastdBToLin
#include "AkAudiolib/Common/AkVBAP.h"

TUnk_E5F2D0::~TUnk_E5F2D0() {}

void TUnk_E5F2D0::fn_7100ABAEF0(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) {
    out_uOutputID = out_uDevicePlugin = ~0u;
    TUnk_A3FA40* pOutput = m_output.fn_7100A3FA40();
    if (pOutput) {
        pOutput->fn_7100A3CA30(out_uOutputID, out_uDevicePlugin);
    }
}

AKRESULT TUnk_E5F358::fn_7100ABD050(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) {
    fn_7100ABAEF0(out_uOutputID, out_uDevicePlugin);
    return AK_Success;
}

void TUnk_E5F358::fn_7100ABD100(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) {
    TUnk_E5EBB8Media* pEntry = m_media.Find(in_uIndex);
    if (pEntry != m_media.End()) {
        out_rDataSize = pEntry->m_media.m_uSize;
        out_rpData = pEntry->m_media.m_pData;
        return;
    }
    out_rpData = 0;
    out_rDataSize = 0;
}

void TUnk_E5F358::fn_7100ABD1F0(void*& out_rpData, AkUInt32& out_rDataSize) {
    out_rpData = 0;
    out_rDataSize = 0;
}

AKRESULT TUnk_E5F358::fn_7100ABDF90(void* in_pData, AkUInt32 in_uDataSize) {
    return AK_Fail;
}

bool TUnk_E5F358::fn_7100ABDFB0() {
    return false;
}

AKRESULT TUnk_E5F358::fn_7100ABDFD0(const char* in_pszError, AkUInt32 in_eErrorLevel) {
    return AK_Fail;
}

AkReal32 TUnk_E5F358::fn_7100ABDFF0() {
    return AK::FastdBToLin(m_fVolumeDB);
}

TUnk_A6C1C0* TUnk_E5F358::fn_7100ABE340() {
    return fn_7100A6C150();
}

AkUInt32 TUnk_E5F358::fn_7100AC3D10() {
    TUnk_E59980* pDevice = m_output.m_pDevice;
    return pDevice ? pDevice->m_key : 0;
}

void TUnk_E5F358::fn_7100AC3D40(AkUInt32 in_uValue) {
    m_uMixerSetting = in_uValue;
}

AkUInt16 TUnk_E5F358::fn_7100ABE360() {
    return 0;
}

AKRESULT TUnk_E5F358::fn_7100ABE380(AkReal32* io_pfSpeakerAngles, AkUInt32& io_uNumAngles,
                                    AkReal32& out_fHeightAngle) {
    TUnk_A3FA40* pDevice = m_output.fn_7100A3FA40();
    if (pDevice) {
        return pDevice->fn_7100A3CA00(io_pfSpeakerAngles, io_uNumAngles, out_fHeightAngle);
    }
    return AK_Fail;
}

AKRESULT TUnk_E5F358::fn_7100ABE280(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) {
    TUnk_A3FA40* pDevice = m_output.fn_7100A3FA40();
    if (pDevice) {
        out_uValue = pDevice->m_uValue;
        out_rRecord = pDevice->GetRecord();
        return AK_Success;
    }
    return AK_Fail;
}

AKRESULT TUnk_E5F358::fn_7100ABE7A0(AkReal32 in_fAngle, AkChannelConfig in_outputConfig, AkReal32 in_fCenterPerc,
                                    AkReal32* out_pVolumes) {
    TUnk_A3FA40* pDevice = m_output.fn_7100A3FA40();
    if (pDevice) {
        return pDevice->m_panner.fn_7100A81720(in_fAngle, in_outputConfig, in_fCenterPerc, out_pVolumes);
    }
    return AK_Fail;
}

AKRESULT TUnk_E5F358::fn_7100ABE880(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pPoints,
                                    AkUInt32 in_uNumPoints, TUnk_A95170*& out_pPannerData) {
    // AK_PLUGIN_NEW: the original passes this file name and line (the string is in this unit's .rodata).
    TUnk_A95170* pPannerData = new (in_pAllocator, "../Common\\AkVBAP.h", 193) TUnk_A95170;
    if (pPannerData && pPannerData->fn_7100A959C0(in_pAllocator, in_pPoints, in_uNumPoints, true) != AK_Success) {
        AkPluginDelete(in_pAllocator, pPannerData);
        pPannerData = 0;
    }
    out_pPannerData = pPannerData;
    return pPannerData ? AK_Success : AK_Fail;
}

AKRESULT TUnk_E5F358::fn_7100ABEA00(TUnk_A95170* in_pPannerData, AkReal32 in_fAzimuth, AkReal32 in_fElevation,
                                    AkUInt32 in_uNumChannels, AkReal32* out_pVolumes) {
    in_pPannerData->fn_7100A96280(in_uNumChannels, out_pVolumes, in_fAzimuth, in_fElevation);
    return AK_Success;
}

AKRESULT TUnk_E5F358::fn_7100ABEA60(AK::IAkPluginMemAlloc* in_pAllocator, TUnk_A95170* in_pPannerData) {
    in_pPannerData->fn_7100A95E50(in_pAllocator);
    AkPluginDelete(in_pAllocator, in_pPannerData);
    return AK_Success;
}

AKRESULT TUnk_E5F358::fn_7100ABEB00(AkUInt32 in_uKey, const void* in_pLayout) {
    TUnk_A3FA40* pDevice = m_output.fn_7100A3FA40();
    if (pDevice) {
        return pDevice->m_panner.fn_7100A833C0(in_uKey, in_pLayout, m_pCtx->m_uPannerKey);
    }
    return AK_Fail;
}

void TUnk_E5F358::fn_7100ABEBE0(AkUInt32 in_uKey) {
    TUnk_A3FA40* pDevice = m_output.fn_7100A3FA40();
    if (pDevice) {
        pDevice->m_panner.fn_7100A83920(in_uKey, m_pCtx->m_uPannerKey);
    }
}

AKRESULT TUnk_E5F358::fn_7100ABF270(const void* in_pSource, AkChannelConfig in_inputConfig,
                                    AkChannelConfig in_outputConfig, AkReal32* out_pVolumes) {
    TUnk_A3FA40* pDevice = m_output.fn_7100A3FA40();
    AkUInt32 uPannerKey = in_outputConfig.eConfigType == 0 ? m_pCtx->m_uPannerKey : 0;
    return fn_7100A76BC0(in_pSource, in_inputConfig, in_outputConfig, uPannerKey, pDevice ? &pDevice->m_panner : 0,
                         out_pVolumes);
}

AkUInt64 TUnk_E5F358::fn_7100ACEA20() {
    return m_output.fn_7100A2A940();
}

AK::IAkGlobalPluginContext* TUnk_E5F358::GlobalContext() const {
    return fn_71009D2040();
}

AkUInt32 TUnk_E5F358::fn_7100AC3D00() {
    return g_uNumSamplesPerFrame;
}

TUnk_E60148* TUnk_E5F358::fn_7100AC3D30() {
    return this;
}

TUnk_E601B8* TUnk_E5F870::fn_7100ABA7F0() {
    return this;
}

// The voice context of these nodes is the third base of a voice (TUnk_E5BE80).
AkUInt32 TUnk_E5F870::fn_7100ACE9F0() {
    TUnk_E5BE80* pVoice = static_cast<TUnk_E5BE80*>(m_pCtx);
    return pVoice->m_playingID;
}

AkInt32 TUnk_E5F870::fn_7100ACEA00() {
    TUnk_E5BE80* pVoice = static_cast<TUnk_E5BE80*>(m_pCtx);
    return (AkInt32)pVoice->m_fPriority;
}

AkInt32 TUnk_E5F870::fn_7100ACEA10(AkReal32 in_fDistance) {
    TUnk_E5BE80* pVoice = static_cast<TUnk_E5BE80*>(m_pCtx);
    return pVoice->fn_7100A45320(in_fDistance);
}

void TUnk_E5F870::fn_7100AC9320(AkUInt32 in_uID, AkUInt16 in_uValue) {
    OutputEntry* pEntry = m_outputs.Exists((AkUInt8)in_uID);
    if (pEntry && pEntry->m_pOutput) {
        pEntry->m_pOutput->m_uValue = in_uValue;
    }
}

void TUnk_E5F870::fn_7100AC93A0(AkUInt32 in_uID, AkUInt16 in_uDelta) {
    OutputEntry* pEntry = m_outputs.Exists((AkUInt8)in_uID);
    if (pEntry && pEntry->m_pOutput) {
        pEntry->m_pOutput->m_uValue += in_uDelta;
    }
}

TUnk_E5F870::~TUnk_E5F870() {
    m_outputs.Term();
}

void TUnk_E5F870::fn_7100AC86C0() {
    // Through a node pointer: the original calls slot 3 virtually (a call on the member itself is devirtualized).
    TUnk_ACADC0* pNode = &m_passThrough;
    pNode->fn_7100AAE5A0();
}

void TUnk_E5F870::fn_7100AC86D0() {
    fn_7100AB8000();
}

TUnk_E5FB18::TUnk_E5FB18() : m_uState(0) {}

void TUnk_E5F870::fn_7100ACA320(TUnk_E5F870State* in_pState) {
    m_pCtx->m_fStoppedValue = 101.0f;
}

void TUnk_E5F870::fn_7100AC5570() {
    if (m_eReleaseState != 0) {
        if (m_eReleaseState != 2) {
            if (m_pSource)
                m_pSource->fn_7100ACD340();
            m_eReleaseState = 2;
            m_state.m_uStopCode = 0x11;
        }
        return;
    }
    m_pSource->fn_7100ACD1F0();
    m_eReleaseState = 1;
}

void TUnk_E5F870::fn_7100AC5730() {
    if (m_eReleaseState == 3)
        return;
    if (m_eReleaseState == 1) {
        m_pSource->fn_7100ACD3A0();
        m_eReleaseState = 3;
    } else {
        if (m_pSource)
            m_pSource->fn_7100ACD340();
        m_eReleaseState = 2;
        m_state.m_uStopCode = 0x11;
    }
}

void TUnk_E5F870::fn_7100AC57B0() {
    if (m_eReleaseState == 1)
        return;
    if (m_eReleaseState == 3) {
        m_pSource->fn_7100ACD400(m_pPitchNode ? m_pPitchNode->m_resampler.fn_7100AA8F80() : 1.0f);
        m_eReleaseState = 1;
    } else {
        if (m_pSource)
            m_pSource->fn_7100ACD340();
        m_eReleaseState = 2;
        m_state.m_uStopCode = 0x11;
    }
}

bool TUnk_E5F870::fn_7100ACA600(TUnk_E5BE80* in_pVoice) {
    if (m_pSource && m_pSource->m_pCtx == in_pVoice && m_pSource->fn_7100AAE5D0())
        return true;
    if (m_pNextSource && m_pNextSource->m_pCtx == in_pVoice && m_pNextSource->fn_7100AAE5D0())
        return true;
    return false;
}

void TUnk_E5F870::fn_7100ACA330(TUnk_E5BE80* in_pVoice) {
    if (m_pSource && m_pSource->m_pCtx == in_pVoice) {
        if (m_pSource->m_bIOReady && m_pSource->fn_7100AADEC0() == AK_Success)
            return;
        if (m_pSource)
            m_pSource->fn_7100ACD340();
        m_eReleaseState = 2;
        m_state.m_uStopCode = 0x11;
    } else if (m_pNextSource && m_pNextSource->m_pCtx == in_pVoice) {
        m_pNextSource->fn_7100ACD170(0);
        if (m_pNextSource)
            AkDelete(5, m_pNextSource);
        m_pNextSource = 0;
    }
}

void TUnk_E5F870::fn_7100AC54B0(AkUInt32 in_uArg) {
    if (m_pSource) {
        m_pSource->fn_7100ACD170(in_uArg);
        if (m_pSource)
            AkDelete(5, m_pSource);
        m_pSource = 0;
    }
    fn_7100AC91A0();
    m_bSourceEnded = true;
    if (m_pNextSource) {
        m_pNextSource->fn_7100ACD170(in_uArg);
        if (m_pNextSource)
            AkDelete(5, m_pNextSource);
        m_pNextSource = 0;
    }
}

AkChannelConfig TUnk_E5F358::fn_7100ABCFC0() {
    AkChannelConfig config = m_channelConfig;
    if (m_uAllEntriesSwitch == 0) {
        for (AkUInt32 i = m_entries.m_uLength - 1; i > 0; --i) {
            TUnk_ABBAA0* pEffect = m_entries.m_pItems[i].m_pEffect;
            if (pEffect->m_bSkipped || pEffect->m_uBypass != 0) {
                continue;
            }
            if (!pEffect->m_bObjectConfig && pEffect->m_items.m_uLength == 1) {
                config = pEffect->m_items.m_pItems[0].m_channelConfig;
            } else {
                config = AkChannelConfig();
                config.eConfigType = 3;  // an objects configuration (the SDK's AkChannelConfig::SetObject)
            }
            break;
        }
    }
    return config;
}

void TUnk_E5F358::fn_7100ABCAB0(AkUInt8 in_uIndex, bool in_bValue) {
    fn_7100ABCAC0(in_uIndex, in_bValue);
}

TUnk_E5F358::~TUnk_E5F358() {
    AkUInt32 uPrevious = 0;
    for (AkUInt32 i = 1; i < m_entries.m_uLength; ++i) {
        TUnk_ABBAA0* pEffect = m_entries.m_pItems[i].m_pEffect;
        bool bActive = !pEffect->m_bSkipped && pEffect->m_uBypass == 0 && m_uAllEntriesSwitch == 0;
        m_entries.m_pItems[uPrevious].m_uIndex = uPrevious;
        if (m_entries.m_pItems[i].m_pEffect) {
            m_entries.m_pItems[i].m_pEffect->fn_7100ABB9C0();
        }
        if (bActive) {
            uPrevious = i;
        }
    }
    m_bFlag0 = false;
    m_bSwitchChanged = false;
}

TUnk_ABBAA0::~TUnk_ABBAA0() {
    m_inputs.term();
    m_items.Term();
    fn_7100A2B310(&m_table, &g_pool6PluginAlloc);
}
