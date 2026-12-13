// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkGuitarDistortion/AkGuitarDistortionFX.cpp".
#include "Plugins/Effects/AkGuitarDistortion/AkGuitarDistortionFX.h"

AK::IAkPlugin* CreateAkGuitarDistortionFX(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator,
                "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkGuitarDistortion/AkGuitarDistortionFX.cpp", 25)
        CAkGuitarDistortionFX();
}

CAkGuitarDistortionFX::CAkGuitarDistortionFX() : m_pSharedParams(NULL), m_pAllocator(NULL), m_pDCBlockers(NULL) {}

CAkGuitarDistortionFX::~CAkGuitarDistortionFX() {}

AKRESULT CAkGuitarDistortionFX::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    m_PreEQ.fn_710094DF80(in_pAllocator);
    m_PostEQ.fn_710094DF80(in_pAllocator);
    if (m_pDCBlockers) {
        in_pAllocator->Free(m_pDCBlockers);
        m_pDCBlockers = NULL;
    }
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkGuitarDistortionFX::Reset() {
    m_PreEQ.fn_710094E060();
    m_PostEQ.fn_710094E060();
    for (AkUInt32 i = 0; i < m_uNumChannels; i++)
        m_pDCBlockers[i].Reset();
    return AK_Success;
}

AKRESULT CAkGuitarDistortionFX::GetPluginInfo(AkPluginInfo& out_rPluginInfo) {
    out_rPluginInfo.eType = AkPluginTypeEffect;
    out_rPluginInfo.bIsInPlace = true;
    out_rPluginInfo.uBuildVersion = AK_WWISESDK_VERSION_COMBINED;
    return AK_Success;
}

AKRESULT CAkGuitarDistortionFX::fn_710094DC50() { return AK_DataReady; }
