// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkGuitarDistortion/AkGuitarDistortionFX.cpp".
#include "Plugins/Effects/AkGuitarDistortion/AkGuitarDistortionFX.h"

#include <new>
#include "AkAudiolib/Common/AkPluginServices.h"

// The memory service (id 6) and the allocator it hands out, fetched by the first Init (lbl_71011C5D38,
// lbl_71011C5D40; Execute allocates from the allocator). The names are not the original's.
TUnk_E5CC58* g_pGuitarDistortionMemoryService;
TUnk_E53E38* g_pGuitarDistortionAllocator;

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

AKRESULT CAkGuitarDistortionFX::Init(AK::IAkPluginMemAlloc* in_pAllocator,
                                     AK::IAkEffectPluginContext* in_pEffectPluginContext,
                                     AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat) {
    if (!g_pGuitarDistortionMemoryService) {
        g_pGuitarDistortionMemoryService =
            static_cast<TUnk_E5CC58*>(in_pEffectPluginContext->GlobalContext()->fn_71009D0EA0(6));
        g_pGuitarDistortionAllocator = g_pGuitarDistortionMemoryService->fn_7100A58F50();
    }
    m_pSharedParams = static_cast<CAkGuitarDistortionFXParams*>(in_pParams);
    m_pAllocator = in_pAllocator;
    m_uNumChannels = io_rFormat.channelConfig.uNumChannels;
    m_uSampleRate = io_rFormat.uSampleRate;

    AKRESULT eResult = m_PreEQ.fn_710094DC80(in_pAllocator, m_uNumChannels, AKGUITARDISTORTION_NUMEQBANDS);
    if (eResult != AK_Success)
        return eResult;
    eResult = m_PostEQ.fn_710094DC80(in_pAllocator, m_uNumChannels, AKGUITARDISTORTION_NUMEQBANDS);
    if (eResult != AK_Success)
        return eResult;

    m_pDCBlockers = static_cast<AkDCBlocker*>(in_pAllocator->Malloc(
        sizeof(AkDCBlocker) * m_uNumChannels,
        "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkGuitarDistortion/AkGuitarDistortionFX.cpp", 93));
    if (!m_pDCBlockers)
        return AK_InsufficientMemory;
    for (AkUInt32 i = 0; i < m_uNumChannels; i++) {
        new (&m_pDCBlockers[i]) AkDCBlocker();
        m_pDCBlockers[i].fR = 1.0f - (2.0f * 3.14159265f * 40.0f) / m_uSampleRate;
    }

    m_pSharedParams->fn_710094D180(&m_Params);
    fn_710094D530(m_Params);
    m_Distortion.fn_710094F640(m_Params.Distortion.eDistortionType, m_Params.Distortion.fDrive,
                               m_Params.Distortion.fTone, true);
    m_Rectifier.fn_7100950150(m_Params.Distortion.fRectification, true);
    m_fCurrentGain = m_Params.fOutputLevel;
    m_fCurrentWetDry = m_Params.fWetDryMix;
    return AK_Success;
}

void CAkGuitarDistortionFX::fn_710094D530(const AkGuitarDistortionFXParams& in_rParams) {
    for (AkUInt32 i = 0; i < AKGUITARDISTORTION_NUMEQBANDS; i++) {
        if (in_rParams.PreEQ[i].bHasChanged) {
            m_PreEQ.fn_710094E0E0(i, m_uSampleRate, in_rParams.PreEQ[i].eFilterType, in_rParams.PreEQ[i].fFrequency,
                                  in_rParams.PreEQ[i].fGain, in_rParams.PreEQ[i].fQFactor);
            m_PreEQ.fn_710094E110(i, in_rParams.PreEQ[i].bOnOff);
        }
    }
    for (AkUInt32 i = 0; i < AKGUITARDISTORTION_NUMEQBANDS; i++) {
        if (in_rParams.PostEQ[i].bHasChanged) {
            m_PostEQ.fn_710094E0E0(i, m_uSampleRate, in_rParams.PostEQ[i].eFilterType,
                                   in_rParams.PostEQ[i].fFrequency, in_rParams.PostEQ[i].fGain,
                                   in_rParams.PostEQ[i].fQFactor);
            m_PostEQ.fn_710094E110(i, in_rParams.PostEQ[i].bOnOff);
        }
    }
}

AKRESULT CAkGuitarDistortionFX::fn_710094DC50() { return AK_DataReady; }
