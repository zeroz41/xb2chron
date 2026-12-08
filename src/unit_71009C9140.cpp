// The source half of "D:/wwise/SDK/source/SoundEngine/Plugins/Sources/AkSilenceSource/AkFXSrcSilence.cpp" (the split
// cuts that file at the source's constructor; its registration _GLOBAL__sub_I_AkFXSrcSilence.cpp ends this range).
#include "Plugins/Sources/AkSilenceSource/AkFXSrcSilence.h"

#include <string.h>

CAkFXSrcSilence::CAkFXSrcSilence()
    : m_uSampleRate(0),
      m_uBytesPerSample(0),
      m_fRandomOffset(0.0f),
      m_sNumLoops(1),
      m_reserved1A(0),
      m_fDuration(0.0f),
      m_pParams(NULL),
      m_pSourceFXContext(NULL) {}

CAkFXSrcSilence::~CAkFXSrcSilence() {}

AKRESULT CAkFXSrcSilence::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT CAkFXSrcSilence::Reset() {
    m_uBytesProduced = 0;
    m_reserved1A = 0;
    return AK_Success;
}

AKRESULT CAkFXSrcSilence::GetPluginInfo(AkPluginInfo& out_rPluginInfo) {
    out_rPluginInfo.eType = AkPluginTypeSource;
    out_rPluginInfo.bIsInPlace = true;
    out_rPluginInfo.uBuildVersion = AK_WWISESDK_VERSION_COMBINED;
    return AK_Success;
}

AkReal32 CAkFXSrcSilence::GetDuration() const {
    return m_fDuration * 1000.0f * (AkReal32)m_sNumLoops;
}

AKRESULT CAkFXSrcSilence::StopLooping() {
    m_sNumLoops = 1;
    return AK_Success;
}

void CAkFXSrcSilence::Execute(AkAudioBuffer* io_pBufferOut) {
    AkUInt32 uFrames = io_pBufferOut->MaxFrames();
    io_pBufferOut->eState = TimeSkip(uFrames);
    io_pBufferOut->uValidFrames = (AkUInt16)uFrames;
    memset(io_pBufferOut->GetInterleavedData(), 0, m_uBytesPerSample * uFrames);
}

AK_IMPLEMENT_PLUGIN_FACTORY(AkFXSrcSilence, AkPluginTypeSource, AKCOMPANYID_AUDIOKINETIC, 101)
