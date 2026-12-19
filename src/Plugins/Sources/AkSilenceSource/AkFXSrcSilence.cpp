#include "Plugins/Sources/AkSilenceSource/AkFXSrcSilence.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "Plugins/Effects/Common/AllpassFilter.h"

#include <string.h>

// AllpassFilter's Term and Reset follow its Init in the binary; the split puts them in this unit (split lead, see
// AllpassFilter.h).
void AllpassFilter::fn_71009C88A0(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (pfDelay) {
        in_pAllocator->Free(pfDelay);
        pfDelay = NULL;
    }
    uDelayLineLength = 0;
}

void AllpassFilter::fn_71009C88F0() {
    if (pfDelay)
        memset(pfDelay, 0, uDelayLineLength * sizeof(AkReal32) * 2);
}

// AK_PLUGIN_NEW's __FILE__; the line numbers passed with it are the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/Plugins/Sources/AkSilenceSource/AkFXSrcSilence.cpp";

AK::IAkPluginParam* CreateAkFXSrcSilenceParams(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 28) CAkFXSrcSilenceParams();
}

AK::IAkPlugin* CreateAkFXSrcSilence(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 140) CAkFXSrcSilence();
}

CAkFXSrcSilenceParams::CAkFXSrcSilenceParams() {}

CAkFXSrcSilenceParams::CAkFXSrcSilenceParams(const CAkFXSrcSilenceParams& in_rCopy) {
    m_Params = in_rCopy.m_Params;
}

CAkFXSrcSilenceParams::~CAkFXSrcSilenceParams() {}

AK::IAkPluginParam* CAkFXSrcSilenceParams::Clone(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 55) CAkFXSrcSilenceParams(*this);
}

AKRESULT CAkFXSrcSilenceParams::Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock,
                                     AkUInt32 in_ulBlockSize) {
    if (in_ulBlockSize == 0) {
        m_Params.fDuration = 1.0f;
        m_Params.fRandomizedLengthMinus = 0.0f;
        m_Params.fRandomizedLengthPlus = 0.0f;
        return AK_Success;
    }
    return SetParamsBlock(in_pParamsBlock, in_ulBlockSize);
}

AKRESULT CAkFXSrcSilenceParams::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkFXSrcSilenceParams::SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize) {
    const AkUInt8* pParamsBlock = static_cast<const AkUInt8*>(in_pParamsBlock);
    m_Params.fDuration = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.fRandomizedLengthMinus = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    m_Params.fRandomizedLengthPlus = AK::ReadBankData<AkReal32>(pParamsBlock, in_ulBlockSize);
    return AK_Success;
}

AKRESULT CAkFXSrcSilenceParams::SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize) {
    if (in_pValue == NULL) {
        return AK_InvalidParameter;
    }
    const AkReal32* pfValue = static_cast<const AkReal32*>(in_pValue);
    switch (in_paramID) {
    case 0:
        m_Params.fDuration = *pfValue;
        break;
    case 1:
        m_Params.fRandomizedLengthMinus = *pfValue;
        break;
    case 2:
        m_Params.fRandomizedLengthPlus = *pfValue;
        break;
    default:
        return AK_InvalidParameter;
    }
    return AK_Success;
}
