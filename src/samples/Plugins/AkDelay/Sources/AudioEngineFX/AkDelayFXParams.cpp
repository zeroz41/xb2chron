#include "samples/Plugins/AkDelay/Sources/AudioEngineFX/AkDelayFXParams.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "AK/Tools/Common/AkMath.h"

// AK_PLUGIN_NEW's __FILE__; the line numbers passed with it are the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/samples/Plugins/AkDelay/Sources/AudioEngineFX/AkDelayFXParams.cpp";

AK::IAkPluginParam* CAkDelayFXParams::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 50) CAkDelayFXParams(*this);
}

AKRESULT CAkDelayFXParams::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock,
                                AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0) {
        m_ParamsNonRTPC.fDelayTime = 0.5f;
        m_ParamsRTPC.fFeedback = 0.0f;
        m_ParamsRTPC.fWetDryMix = 0.5f;
        m_ParamsRTPC.fOutputLevel = 1.0f;
        m_ParamsRTPC.bFeedbackEnabled = false;
        m_ParamsNonRTPC.bProcessLFE = true;
        m_ParamsRTPC.bHasChanged = true;
        m_ParamsNonRTPC.bHasChanged = true;
        return AK_Success;
    }
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT CAkDelayFXParams::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkDelayFXParams::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    const AkUInt8* pParamsBlock = static_cast<const AkUInt8*>(in_pParamsBlock);
    m_ParamsNonRTPC.fDelayTime = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.fFeedback = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.fWetDryMix = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_ParamsRTPC.fOutputLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    m_ParamsRTPC.bFeedbackEnabled = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    m_ParamsNonRTPC.bProcessLFE = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    // Percent parameters to 0..1.
    m_ParamsRTPC.fFeedback *= 0.01f;
    m_ParamsRTPC.fWetDryMix *= 0.01f;
    m_ParamsRTPC.bHasChanged = true;
    m_ParamsNonRTPC.bHasChanged = true;
    return AK_Success;
}

AKRESULT CAkDelayFXParams::SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize) {
    const AkReal32* pfValue = static_cast<const AkReal32*>(in_pValue);
    switch (in_paramID) {
    case 0:
        m_ParamsNonRTPC.fDelayTime = *pfValue;
        m_ParamsNonRTPC.bHasChanged = true;
        break;
    case 1: {
        AkReal32 fFeedback = AK::AkClamp(*pfValue, 0.0f, 100.0f);
        m_ParamsRTPC.fFeedback = fFeedback * 0.01f;
        m_ParamsRTPC.bHasChanged = true;
        break;
    }
    case 2: {
        AkReal32 fWetDryMix = AK::AkClamp(*pfValue, 0.0f, 100.0f);
        m_ParamsRTPC.fWetDryMix = fWetDryMix * 0.01f;
        break;
    }
    case 3: {
        AkReal32 fOutputLevel = AK::AkClamp(*pfValue, -96.3f, 0.0f);
        m_ParamsRTPC.fOutputLevel = AK::dBToLin(fOutputLevel);
        break;
    }
    case 4:
        m_ParamsRTPC.bFeedbackEnabled = *pfValue != 0.0f;
        m_ParamsRTPC.bHasChanged = true;
        break;
    case 5:
        m_ParamsNonRTPC.bProcessLFE = *static_cast<const bool*>(in_pValue);
        m_ParamsNonRTPC.bHasChanged = true;
        break;
    default:
        return AK_InvalidParameter;
    }
    return AK_Success;
}

// The flanger effect's registration (id 125; its factory reads "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/
// AkFlanger/AkFlangerFX.cpp"). The SDK places it in AkFlangerFX.cpp; the current split ends this unit with it.
AK_IMPLEMENT_PLUGIN_FACTORY(AkFlangerFX, AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, 125)
