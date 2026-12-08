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

// Init, Term, SetParamsBlock and SetParam are compiled with the effect (the split puts them at the start of AkPeakLimiterFX's range).
