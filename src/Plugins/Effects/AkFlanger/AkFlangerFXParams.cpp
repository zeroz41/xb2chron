#include "Plugins/Effects/AkFlanger/AkFlangerFXParams.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "AK/Tools/Common/AkMath.h"

// AK_PLUGIN_NEW's __FILE__; the line numbers passed with it are the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFlanger/AkFlangerFXParams.cpp";

AK::IAkPluginParam* CreateAkFlangerFXParams(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 18) CAkFlangerFXParams();
}

CAkFlangerFXParams::CAkFlangerFXParams() {}

CAkFlangerFXParams::~CAkFlangerFXParams() {}

CAkFlangerFXParams::CAkFlangerFXParams(const CAkFlangerFXParams& in_rCopy) {
    m_Params = in_rCopy.m_Params;
    fn_71009496A0(true);
}

void CAkFlangerFXParams::fn_71009496A0(bool in_bDirty) {
    m_Params.NonRTPC.bHasChanged = in_bDirty;
    m_Params.RTPC.bHasChanged = in_bDirty;
}

AK::IAkPluginParam* CAkFlangerFXParams::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 46) CAkFlangerFXParams(*this);
}

AKRESULT CAkFlangerFXParams::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock,
                                  AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0) {
        m_Params.NonRTPC.fDelayTime = 3.0f;
        m_Params.RTPC.fWetDryMix = 1.0f;
        m_Params.NonRTPC.bProcessLFE = false;
        m_Params.RTPC.fDryLevel = 0.0f;
        m_Params.RTPC.fFfwdLevel = 0.0f;
        m_Params.RTPC.fFbackLevel = 0.0f;
        m_Params.RTPC.modParams.eWaveform = 0;
        m_Params.RTPC.modParams.fFrequency = 1.0f;
        m_Params.RTPC.fModDepth = 0.5f;
        m_Params.NonRTPC.bEnableLFO = true;
        m_Params.RTPC.fOutputLevel = 1.0f;
        m_Params.NonRTPC.bProcessCenter = false;
        m_Params.RTPC.modParams.fPhaseOffset = 0.0f;
        m_Params.RTPC.modParams.ePhaseMode = 0;
        m_Params.RTPC.modParams.fPhaseSpread = 0.0f;
        fn_71009496A0(true);
        return AK_Success;
    }
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT CAkFlangerFXParams::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkFlangerFXParams::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    const AkUInt8* pParamsBlock = static_cast<const AkUInt8*>(in_pParamsBlock);
    m_Params.NonRTPC.fDelayTime = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.RTPC.fDryLevel = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.RTPC.fFfwdLevel = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.RTPC.fFbackLevel = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.RTPC.fModDepth = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.RTPC.modParams.fFrequency = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.RTPC.modParams.eWaveform = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_Params.RTPC.modParams.fPWM = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.RTPC.modParams.fSmooth = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.RTPC.modParams.fPhaseOffset = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.RTPC.modParams.ePhaseMode = AK::ReadBankData<AkUInt32>(pParamsBlock, in_ulBlockSize);
    m_Params.RTPC.modParams.fPhaseSpread = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.RTPC.fModDepth *= 0.01f;
    m_Params.RTPC.modParams.fPWM *= 0.01f;
    m_Params.RTPC.modParams.fSmooth *= 0.01f;
    m_Params.RTPC.fOutputLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_Params.RTPC.fWetDryMix = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize) * 0.01f;
    m_Params.NonRTPC.bEnableLFO = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    m_Params.NonRTPC.bProcessCenter = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    m_Params.NonRTPC.bProcessLFE = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    fn_71009496A0(true);
    return AK_Success;
}

AKRESULT CAkFlangerFXParams::SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize) {
    if (in_pValue == nullptr)
        return AK_InvalidParameter;
    const AkReal32* pfValue = static_cast<const AkReal32*>(in_pValue);
    const AkUInt8* pbValue = static_cast<const AkUInt8*>(in_pValue);
    switch (in_paramID) {
    case 0:
        m_Params.NonRTPC.fDelayTime = *pfValue;
        m_Params.NonRTPC.bHasChanged = true;
        break;
    case 19:
        m_Params.RTPC.modParams.fSmooth = AK::AkClamp(*pfValue, 0.0f, 100.0f) * 0.01f;
        m_Params.RTPC.bHasChanged = true;
        break;
    case 16:
        m_Params.RTPC.fOutputLevel = AK::dBToLin(AK::AkClamp(*pfValue, -24.0f, 24.0f));
        m_Params.RTPC.bHasChanged = true;
        break;
    case 6:
        m_Params.RTPC.fFfwdLevel = AK::AkClamp(*pfValue, -1.0f, 1.0f);
        m_Params.RTPC.bHasChanged = true;
        break;
    case 18:
        m_Params.RTPC.modParams.fPWM = AK::AkClamp(*pfValue, 0.0f, 100.0f) * 0.01f;
        m_Params.RTPC.bHasChanged = true;
        break;
    case 1:
        m_Params.RTPC.fWetDryMix = AK::AkClamp(*pfValue, 0.0f, 100.0f) * 0.01f;
        m_Params.RTPC.bHasChanged = true;
        break;
    case 7:
        m_Params.RTPC.fFbackLevel = AK::AkClamp(*pfValue, -1.0f, 1.0f);
        m_Params.RTPC.bHasChanged = true;
        break;
    case 17:
        m_Params.NonRTPC.bProcessCenter = *pbValue != 0;
        m_Params.NonRTPC.bHasChanged = true;
        break;
    case 5:
        m_Params.RTPC.fDryLevel = AK::AkClamp(*pfValue, 0.0f, 1.0f);
        m_Params.RTPC.bHasChanged = true;
        break;
    case 2:
        m_Params.NonRTPC.bProcessLFE = *pbValue != 0;
        m_Params.NonRTPC.bHasChanged = true;
        break;
    case 8:
        m_Params.RTPC.modParams.eWaveform = static_cast<AkUInt32>(*pfValue);
        m_Params.RTPC.bHasChanged = true;
        break;
    case 9:
        m_Params.RTPC.modParams.fFrequency = *pfValue;
        m_Params.RTPC.bHasChanged = true;
        break;
    case 20:
        m_Params.RTPC.modParams.fPhaseOffset = AK::AkClamp(*pfValue, -180.0f, 180.0f);
        break;
    case 21:
        m_Params.RTPC.modParams.ePhaseMode = static_cast<AkUInt32>(*pfValue);
        break;
    case 14:
        m_Params.NonRTPC.bEnableLFO = *pbValue != 0;
        m_Params.NonRTPC.bHasChanged = true;
        break;
    case 10:
        m_Params.RTPC.fModDepth = AK::AkClamp(*pfValue, 0.0f, 100.0f) * 0.01f;
        m_Params.RTPC.bHasChanged = true;
        break;
    case 22:
        m_Params.RTPC.modParams.fPhaseSpread = AK::AkClamp(*pfValue, 0.0f, 360.0f);
        break;
    }
    return AK_Success;
}
