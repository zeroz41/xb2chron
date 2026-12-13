// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFlanger/AkFlangerFX.cpp" (the split also puts the parameters'
// SetParam first; it stays in AkFlangerFXParams.cpp until it matches).
#include "Plugins/Effects/AkFlanger/AkFlangerFX.h"

#include "AK/Tools/NX/AkPlatformFuncs.h"

AK::IAkPlugin* CreateAkFlangerFX(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFlanger/AkFlangerFX.cpp", 26)
        CAkFlangerFX();
}

CAkFlangerFX::CAkFlangerFX() : m_pUniCombs(NULL), m_pLFO(NULL) {
    AKPLATFORM::AkMemSet(&m_FXInfo, 0, sizeof(m_FXInfo));
}

CAkFlangerFX::~CAkFlangerFX() {}

AKRESULT CAkFlangerFX::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (m_pUniCombs) {
        for (AkUInt32 i = 0; i < m_uNumProcessedChannels; i++)
            m_pUniCombs[i].fn_710094BBB0(m_FXInfo.pAllocator);
        m_FXInfo.pAllocator->Free(m_pUniCombs);
        m_pUniCombs = NULL;
    }
    if (m_pLFO) {
        m_pLFO->Term(m_FXInfo.pAllocator);
        AkPluginDelete(m_FXInfo.pAllocator, m_pLFO);
        m_pLFO = NULL;
    }
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkFlangerFX::Reset() {
    const AkUInt32 uNumChannels = m_uNumProcessedChannels;
    UniComb* const pUniCombs = m_pUniCombs;  // both read before the test: the count is tested first
    if (uNumChannels != 0 && pUniCombs != NULL) {
        for (AkUInt32 i = 0; i < uNumChannels; i++)
            m_pUniCombs[i].fn_710094BC00();
    }
    return AK_Success;
}

AKRESULT CAkFlangerFX::GetPluginInfo(AkPluginInfo& out_rPluginInfo) {
    out_rPluginInfo.eType = AkPluginTypeEffect;
    out_rPluginInfo.bIsInPlace = true;
    out_rPluginInfo.uBuildVersion = AK_WWISESDK_VERSION_COMBINED;
    return AK_Success;
}

AKRESULT CAkFlangerFX::fn_710094B810() { return AK_DataReady; }
