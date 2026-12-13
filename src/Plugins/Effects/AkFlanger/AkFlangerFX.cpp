// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFlanger/AkFlangerFX.cpp" (the split also puts the parameters'
// SetParam first; it stays in AkFlangerFXParams.cpp until it matches).
#include "Plugins/Effects/AkFlanger/AkFlangerFX.h"

#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "AkAudiolib/Common/AkPluginServices.h"

// The memory service (id 6) and the allocator it hands out, fetched by the first Init (lbl_71011C5CB8,
// lbl_71011C5CC0; Execute allocates its scratch buffers from the allocator). The names are not the original's.
TUnk_E5CC58* g_pFlangerMemoryService;
TUnk_E53E38* g_pFlangerAllocator;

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

inline AKRESULT CAkFlangerFX::InitLFO(AkChannelConfig in_channelConfig) {
    if (in_channelConfig.uNumChannels) {
        m_pLFO = new (m_FXInfo.pAllocator, "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFlanger/AkFlangerFX.cpp",
                      139) AkFlangerLFO();
        if (!m_pLFO)
            return AK_InsufficientMemory;
        return m_pLFO->fn_710094A000(m_FXInfo.pAllocator, m_FXInfo.pFXCtx->GlobalContext(), in_channelConfig,
                                     m_uSampleRate, m_FXInfo.Params.RTPC.modParams);
    }
    return AK_Success;
}

AKRESULT CAkFlangerFX::Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkEffectPluginContext* in_pEffectPluginContext,
                           AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat) {
    if (!g_pFlangerMemoryService) {
        g_pFlangerMemoryService =
            static_cast<TUnk_E5CC58*>(in_pEffectPluginContext->GlobalContext()->fn_71009D0EA0(6));
        g_pFlangerAllocator = g_pFlangerMemoryService->fn_7100A58F50();
    }
    m_FXInfo.pParams = static_cast<CAkFlangerFXParams*>(in_pParams);
    m_FXInfo.Params = m_FXInfo.pParams->m_Params;
    m_FXInfo.pParams->fn_71009496A0(false);
    if (!m_FXInfo.Params.NonRTPC.bEnableLFO)
        m_FXInfo.Params.RTPC.fModDepth = 0.0f;
    m_FXInfo.pFXCtx = in_pEffectPluginContext;
    m_FXInfo.PrevParams = m_FXInfo.Params;

    AkChannelConfig channelConfig = io_rFormat.channelConfig;
    if (!m_FXInfo.Params.NonRTPC.bProcessLFE)
        channelConfig.RemoveLFE();
    if ((channelConfig.uChannelMask & 0x7) == 0x7 && !m_FXInfo.Params.NonRTPC.bProcessCenter)
        channelConfig.RemoveCenter();
    m_uNumProcessedChannels = channelConfig.uNumChannels;
    m_uSampleRate = io_rFormat.uSampleRate;
    m_FXInfo.pAllocator = in_pAllocator;

    AKRESULT eResult = fn_7100949E80(channelConfig);
    if (eResult == AK_Success && m_FXInfo.Params.NonRTPC.bEnableLFO)
        eResult = InitLFO(channelConfig);
    return eResult;
}

AKRESULT CAkFlangerFX::fn_710094B810() { return AK_DataReady; }
