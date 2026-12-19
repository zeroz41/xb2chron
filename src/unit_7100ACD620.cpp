#include "unit_7100ACD620.h"
#include "unit_7100A64F90.h"  // TUnk_E5D3F0 (TUnk_A70410::m_pPositions)

#include "AK/Tools/Common/AkMath.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_71009CF7B0.h"
#include "unit_710096A780.h"
#include "unit_7100A06DD0.h"
#include "unit_7100A54B80.h"
#include "unit_7100AD1A60.h"
#include "unit_7100A6C1C0.h"  // fn_7100A6D590
#include "unit_7100ABA820.h"  // TUnk_E5F870 (fn_7100ACDF20)
#include "unit_7100A276B0.h"  // TUnk_A29DC0 (fn_7100ACDF20)

TUnk_E5FE50::TUnk_E5FE50(TUnk_E5BE80* in_pCtx) : TUnk_E5FD28(in_pCtx), m_pOutput(0) {}

TUnk_E5FE50::~TUnk_E5FE50() {
    fn_7100AADEB0();
}

void TUnk_E601F0::fn_7100A126C0() {
    if (m_pEffect) {
        m_pEffect->Term(&g_pool6PluginAlloc);
        m_pEffect = 0;
    }
    TUnk_E5AA88::fn_7100A126C0();
}

void TUnk_E5FE50::fn_7100AADEB0() {
    fn_7100AAE5A0();
    m_plugin.fn_7100A126C0();
}

void TUnk_E5FE50::fn_7100AAE5A0() {
    if (m_pOutput) {
        fn_710096C3B0(5, m_pOutput);
        m_pOutput = 0;
    }
}

AKRESULT TUnk_E5FE50::fn_7100ACD4B0(AkUInt32& io_uFrames) {
    if (!m_plugin.m_pEffect) {
        return AK_DataReady;
    }
    AKRESULT eResult = m_plugin.m_pEffect->TimeSkip(io_uFrames);
    if (eResult == AK_NotImplemented) {
        return TUnk_E5FD28::fn_7100ACD4B0(io_uFrames);
    }
    return eResult;
}

void TUnk_E5FE50::fn_7100AAE5B0(AkUInt32 in_eBehavior) {
    if (in_eBehavior == 0 && m_plugin.m_pEffect) {
        m_plugin.m_pEffect->Reset();
    }
}

AkReal32 TUnk_E5FE50::fn_7100ACD610(AkUInt32 in_uBackFrames) {
    if (!m_plugin.m_pEffect) {
        return 0.0f;
    }
    return AK::FastLinTodB(m_plugin.m_pEffect->GetEnvelope());
}

AkReal32 TUnk_E5FE50::fn_7100AAE050() {
    if (m_plugin.m_pEffect) {
        return m_plugin.m_pEffect->GetDuration();
    }
    return 0.0f;
}

AKRESULT TUnk_E5FE50::fn_7100AADEC0() {
    if (m_plugin.m_pEffect) {
        return m_plugin.m_pEffect->StopLooping();
    }
    return AK_Fail;
}

void TUnk_E5FE50::fn_7100AAE550(TUnk_BufferPosInfo& out_info) {}

void* TUnk_E5FE50::fn_7100ACE610() {
    if (g_pPlayingIdRegistry && m_pCtx) {
        return g_pPlayingIdRegistry->fn_7100A57E20(m_pCtx->GetPlayingID());
    }
    return 0;
}

TUnk_A6C1C0* TUnk_E5FE50::fn_7100ACE670() {
    return fn_7100A6C150();
}

AKRESULT TUnk_E5FE50::fn_7100ACE5D0(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) {
    out_uValue = 0;
    out_rRecord = TUnk_ACE5D0Out();
    return AK_Fail;
}

// 0x40001: the codec key whose grain codec the node hands out (codec of the plug-in's media; role unproven).
// The source node's input that is in state 0, when one is (counted first; the effect context's slots 11 and 14 read
// the same input through fn_7100AB81A0), as its target; else null (role inferred).
void* TUnk_E5FE50::fn_7100ACDF20() {
    TUnk_E5F870* pNode = m_pCtx->m_pSourceNode;
    AkUInt32 uCount = 0;
    for (TUnk_A29DC0* pInput = pNode->m_pInputs; pInput; pInput = pInput->m_pNext) {
        if (pInput->m_uState == 0) {
            ++uCount;
        }
    }
    if (uCount == 0) {
        return 0;
    }
    return pNode->fn_7100AB81A0()->fn_7100A2A390();
}

IAkGrainCodec* TUnk_E5FE50::fn_7100ACDFE0() {
    return fn_7100A0D840(0x40001);
}

void TUnk_E5FE50::fn_7100ACE000(IAkGrainCodec* in_pCodec) {
    fn_7100A0D8B0(in_pCodec);
}

AkUInt16 TUnk_E5FE50::fn_7100ACE970() {
    return m_pCtx->m_uLoopCount;
}

TUnk_E5BE80Event TUnk_E5FE50::fn_7100ACE980() {
    return m_pCtx->m_event;
}

AK::IAkGlobalPluginContext* TUnk_E5FE50::GlobalContext() const {
    return fn_71009D2040();
}

AkUInt32 TUnk_E5FE50::fn_7100ACE9B0() {
    return g_uNumSamplesPerFrame;
}

AkUInt32 TUnk_E5FE50::fn_7100ACE9C0() {
    return 4;
}

// The secondary-table entry fn_7100ACE3C0 is this function's this-adjusting thunk with the body inlined.
void TUnk_E5FE50::fn_7100ACE300(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) {
    TUnk_E5EBB8Media* pMedia = m_media.Find(in_uIndex);
    if (pMedia != m_media.End()) {
        out_rDataSize = pMedia->m_media.m_uSize;
        out_rpData = pMedia->m_media.m_pData;
        if (fn_7100A0E820(out_rpData, out_rDataSize)) {
            return;
        }
    }
    out_rpData = 0;
    out_rDataSize = 0;
}

void TUnk_E5FE50::fn_7100ACE470(void*& out_rpData, AkUInt32& out_rDataSize) {
    fn_7100A071C0(0, fn_7100ACEA20(), m_plugin.m_uID, out_rpData, out_rDataSize);
}

AKRESULT TUnk_E5FE50::fn_7100ACE530(void* in_pData, AkUInt32 in_uDataSize) {
    return AK_Fail;
}

bool TUnk_E5FE50::fn_7100ACE550() {
    return false;
}

AKRESULT TUnk_E5FE50::fn_7100ACE570(const char* in_pszMessage, AkUInt32 in_eLevel) {
    return AK_Fail;
}

AkReal32 TUnk_E5FE50::fn_7100ACE590() {
    return 1.0f;
}

AKRESULT TUnk_E5FE50::fn_7100ACE5B0(AkUInt32& out_uValue) {
    out_uValue = 0;
    return AK_Fail;
}

TUnk_E601B8* TUnk_E5FE50::fn_7100ACE9D0() {
    return this;
}

TUnk_E60148* TUnk_E5FE50::fn_7100ACE9E0() {
    return this;
}

AkUInt32 TUnk_E5FE50::fn_7100ACE9F0() {
    return m_pCtx->GetPlayingID();
}

AkInt32 TUnk_E5FE50::fn_7100ACEA00() {
    return (AkInt32)m_pCtx->m_fPriority;
}

AkInt32 TUnk_E5FE50::fn_7100ACEA10(AkReal32 in_fDistance) {
    return m_pCtx->fn_7100A45320(in_fDistance);
}

AkUInt32 TUnk_E5FE50::fn_7100ACE110() {
    return m_pCtx->fn_71009FAC30();
}

AkUInt64 TUnk_E5FE50::fn_7100ACEA20() {
    return m_pCtx->m_rtpcKey.GameObj()->m_id;
}

AkUInt32 TUnk_E5FE50::fn_7100ACEA30() {
    return m_pCtx->m_rtpcKey.GameObj()->fn_7100A65650();
}

AKRESULT TUnk_E5FE50::fn_7100ACEA40(AkUInt32 in_uIndex, TUnk_9FAEF0Out& out_rRecord) {
    return m_pCtx->fn_71009FAEF0(in_uIndex, out_rRecord);
}

AkUInt16 TUnk_E5FE50::fn_7100ACEA50() {
    return m_pCtx->m_rtpcKey.GameObj()->m_pPositions->m_set.m_uNumPositions;
}

AkUInt32 TUnk_E5FE50::fn_7100ACEA70() {
    return m_pCtx->m_rtpcKey.GameObj()->m_pPositions->m_set.m_eMultiPositionType;
}

AkReal32 TUnk_E5FE50::fn_7100ACEA90() {
    return m_pCtx->m_rtpcKey.GameObj()->m_pPositions->m_fScaling;
}

AKRESULT TUnk_E5FE50::fn_7100ACEAB0(AkUInt32 in_uIndex, TUnk_9FAD10Out& out_rRecord) {
    return m_pCtx->fn_71009FAD10(in_uIndex, out_rRecord);
}

bool TUnk_E5FE50::fn_7100ACEAC0(AkUInt64* out_aListenerIDs, AkUInt32& io_uSize) {
    TUnk_A65590* pSet = m_pCtx->m_rtpcKey.GameObj()->fn_7100A65590();
    AkUInt32 uNumListeners = pSet->m_listeners.m_length;
    if (!out_aListenerIDs) {
        io_uSize = uNumListeners;
        return true;
    }
    io_uSize = AkMin(uNumListeners, io_uSize);
    for (AkUInt32 i = 0; i < io_uSize; ++i) {
        out_aListenerIDs[i] = pSet->m_listeners.m_items[i];
    }
    return io_uSize == pSet->m_listeners.m_length;
}

AKRESULT TUnk_E5FE50::fn_7100ACEB50(AkUInt64 in_listenerID, TUnk_9FAD60Out& out_rRecord) {
    return m_pCtx->fn_71009FAD60(in_listenerID, out_rRecord);
}

AKRESULT TUnk_E5FE50::fn_7100ACEB60(AkUInt64 in_listenerID, TUnk_9FAE20Out& out_rRecord) {
    return m_pCtx->fn_71009FAE20(in_listenerID, out_rRecord);
}

TUnk_E60248::~TUnk_E60248() {}

AKRESULT TUnk_E60248::fn_7100ACEDA0(TUnk_E5BE80* in_pCtx) {
    m_pCtx = in_pCtx;
    return AK_Success;
}

void TUnk_E60248::fn_7100ACEDB0(TUnk_E5F870State* io_pState) {
    if (io_pState->m_pData && m_pCtx->m_paramSet.m_pShared) {
        fn_7100ACEDD0(io_pState);
    }
}

void TUnk_E60248::fn_7100993B50(TUnk_ACD4B0State& io_state) {}

void TUnk_E60248::fn_7100AAE5A0() {
    if (m_pInput) {
        m_pInput->fn_7100AAE5A0();
    }
}

AKRESULT TUnk_E60248::fn_7100ACD4B0(AkUInt32& io_uFrames) {
    return m_pInput->fn_7100ACD4B0(io_uFrames);
}

void TUnk_E60248::fn_7100AAE5B0(AkUInt32 in_eBehavior) {
    if (m_pInput) {
        m_pInput->fn_7100AAE5B0(in_eBehavior);
    }
}

bool fn_7100ACFF60(const TUnk_WaveFormatEx* in_pFormat) {
    if (in_pFormat->wFormatTag != 0x8311)
        return false;
    if (in_pFormat->nChannels == 0)
        return false;
    return in_pFormat->nBlockAlign == in_pFormat->nChannels * 36;
}

void TUnk_ACFFA0::fn_7100ACFFC0() {
    if (m_event._state == 1) {
        nn::os::SignalEvent(&m_event);
    }
}

void fn_7100AD01F0() {
    nn::os::SleepThread(nn::TimeSpan::FromMicroSeconds(100));
}

AKRESULT fn_7100AD0210(const char* in_pszDllName, const char* in_pszDllPath) {
    return AK_NotImplemented;
}

nn::os::SystemEvent g_outputDeviceEvent;

void fn_7100AD0300(TUnk_A22960& out_settings) {
    fn_7100A22960(out_settings);
}

AKRESULT fn_7100AD0310() {
    fn_7100A6D590(g_platformInitSettings.uSampleRate, g_initSettings.uNumSamplesPerFrame);
    AKRESULT eResult = fn_7100A98850();
    if (eResult == AK_Fail)
        return AK_Fail;
    return fn_7100AD2160(&g_initSettings, &g_platformInitSettings);
}

bool g_bOutputDeviceEventAcquired;

inline TUnk_E602B8::TUnk_E602B8()
    : m_uChannelCount(nn::audio::GetActiveAudioDeviceChannelCountForOutput()), m_bNotified(false) {
    nn::audio::GetActiveAudioDeviceName(&m_deviceName);
    AkChannelConfig config = g_initSettings.settingsMainOutput.m_channelConfig;
    AkUInt32 uType = config.eConfigType;
    if ((uType > 3 || (config.uNumChannels == 0 && uType != 3)) &&
        g_platformInitSettings.bOutputDeviceNotification == true) {
        if (!g_bOutputDeviceEventAcquired) {
            if (nn::audio::AcquireAudioDeviceNotificationForOutput(&g_outputDeviceEvent).IsSuccess()) {
                g_bOutputDeviceEventAcquired = true;
            }
        }
        if (g_bOutputDeviceEventAcquired) {
            m_bNotified = true;
        }
    }
}

AKRESULT fn_7100AD0370() {
    g_pPlatformContext = AkNew(16, TUnk_E602B8());
    if (!g_pPlatformContext) {
        return AK_InsufficientMemory;
    }
    return AK_Success;
}

void fn_7100AD0460() {
    fn_7100AD26C0();
    fn_7100A988F0();
}

void fn_7100AD05E0(AkUInt32 in_uPostProcess) {
    if (g_platformInitSettings.bHwSourcesInPreProcess == !in_uPostProcess) {
        fn_7100AD2810();
    }
}

bool fn_7100AD0610(TUnk_E5F870** in_ppVoices, AkUInt32* io_puCount, AkUInt32 in_uArg) {
    fn_7100AD3FE0();
    AkUInt32 uCount = g_lengineVoices.m_uLength - in_uArg;
    *io_puCount = uCount;
    AKPLATFORM::AkMemCpy(in_ppVoices, g_lengineVoices.m_pItems + in_uArg, uCount * sizeof(TUnk_E5F870*));
    return false;
}

AKRESULT fn_7100AD0670(AkUInt32 in_pluginID, AkUInt32& io_maxNumDevices, AkDeviceDescription* out_deviceDescriptions) {
    return in_pluginID == 0xAE ? AK_NotImplemented : AK_NotCompatible;
}

AkInt32 TUnk_E602B8::fn_7100AD06A0() {
    if (m_bNotified == true) {
        return m_uChannelCount;
    }
    return nn::audio::GetActiveAudioDeviceChannelCountForOutput();
}

void TUnk_E602B8::fn_7100AD07B0(nn::audio::AudioDeviceName* out_pName) {
    if (m_bNotified == true) {
        memcpy(out_pName, &m_deviceName, sizeof(nn::audio::AudioDeviceName));
        return;
    }
    nn::audio::GetActiveAudioOutputDeviceName(out_pName);
}

void fn_7100AD0480() {
    if (g_pPlatformContext) {
        AkDelete(16, g_pPlatformContext);
    }
    g_pPlatformContext = 0;
}
