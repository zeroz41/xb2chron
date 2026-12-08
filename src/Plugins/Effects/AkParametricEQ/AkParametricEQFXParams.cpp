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
