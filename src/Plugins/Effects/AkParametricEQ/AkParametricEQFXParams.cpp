#include "Plugins/Effects/AkParametricEQ/AkParametricEQFXParams.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "AK/Tools/Common/AkMath.h"

// AK_PLUGIN_NEW's __FILE__; the line numbers passed with it are the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkParametricEQ/AkParametricEQFXParams.cpp";

AK::IAkPluginParam* CreateAkParametricEQFXParams(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 19) CAkParametricEQFXParams();
}

CAkParametricEQFXParams::CAkParametricEQFXParams() {
    m_bBandHasChanged[0] = true;
    m_bBandHasChanged[1] = true;
    m_bBandHasChanged[2] = true;
}

CAkParametricEQFXParams::~CAkParametricEQFXParams() {}

CAkParametricEQFXParams::CAkParametricEQFXParams(const CAkParametricEQFXParams& in_rCopy) {
    m_Params = in_rCopy.m_Params;
    m_bBandHasChanged[0] = true;
    m_bBandHasChanged[1] = true;
    m_bBandHasChanged[2] = true;
}

AK::IAkPluginParam* CAkParametricEQFXParams::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 47) CAkParametricEQFXParams(*this);
}

AKRESULT CAkParametricEQFXParams::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock,
                                       AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0) {
        m_Params.Band[0].eFilterType = 4;
        m_Params.Band[0].fGain = 0.0f;
        m_Params.Band[0].fFrequency = 120.0f;
        m_Params.Band[0].fQFactor = 5.0f;
        m_Params.Band[0].bOnOff = true;
        m_Params.Band[1].eFilterType = 6;
        m_Params.Band[1].fGain = 0.0f;
        m_Params.Band[1].fFrequency = 2000.0f;
        m_Params.Band[1].fQFactor = 5.0f;
        m_Params.Band[1].bOnOff = true;
        m_Params.Band[2].eFilterType = 5;
        m_Params.Band[2].fGain = 0.0f;
        m_Params.Band[2].fFrequency = 5000.0f;
        m_Params.Band[2].fQFactor = 5.0f;
        m_Params.Band[2].bOnOff = true;
        m_Params.fOutputLevel = 0.0f;
        m_Params.bProcessLFE = true;
        m_bBandHasChanged[0] = true;
        m_bBandHasChanged[1] = true;
        m_bBandHasChanged[2] = true;
        return AK_Success;
    }
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT CAkParametricEQFXParams::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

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
