// The start of "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkParametricEQ/AkParametricEQFX.cpp" (the split also
// puts the parameters' SetParamsBlock/SetParam first and ends this unit with the peak limiter's registration).
#include "Plugins/Effects/AkParametricEQ/AkParametricEQFX.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "AK/Tools/Common/AkMath.h"

// The parameters' last two members are compiled with the effect (the split puts them at this unit's start).
AKRESULT CAkParametricEQFXParams::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    const AkUInt8* pParamsBlock = static_cast<const AkUInt8*>(in_pParamsBlock);
    for (AkUInt32 i = 0; i < AK_PARAMETRICEQ_NUMBANDS; i++) {
        m_Params.Band[i].eFilterType = AK::ReadBankData<AkInt32>(pParamsBlock, in_ulBlockSize);
        m_Params.Band[i].fGain = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
        m_Params.Band[i].fFrequency = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
        m_Params.Band[i].fQFactor = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
        m_Params.Band[i].bOnOff = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    }
    m_Params.fOutputLevel = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.bProcessLFE = AK::ReadBankData<bool>(pParamsBlock, in_ulBlockSize);
    m_bBandHasChanged[0] = true;
    m_bBandHasChanged[1] = true;
    m_bBandHasChanged[2] = true;
    return AK_Success;
}

AKRESULT CAkParametricEQFXParams::SetParam(AkPluginParamID in_paramID, const void* in_pValue,
                                           AkUInt32 in_uParamSize) {
    if (in_pValue == NULL)
        return AK_InvalidParameter;
    const AkReal32* pfValue = static_cast<const AkReal32*>(in_pValue);
    AkUInt32 uBand = in_paramID / 5;
    switch (in_paramID) {
    case 0:
    case 5:
    case 10:
        m_Params.Band[uBand].eFilterType = (AkInt32)*pfValue;
        m_bBandHasChanged[uBand] = true;
        break;
    case 1:
    case 6:
    case 11:
        m_Params.Band[uBand].fGain = AK::AkClamp(*pfValue, -24.0f, 24.0f);
        m_bBandHasChanged[uBand] = true;
        break;
    case 2:
    case 7:
    case 12:
        m_Params.Band[uBand].fFrequency = *pfValue;
        m_bBandHasChanged[uBand] = true;
        break;
    case 3:
    case 8:
    case 13:
        m_Params.Band[uBand].fQFactor = *pfValue;
        m_bBandHasChanged[uBand] = true;
        break;
    case 4:
    case 9:
    case 14:
        m_Params.Band[uBand].bOnOff = *pfValue != 0.0f;
        m_bBandHasChanged[uBand] = true;
        break;
    case 15:
        m_Params.fOutputLevel = AK::AkClamp(*pfValue, -24.0f, 24.0f);
        break;
    case 16:
        m_Params.bProcessLFE = *static_cast<const bool*>(in_pValue);
        break;
    default:
        return AK_InvalidParameter;
    }
    return AK_Success;
}


AK::IAkPlugin* CreateAkParametricEQFX(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkParametricEQ/AkParametricEQFX.cpp", 42)
        CAkParametricEQFX();
}

CAkParametricEQFX::CAkParametricEQFX() : m_pSharedParams(NULL), m_fSampleRate(0.0f), m_fCurrentGain(1.0f) {
    AKPLATFORM::AkMemSet(m_Coefs, 0, sizeof(m_Coefs));
}

CAkParametricEQFX::~CAkParametricEQFX() {}

AKRESULT CAkParametricEQFX::Reset() {
    // Three bands of four floats per slot.
    AKPLATFORM::AkMemSet(m_FilterMemory.pStates, 0, m_FilterMemory.uCount * AK_PARAMETRICEQ_NUMBANDS * 16);
    return AK_Success;
}

AKRESULT CAkParametricEQFX::GetPluginInfo(AkPluginInfo& out_rPluginInfo) {
    out_rPluginInfo.eType = AkPluginTypeEffect;
    out_rPluginInfo.bIsInPlace = true;
    out_rPluginInfo.bCanProcessObjects = true;
    out_rPluginInfo.bUsesGainAttribute = true;
    out_rPluginInfo.uBuildVersion = AK_WWISESDK_VERSION_COMBINED;
    return AK_Success;
}

AK_IMPLEMENT_PLUGIN_FACTORY(AkPeakLimiterFX, AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, 110)
