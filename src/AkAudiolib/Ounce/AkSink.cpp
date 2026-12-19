#include "AkAudiolib/Ounce/AkSink.h"
#include "unit_71009DB180.h"  // g_pAudioMgr, g_platformInitSettings, g_uNumSamplesPerFrame, g_iAudioWaitTimeMs
#include "unit_710096A780.h"  // fn_710096C370, fn_710096C380, fn_710096C3B0

// AK_PLUGIN_NEW's __FILE__; the line number passed with it is the original's __LINE__.
static const char s_file[] = "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Ounce/AkSink.cpp";

// Init (fn_7100AD0A20, with lbl_7100C48014, the external output's name) and slot 14 (fn_7100AD14C0) are not written.

AK::IAkPlugin* fn_7100AD0800(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, s_file, 63) TUnk_E602F0();
}

void TUnk_E602F0::fn_7100AD0860(TUnk_E602F0* in_pSink) {
    const nn::TimeSpan timeout = nn::TimeSpan::FromMilliSeconds(4 * g_iAudioWaitTimeMs);  // four audio waits
    do {
        nn::os::TimedWaitSystemEvent(in_pSink->m_mainStreamEvent.GetBase(), timeout);
        g_pAudioMgr->WakeupEventsConsumer();
    } while (!in_pSink->m_bStopWakeupThread);
}

TUnk_E602F0::TUnk_E602F0()
    : m_pMainStreamBuffer(NULL), m_pPassthroughStreamBuffer(NULL), m_bStarved(false), m_bStopWakeupThread(false),
      m_pMainParams(NULL), m_bParamsChanged(false) {
    m_mainBuffer.Clear();
    m_passthroughBuffer.Clear();
    memset(&m_mainStream, 0, sizeof(m_mainStream));
    memset(&m_passthroughStream, 0, sizeof(m_passthroughStream));
    m_wakeupThread.Clear();
}

TUnk_E602F0::~TUnk_E602F0() {}


AKRESULT TUnk_E602F0::fn_7100AD1040(const AkChannelConfig& in_config, bool in_bFlag) {
    void* pData = fn_710096C370(5, static_cast<AkUInt16>(g_uNumSamplesPerFrame) * sizeof(AkReal32) *
                                       in_config.uNumChannels);
    if (!pData)
        return AK_Fail;
    m_mainBuffer.AttachInterleavedData(pData, static_cast<AkUInt16>(g_uNumSamplesPerFrame), 0, in_config);

    int frameCount = m_mainBuffer.MaxFrames() * g_platformInitSettings.uMaxBuffersPerPerform;
    nn::audio::StreamFormat format = {static_cast<nn::audio::SampleFormat>(5),
                                      static_cast<int>(in_config.uNumChannels),
                                      static_cast<int>(g_platformInitSettings.uSampleRate)};
    AkUInt32 uSize = nn::audio::GetRequiredBufferSizeForOutputStream(format, frameCount);
    m_pMainStreamBuffer = fn_710096C380(5, uSize, 0x1000);
    if (!m_pMainStreamBuffer)
        return AK_Fail;

    nn::audio::AudioDeviceName device;
    nn::audio::GetDefaultVirtualOutputDevice(&device);
    nn::audio::OutputStreamFlagSet flags = {{in_bFlag ? 0u : 0x10000u}};
    if (nn::audio::OpenOutputStream(&m_mainStream, &m_mainStreamEvent, m_pMainStreamBuffer, uSize, device, format,
                                    frameCount, frameCount - m_mainBuffer.MaxFrames(), flags)
            .IsFailure())
        return AK_Fail;
    nn::audio::SetOutputStreamGain(&m_mainStream, 1.0f, nn::TimeSpan::FromMilliSeconds(0));
    return AK_Success;
}

AKRESULT TUnk_E602F0::fn_7100AD1190() {
    void* pData = fn_710096C370(5, static_cast<AkUInt16>(g_uNumSamplesPerFrame) * 2 * sizeof(AkReal32));
    if (!pData)
        return AK_Fail;
    m_passthroughBuffer.AttachInterleavedData(pData, static_cast<AkUInt16>(g_uNumSamplesPerFrame), 0,
                                              AkChannelConfig(2, 0x3));

    AkUInt32 uSampleRate = g_platformInitSettings.uSampleRate;
    int frameCount = m_passthroughBuffer.MaxFrames() * g_platformInitSettings.uMaxBuffersPerPerform;
    nn::audio::StreamFormat format = {static_cast<nn::audio::SampleFormat>(5), 2, static_cast<int>(uSampleRate)};
    AkUInt32 uSize = nn::audio::GetRequiredBufferSizeForOutputStream(format, frameCount);
    m_pPassthroughStreamBuffer = fn_710096C380(5, uSize, 0x1000);
    if (!m_pPassthroughStreamBuffer)
        return AK_Fail;

    nn::audio::AudioDeviceName device;
    nn::audio::GetDefaultVirtualOutputDevice(&device);
    nn::audio::OutputStreamFlagSet flags = {{1u}};
    if (nn::audio::OpenOutputStream(&m_passthroughStream, m_pPassthroughStreamBuffer, uSize, device, format,
                                    frameCount, flags)
            .IsFailure())
        return AK_Fail;
    nn::audio::SetOutputStreamGain(&m_passthroughStream, 1.0f, nn::TimeSpan::FromMilliSeconds(0));
    return AK_Success;
}

AKRESULT TUnk_E602F0::Term(AK::IAkPluginMemAlloc* in_pAllocator) {
    m_pMainParams = NULL;
    m_bStopWakeupThread = true;
    if (m_wakeupThread.IsValid()) {
        m_wakeupThread.Wait();
        m_wakeupThread.Close();
        m_wakeupThread.Clear();
    }

    if (nn::audio::GetOutputStreamState(&m_mainStream) == nn::audio::OutputStreamState_Started)
        nn::audio::StopOutputStream(&m_mainStream);
    if (nn::audio::GetOutputStreamState(&m_mainStream) == nn::audio::OutputStreamState_Stopped) {
        nn::audio::PurgeOutputStream(&m_mainStream);
        nn::audio::CloseOutputStream(&m_mainStream);
    }
    if (nn::audio::GetOutputStreamState(&m_passthroughStream) == nn::audio::OutputStreamState_Started)
        nn::audio::StopOutputStream(&m_passthroughStream);
    if (nn::audio::GetOutputStreamState(&m_passthroughStream) == nn::audio::OutputStreamState_Stopped) {
        nn::audio::PurgeOutputStream(&m_passthroughStream);
        nn::audio::CloseOutputStream(&m_passthroughStream);
    }

    if (m_mainBuffer.GetInterleavedData()) {
        fn_710096C3B0(5, m_mainBuffer.DetachInterleavedData());
        m_mainBuffer.Clear();
    }
    if (m_pMainStreamBuffer) {
        fn_710096C3B0(5, m_pMainStreamBuffer);
        m_pMainStreamBuffer = NULL;
    }
    if (m_passthroughBuffer.GetInterleavedData()) {
        fn_710096C3B0(5, m_passthroughBuffer.DetachInterleavedData());
        m_passthroughBuffer.Clear();
    }
    if (m_pPassthroughStreamBuffer) {
        fn_710096C3B0(5, m_pPassthroughStreamBuffer);
        m_pPassthroughStreamBuffer = NULL;
    }

    AkPluginDelete(in_pAllocator, this);
    return AK_Success;
}

AKRESULT TUnk_E602F0::GetPluginInfo(AkPluginInfo& out_rPluginInfo) {
    out_rPluginInfo.eType = AkPluginTypeSink;
    out_rPluginInfo.bIsInPlace = false;
    out_rPluginInfo.uBuildVersion = AK_WWISESDK_VERSION_COMBINED;
    return AK_Success;
}

void TUnk_E602F0::fn_7100A6D7D0(TUnk_ACE5D0Out& out_rRecord) {
    out_rRecord.m_bFlagD = false;
    out_rRecord.m_bFlagC = m_pPassthroughStreamBuffer != NULL;
    out_rRecord.m_channelConfig = m_mainBuffer.channelConfig;
    out_rRecord.m_uValue4 = 0;
    out_rRecord.m_uValue8 = 0;
}

void TUnk_E602F0::Consume(AkAudioBuffer* in_pInputBuffer) {
    if (m_pMainParams && m_pMainParams->m_changed) {
        m_bParamsChanged = true;
        m_pMainParams->m_changed = 0;
    }

    m_bStarved |= nn::audio::GetOutputStreamStatistics(&m_mainStream, true).underrunCount > 0;
    if (m_mainBuffer.uValidFrames == 0 &&
        nn::audio::GetOutputStreamFreeFrameCount(&m_mainStream) >= m_mainBuffer.MaxFrames()) {
        m_mainBuffer.ZeroPadToMaxFrames();
        nn::audio::WriteOutputStream(&m_mainStream, m_mainBuffer.GetInterleavedData(), m_mainBuffer.MaxFrames());
    }
    m_mainBuffer.uValidFrames = 0;

    if (m_pPassthroughStreamBuffer) {
        m_bStarved |= nn::audio::GetOutputStreamStatistics(&m_passthroughStream, true).underrunCount > 0;
        if (m_passthroughBuffer.uValidFrames == 0 &&
            nn::audio::GetOutputStreamFreeFrameCount(&m_passthroughStream) >= m_passthroughBuffer.MaxFrames()) {
            m_passthroughBuffer.ZeroPadToMaxFrames();
            nn::audio::WriteOutputStream(&m_passthroughStream, m_passthroughBuffer.GetInterleavedData(),
                                         m_passthroughBuffer.MaxFrames());
        }
    }
    m_passthroughBuffer.uValidFrames = 0;
}

bool TUnk_E602F0::IsStarved() {
    return m_bStarved;
}

void TUnk_E602F0::ResetStarved() {
    m_bStarved = false;
}

AKRESULT TUnk_E602F0::IsDataNeeded(AkUInt32& out_uNumFramesNeeded) {
    out_uNumFramesNeeded =
        static_cast<AkUInt32>(nn::audio::GetOutputStreamFreeFrameCount(&m_mainStream)) / m_mainBuffer.MaxFrames();
    return m_bParamsChanged ? AK_Fail : AK_Success;
}

AKRESULT TUnk_E602F0::Reset() {
    return AK_Success;
}
