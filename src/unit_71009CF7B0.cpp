#include "unit_71009CF7B0.h"
#include "AkAudiolib/Common/AkPluginServices.h"
#include "unit_71009DB180.h"  // g_pAudioMgr, the queued messages
#include "unit_7100A02D00.h"  // g_pool2PluginAlloc
#include "unit_7100A3BD60.h"  // g_iAudioWaitTimeMs
#include "unit_7100A89490.h"  // g_pExternalStateHandler
#include "unit_7100A96280.h"  // the index-12 object's parameters by id
#include "unit_7100A924E0.h"  // the voice limits (TUnk_1CBA30)
#include "unit_7100A6FA10.h"  // g_fVolumeThreshold, g_fVolumeThresholdDB
#include "unit_7100A70AE0.h"  // fn_7100A7B080
#include "unit_7100ACD620.h"  // fn_7100AD0670
#include "unit_71009D4A80.h"  // TUnk_E58100, TUnk_D9B00Out
#include "AK/Tools/Common/AkMath.h"  // AkClamp, IsValidFloatInput, dBToLin, FastdBToLin
#include <float.h>  // FLT_MAX
#include <string.h>

static const bool s_aValidEngineCallbackLocations[15] = {
    false, true, true, true, true, true, true, false, false, false, false, false, false, false, false,
};

// Wwise (Audiokinetic) sound engine API: the global plug-in context and its global callbacks. The inferred SDK file is
// AkAudioLib.cpp (the sound engine's public functions, AK::SoundEngine); the unit carries no __FILE__ string of its
// own. The context's first members (fn_71009CF6E0..fn_71009CF770) sit just before the unit's split start, at the end
// of unit_71009CCCF0: they belong here (see NOTES: split lead).

AK::IAkStreamMgr* TUnk_E57D28::fn_71009CF6E0() const {
    return g_pStreamMgr;
}

const TUnk_1CB120* TUnk_E57D28::fn_71009CF6F0() const {
    return &g_platformInitSettings;
}

const TUnk_1CA690* TUnk_E57D28::fn_71009CF700() const {
    return &g_initSettings;
}

AkUInt16 TUnk_E57D28::fn_71009CF710() const {
    return g_uNumSamplesPerFrame;
}

AkUInt32 TUnk_E57D28::fn_71009CF720() const {
    return g_uSampleRate;
}

bool TUnk_E57D28::fn_71009CF730() const {
    return g_bOfflineRendering;
}

AKRESULT TUnk_E57D28::fn_71009CF740(const char* in_pszError, AkUInt32 in_eErrorLevel) {
    return AK_NotImplemented;
}

AKRESULT TUnk_E57D28::fn_71009CF750(AkPluginType in_eType, AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                                    AkCreatePluginCallback in_pCreateFunc,
                                    AkCreateParamCallback in_pCreateParamFunc) {
    return fn_7100A0D140(in_eType, in_ulCompanyID, in_ulPluginID, in_pCreateFunc, in_pCreateParamFunc, NULL);
}

AKRESULT TUnk_E57D28::fn_71009CF770(AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                                    AkCreateFileSourceCallback in_pFileCreateFunc,
                                    AkCreateBankSourceCallback in_pBankCreateFunc) {
    AkCodecDescriptor codecDescriptor = {in_pFileCreateFunc, in_pBankCreateFunc, NULL, NULL};
    return fn_7100A0CDC0(in_ulCompanyID, in_ulPluginID, codecDescriptor);
}

AKRESULT TUnk_E57D28::fn_71009CF7B0(AkPluginType in_eType, AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                                    AkGlobalCallbackFunc in_pCallback, AkUInt32 in_eLocation, void* in_pCookie) {
    if (in_eType == AkPluginTypeNone) {
        return AK_InvalidParameter;
    }
    return fn_71009D39E0(g_aGlobalCallbacks, in_pCallback, in_eLocation, in_pCookie, in_eType, in_ulCompanyID,
                         in_ulPluginID);
}

AKRESULT fn_71009CF7F0(AkGlobalCallbackFunc in_pCallback, AkUInt32 in_eLocation, void* in_pCookie, AkPluginType in_eType,
                       AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID) {
    return fn_71009D39E0(g_aGlobalCallbacks, in_pCallback, in_eLocation, in_pCookie, in_eType, in_ulCompanyID,
                         in_ulPluginID);
}

AKRESULT TUnk_E57D28::fn_71009CF820(AkGlobalCallbackFunc in_pCallback, AkUInt32 in_eLocation) {
    return fn_71009CF840(in_pCallback, in_eLocation);
}

AK::IAkPluginMemAlloc* TUnk_E57D28::fn_71009CF970() {
    return &g_pool2PluginAlloc;
}

AKRESULT TUnk_E57D28::fn_71009CFBA0(AkUInt32 in_busID, AkUInt64 in_busObjectID, AkPluginType in_eType,
                                    AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID, const void* in_pData,
                                    AkUInt32 in_uSizeInBytes) {
    if (!g_bInitialized) {
        return AK_NotInitialized;
    }
    void* pCopy = NULL;
    TUnk_1CA618Msg* pItem;
    if (in_uSizeInBytes != 0) {
        pCopy = fn_710096C370(5, in_uSizeInBytes);
        if (!pCopy) {
            return AK_InsufficientMemory;
        }
        AkUInt16 uSize = fn_71009DC110();
        pItem = g_pAudioMgr->fn_71009DCB40(53, uSize);
        memcpy(pCopy, in_pData, in_uSizeInBytes);
    } else {
        AkUInt16 uSize = fn_71009DC110();
        pItem = g_pAudioMgr->fn_71009DCB40(53, uSize);
    }
    pItem->pluginCustomData.busID = in_busID;
    pItem->pluginCustomData.busObjectID = in_busObjectID;
    pItem->pluginCustomData.eType = in_eType;
    pItem->pluginCustomData.uCompanyID = in_ulCompanyID;
    pItem->pluginCustomData.uPluginID = in_ulPluginID;
    pItem->pluginCustomData.pData = pCopy;
    pItem->pluginCustomData.uSizeInBytes = in_uSizeInBytes;
    g_pAudioMgr->FinishQueueWrite();
    return AK_Success;
}

AKRESULT TUnk_E57D28::fn_71009CFCD0(TUnk_9CFCD0& out_audioSettings) const {
    if (g_bInitialized) {
        out_audioSettings.uNumSamplesPerFrame = (AkUInt16)g_uNumSamplesPerFrame;
        out_audioSettings.uNumSamplesPerSecond = g_uSampleRate;
        return AK_Success;
    }
    return AK_NotInitialized;
}

AkUInt32 TUnk_E57D28::fn_71009CFD20(const char* in_pszString) const {
    return fn_71009CFD80(in_pszString);
}

AkUInt32 fn_71009CFD80(const char* name) {
    if (!name) {
        return 0;
    }
    AkUInt32 hash = 0x811C9DC5;
    while (char c = *name++) {
        hash = (hash * 0x01000193) ^ (AkUInt8)((c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c);
    }
    return hash;
}

void TUnk_9D02E0::fn_71009D02E0() {
    if (--m_iRef == 0) {
        for (AkUInt32 i = 0; i < m_uNumEntries; ++i) {
            if (m_entries[i].m_pszFile)
                fn_710096C3B0(0, m_entries[i].m_pszFile);
        }
        fn_710096C3B0(0, this);
    }
}

AkUInt32 TUnk_E57D28::fn_71009D0900() {
    g_akRandomSeed = g_akRandomSeed * 6364136223846793005UL + 1;
    return g_akRandomSeed >> 33;
}

AKRESULT TUnk_E57D28::fn_71009D0930(void* in_pData, AkUInt32 in_uSize, TUnk_A03900* in_pCaptureFile) {
    return in_pCaptureFile->fn_7100A03DB0(in_pData, in_uSize);
}

TUnk_A03900* TUnk_E57D28::fn_71009D0940(const char* in_pszFileName, AkUInt32 in_uSampleRate, AkUInt32 in_uArg3,
                                  AkUInt32 in_uFormat, AkChannelConfig in_channelConfig) {
    return TUnk_E5A2F0::fn_7100A03660()->fn_7100A03710(in_pszFileName, in_uSampleRate, in_uArg3, in_uFormat,
                                                       in_channelConfig);
}

void TUnk_E57D28::fn_71009D09B0(TUnk_A03900*& io_pCaptureFile) {
    io_pCaptureFile->fn_7100A039A0();
    io_pCaptureFile = NULL;
}

AkUInt32 TUnk_E57D28::fn_71009D09E0() const {
    return g_iAudioWaitTimeMs;
}

AkUInt32 TUnk_E57D28::fn_71009D09F0() const {
    return g_uSampleRate;
}

AkUInt32 TUnk_E57D28::fn_71009D0A00() const {
    return g_uNumSamplesPerFrame;
}

void TUnk_E57D28::fn_71009D0A10(AkReal32 in_fAzimuth, AkReal32 in_fElevation, AkChannelConfig in_cfgAmbisonics,
                                AkReal32* out_pVolumes) {
    fn_7100A777C0(out_pVolumes, in_cfgAmbisonics.uNumChannels, in_fAzimuth, in_fElevation);
}

const TUnk_E5E928Params* TUnk_E57D28::fn_71009D0CD0(AkUInt32 in_id) {
    return fn_7100A96BA0(in_id);
}

AKRESULT TUnk_E57D28::fn_71009D0CE0(const TUnk_D9B00Out& in_pair, AkReal32& out_fAzimuth, AkReal32& out_fElevation) {
    TUnk_E58100* pListener = TUnk_E58100::fn_71009D4E50(in_pair.m_listenerID);
    if (!pListener) {
        return AK_Fail;
    }
    pListener->fn_71009D94C0(in_pair, out_fAzimuth, out_fElevation);
    return AK_Success;
}

// A standard configuration with one pair of surround speakers has it read as the side pair: back left / right (mask
// 0x30) dropped for side left / right (0x600). Inferred the SDK's BackToSideChannels; the name is not the original's.
static AkChannelConfig ReadBackPairAsSide(AkChannelConfig in_config) {
    if (in_config.eConfigType == 1) {
        AkUInt32 uMask = in_config.uChannelMask;
        if (((uMask >> 4) ^ (uMask >> 9)) & 1) {
            uMask = (uMask & ~0x630u) | 0x600;
        }
        in_config.uChannelMask = uMask;
    }
    return in_config;
}

void TUnk_E57D28::fn_71009D0D50(AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig,
                                AkReal32 in_fCenterPerc, AkReal32* out_pVolumes) {
    fn_7100A7B080(ReadBackPairAsSide(in_inputConfig), ReadBackPairAsSide(in_outputConfig), 0, out_pVolumes,
                  in_fCenterPerc);
}

TUnk_E602B8* TUnk_E57D28::fn_71009D0E90() {
    return g_pPlatformContext;
}

TUnk_A58590* TUnk_E57D28::fn_71009D0EA0(AkUInt32 in_uServiceID) {
    switch (in_uServiceID) {
    case 0:
        return fn_7100A58290();
    case 1:
        return fn_7100A582F0();
    case 2:
        return fn_7100A58350();
    case 3:
        return fn_7100A583B0();
    case 4:
        return fn_7100A58470();
    case 5:
        return fn_7100A584D0();
    case 6:
        return fn_7100A58530();
    case 0x10000:
        return fn_7100A58410();
    }
    return NULL;
}

AkUInt32 TUnk_E57D28::fn_71009D0F20() const {
    return g_pAudioMgr->GetBufferTick();
}

void* TUnk_E57D28::fn_71009D0F40() {
    return NULL;
}

void TUnk_E57D28::fn_71009D0F50() {
}

AK::IAkGlobalPluginContext* fn_71009D2040() {
    static TUnk_E57D28 s_globalPluginContext;
    return &s_globalPluginContext;
}

void fn_71009D11F0(AkUInt64 in_uSeed) {
    g_akRandomSeed = in_uSeed;
}

// The stores' order is the one that merges and pairs them as the original does (+0x80 with +0x84, +0x98 with +0xA0).
void fn_71009D1490(TUnk_1CA690& out_settings) {
    out_settings.pfnAssertHook = NULL;
    out_settings.uMaxNumPaths = 255;
    out_settings.uMsgQueueSize = 0x40000;
    out_settings.bBankMgrFlag = false;
    out_settings.uNumRefillsInVoice = 1;
    out_settings.uNumSamplesPerFrame = 512;
    out_settings.uMonitorQueuePoolSize = 0x100000;
    out_settings.uCpuMonitorQueueMaxSize = 0x800000;
    out_settings.bUseSoundBankMgrThread = true;
    out_settings.bUseAudioThread = true;
    out_settings.uMaxHardwareTimeoutMs = 1000;
    out_settings.BGMCallback = NULL;
    out_settings.BGMCallbackCookie = NULL;
    out_settings.szPluginDLLPath = NULL;
    out_settings.fGameUnitsToMeters = 1.0f;
    out_settings.eFloorPlane = 0;
    out_settings.uBankReadBufferSize = 0x8000;
    out_settings.fDebugOutOfRangeLimit = 16.0f;
    out_settings.bOfflineRendering = false;
    out_settings.bDebugOutOfRangeCheckEnabled = false;
    out_settings.fnProfilerPushTimer = NULL;
    out_settings.fnProfilerPopTimer = NULL;
    out_settings.fnProfilerPostMarker = NULL;
    fn_7100AD0300(out_settings.settingsMainOutput);
    fn_7100A21190(out_settings.settingsJobManager);
}

void fn_71009D1FF0(TUnk_1CB120& out_settings) {
    fn_7100AD0220(out_settings);
}

int fn_71009D2000(bool in_bAllowSyncRender) {
    if (g_bInitialized) {
        return g_pAudioMgr->fn_71009DCA00(in_bAllowSyncRender, false);
    }
    return AK_NotInitialized;
}

AKRESULT fn_71009D20B0(AkUInt64 in_gameObjectID, const TUnk_9D20D0Position& in_position, AkUInt8 in_eFlags) {
    if (in_gameObjectID >= (AkUInt64)-32) {
        return AK_InvalidParameter;
    }
    return fn_71009D20D0(in_gameObjectID, in_position, in_eFlags);
}

AKRESULT fn_71009D26E0(const char* in_pszSwitchGroup, const char* in_pszSwitchState, AkUInt64 in_gameObjectID) {
    AkUInt32 switchGroupID = fn_71009CFD80(in_pszSwitchGroup);
    AkUInt32 switchStateID = fn_71009CFD80(in_pszSwitchState);
    if (switchGroupID == 0 || switchStateID == 0) {
        return AK_InvalidID;
    }
    if (!g_bInitialized) {
        return AK_NotInitialized;
    }
    AkUInt16 uSize = fn_71009DC070();  // the size first: the original loads g_pAudioMgr after this call
    TUnk_1CA618Msg* pItem = g_pAudioMgr->fn_71009DCB40(8, uSize);
    pItem->switchState.gameObjID = in_gameObjectID;
    pItem->switchState.uSwitchGroupID = switchGroupID;
    pItem->switchState.uSwitchStateID = switchStateID;
    g_pAudioMgr->FinishQueueWrite();
    return AK_Success;
}

AKRESULT fn_71009D2830(AkUInt32 in_stateGroup, AkUInt32 in_state, bool in_bSkipTransition, bool in_bSkipExtension) {
    if (!g_bInitialized) {
        return AK_NotInitialized;
    }
    AkUInt16 uSize = fn_71009DC060();  // the size first: the original loads g_pAudioMgr after this call
    TUnk_1CA618Msg* pItem = g_pAudioMgr->fn_71009DCB40(7, uSize);
    pItem->state.uStateGroupID = in_stateGroup;
    pItem->state.uStateID = in_state;
    pItem->state.bSkipTransition = in_bSkipTransition;
    pItem->state.bSkipExtension = in_bSkipExtension;
    g_pAudioMgr->FinishQueueWrite();
    return AK_Success;
}

AKRESULT fn_71009D2990(AkInt32 in_iPriority, AkReal32 in_fThresholdDB) {
    if (in_fThresholdDB < -96.3f || in_fThresholdDB > 0.0f) {
        return AK_InvalidParameter;
    }
    if (g_iVolumeThresholdPriority >= in_iPriority) {
        g_iVolumeThresholdPriority = in_iPriority;
        AkReal32 fLin = AK::dBToLin(in_fThresholdDB);
        AkReal32 fFast = AK::FastdBToLin(in_fThresholdDB);
        g_fVolumeThreshold = fmaxf(fLin, fFast);
        g_fVolumeThresholdDB = in_fThresholdDB;
    }
    return AK_Success;
}

AKRESULT fn_71009D2AC0(AkUInt16 in_uMaxVoices, AkInt32 in_iPriority) {
    if (in_uMaxVoices == 0) {
        return AK_InvalidParameter;
    }
    if (g_iMaxVoicesPriority >= in_iPriority) {
        g_iMaxVoicesPriority = in_iPriority;
        TUnk_1CBA30::s_globalLimiter.m_uMaxVoices = in_uMaxVoices;
    }
    return AK_Success;
}

AKRESULT fn_71009D2B00(bool in_bExternalOutput, AkUInt64 in_outputDeviceID) {
    AkUInt16 uSize = fn_71009DC100();  // the size first: the original loads g_pAudioMgr after this call
    TUnk_1CA618Msg* pItem = g_pAudioMgr->fn_71009DCB40(47, uSize);
    pItem->externalOutput.outputDeviceID = in_outputDeviceID;
    pItem->externalOutput.bExternalOutput = in_bExternalOutput;
    g_pAudioMgr->FinishQueueWrite();
    return AK_Success;
}

AKRESULT fn_71009D2B70(AkUInt16 in_uMaxVoices, AkInt32 in_iPriority) {
    if (g_iMaxDangerousVoicesPriority >= in_iPriority) {
        g_iMaxDangerousVoicesPriority = in_iPriority;
        TUnk_1CBA30::s_uMaxDangerousVoices = in_uMaxVoices;
    }
    return AK_Success;
}

AKRESULT fn_71009D32B0(AkUInt64 in_gameObjectID) {
    if (!g_bInitialized) {
        return AK_NotInitialized;
    }
    if (in_gameObjectID >= (AkUInt64)-32) {
        return AK_InvalidParameter;
    }
    AkUInt16 uSize = fn_71009DC080();  // the size first: the original loads g_pAudioMgr after this call
    TUnk_1CA618Msg* pItem = g_pAudioMgr->fn_71009DCB40(11, uSize);
    pItem->registerObj.gameObjID = in_gameObjectID;
    pItem->registerObj.bFlag = false;
    g_pAudioMgr->FinishQueueWrite();
    return AK_Success;
}

AKRESULT fn_71009D3340(AkUInt64 in_gameObjectID) {
    if (!g_bInitialized) {
        return AK_NotInitialized;
    }
    if (in_gameObjectID >= (AkUInt64)-32) {
        return AK_InvalidParameter;
    }
    AkUInt16 uSize = fn_71009DC090();  // the size first: the original loads g_pAudioMgr after this call
    TUnk_1CA618Msg* pItem = g_pAudioMgr->fn_71009DCB40(12, uSize);
    pItem->unregisterObj.gameObjID = in_gameObjectID;
    g_pAudioMgr->FinishQueueWrite();
    return AK_Success;
}

void fn_71009D33D0(AkUInt32 in_bankID, const void* in_pInMemoryBankPtr, AKRESULT in_eLoadResult,
                   TUnk_9D33D0SyncCaller* in_pCookie) {
    in_pCookie->m_eResult = in_eLoadResult;
    nn::os::SignalEvent(&in_pCookie->m_hEvent);
}

int fn_71009D2FC0(unsigned int eventId, unsigned long gameObject, int positionMs, bool seekToNearestMarker,
                  unsigned int playingId) {
    if (!g_bInitialized) {
        return AK_NotInitialized;
    }
    TUnk_E5A598* pEvent = g_pIndex->m_items[2].fn_71009E04C0<TUnk_E5A598>(eventId);
    if (pEvent) {
        AkUInt16 uSize = fn_71009DC0F0();
        TUnk_1CA618Msg* pItem = g_pAudioMgr->fn_71009DCB40(40, uSize);
        pItem->seekOnEvent.gameObjID = gameObject;
        pItem->seekOnEvent.pEvent = pEvent;
        pItem->seekOnEvent.eventID = eventId;
        pItem->seekOnEvent.playingID = playingId;
        pItem->seekOnEvent.bIsPercent = false;
        pItem->seekOnEvent.iPosition = positionMs;
        pItem->seekOnEvent.bSeekToNearestMarker = seekToNearestMarker;
        g_pAudioMgr->FinishQueueWrite();
        return AK_Success;
    }
    return AK_IDNotFound;
}

int fn_71009D3180(const char* eventName, unsigned long gameObject, int positionMs, bool seekToNearestMarker,
                  unsigned int playingId) {
    return fn_71009D2FC0(fn_71009CFD80(eventName), gameObject, positionMs, seekToNearestMarker, playingId);
}

void fn_71009D31E0(AkUInt32 in_playingID) {
    if (g_bInitialized) {
        g_pPlayingIdRegistry->fn_7100A56A40(in_playingID);
    }
}

int fn_71009D3210(unsigned int playingId, int* positionMs, bool extrapolate) {
    if (!g_bInitialized) {
        return AK_NotInitialized;
    }
    if (!positionMs) {
        return AK_InvalidParameter;
    }
    TUnk_A5A980Position position = {};
    AkUInt32 uNumPositions = 1;
    AKRESULT eResult = g_pFrameTicked->fn_7100A5A980(playingId, &position, &uNumPositions, extrapolate);
    *positionMs = position.m_msTime;
    return eResult;
}

void fn_71009D3E10(bool (*in_pHandler)(AkUInt32 in_groupID, AkUInt32 in_stateID)) {
    g_pExternalStateHandler = in_pHandler;
}

AKRESULT fn_71009D3B80(AkEngineJobFunc in_pCallback, AkUInt32 in_eLocation, void* in_pCookie) {
    TUnk_A1F540 lock;
    if (!in_pCallback || (in_eLocation >> 15) != 0) {
        return AK_InvalidParameter;
    }
    if (in_eLocation == 0) {
        return AK_Success;
    }
    do {
        AkUInt32 uBit = __builtin_ctz(in_eLocation);
        if (!s_aValidEngineCallbackLocations[uBit]) {
            return AK_InvalidParameter;
        }
        TUnk_E57FB8* pItem = new (0x10) TUnk_E57FB8(in_pCallback, in_pCookie);
        if (!pItem) {
            return AK_InsufficientMemory;
        }
        g_aEngineCallbacks[uBit].AddLast(pItem);
        in_eLocation &= ~(1 << uBit);
    } while (in_eLocation);
    return AK_Success;
}

AKRESULT fn_71009D3CA0(AkEngineJobFunc in_pCallback, AkUInt32 in_eLocation) {
    return fn_71009D3CC0(g_aEngineCallbacks, in_pCallback, in_eLocation);
}

void fn_71009D3E20(AKRESULT (*in_pHook)(const TUnk_9EE920Section&, TUnk_9EB7D0*, AkUInt32*, TUnk_A1F340*&)) {
    g_pBankChunkHook = in_pHook;
}

void fn_71009D3E30(void (*in_pHook)(void*)) {
    g_pMsg26Hook = in_pHook;
}

void fn_71009D3E40(void (*in_pHook)(void*, void*, void*)) {
    g_pMsg27Hook = in_pHook;
}

void fn_71009D3E50(AkUInt32 in_playingID, AkInt32 in_uTransitionDuration, AkInt32 in_eFadeCurve) {
    // the engine test first: the compiler moves the cheaper id test (cbz) ahead and keeps the bool's tbz
    if (!g_bInitialized || in_playingID == 0) {
        return;
    }
    AkUInt16 uSize = fn_71009DC0D0();  // the size first: the original loads g_pAudioMgr after this call
    TUnk_1CA618Msg* pItem = g_pAudioMgr->fn_71009DCB40(33, uSize);
    pItem->stopPlayingID.playingID = in_playingID;
    pItem->stopPlayingID.uTransitionDuration = in_uTransitionDuration;
    pItem->stopPlayingID.eFadeCurve = in_eFadeCurve;
    g_pAudioMgr->FinishQueueWrite();
}

void fn_71009D3ED0(int action, unsigned int playingId, int transitionMs, int curve) {
    // the engine test first, as in fn_71009D3E50
    if (!g_bInitialized || playingId == 0) {
        return;
    }
    AkUInt16 uSize = fn_71009DC0E0();  // the size first: the original loads g_pAudioMgr after this call
    TUnk_1CA618Msg* pItem = g_pAudioMgr->fn_71009DCB40(57, uSize);
    pItem->playingIDAction.eActionType = action;
    pItem->playingIDAction.playingID = playingId;
    pItem->playingIDAction.uTransitionDuration = transitionMs;
    pItem->playingIDAction.eFadeCurve = curve;
    g_pAudioMgr->FinishQueueWrite();
}

AKRESULT fn_71009D3F60(AkUInt32 in_uCompanyID, AkUInt32 in_uPluginID, AkUInt32& io_maxNumDevices,
                       AkDeviceDescription* out_deviceDescriptions) {
    if (in_uCompanyID == 0 && in_uPluginID >= 0xAE && in_uPluginID <= 0xB4) {
        AKRESULT eResult = fn_7100AD0670(in_uPluginID, io_maxNumDevices, out_deviceDescriptions);
        if (eResult == AK_Success) {
            return AK_Success;
        }
        io_maxNumDevices = 0;
        return eResult;
    }
    if (in_uCompanyID == 0 && in_uPluginID == 0xB5) {
        io_maxNumDevices = 0;
        return AK_NotImplemented;
    }
    AkUInt32 uPluginKey = ((in_uPluginID << 16) + (in_uCompanyID << 4)) | AkPluginTypeSink;
    if (g_registeredPlugins.FindEx(uPluginKey) == g_registeredPlugins.End().pItem &&
        g_registeredCodecs.FindEx(uPluginKey) == g_registeredCodecs.End().pItem) {
        io_maxNumDevices = 0;
        return static_cast<AKRESULT>(88);
    }
    PluginFactoryRecord* pRecord = fn_7100A0D900(uPluginKey);
    if (!pRecord) {
        io_maxNumDevices = 0;
        return static_cast<AKRESULT>(88);
    }
    if (!pRecord->pGetDeviceListFunc) {
        io_maxNumDevices = 0;
        return AK_NotImplemented;
    }
    AKRESULT eResult = pRecord->pGetDeviceListFunc(io_maxNumDevices, out_deviceDescriptions);
    if (eResult == AK_Success) {
        return AK_Success;
    }
    io_maxNumDevices = 0;
    return eResult;
}

AKRESULT fn_71009D40E0(AkUInt32 in_audioDeviceShareSetID, AkUInt32& io_maxNumDevices,
                       AkDeviceDescription* out_deviceDescriptions) {
    if (!g_bInitialized) {
        return AK_NotInitialized;
    }
    if (!in_audioDeviceShareSetID) {
        return AK_InvalidID;
    }
    TUnk_E5A830* pDevice = g_pIndex->m_items[11].fn_71009E04C0<TUnk_E5A830>(in_audioDeviceShareSetID);
    if (!pDevice) {
        return AK_IDNotFound;
    }
    AkUInt32 uPluginID = pDevice->m_paramPluginID;
    pDevice->Release();
    return fn_71009D3F60((uPluginID >> 4) & 0xFFF, uPluginID >> 16, io_maxNumDevices, out_deviceDescriptions);
}

AKRESULT fn_71009D42C0(const char* in_pszName) {
    if (g_pszCustomPlatformName) {
        return strcmp(in_pszName, g_pszCustomPlatformName) == 0 ? AK_Success : static_cast<AKRESULT>(83);
    }
    g_pszCustomPlatformName = static_cast<char*>(fn_710096C370(0x10, strlen(in_pszName) + 1));
    if (!g_pszCustomPlatformName) {
        return AK_InsufficientMemory;
    }
    strcpy(g_pszCustomPlatformName, in_pszName);
    return AK_Success;
}

AKRESULT fn_71009D4340(const char* in_pszError, AkUInt32 in_eErrorLevel, AkUInt32 in_playingID, AkUInt64 in_gameObjID,
                       AkUInt32 in_nodeID, bool in_bIsBus) {
    return AK_NotCompatible;
}
