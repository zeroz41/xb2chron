#include "Plugins/Effects/AkMeter/AkMeterFXParams.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "AK/Tools/Common/AkMath.h"

// AK_PLUGIN_NEW's __FILE__; the line numbers passed with it are the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkMeter/AkMeterFXParams.cpp";

AK::IAkPluginParam* CreateAkMeterFXParams(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 20) CAkMeterFXParams();
}

CAkMeterFXParams::CAkMeterFXParams() {}

CAkMeterFXParams::~CAkMeterFXParams() {}

CAkMeterFXParams::CAkMeterFXParams(const CAkMeterFXParams& in_rCopy) {
    m_ParamsRTPC = in_rCopy.m_ParamsRTPC;
    m_ParamsNonRTPC = in_rCopy.m_ParamsNonRTPC;
}

AK::IAkPluginParam* CAkMeterFXParams::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 43) CAkMeterFXParams(*this);
}

AKRESULT CAkMeterFXParams::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock,
                                AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0) {
        m_ParamsRTPC.fAttack = 0.0f;
        m_ParamsRTPC.fRelease = 0.1f;
        m_ParamsRTPC.fMin = -48.0f;
        m_ParamsRTPC.fMax = 6.0f;
        m_ParamsRTPC.fHold = 0.0f;
        m_ParamsRTPC.bInfiniteHold = false;
        m_ParamsNonRTPC.eMode = 0;
        m_ParamsNonRTPC.eScope = 0;
        m_ParamsNonRTPC.bApplyDownstreamVolume = false;
        m_ParamsNonRTPC.uGameParamID = 0;
        return AK_Success;
    }
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT CAkMeterFXParams::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkMeterFXParams::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    const AkUInt8* pParamsBlock = static_cast<const AkUInt8*>(in_pParamsBlock);
    m_ParamsRTPC.fAttack = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.fRelease = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.fMin = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.fMax = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.fHold = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.bInfiniteHold = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    m_ParamsNonRTPC.eMode = AK::ReadBankData<AkUInt8>(pParamsBlock, in_ulBlockSize);
    m_ParamsNonRTPC.eScope = AK::ReadBankData<AkUInt8>(pParamsBlock, in_ulBlockSize);
    m_ParamsNonRTPC.bApplyDownstreamVolume = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    m_ParamsNonRTPC.uGameParamID = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    return AK_Success;
}

AKRESULT CAkMeterFXParams::SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize) {
    AKRESULT eResult = AK_Success;
    const AkReal32* pfValue = static_cast<const AkReal32*>(in_pValue);
    const AkUInt32* puValue = static_cast<const AkUInt32*>(in_pValue);
    switch (in_paramID) {
    case 0:
        m_ParamsRTPC.fAttack = AK::AkClamp(*pfValue, 0.0f, 10.0f);
        break;
    case 1:
        m_ParamsRTPC.fRelease = AK::AkClamp(*pfValue, 0.0f, 10.0f);
        break;
    case 2:
        m_ParamsNonRTPC.eMode = *puValue;
        break;
    case 4:
        m_ParamsRTPC.fMin = AK::AkClamp(*pfValue, -93.3f, 0.0f);
        break;
    case 5:
        m_ParamsRTPC.fMax = AK::AkClamp(*pfValue, -93.3f, 12.0f);
        break;
    case 6:
        m_ParamsRTPC.fHold = AK::AkClamp(*pfValue, 0.0f, 10.0f);
        break;
    case 7:
        m_ParamsNonRTPC.bApplyDownstreamVolume = *static_cast<const bool*>(in_pValue);
        break;
    case 8:
        m_ParamsNonRTPC.eScope = *puValue;
        break;
    case 9:
        m_ParamsRTPC.bInfiniteHold = *pfValue != 0.0f;
        break;
    case 0x7fff:
        m_ParamsNonRTPC.uGameParamID = *puValue;
        break;
    default:
        eResult = AK_InvalidParameter;
        break;
    }
    return eResult;
}
