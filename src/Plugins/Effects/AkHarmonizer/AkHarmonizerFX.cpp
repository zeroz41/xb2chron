// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkHarmonizer/AkHarmonizerFX.cpp".
#include "Plugins/Effects/AkHarmonizer/AkHarmonizerFX.h"

AK::IAkPlugin* CreateAkHarmonizerFX(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkHarmonizer/AkHarmonizerFX.cpp", 25)
        CAkHarmonizerFX();
}

CAkHarmonizerFX::CAkHarmonizerFX()
    : m_pSharedParams(NULL), m_pAllocator(NULL), m_uNumChannels(0), m_uVocoderArg(0) {
    // Assigned after the members' constructors: the original pairs this store with the parameters' first word.
    m_pDryDelays = NULL;
}

// Key function (emits the vtable and D0). D2 is 10 words off the original: the voices' addresses come from other
// registers (post-index on the vptr store), a register-allocation difference the source does not control.
CAkHarmonizerFX::~CAkHarmonizerFX() {}

AKRESULT CAkHarmonizerFX::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    fn_71009511A0();
    if (m_pDryDelays) {
        for (AkUInt32 i = 0; i < m_uNumChannels; i++)
            m_pDryDelays[i].fn_710095EA50(m_pAllocator);
        m_pAllocator->Free(m_pDryDelays);
        m_pDryDelays = NULL;
    }
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkHarmonizerFX::Reset() {
    if (m_Params.Voice[0].bEnable) {
        m_PhaseVocoders[0].fn_710095EF80(true, false);
        m_VoiceFilters[0].Memory.Reset();
    }
    if (m_Params.Voice[1].bEnable) {
        m_PhaseVocoders[1].fn_710095EF80(true, false);
        m_VoiceFilters[1].Memory.Reset();
    }
    for (AkUInt32 i = 0; i < m_uNumChannels; i++)
        m_pDryDelays[i].fn_710095EAA0();
    return AK_Success;
}

AKRESULT CAkHarmonizerFX::GetPluginInfo(AkPluginInfo& out_rPluginInfo) {
    out_rPluginInfo.eType = AkPluginTypeEffect;
    out_rPluginInfo.bIsInPlace = true;
    out_rPluginInfo.uBuildVersion = AK_WWISESDK_VERSION_COMBINED;
    return AK_Success;
}

AKRESULT CAkHarmonizerFX::fn_7100951B40() { return AK_DataReady; }
