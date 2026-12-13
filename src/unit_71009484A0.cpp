// The end of "D:/wwise/SDK/samples/Plugins/AkDelay/Sources/AudioEngineFX/AkDelayFX.cpp" (the factories sit in the
// unit before; the split cuts the file at the effect's constructor): the plug-in's registration.
#include "samples/Plugins/AkDelay/Sources/AudioEngineFX/AkDelayFX.h"

AK_IMPLEMENT_PLUGIN_FACTORY(AkDelayFX, AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, 106)

CAkDelayFX::CAkDelayFX() : m_pParams(NULL), m_pAllocator(NULL) {}

CAkDelayFX::~CAkDelayFX() {}

AKRESULT CAkDelayFX::Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkEffectPluginContext* in_pEffectPluginContext,
                          AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat) {
    m_pParams = static_cast<CAkDelayFXParams*>(in_pParams);
    m_pAllocator = in_pAllocator;
    m_FXState.fn_71009487F0(m_pParams, io_rFormat.uSampleRate);
    AKRESULT eResult = m_FXState.fn_7100948820(in_pAllocator, m_pParams, io_rFormat.channelConfig);
    m_FXState.fn_7100948AF0(m_pParams->RTPC.bFeedbackEnabled, m_pParams->RTPC.fFeedback);
    m_pParams->NonRTPC.bHasChanged = false;
    m_pParams->RTPC.bHasChanged = false;
    return eResult;
}

AKRESULT CAkDelayFX::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    m_FXState.fn_7100948A40(in_pAllocator);
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkDelayFX::Reset() {
    m_FXState.fn_71009489C0();
    return AK_Success;
}

AKRESULT CAkDelayFX::GetPluginInfo(AkPluginInfo& out_rPluginInfo) {
    out_rPluginInfo.eType = AkPluginTypeEffect;
    out_rPluginInfo.bIsInPlace = true;
    out_rPluginInfo.uBuildVersion = AK_WWISESDK_VERSION_COMBINED;
    return AK_Success;
}

void CAkDelayFX::Execute(AkAudioBuffer* io_pBuffer) {
    if (m_pParams->NonRTPC.bHasChanged) {
        AKRESULT eResult = m_FXState.fn_7100948820(m_pAllocator, m_pParams, io_pBuffer->channelConfig);
        if (eResult != AK_Success)
            return;
        m_FXState.fn_71009489C0();
        m_pParams->NonRTPC.bHasChanged = false;
    }
    if (m_pParams->RTPC.bHasChanged) {
        m_FXState.fn_7100948AF0(m_pParams->RTPC.bFeedbackEnabled, m_pParams->RTPC.fFeedback);
        m_pParams->RTPC.bHasChanged = false;
    }
    m_FXState.fn_7100948B80(io_pBuffer, m_pParams);
}
