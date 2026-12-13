#include "unit_71009CF7B0.h"
#include "AkAudiolib/Common/AkPluginServices.h"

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

AkUInt32 TUnk_E57D28::fn_71009D0900() {
    g_akRandomSeed = g_akRandomSeed * 6364136223846793005UL + 1;
    return g_akRandomSeed >> 33;
}

void TUnk_E57D28::fn_71009D0930(void* in_pArg1, void* in_pArg2, void* in_pArg3) {
    fn_7100A03DB0(in_pArg3);
}

void TUnk_E57D28::fn_71009D09B0(void** io_ppArg1) {
    fn_7100A039A0(*io_ppArg1);
    *io_ppArg1 = NULL;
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

AKRESULT TUnk_E57D28::fn_71009D0CD0(AkUInt32 in_uArg1) {
    return fn_7100A96BA0(in_uArg1);
}

AK::IAkJobWorkerMgr* TUnk_E57D28::fn_71009D0E90() {
    return g_pJobWorkerMgr;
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

void* TUnk_E57D28::fn_71009D0F40() {
    return NULL;
}

void TUnk_E57D28::fn_71009D0F50() {
}

AK::IAkGlobalPluginContext* fn_71009D2040() {
    static TUnk_E57D28 s_globalPluginContext;
    return &s_globalPluginContext;
}
