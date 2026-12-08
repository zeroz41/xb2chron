#include "Plugins/Effects/AkFDNReverb/AkFDNReverbFXParams.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "AK/Tools/Common/AkMath.h"

// AK_PLUGIN_NEW's __FILE__; the line numbers passed with it are the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFDNReverb/AkFDNReverbFXParams.cpp";

AK::IAkPluginParam* CreateAkFDNReverbFXParams(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 18) CAkFDNReverbFXParams();
}

CAkFDNReverbFXParams::CAkFDNReverbFXParams() {}

CAkFDNReverbFXParams::~CAkFDNReverbFXParams() {}

CAkFDNReverbFXParams::CAkFDNReverbFXParams(const CAkFDNReverbFXParams& in_rCopy) {
    m_ParamsRTPC = in_rCopy.m_ParamsRTPC;
    m_ParamsNonRTPC = in_rCopy.m_ParamsNonRTPC;
    m_ParamsNonRTPC.bHasChanged = true;
}

AK::IAkPluginParam* CAkFDNReverbFXParams::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 41) CAkFDNReverbFXParams(*this);
}

AKRESULT CAkFDNReverbFXParams::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock,
                                    AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0) {
        m_ParamsRTPC.fReverbTime = 4.0f;
        m_ParamsRTPC.fHFRatio = 2.0f;
        m_ParamsRTPC.fDryLevel = 0.70794576f;
        m_ParamsRTPC.fWetLevel = 0.31622776f;
        m_ParamsNonRTPC.uNumberOfDelays = 8;
        m_ParamsNonRTPC.fPreDelay = 0.0f;
        m_ParamsNonRTPC.uProcessLFE = 1;
        m_ParamsNonRTPC.uDelayLengthsMode = 0;
        m_ParamsNonRTPC.bHasChanged = true;
        return AK_Success;
    }
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT CAkFDNReverbFXParams::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkFDNReverbFXParams::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    const AkUInt8* pParamsBlock = static_cast<const AkUInt8*>(in_pParamsBlock);
    m_ParamsRTPC.fReverbTime = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.fHFRatio = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsNonRTPC.uNumberOfDelays = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.fDryLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_ParamsRTPC.fWetLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_ParamsNonRTPC.fPreDelay = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsNonRTPC.uProcessLFE = AK::ReadBankData<AkUInt8>(pParamsBlock, in_ulBlockSize);
    m_ParamsNonRTPC.uDelayLengthsMode = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    if (m_ParamsNonRTPC.uDelayLengthsMode == 1) {
        for (AkUInt32 i = 0; i < m_ParamsNonRTPC.uNumberOfDelays; i++)
            m_ParamsNonRTPC.fDelayTime[i] = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    }
    m_ParamsNonRTPC.bHasChanged = true;
    return AK_Success;
}

AKRESULT CAkFDNReverbFXParams::SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize) {
    const AkReal32* pfValue = static_cast<const AkReal32*>(in_pValue);
    const AkUInt32* puValue = static_cast<const AkUInt32*>(in_pValue);
    switch (in_paramID) {
    case 0:
        m_ParamsRTPC.fReverbTime = *pfValue;
        return AK_Success;
    case 1:
        m_ParamsRTPC.fHFRatio = *pfValue;
        return AK_Success;
    case 3:
        m_ParamsRTPC.fDryLevel = AK::dBToLin(AK::AkClamp(*pfValue, -96.3f, 0.0f));
        return AK_Success;
    case 4:
        m_ParamsRTPC.fWetLevel = AK::dBToLin(AK::AkClamp(*pfValue, -96.3f, 0.0f));
        return AK_Success;
    case 2:
        m_ParamsNonRTPC.uNumberOfDelays = *puValue;
        break;
    case 5:
        m_ParamsNonRTPC.fPreDelay = *pfValue;
        break;
    case 6:
        m_ParamsNonRTPC.uProcessLFE = *static_cast<const bool*>(in_pValue);
        break;
    case 7:
        m_ParamsNonRTPC.uDelayLengthsMode = *puValue;
        break;
    default:
        m_ParamsNonRTPC.fDelayTime[in_paramID - 8] = *pfValue;
        break;
    }
    m_ParamsNonRTPC.bHasChanged = true;
    return AK_Success;
}
