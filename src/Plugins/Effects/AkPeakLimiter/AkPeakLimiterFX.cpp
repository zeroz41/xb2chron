// The start of "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkPeakLimiter/AkPeakLimiterFX.cpp" (the split also puts
// the parameters' Init, Term, SetParamsBlock and SetParam first and ends this unit with the room verb's registration).
#include "Plugins/Effects/AkPeakLimiter/AkPeakLimiterFX.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "AK/Tools/Common/AkMath.h"
#include <string.h>

AKRESULT CAkPeakLimiterFXParams::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock,
                                      AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0) {
        m_ParamsRTPC.fThreshold = -12.0f;
        m_ParamsRTPC.fRatio = 10.0f;
        m_ParamsRTPC.fRelease = 0.2f;
        m_ParamsRTPC.fOutputLevel = 1.0f;
        m_ParamsRTPC.bHasChanged = true;
        m_ParamsNonRTPC.fLookAhead = 0.01f;
        m_ParamsNonRTPC.bProcessLFE = true;
        m_ParamsNonRTPC.bChannelLink = true;
        m_ParamsNonRTPC.bHasChanged = true;
        return AK_Success;
    }
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT CAkPeakLimiterFXParams::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkPeakLimiterFXParams::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    const AkUInt8* pParamsBlock = static_cast<const AkUInt8*>(in_pParamsBlock);
    m_ParamsRTPC.fThreshold = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.fRatio = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsNonRTPC.fLookAhead = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.fRelease = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.fOutputLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_ParamsNonRTPC.bProcessLFE = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    m_ParamsNonRTPC.bChannelLink = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.bHasChanged = true;
    m_ParamsNonRTPC.bHasChanged = true;
    return AK_Success;
}

AKRESULT CAkPeakLimiterFXParams::SetParam(AkPluginParamID in_paramID, const void* in_pValue,
                                          AkUInt32 in_uParamSize) {
    AKRESULT eResult = AK_Success;
    const AkReal32* pfValue = static_cast<const AkReal32*>(in_pValue);
    const bool* pbValue = static_cast<const bool*>(in_pValue);
    switch (in_paramID) {
    case 0:
        m_ParamsRTPC.fThreshold = AK::AkClamp(*pfValue, -96.3f, 0.0f);
        m_ParamsRTPC.bHasChanged = true;
        break;
    case 1:
        m_ParamsRTPC.fRatio = *pfValue;
        m_ParamsRTPC.bHasChanged = true;
        break;
    case 2:
        m_ParamsNonRTPC.fLookAhead = *pfValue;
        m_ParamsNonRTPC.bHasChanged = true;
        break;
    case 3:
        m_ParamsRTPC.fRelease = *pfValue;
        m_ParamsRTPC.bHasChanged = true;
        break;
    case 4:
        m_ParamsRTPC.fOutputLevel = AK::dBToLin(AK::AkClamp(*pfValue, -24.0f, 24.0f));
        m_ParamsRTPC.bHasChanged = true;
        break;
    case 5:
        m_ParamsNonRTPC.bProcessLFE = *pbValue;
        m_ParamsNonRTPC.bHasChanged = true;
        break;
    case 6:
        m_ParamsNonRTPC.bChannelLink = *pbValue;
        m_ParamsNonRTPC.bHasChanged = true;
        break;
    default:
        eResult = AK_InvalidParameter;
        break;
    }
    return eResult;
}

AK::IAkPlugin* CreateAkPeakLimiterFX(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkPeakLimiter/AkPeakLimiterFX.cpp", 24)
        CAkPeakLimiterFX();
}

CAkPeakLimiterFX::CAkPeakLimiterFX()
    : m_fpPerformDSP(NULL), m_pSharedParams(NULL), m_pAllocator(NULL), m_pSideChain(NULL), m_pfDelayBuffer(NULL) {}

CAkPeakLimiterFX::~CAkPeakLimiterFX() {}

AKRESULT CAkPeakLimiterFX::Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkEffectPluginContext* in_pEffectPluginContext,
                                AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat) {
    m_pSharedParams = static_cast<CAkPeakLimiterFXParams*>(in_pParams);
    m_pAllocator = in_pAllocator;
    m_Format = io_rFormat;
    m_fCurrentGain = m_pSharedParams->m_ParamsRTPC.fOutputLevel;
    return fn_71009BBA80();
}

AKRESULT CAkPeakLimiterFX::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (m_pfDelayBuffer)
        in_pAllocator->Free(m_pfDelayBuffer);
    if (m_pSideChain)
        in_pAllocator->Free(m_pSideChain);
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkPeakLimiterFX::Reset() {
    if (m_pfDelayBuffer)
        memset(m_pfDelayBuffer, 0, sizeof(AkReal32) * m_uLookAheadFrames * m_Format.channelConfig.uNumChannels);
    if (m_pSideChain) {
        for (AkUInt32 i = 0; i < m_uNumSideChain; i++) {
            m_pSideChain[i].fState[1] = 0.0f;
            m_pSideChain[i].fState[2] = 0.0f;
            m_pSideChain[i].fState[0] = 0.0f;
            m_pSideChain[i].fState[3] = 0.0f;
        }
    }
    m_bFirstTime = true;
    return AK_Success;
}

AKRESULT CAkPeakLimiterFX::GetPluginInfo(AkPluginInfo& out_rPluginInfo) {
    out_rPluginInfo.eType = AkPluginTypeEffect;
    out_rPluginInfo.bIsInPlace = true;
    out_rPluginInfo.bCanRunOnObjectConfig = false;
    out_rPluginInfo.uBuildVersion = AK_WWISESDK_VERSION_COMBINED;
    return AK_Success;
}
AKRESULT CAkPeakLimiterFX::fn_71009BDFA0() { return AK_DataReady; }

AK_IMPLEMENT_PLUGIN_FACTORY(AkRoomVerbFX, AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, 118)
