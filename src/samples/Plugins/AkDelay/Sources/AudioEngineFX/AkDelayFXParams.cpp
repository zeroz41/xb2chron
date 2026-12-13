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
        NonRTPC.fDelayTime = 0.5f;
        RTPC.fFeedback = 0.0f;
        RTPC.fWetDryMix = 0.5f;
        RTPC.fOutputLevel = 1.0f;
        RTPC.bFeedbackEnabled = false;
        NonRTPC.bProcessLFE = true;
        RTPC.bHasChanged = true;
        NonRTPC.bHasChanged = true;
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
    NonRTPC.fDelayTime = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    RTPC.fFeedback = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    RTPC.fWetDryMix = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    RTPC.fOutputLevel = AK::dBToLin(AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize));
    RTPC.bFeedbackEnabled = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    NonRTPC.bProcessLFE = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    // Percent parameters to 0..1.
    RTPC.fFeedback *= 0.01f;
    RTPC.fWetDryMix *= 0.01f;
    RTPC.bHasChanged = true;
    NonRTPC.bHasChanged = true;
    return AK_Success;
}

AKRESULT CAkDelayFXParams::SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize) {
    const AkReal32* pfValue = static_cast<const AkReal32*>(in_pValue);
    switch (in_paramID) {
    case 0:
        NonRTPC.fDelayTime = *pfValue;
        NonRTPC.bHasChanged = true;
        break;
    case 1: {
        AkReal32 fFeedback = AK::AkClamp(*pfValue, 0.0f, 100.0f);
        RTPC.fFeedback = fFeedback * 0.01f;
        RTPC.bHasChanged = true;
        break;
    }
    case 2: {
        AkReal32 fWetDryMix = AK::AkClamp(*pfValue, 0.0f, 100.0f);
        RTPC.fWetDryMix = fWetDryMix * 0.01f;
        break;
    }
    case 3: {
        AkReal32 fOutputLevel = AK::AkClamp(*pfValue, -96.3f, 0.0f);
        RTPC.fOutputLevel = AK::dBToLin(fOutputLevel);
        break;
    }
    case 4:
        RTPC.bFeedbackEnabled = *pfValue != 0.0f;
        RTPC.bHasChanged = true;
        break;
    case 5:
        NonRTPC.bProcessLFE = *static_cast<const bool*>(in_pValue);
        NonRTPC.bHasChanged = true;
        break;
    default:
        return AK_InvalidParameter;
    }
    return AK_Success;
}

// The flanger effect's registration (id 125; its factory reads "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/
// AkFlanger/AkFlangerFX.cpp"). The SDK places it in AkFlangerFX.cpp; the current split ends this unit with it.
AK_IMPLEMENT_PLUGIN_FACTORY(AkFlangerFX, AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, 125)
