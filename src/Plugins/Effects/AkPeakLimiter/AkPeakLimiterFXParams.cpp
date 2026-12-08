#include "Plugins/Effects/AkPeakLimiter/AkPeakLimiterFXParams.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "AK/Tools/Common/AkMath.h"

// AK_PLUGIN_NEW's __FILE__; the line numbers passed with it are the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkPeakLimiter/AkPeakLimiterFXParams.cpp";

AK::IAkPluginParam* CreateAkPeakLimiterFXParams(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 19) CAkPeakLimiterFXParams();
}

CAkPeakLimiterFXParams::CAkPeakLimiterFXParams() {}

CAkPeakLimiterFXParams::~CAkPeakLimiterFXParams() {}

CAkPeakLimiterFXParams::CAkPeakLimiterFXParams(const CAkPeakLimiterFXParams& in_rCopy) {
    m_ParamsRTPC = in_rCopy.m_ParamsRTPC;
    m_ParamsRTPC.bHasChanged = true;
    m_ParamsNonRTPC = in_rCopy.m_ParamsNonRTPC;
    m_ParamsNonRTPC.bHasChanged = true;
}

AK::IAkPluginParam* CAkPeakLimiterFXParams::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 43) CAkPeakLimiterFXParams(*this);
}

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
