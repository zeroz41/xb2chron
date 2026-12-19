#ifndef UNIT_71009CF7B0_H
#define UNIT_71009CF7B0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/Common/IAkStreamMgr.h"  // g_pStreamMgr
#include "AK/SoundEngine/unit_71009CF7B0.h"
#include "unit_710096A780.h"
#include "AK/SoundEngine/Common/AkIndexable.h"
#include "AK/Tools/Common/AkLock.h"
#include "unit_7100A5A300.h"  // TUnk_A5B150
#include "AK/SoundEngine/unit_7100B66060.h"  // TUnk_ThreadProperties
#include "nn/os.h"  // nn::os::EventType
#include "unit_7100A227E0.h"  // TUnk_A22960 (the output settings)
#include "AkAudiolib/Common/AkHashTable.h"  // TUnk_1CAD68 (the job pool settings)

// Wwise (Audiokinetic) data of unit_71009CF7B0 with no symbols.

// State of the 64-bit linear congruential generator (x * 6364136223846793005 + 1) the plug-in services' random entries
// (TUnk_E5CB50 in AkPluginServices.h) advance; the sound engine's code uses it widely.
extern AkUInt64 g_akRandomSeed;  // lbl_71011CA678 (the name is not the original's)

// Advances g_akRandomSeed and returns its top 31 bits, the engine's random number in [0, 0x7FFFFFFF] (inline at each
// user: inferred the SDK's AKRANDOM::AkRandom; the name is not the original's).
inline AkUInt32 AkRandomNext() {
    g_akRandomSeed = g_akRandomSeed * 6364136223846793005ULL + 1;
    return (AkUInt32)(g_akRandomSeed >> 33);
}
// A random value in [0, in_fRange] from the engine's generator, 0 for an empty range (the seek action's randomized
// position, the set-property action's value; lead: the SDK's RandomizerModifier, inferred). The name is not the
// original's.
inline AkReal32 AkRandomInRange(AkReal32 in_fRange) {
    AkReal32 fRandom = 0.0f;
    if (in_fRange != 0.0f) {
        fRandom = (AkReal32)((double)AkRandomNext() / 2147483647.0 * in_fRange);
    }
    return fRandom;
}

// The sound engine's settings in unsplit .data (proposed names; the SDK keeps them in AkAudioLibSettings).
extern AkUInt32 g_uSampleRate;          // lbl_7100E900F4, 48000 (the name is not the original's)
extern AkUInt32 g_uNumSamplesPerFrame;  // lbl_7100E90100, 512 (the name is not the original's)
// A quarter of the buffer tick in milliseconds (fn_7100A6D590 sets it from the frame size and the sample rate; the audio
// thread's loop fn_7100ACFFE0 waits four of them). Proposed name, lbl_7100E900FC; the name is not the original's.
extern AkUInt32 g_uQuarterBufferTickMs;
// Set while the engine renders offline (lbl_71011CA60C; the name is not the original's).
extern bool g_bOfflineRendering;
// A mode fn_71009CF680 sets (it calls fn_7100A99C80 when the value changes); at 1, TUnk_E5EE00's slot 15 resets
// value slots 2, 3 and 12..23 before applying the offsets, and slot 10 files offsets instead of adding (lbl_71011CA680;
// role unproven, the name is not the original's).
extern AkUInt32 g_uParamMode;
// The state manager (lbl_71011CA620; the sound engine's init fn_71009D1520 makes it, unit_7100A89490.h; the name is not
// the original's).
class TUnk_A89490;
extern TUnk_A89490* g_pStateMgr;
// Set once the engine is initialized (lbl_71011CA688; inferred AK::SoundEngine::IsInitialized's flag; the name is not
// the original's).
extern bool g_bInitialized;
// A copy of the name fn_71009D42C0 is first given (pool 0x10; the engine's term fn_71009D1AC0 frees it). lbl_71011CAA38;
// proposed name, inferred from the SDK's custom platform name (the init bank's reader fn_71009EFA20 passes it).
extern char* g_pszCustomPlatformName;
// Keeps a copy of in_pszName the first time (52 when the copy cannot be allocated); later calls only compare: 1 when
// the name is the same, 83 otherwise (inferred the SDK's SetCustomPlatformName).
AKRESULT fn_71009D42C0(const char* in_pszName);
// The platform output object (lbl_71011CBFA0, unit_7100ACD620's .bss: fn_7100AD0370 makes a TUnk_E602B8 there,
// fn_7100AD0480 deletes it; inferred the SDK's platform context; the name is not the original's).
class TUnk_E602B8;  // unit_7100ACD620.h
extern TUnk_E602B8* g_pPlatformContext;

// The engine's init settings (0xB0 bytes; inferred AkInitSettings): only the fields read so far.
struct TUnk_1CA690 {
    // +0x0: cleared by default (fn_71009D1490; inferred pfnAssertHook)
    void (*pfnAssertHook)(const char* in_pszExpression, const char* in_pszFileName, int in_lineNumber);
    AkUInt32 uMaxNumPaths;  // +0x8: 255 by default (inferred)
    // +0xC: the bytes of the audio manager's message queue (fn_71009DC1E0 allocates them; inferred uCommandQueueSize)
    AkUInt32 uMsgQueueSize;
    bool bBankMgrFlag;  // +0x10: what the bank manager's game-sync member keeps (role unproven)
    // +0x14: the extra frames a voice buffers ahead (TUnk_E5F870::fn_7100AC55F0 waits for one frame plus this many;
    // inferred uNumRefillsInVoice); 1 by default
    AkUInt32 uNumRefillsInVoice;
    // +0x18: the samples of one audio frame (fn_7100AD0310 hands it to the buffer settings fn_7100A6D590; inferred
    // uNumSamplesPerFrame)
    AkUInt32 uNumSamplesPerFrame;
    AkUInt32 uMonitorQueuePoolSize;    // +0x1C: 1 MB by default (inferred)
    AkUInt32 uCpuMonitorQueueMaxSize;  // +0x20: 8 MB by default (inferred)
    // +0x24: the main output's settings (fn_7100AD0300 gives their defaults; inferred settingsMainOutput). Its channel
    // configuration (+0x30): fn_7100AD0370 acquires device notifications for a configuration type above 3 or an
    // invalid one.
    TUnk_A22960 settingsMainOutput;
    // +0x38: the job pool's settings (fn_7100A21190 gives their defaults; inferred settingsJobManager)
    TUnk_1CAD68 settingsJobManager;
    // +0x60: how long the audio manager waits without buffers before resetting the output (its starvation check
    // compares the elapsed milliseconds; inferred uMaxHardwareTimeoutMs)
    AkUInt32 uMaxHardwareTimeoutMs;
    bool bUseSoundBankMgrThread;  // +0x64: set by default (inferred)
    // +0x65: the engine performs on its own audio thread (fn_71009DCA00 wakes it, else performs in the caller;
    // fn_71009E3800 stops it; inferred bUseLEngineThread)
    bool bUseAudioThread;
    // +0x68: called with the new state when the background music is muted or unmuted, with +0x70 (fn_7100A02340 /
    // fn_7100A02420; inferred BGMCallback and BGMCallbackCookie)
    void (*BGMCallback)(bool in_bBackgroundMusicMuted, void* in_pCookie);
    void* BGMCallbackCookie;
    // +0x78: the plug-in folder (the lower engine's init fn_7100A0CA80 replaces it with a pool-0 copy ending in '/',
    // which its term fn_7100A0D1F0 gives back; inferred szPluginDLLPath)
    char* szPluginDLLPath;
    AkUInt32 eFloorPlane;  // +0x80: 0 by default (inferred)
    // +0x84: the game units in one meter (the spatial-audio code divides distances by it: fn_7100AFBA60 turns a
    // distance into centimetres with it, fn_7100AFB940 scales a log10 term; inferred fGameUnitsToMeters)
    AkReal32 fGameUnitsToMeters;
    // +0x88: the least bytes of each half of the bank reader's read buffer (TUnk_9F8B00 allocates twice the larger
    // of it and the stream's block size; inferred uBankReadBufferSize)
    AkUInt32 uBankReadBufferSize;
    AkReal32 fDebugOutOfRangeLimit;       // +0x8C: 16 by default (inferred)
    bool bDebugOutOfRangeCheckEnabled;    // +0x90: read by fn_71009D1520 (inferred)
    bool bOfflineRendering;               // +0x91: read by fn_71009D1520 (inferred)
    // +0x98..+0xB0: three pointers cleared by default and read nowhere found (inferred: the SDK's profiler hooks
    // fnProfilerPushTimer, fnProfilerPopTimer, fnProfilerPostMarker)
    void* fnProfilerPushTimer;
    void* fnProfilerPopTimer;
    void* fnProfilerPostMarker;
};

// The engine's platform init settings (0xF8 bytes; inferred AkPlatformInitSettings): only the fields read so far.
struct TUnk_1CB120 {
    // +0x0: the settings of the audio thread "AK::EventManager" (fn_7100AD0070 creates it with them; inferred
    // threadLEngine, the name is not the original's)
    TUnk_ThreadProperties threadLEngine;
    AkUInt8 pad_20[0x20];
    // +0x40: the settings of the bank thread "AK::BankManager" (TUnk_E5E8A0::fn_7100A90440 creates it with them;
    // inferred threadBankManager, the name is not the original's)
    TUnk_ThreadProperties threadBankManager;
    AkUInt8 pad_60[0x60];
    // +0xC0: the settings of the platform sink's "AK Audio Sink Wakeup Thread" (AkSink.cpp's Init fn_7100AD0A20
    // creates it with them; the name is not the original's)
    TUnk_ThreadProperties threadSinkWakeup;
    AkUInt8 pad_E0[0x4];
    // +0xE4: the output's sample rate (48000 by default; fn_7100AD0310 hands it to the buffer settings fn_7100A6D590;
    // inferred uSampleRate)
    AkUInt32 uSampleRate;
    // +0xE8: the most buffers one perform renders unless rendering offline (the ProcessPlayCmds job compares the
    // buffers done with it; role inferred, the name is not the original's)
    AkUInt16 uMaxBuffersPerPerform;
    AkUInt8 pad_EA[0x1];
    // +0xEB: in which of the lower engine's hardware-source jobs fn_7100AD05E0 runs fn_7100AD2810 (set: the
    // PreProcess job; role unproven, the name is not the original's)
    bool bHwSourcesInPreProcess;
    AkUInt8 pad_EC[0x8];
    // +0xF4: fn_7100AD06C0 reports the output device kind to fn_71009D2B00 only when set (role unproven, the name is
    // not the original's)
    bool bReportOutputDevice;
    // +0xF5: fn_7100AD0370 acquires the output device notification only when set (role unproven, the name is not
    // the original's)
    bool bOutputDeviceNotification;
    AkUInt8 pad_F6[0x2];
};

// The engine's init settings as Init copied them (layouts not written yet; inferred AkInitSettings and
// AkPlatformInitSettings). The names are not the original's.
extern TUnk_1CA690 g_initSettings;          // lbl_71011CA690 (0xB0 bytes)
extern TUnk_1CB120 g_platformInitSettings;  // lbl_71011CB120 (0xF8 bytes, in AkHashTable.cpp's .bss range)

// Registers a global callback on the plug-ins' lists (inferred AK::SoundEngine::RegisterGlobalCallback).
AKRESULT fn_71009CF7F0(AkGlobalCallbackFunc in_pCallback, AkUInt32 in_eLocation, void* in_pCookie, AkPluginType in_eType,
                       AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID);

// The global plug-in context (vtable lbl_7100E57D28, 8 bytes: the vtable pointer only). fn_71009D2040 hands out its
// one function-local static instance (inferred AK::SoundEngine::GetGlobalPluginContext). The name is not the
// original's (inferred SDK role: the sound engine's AkGlobalPluginContextImpl).
class TUnk_E57D28 : public AK::IAkGlobalPluginContext {
public:
    // Not constexpr: fn_71009D2040 stores the vtable pointer under the guard.
    TUnk_E57D28() {}

    virtual AK::IAkStreamMgr* fn_71009CF6E0() const;
    virtual AkUInt16 fn_71009CF710() const;
    virtual bool fn_71009CF730() const;
    virtual AkUInt32 fn_71009CF720() const;
    virtual AKRESULT fn_71009CF740(const char* in_pszError, AkUInt32 in_eErrorLevel);
    virtual AKRESULT fn_71009CF750(AkPluginType in_eType, AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                                   AkCreatePluginCallback in_pCreateFunc, AkCreateParamCallback in_pCreateParamFunc);
    virtual AKRESULT fn_71009CF770(AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                                   AkCreateFileSourceCallback in_pFileCreateFunc,
                                   AkCreateBankSourceCallback in_pBankCreateFunc);
    virtual AKRESULT fn_71009CF7B0(AkPluginType in_eType, AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                                   AkGlobalCallbackFunc in_pCallback, AkUInt32 in_eLocation, void* in_pCookie);
    virtual AKRESULT fn_71009CF820(AkGlobalCallbackFunc in_pCallback, AkUInt32 in_eLocation);
    virtual AK::IAkPluginMemAlloc* fn_71009CF970();
    virtual AKRESULT fn_71009CF980(AkUInt32 in_rtpcID, AkReal32 in_value, AkUInt64 in_gameObjectID,
                                   AkInt32 in_uValueChangeDuration, AkInt32 in_eFadeCurve,
                                   bool in_bBypassInternalValueInterpolation);
    virtual AKRESULT fn_71009CFBA0(AkUInt32 in_busID, AkUInt64 in_busObjectID, AkPluginType in_eType,
                                   AkUInt32 in_uCompanyID, AkUInt32 in_uPluginID, const void* in_pData,
                                   AkUInt32 in_uSizeInBytes);
    virtual void fn_71009D0A10(AkReal32 in_fAzimuth, AkReal32 in_fElevation, AkChannelConfig in_cfgAmbisonics,
                               AkReal32* out_pVolumes);
    virtual AKRESULT fn_71009D0A20(void* in_pArg1, AkUInt64 in_uArg2, AkUInt64 in_uArg3, void* in_pArg4);
    virtual const TUnk_E5E928Params* fn_71009D0CD0(AkUInt32 in_id);
    virtual AKRESULT fn_71009D0CE0(const TUnk_D9B00Out& in_pair, AkReal32& out_fAzimuth, AkReal32& out_fElevation);
    virtual const TUnk_1CB120* fn_71009CF6F0() const;
    virtual const TUnk_1CA690* fn_71009CF700() const;
    virtual AKRESULT fn_71009CFCD0(TUnk_9CFCD0& out_audioSettings) const;
    virtual AkUInt32 fn_71009CFD20(const char* in_pszString) const;
    virtual AkUInt32 fn_71009CFDE0(AkUInt32 in_eventID, AkUInt64 in_gameObjectID, AkUInt32 in_uFlags,
                                   void* in_pCallback, void* in_pCookie);
    virtual AkUInt32 fn_71009D0380(AkUInt32 in_eventID, AkUInt64 in_gameObjectID, void* in_pPosts,
                                   AkUInt16 in_uNumPosts, bool in_bAbsoluteOffsets, AkUInt32 in_uFlags,
                                   void* in_pCallback, void* in_pCookie);
    virtual AKRESULT fn_71009D0700(AkUInt32 in_eventID, AkUInt64 in_gameObjectID, AkUInt32 in_playingID);
    virtual TUnk_E602B8* fn_71009D0E90();
    virtual TUnk_A58590* fn_71009D0EA0(AkUInt32 in_uServiceID);
    virtual AkUInt32 fn_71009D0F20() const;
    virtual AkUInt32 fn_71009D0900();
    virtual AKRESULT fn_71009D0930(void* in_pData, AkUInt32 in_uSize, TUnk_A03900* in_pCaptureFile);
    // Makes a capture file writer through the default writer factory (TUnk_E5A2F0::fn_7100A03710, the same arguments).
    virtual TUnk_A03900* fn_71009D0940(const char* in_pszFileName, AkUInt32 in_uSampleRate, AkUInt32 in_uArg3,
                                AkUInt32 in_uFormat, AkChannelConfig in_channelConfig);
    virtual void fn_71009D09B0(TUnk_A03900*& io_pCaptureFile);
    virtual AkUInt32 fn_71009D09E0() const;
    virtual AkUInt32 fn_71009D09F0() const;
    virtual AkUInt32 fn_71009D0A00() const;
    // The direct speaker volumes of an input over an output configuration (fn_7100A7B080 with pan key 0) after
    // each standard configuration's lone back pair is read as a side pair (inferred SDK role:
    // ComputeSpeakerVolumesDirect).
    virtual void fn_71009D0D50(AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig,
                               AkReal32 in_fCenterPerc, AkReal32* out_pVolumes);
    virtual AKRESULT fn_71009D0DC0(AkUInt32 in_rtpcID, AkReal32 in_value, AkUInt64 in_gameObjectID,
                                   AkInt32 in_uValueChangeDuration, AkInt32 in_eFadeCurve,
                                   bool in_bBypassInternalValueInterpolation);
    virtual void* fn_71009D0F40();
    virtual void fn_71009D0F50();
};

// A registered global callback (vtable lbl_7100E57E70, 0x20 bytes): the context the callback gets, holding the
// callback, its cookie and the next item of its location's list. fn_71009D39E0 allocates them (pool 0x10) into
// g_aGlobalCallbacks; fn_71009D0F60 calls each through a stack copy. The name is not the original's.
class TUnk_E57E70 : public TUnk_E57D28 {
public:
    TUnk_E57E70(AkGlobalCallbackFunc in_pCallback, void* in_pCookie)
        : m_pCallback(in_pCallback), m_pCookie(in_pCookie), m_pNextItem(NULL) {}

    AkGlobalCallbackFunc m_pCallback;
    void* m_pCookie;
    TUnk_E57E70* m_pNextItem;
};

// What the engine's own callback lists hold: a job function answering a job result (fn_7100AD4390 and fn_7100AD69B0
// are registered through fn_71009D3B80 and removed through fn_71009D3CA0). Role name, not the original's.
class AkJobResult;  // AkAudiolib/Common/AkHashTable.h
typedef AkJobResult (*AkEngineJobFunc)();

// The same for the engine's own callback lists g_aEngineCallbacks (vtable lbl_7100E57FB8, 0x20 bytes, items made by
// fn_71009D3B80). The name is not the original's.
class TUnk_E57FB8 : public TUnk_E57D28 {
public:
    TUnk_E57FB8(AkEngineJobFunc in_pCallback, void* in_pCookie)
        : m_pCallback(in_pCallback), m_pCookie(in_pCookie), m_pNextItem(NULL) {}

    AkEngineJobFunc m_pCallback;
    void* m_pCookie;
    TUnk_E57FB8* m_pNextItem;
};

// One location's callback list (0x18 bytes): count, last, first (inferred SDK AkListBare with count and last
// policies). The name is not the original's.
struct TUnk_1CA740 {
    void AddLast(TUnk_E57E70* in_pItem) {
        if (m_pFirst == NULL) {
            m_pFirst = in_pItem;
        } else {
            m_pLast->m_pNextItem = in_pItem;
        }
        m_pLast = in_pItem;
        ++m_ulNumListItems;
    }

    AkUInt32 m_ulNumListItems;
    TUnk_E57E70* m_pLast;
    TUnk_E57E70* m_pFirst;
};

// The plug-ins' global callbacks, one list per location bit (lbl_71011CA740, 15 lists; the name is not the
// original's).
extern TUnk_1CA740 g_aGlobalCallbacks[15];

// One location's list of the engine's own callbacks (0x18 bytes, laid out as TUnk_1CA740). The name is not the
// original's.
struct TUnk_1CA8A8 {
    void AddLast(TUnk_E57FB8* in_pItem) {
        if (m_pFirst == NULL) {
            m_pFirst = in_pItem;
        } else {
            m_pLast->m_pNextItem = in_pItem;
        }
        m_pLast = in_pItem;
        ++m_ulNumListItems;
    }

    AkUInt32 m_ulNumListItems;
    TUnk_E57FB8* m_pLast;
    TUnk_E57FB8* m_pFirst;
};
// The engine's own callbacks, one list per location bit (lbl_71011CA8A8, 0x168 bytes = 15 lists; fn_71009D1060 and
// fn_71009D1AC0 read them; proposed name, not the original's).
extern TUnk_1CA8A8 g_aEngineCallbacks[15];
// Adds in_pCallback to every valid location bit of g_aEngineCallbacks (allocations from pool 0x10; checked against
// lbl_7100C44790); 31 for no callback, a mask past bit 14, or an invalid bit, 52 on allocation failure.
AKRESULT fn_71009D3B80(AkEngineJobFunc in_pCallback, AkUInt32 in_eLocation, void* in_pCookie);
// Removes in_pCallback from every location list of the mask in io_pLists (fn_71009D3CC0, 0x148 bytes, not written:
// the same steps as fn_71009CF840 over g_aGlobalCallbacks, with a byte table lbl_7100C44790 check); 31 for an empty
// mask or one past bit 14.
AKRESULT fn_71009D3CC0(TUnk_1CA8A8* io_pLists, AkEngineJobFunc in_pCallback, AkUInt32 in_eLocation);
// fn_71009D3CC0 over g_aEngineCallbacks (caller fn_7100AD6A60 with fn_7100AD4390 / 8 and fn_7100AD69B0 / 0x20).
AKRESULT fn_71009D3CA0(AkEngineJobFunc in_pCallback, AkUInt32 in_eLocation);

// Adds a callback to every location of the mask (allocations from pool 0x10); calls it at once for the register
// location (bit 0). 31 for no callback or a mask past bit 14, 52 when an allocation fails.
AKRESULT fn_71009D39E0(TUnk_1CA740* io_pLists, AkGlobalCallbackFunc in_pCallback, AkUInt32 in_eLocation,
                       void* in_pCookie, AkPluginType in_eType, AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID);
// Removes a callback from every location of the mask (inferred AK::SoundEngine::UnregisterGlobalCallback).
AKRESULT fn_71009CF840(AkGlobalCallbackFunc in_pCallback, AkUInt32 in_eLocation);
// The global context (inferred AK::SoundEngine::GetGlobalPluginContext).
AK::IAkGlobalPluginContext* fn_71009D2040();

// The SDK's pool new (inferred AkNew): a non-throwing allocation from a memory pool id (fn_710096C370), so the
// result is tested before the constructor runs.
inline void* operator new(size_t in_uSize, int in_poolId) throw() {
    return fn_710096C370(in_poolId, in_uSize);
}

// The sound engine's scoped lock (an empty object on the stack: fn_7100A1F540 takes the engine's lock, fn_7100A1F590
// gives it back; unit_7100A02D00). The name is not the original's.
class TUnk_A1F540 {
public:
    TUnk_A1F540();   // fn_7100A1F540
    ~TUnk_A1F540();  // fn_7100A1F590
};

// Calls the plug-ins' global callbacks registered for in_eLocation (2 at the perform prologue, 0x40 at its end;
// inferred the SDK's global-callback dispatch); answers a job result.
AkJobResult fn_71009D1060(AkUInt32 in_eLocation);

// Callees in other units (placeholders; the classes they belong to are not known yet).
// unit_7100A02D00: registers a plug-in's factories (type, company, id, create, create params, device list).
AKRESULT fn_7100A0D140(AkPluginType in_eType, AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                       AkCreatePluginCallback in_pCreateFunc, AkCreateParamCallback in_pCreateParamFunc,
                       AkGetDeviceListCallback in_pGetDeviceListFunc);
// unit_7100A02D00: registers a codec's descriptor.
AKRESULT fn_7100A0CDC0(AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID, const AkCodecDescriptor& in_rDescriptor);
// unit_7100A70AE0: ambisonic encoding gains of a direction for a channel count (order from table lbl_7100C44B88).
void fn_7100A777C0(AkReal32* out_pVolumes, AkUInt32 in_uNumChannels, AkReal32 in_fAzimuth, AkReal32 in_fElevation);

class TUnk_9F33E0;
class TUnk_9F3CF0;
class TUnk_9EB7D0;

// A media handle (0x20 bytes: the entry +0x0, +0x8, the in-memory data +0x10 and its size +0x18; inferred from
// fn_71009EB5E0). The name is not the original's.
class TUnk_9EB340 {
public:
    // Releases what the handle holds.
    void fn_71009EB340();
    // Releases what it holds and takes in-memory data.
    void fn_71009EB5E0(void* in_pData, AkUInt32 in_uSize);
    // Takes an entry (a reference added; the previous one released under the bank manager's lock).
    void fn_71009EB640(TUnk_9F33E0* in_pEntry);
    // Takes a data item of an entry: a reference on the entry (when it is not the held one, after releasing that), a
    // load count on a type 2 item's bank, the item's data and size, a reference on the item (fn_71009EFD60 and
    // fn_71009F33E0 inline it, defined in unit_71009EBA20; the name is not the original's).
    void Take(TUnk_9F33E0* in_pEntry, TUnk_9F3CF0* in_pItem);

    // Releases on destruction (unit_7100A9FDC0's media arrays call fn_71009EB340 on each entry's handle).
    ~TUnk_9EB340() { fn_71009EB340(); }

    // +0x0: the media entry fn_71009EB640 takes (it stores it here; fn_71009EFD60 compares it with its entry). The
    // name is not the original's.
    TUnk_9F33E0* m_pEntry;

    // +0x8: the loaded bank of a type 2 data item: the handle holds a load count on it (fn_71009EB4A0 drops it). The
    // name is not the original's.
    TUnk_9EB7D0* m_pSlot;
    AkUInt8* m_pData;  // +0x10: the in-memory data (the name is not the original's)
    AkUInt32 m_uSize;  // +0x18: its size (the name is not the original's)
};

// A media entry of the bank manager's table (the value of its +0x88 hash list, keyed by source id; fn_71009F33E0 fills
// a handle from one). The names are not the original's.
class TUnk_9F33E0 {
public:
    // Fills a handle from the entry (true when it took it).
    bool fn_71009F33E0(TUnk_9EB340* io_pHandle);
    // Fills a handle from the entry's first data item of type 1 or 4 (unit_71009EBA20, not written): AK_Fail when
    // there is none, it has no data or the entry is flagged (+0x17 bit 6), else AK_Success (role inferred from the body).
    AKRESULT fn_71009EFD60(TUnk_9EB340* io_pHandle);

    // Unlinks and frees the data items that own their data (types 4 and 1: fn_71009F3CF0, then pool 16) and empties
    // the list (inlined in TUnk_9F3E60::fn_71009F3900; the name is not the original's).
    void ReleaseOwnedItems();

    // +0x0: the data list's last item (the removal moves it back to the previous item; the name is not the original's)
    TUnk_9F3CF0* m_pLastItem;
    TUnk_9F3CF0* m_pItems;      // +0x8: the data list (fn_71009EFD60 takes its first item of type 1 or 4)
    AkUInt32 m_uMediaID;        // +0x10: fn_71009EBBE0 hands it to the release list when the count drops to 0
    AkUInt32 m_uRefCount : 30;  // +0x14
    AkUInt32 m_bFlag30 : 1;     // +0x14 bit 30: fn_71009F3540 counts the entry as loaded when set (role unproven)
};

// The bank manager's bank reader at +0x8 (0x58 bytes; unit_71009F7060: constructor fn_71009F8B00, tear-down
// fn_71009F8B30, destructor fn_71009F8B90). Inferred the SDK's CAkBankReader (its defaults: throughput 1048.576
// kB/ms, priority 50); the names are not the original's.
struct TUnk_StreamInfo;  // AK/SoundEngine/unit_7100B66060.h
// It reads a file through a standard stream into two halves of one buffer (one is filled while the other is read), or
// a bank already in memory. Field names are roles (inferred from the SDK), not the original's.
class TUnk_9F8B00 {
public:
    TUnk_9F8B00();
    ~TUnk_9F8B00();
    // Destroys the stream, forgets the data and frees the read buffer (inferred Term).
    void fn_71009F8B30();
    // Opens a bank file by name, else by id (the id also goes in the flags), and starts its buffers at
    // in_uFileOffset (inferred SetFile): AK_InvalidParameter for a name too long, AK_Fail for a stream without a
    // block size. Not written yet.
    AKRESULT fn_71009F8C10(const char* in_pszFileName, AkUInt32 in_fileID, AkUInt32 in_uFileOffset,
                           AkUInt32 in_codecID, void* in_pCookie, bool in_bIsLanguageSpecific);
    // Reads a bank already in memory (inferred SetFile from memory): AK_Success.
    AKRESULT fn_71009F8BF0(const AkUInt8* in_pInMemoryFile, AkUInt32 in_uFileSize);
    // Hands out in_uSize bytes: in place when they are buffered, else read into m_pTempData (inferred GetData).
    const void* fn_71009F8DC0(AkUInt32 in_uSize);
    // Reads in_uSize bytes into in_pBuffer, first moving the stream to in_uFileOffset unless it is -1 (and
    // restarting the buffers); the bytes read out (inferred FillData). Not written yet.
    AKRESULT fn_71009F8EE0(void* in_pBuffer, AkUInt32 in_uSize, AkUInt32& out_uRead, AkUInt32 in_uFileOffset);
    // Frees what fn_71009F8DC0 read into m_pTempData (inferred ReleaseData).
    void fn_71009F91B0();
    // fn_71009F8EE0 without a seek: AK_BankReadError when fewer bytes came (inferred FillDataEx).
    AKRESULT fn_71009F91F0(void* in_pBuffer, AkUInt32 in_uSize);
    // Skips in_uSize bytes, the bytes skipped out (inferred Skip).
    AKRESULT fn_71009F9240(AkUInt32 in_uSize, AkUInt32& out_uSkipped);
    // The stream's info (the bank manager reads the file size from it; inferred GetStreamInfo).
    void fn_71009F9380(TUnk_StreamInfo& out_info);

    AkUInt8* m_pBuffers[2];      // +0x0: the halves of m_pBufferAlloc
    AkUInt8* m_pReadPtr;         // +0x10: the next byte to hand out from the current half
    AkUInt32 m_uSizeAvail[2];    // +0x18: the bytes left in each half
    AkUInt32 m_uCurBuffer;       // +0x20: the half being read (0 or 1)
    AkUInt32 m_uBufferSize;      // +0x24: the size of a half
    AkUInt8* m_pBufferAlloc;     // +0x28: both halves (pool 0, 32-byte aligned)
    AkUInt32 m_uBlockSize;       // +0x30: the stream's block size
    AkUInt8* m_pTempData;        // +0x38: fn_71009F8DC0's copy when the data straddles the halves
    TUnk_E614D0* m_pStream;      // +0x40
    AkReal32 m_fThroughput;      // +0x48: 1048.576 (bytes per ms)
    AkUInt8 m_priority;          // +0x4C: 50
    const AkUInt8* m_pInMemory;  // +0x50: the bank in memory, else null
};

// What a bank command reports to (16 bytes the bank manager's slot 0 copies): a callback and its cookie. The callback
// takes the bank id, the in-memory bank data, the result and the cookie (TUnk_9F6DB0::fn_71009F6DF0 calls it so;
// inferred the SDK's AkBankCallbackFunc). The names are not the original's.
typedef void (*TUnk_9F0040NotifyFunc)(AkUInt32 in_uBankID, const void* in_pInMemoryBank, AKRESULT in_eResult,
                                      void* in_pCookie);
struct TUnk_9F0040Notify {
    TUnk_9F0040NotifyFunc m_pFunc;  // +0x0
    void* m_pCookie;                // +0x8
};

// A node of TUnk_9F6DB0's lock-free cookie list (16 bytes from the list's memory pool). The link word holds the next
// node's address with two flag bits: bit 0 marks a free node (removed, kept for reuse), bit 1 a node being claimed.
// The names are not the original's.
struct TUnk_9F6DB0Node {
    AkUInt64 m_uNext;  // +0x0: the next node's address | flags (the SDK's AkUIntPtr)
    void* m_pCookie;   // +0x8
};

// The bank manager's member at +0xE0 (8 bytes; unit_71009F6DB0: constructor fn_71009F6DB0, destructor fn_71009F6DC0): a
// lock-free list of the callback cookies of pending bank commands (unit_71009F6DD0; the constructor keeps two free
// nodes from pool 16, the destructor frees them all). Role inferred from the bank manager's use; the names are not the
// original's.
class TUnk_9F6DB0 {
public:
    TUnk_9F6DB0();
    ~TUnk_9F6DB0();
    // unit_71009F6DD0: registers a callback cookie (fn_71009F6FA0 with 16; role inferred from the bank manager's
    // slot 8, which stops on a result other than AK_Success).
    AKRESULT fn_71009F6DD0(void* in_pCookie);
    // Drops every node of a cookie (fn_71009F70C0; the bank manager's fn_7100A90C70 calls it).
    void fn_71009F6DE0(void* in_pCookie);
    // unit_71009F6DD0: calls a bank callback with its arguments when the cookie is still registered (fn_71009F7120),
    // then drops the cookie (fn_71009F7060).
    void fn_71009F6DF0(TUnk_9F0040NotifyFunc in_pFunc, AkUInt32 in_uBankID, const void* in_pInMemoryBank,
                       AKRESULT in_eResult, void* in_pCookie);
    // Empties the list and keeps in_iCount free nodes from pool in_iPool (AK_InsufficientMemory when one fails).
    AKRESULT fn_71009F6E80(AkInt32 in_iCount, int in_iPool);
    // Frees every node to pool in_iPool and empties the list.
    void fn_71009F6F40(int in_iPool);
    // Adds a cookie: reuses a free node, else allocates one from pool in_iPool.
    AKRESULT fn_71009F6FA0(void* in_pCookie, int in_iPool);
    // Marks the first live node of a cookie free.
    void fn_71009F7060(void* in_pCookie);
    // Marks every live node of a cookie free.
    void fn_71009F70C0(void* in_pCookie);
    // The first live node of a cookie, or NULL.
    TUnk_9F6DB0Node* fn_71009F7120(void* in_pCookie);

private:
    AkUInt64 m_uHead;  // +0x0: the first node's address (the bank manager keeps the list 8-aligned at +0xE0)
};

// An item of a bank's media list (12 bytes; fn_71009EBBE0 releases the media of each id). The names are not the
// original's.
struct TUnk_9F6480Media {
    AkUInt32 m_uMediaID;  // +0x0
    AkUInt8 pad_4[8];
};

// A bank's key in the bank list (8 bytes, passed in one register; inferred the SDK's AkBankKey). The names are not the
// original's.
struct TUnk_9F67C0Key {
    AkUInt32 m_uBankID;    // +0x0
    AkUInt32 m_eBankType;  // +0x4
};

// A loaded bank (0x70 bytes from pool 0, constructor fn_71009EB7D0, both in unit_71009EB7D0; inferred the SDK's
// CAkUsageSlot): an item of the bank list's chains. The names are not the original's.
class TUnk_9EB7D0 {
public:
    // fn_71009EB7D0 (TUnk_9F3320::fn_71009ED660 news it from pool 0 with 0/1 counts): the load count (flag bit 0 when
    // not 0) and the references, the prepare count's included (roles unproven).
    TUnk_9EB7D0(TUnk_9F67C0Key in_key, AkUInt64 in_uMemoryKey, AkInt32 in_iLoadCount, AkInt32 in_iRefCount,
                AkUInt32 in_uPrepareCount);
    // Drops a reference (all of them when in_bSkip is set) under the bank list's lock; at 0, unless still loading,
    // releases the media, leaves the list, releases the loaded objects (256 at a time under the engine's lock) and frees
    // itself.
    void fn_71009EBA20(bool in_bSkip);
    // Frees the media array when the slot owns it (flag bit 1) and clears it (unit_71009EB7D0; possibly the
    // destructor: fn_71009EBA20 calls it right before freeing the slot).
    void fn_71009EB820();
    // Drops a load count (m_iLoadCount) under the bank list's lock; at 0 frees the bank's data (pool 0x20000003) and
    // hands the slot to the bank manager (unit_71009E9980, not written; every caller passes false, its use unproven).
    void fn_71009EB4A0(bool in_bArg);
    // The in-memory bank's data that m_uMemoryKey holds as a key part (null for other loads), as the bank callbacks
    // take it.
    const void* InMemoryBank() const { return reinterpret_cast<const void*>(m_uMemoryKey); }

    TUnk_9F67C0Key m_key;              // +0x0
    AkUInt64 m_uMemoryKey;             // +0x8: the in-memory bank's data for in-memory loads, else 0 (third key part)
    TUnk_9EB7D0* m_pNextItem;          // +0x10: the next slot of the chain
    AkUInt8* m_pData;                  // +0x18: the bank's data (pool 0x20000003)
    TUnk_9F6480Media* m_pMedia;        // +0x20: the bank's media list
    AkUInt32 m_uDataSize;              // +0x28: m_pData's size (fn_71009EE4B0 stores it)
    bool m_bUnloadQueued;              // +0x2C: set by fn_71009F3BA0 before it queues the slot (role unproven)
    AkUInt8 pad_2D[3];
    AkUInt32 m_uNumMedia;              // +0x30
    // +0x34: the media index's entry count (fn_71009EE800 sets it with m_pMedia; the name is not the original's)
    AkUInt32 m_uIndexSize;
    TUnk_9F0040Notify m_unloadCallback;  // +0x38: fn_71009F3BA0 keeps the unload's callback here
    AkNodeArray<TUnk_A1F340*> m_loadedItems;  // +0x48: the objects the bank loaded (one reference each)
    // +0x58 / +0x5C are volatile (the SDK's AkAtomic32 role): the constructor (fn_71009EB7D0) stores them one by one, in
    // order, after the key.
    volatile AkInt32 m_iLoadCount;     // +0x58: (role unproven) the slot stays while it is above 0
    volatile AkInt32 m_iRefCount;      // +0x5C (atomic)
    AkUInt8 m_bFlag0 : 1;              // +0x60 bit 0 (role unproven)
    AkUInt8 m_bOwnsMedia : 1;          // +0x60 bit 1: m_pMedia was allocated (pool 0)
    AkUInt8 m_bMediaPrepared : 1;      // +0x60 bit 2: the media references are taken (role unproven)
    AkUInt8 pad_61[3];
    AkUInt32 m_uAlignment;             // +0x64: the alignment m_pData is allocated with (fn_71009EE4B0)
    AkUInt32 m_uPrepareCount;          // +0x68: fn_71009ED2C0 drops one (not below 0) before releasing (role unproven)
    AkUInt8 pad_6C[4];
};

// The bank manager's bank list at +0xA0 (0x20 bytes; unit_71009F3E60: set-up fn_71009F6480 -> bool, tear-down
// fn_71009F6650): chains of loaded banks keyed by (bank key, in-memory data), under the lock lbl_71011CAB10.
// The chains themselves: the slots are the chain (next slot +0x10), the buckets a pool-0 array; a key's bucket is
// (bank id + bank type + low half of the memory key) modulo the bucket count (inferred the SDK's AkHashListBare). The
// names are not the original's.
struct TUnk_9F6480Hash {
    TUnk_9F6480Hash() : m_uCount(0) {}
    // Empties it and sizes the buckets to in_uSize, all null (false when they cannot be allocated; the bank list's
    // fn_71009F6480 passes 11; inferred AkHashListBare::Init).
    bool fn_71009F64A0(AkUInt32 in_uSize);
    void Term() { m_buckets.term(); }
    // Grows the buckets to the first of g_akHashPrimes above in_uCurrentSize and rehashes the slots; AK_Fail when none
    // is bigger or out of memory (inferred AkHashListBare::Resize).
    AKRESULT fn_71009F6960(AkUInt32 in_uCurrentSize);
    // Links in in_pItem under its key; false when there are no buckets (grown past 0.9 items per bucket; inferred
    // AkHashListBare's insert).
    bool Insert(TUnk_9EB7D0* in_pItem) {
        if (!m_buckets.m_length ||
            static_cast<AkReal32>(m_uCount) / static_cast<AkReal32>(m_buckets.m_length) > 0.9f) {
            fn_71009F6960(m_buckets.m_length);
            if (!m_buckets.m_length) {
                return false;
            }
        }
        AkUInt32 uIdx = Hash(in_pItem->m_key, in_pItem->m_uMemoryKey) % m_buckets.m_length;
        in_pItem->m_pNextItem = m_buckets.m_items[uIdx];
        m_buckets.m_items[uIdx] = in_pItem;
        ++m_uCount;
        return true;
    }
    static AkUInt32 Hash(TUnk_9F67C0Key in_key, AkUInt64 in_uMemoryKey) {
        return static_cast<AkUInt32>(in_uMemoryKey) + in_key.m_uBankID + in_key.m_eBankType;
    }
    // The slot of a key, or 0 (inferred AkHashListBare::Exists).
    TUnk_9EB7D0* Exists(TUnk_9F67C0Key in_key, AkUInt64 in_uMemoryKey) {
        if (!m_buckets.m_length) {
            return 0;
        }
        AkUInt32 uIdx = Hash(in_key, in_uMemoryKey) % m_buckets.m_length;
        TUnk_9EB7D0* pItem = m_buckets.m_items[uIdx];
        while (pItem) {
            if (pItem->m_key.m_uBankID == in_key.m_uBankID && pItem->m_key.m_eBankType == in_key.m_eBankType &&
                pItem->m_uMemoryKey == in_uMemoryKey) {
                return pItem;
            }
            pItem = pItem->m_pNextItem;
        }
        return 0;
    }
    // Takes the slot of a key out of its chain (inferred AkHashListBare::Unset).
    void Unset(TUnk_9F67C0Key in_key, AkUInt64 in_uMemoryKey) {
        if (!m_buckets.m_length) {
            return;
        }
        AkUInt32 uIdx = Hash(in_key, in_uMemoryKey) % m_buckets.m_length;
        TUnk_9EB7D0** ppBucket = &m_buckets.m_items[uIdx];
        TUnk_9EB7D0* pPrev = 0;
        for (TUnk_9EB7D0* pItem = *ppBucket; pItem; pItem = pItem->m_pNextItem) {
            if (pItem->m_key.m_uBankID == in_key.m_uBankID && pItem->m_key.m_eBankType == in_key.m_eBankType &&
                pItem->m_uMemoryKey == in_uMemoryKey) {
                if (pPrev) {
                    pPrev->m_pNextItem = pItem->m_pNextItem;
                } else {
                    *ppBucket = pItem->m_pNextItem;
                }
                --m_uCount;
                return;
            }
            pPrev = pItem;
        }
    }

    AkNodeArray<TUnk_9EB7D0*> m_buckets;  // +0x0
    AkUInt32 m_uCount;                    // +0x10
};

class TUnk_9F6480 {
public:
    bool fn_71009F6480();
    void fn_71009F6650();
    // The slot of a key (locked), or 0.
    TUnk_9EB7D0* fn_71009F67C0(TUnk_9F67C0Key in_key, AkUInt64 in_uMemoryKey);
    // Takes the slot of a key out of its chain (locked).
    void fn_71009F6880(TUnk_9F67C0Key in_key, AkUInt64 in_uMemoryKey);
    // Keys in_pSlot and links it in unless the key is already there (locked; inferred CAkBankList::Set).
    void fn_71009F66A0(TUnk_9F67C0Key in_key, AkUInt64 in_uMemoryKey, TUnk_9EB7D0* in_pSlot);

    // The bank list's lock (lbl_71011CAB10, unit_71009F3E60's .bss; recursive: fn_71009F67C0 takes it again inside
    // fn_71009EFBA0's hold). The name is not the original's.
    static CAkLock s_lock;

    TUnk_9F6480Hash m_list;  // +0x0

private:
    AkUInt8 pad_18[8];
};

// A chained hash list keyed by 32-bit ids (the buckets in a pool-0 array; inferred the SDK's AkHashList: each item
// holds the next item, the key and the value). The names are not the original's.
template <typename T>
struct AkIdHashList {
    struct Item {
        Item* pNextItem;  // +0x0
        AkUInt32 key;     // +0x8
        T item;           // +0x10 (8-byte aligned values)
    };

    AkIdHashList() : m_uCount(0) {}
    ~AkIdHashList() { Term(); }
    void Term() { m_buckets.term(); }
    // The value of a key (its bucket is the key modulo the bucket count), or 0.
    T* Exists(AkUInt32 in_key) {
        if (!m_buckets.m_length) {
            return 0;
        }
        AkUInt32 uIdx = in_key % m_buckets.m_length;
        Item* pItem = m_buckets.m_items[uIdx];
        while (pItem) {
            if (pItem->key == in_key) {
                return &pItem->item;
            }
            pItem = pItem->pNextItem;
        }
        return 0;
    }

    AkNodeArray<Item*> m_buckets;  // +0x0
    AkUInt32 m_uCount;             // +0x10
};

// The header of one object in a bank's object section (5 bytes, packed): its kind, then the size of its data, which
// follows (fn_71009EE920 reads it before each object; inferred the SDK's AKBKSubHircSection). The names are not the
// original's.
#pragma pack(push, 1)
struct TUnk_9EE920Section {
    AkUInt8 m_eHircType;      // +0x0
    AkUInt32 m_uSectionSize;  // +0x1
};
#pragma pack(pop)

// The bank manager's media table at +0x80 (0x20 bytes): 8 bytes the constructor leaves alone, then the hash list of
// media entries by id (fn_71009F3900 and fn_71009F3E60 are called on +0x80 and read the list at +0x88). Inferred the
// SDK's media hash table; the name is not the original's.
class TUnk_9F3E60 {
public:
    // Tears the table down (unit_71009F3E60).
    void fn_71009F3E60();
    // Removes the entry of an id, if any: its owned data items go (TUnk_9F33E0::ReleaseOwnedItems), then the entry
    // (pool 0); inferred the SDK's hash list Unset.
    void fn_71009F3900(AkUInt32 in_uID);
    TUnk_9F33E0* Exists(AkUInt32 in_key) { return m_list.Exists(in_key); }
    void Term() { m_list.Term(); }

private:
    AkUInt8 pad_0[8];

public:
    AkIdHashList<TUnk_9F33E0> m_list;  // +0x8
};

// A bank command (0x50 bytes: slot 0's frame; built on the stack by fn_71009F0040; fn_71009EFBA0 keys the bank list with its id and
// type). The names are not the original's.
// A command's file name and whether the command owns it (pool 0). The names are not the original's.
struct TUnk_9EB0A0Name {
    TUnk_9EB0A0Name() : m_pszName(0), m_bOwnsName(false) {}
    // unit_71009E9980 (not written): frees an owned name, then clears both fields (TUnk_E5E8A0's queue calls it on
    // the copies of the commands it drops or has run; role inferred)
    void fn_71009EB0A0();

    const char* m_pszName;  // +0x0: the file name (or 0)
    bool m_bOwnsName;       // +0x8: m_pszName was allocated (pool 0)
};

struct TUnk_9EFBA0Item {
    // an empty command: the bank thread's queue (TUnk_E5E8A0) builds its pooled items with it
    TUnk_9EFBA0Item() : m_eType(~0u), m_eBankType(0), m_uBankID(0), m_callback() {}
    TUnk_9EFBA0Item(AkUInt32 in_uBankID, AkUInt32 in_eBankType, const TUnk_9F0040Notify& in_callback)
        : m_eType(~0u), m_eBankType(in_eBankType), m_uBankID(in_uBankID), m_callback(in_callback) {}

    // The bank list's key of the command's bank (by value: built where it is read; the name is not the original's).
    TUnk_9F67C0Key BankKey() const {
        TUnk_9F67C0Key key = {m_uBankID, m_eBankType};
        return key;
    }

    // +0x0: the command's kind (0..13: the handlers of fn_71009EC270 and the completion report switch on it; ~0 on
    // creation; inferred the SDK's AkBankQueueItemType)
    AkUInt32 m_eType;
    AkUInt32 m_eBankType;             // +0x4
    AkUInt32 m_uBankID;               // +0x8
    TUnk_9EB0A0Name m_name;           // +0x10
    TUnk_9F0040Notify m_callback;   // +0x20
    AkUInt32 m_eLoadKind;             // +0x30: fn_71009ED660 tests it against 2 (role unproven; not set by slot 0)
    union {
        const void* m_pInMemoryData;  // +0x38: fn_71009ED660 hands it and m_uInMemorySize to the bank reader
        // +0x38: the same data as the bank list's key part (TUnk_9EB7D0::m_uMemoryKey) for in-memory loads
        AkUInt64 m_uInMemoryKey;
        // +0x38: kinds 2, 3, 12 and 13: how many ids the command holds (one in m_uItemID, more in m_pItemIDs)
        AkUInt32 m_uNumItems;
        AkUInt32 m_uMediaID;  // +0x38: kinds 10 and 11: the media id (fn_71009ED3C0 releases it; the id they report)
        struct {
            // +0x38: kind 7 (fn_71009ED1E0): 1 asks fn_71009EFBA0 for kind 1, else kind 2 (role unproven)
            AkUInt32 m_uPrepareKind;
            bool m_bPrepareFlag;  // +0x3C: kind 7: fn_71009EFBA0's last argument (role unproven)
        };
        struct {
            AkUInt32 m_eGroupType;  // +0x38: kinds 5 and 6: handed to the game-sync member first (role unproven)
            AkUInt32 m_uGroupID;    // +0x3C: kinds 5 and 6: handed to the game-sync member second (role unproven)
        };
    };
    union {
        AkUInt32 m_uInMemorySize;     // +0x40
        AkUInt32 m_uItemID;           // +0x40: the one id (m_uNumItems 1)
        AkUInt32* m_pItemIDs;         // +0x40: the ids (pool 0; the handler frees them)
        AkUInt32 m_uNumGameSyncs;     // +0x40: kinds 5 and 6: how many ids (one in m_uGameSyncID, more in m_pGameSyncIDs)
    };
    union {
        AkUInt32 m_uGameSyncID;       // +0x48: kinds 5 and 6: the one id
        AkUInt32* m_pGameSyncIDs;     // +0x48: kinds 5 and 6: the ids (pool 0; the handler frees them)
    };
};

// The bank manager (lbl_71011CA630 holds it; vtable lbl_7100E58F28, 0x178 bytes, constructor fn_71009EBD10;
// inferred the SDK's CAkBankMgr): a lock at +0x60 and a media table (+0x88) keyed by source id. Slots 8..14 are
// defined in unit_71009F3A30; TUnk_E5E8A0 (fn_7100A902A0) derives from it. The name is not the original's.
struct TUnk_9F3A70Source;  // unit_71009F3A30.h
struct TUnk_9D33D0SyncCaller;  // below

class TUnk_9F3320 {
public:
    TUnk_9F3320();
    // Queues the load of a bank by its id: the name from the +0xC0 list, with ".bnk" appended when it has none.
    virtual AKRESULT fn_71009F0040(AkUInt32 in_uBankID, AkUInt32 in_eBankType, const TUnk_9F0040Notify& in_callback);
    // Releases the loaded bank of an id and type (all its references), if any.
    virtual void fn_71009F0220(AkUInt32 in_uBankID, AkUInt32 in_eBankType);
    // Forward to fn_71009F35C0 / fn_71009F3240; defined out of line in unit_71009EBA20 (the original places each
    // just before its callee's neighbour, in source order, not with the vtable).
    virtual void fn_71009F35A0(AkUInt32* in_pArg);
    virtual void fn_71009F38E0(AkUInt32 in_uID);
    virtual ~TUnk_9F3320();
    // Set-up: the bank list, then the game-sync member (AK_InsufficientMemory when the list fails).
    virtual AKRESULT fn_71009EBE60();
    // Tear-down.
    virtual void fn_71009EBEC0();
    // Runs a bank command: registers its callback's cookie (when it has a callback), loads (fn_71009EC270), then
    // frees an owned name.
    virtual AKRESULT fn_71009F3D20(TUnk_9EFBA0Item* in_pItem);
    // AK_Success; the bank thread (TUnk_E5E8A0) sets up the caller's event (inferred InitSyncLoad)
    virtual AKRESULT fn_71009F3DA0(TUnk_9D33D0SyncCaller& in_rCaller);
    // The last result kept at +0xD8 when in_eResult is AK_Success, else in_eResult; the bank thread waits on the
    // caller's event (inferred WaitForSyncOp)
    virtual AKRESULT fn_71009F3DB0(TUnk_9D33D0SyncCaller& in_rCaller, AKRESULT in_eResult);
    virtual bool fn_71009F3DC0();  // false; the bank thread runs its queued commands (types unproven)
    virtual void fn_71009F3DD0();  // empty; the bank thread stops itself
    virtual void fn_71009F3DE0(void* in_pCookie);  // empty; the bank thread drops the cookie's callbacks
    // Unloads a slot (fn_71009EFAE0); with a callback, keeps the result at +0xD8 and reports it with the slot's
    // bank id and in-memory data.
    virtual AKRESULT fn_71009F3DF0(TUnk_9EB7D0* in_pSlot, TUnk_9F0040NotifyFunc in_pFunc, void* in_pCookie);

    // fn_71009EFCE0 (unit_71009EBA20, not written): fills io_pHandle with in-memory media under the +0x60 lock unless it
    // already holds data (callers: TUnk_E5A620::fn_7100A0FC80, fn_7100AC9F80, TUnk_E5FD28::fn_7100ACD560).
    AKRESULT fn_71009EFCE0(TUnk_9EB340* io_pHandle);

    // Reads a source description from bank data (the cursor moves; the size drops by a plug-in source's parameter
    // block only): AK_BankReadError for an unknown plug-in type or a codec's unknown stream type (inferred the SDK's
    // CAkBankMgr::LoadSource; callers fn_7100982C00, fn_7100A6E8E0).
    static AKRESULT fn_71009F3A70(AkUInt8*& io_pData, AkUInt32& io_uDataSize, TUnk_9F3A70Source& out_source);
    // Releases a slot's loaded objects (255 at a time under the engine's lock, TUnk_A1F540), keeps the callback, and
    // queues the slot to the audio manager (message type 26), which it then wakes. Does not read the bank manager:
    // fn_71009EFAE0 (same translation unit) passes no object.
    AKRESULT fn_71009F3BA0(TUnk_9EB7D0* in_pSlot, TUnk_9F0040NotifyFunc in_pFunc, void* in_pCookie);
    // unit_71009EBA20: unloads a slot and waits for it (a stack cookie registered in m_aux; role inferred).
    AKRESULT fn_71009EFAE0(TUnk_9EB7D0* in_pSlot);
    // unit_71009EBA20: loads the bank of a command (AK_InsufficientMemory or AK_Success; role inferred).
    AKRESULT fn_71009EC270(TUnk_9EFBA0Item* in_pItem);

    // Reads the init bank's platform chunk: the custom platform name (in_uSize bytes) goes to fn_71009D42C0 (its
    // result; AK_Success for an empty chunk or name; fn_71009ED660 calls it; inferred the SDK's
    // ProcessCustomPlatformChunk).
    AKRESULT fn_71009EFA20(AkUInt32 in_uSize);
    // Reads the bank's data chunk (in_uSize bytes) into a new block of the slot (pool 0x20000003, the slot's
    // alignment): AK_Success for an empty chunk, AK_InsufficientMemory without the block, AK_InvalidFile when fewer
    // bytes came (fn_71009ED660 calls it; inferred the SDK's ProcessDataChunk).
    AKRESULT fn_71009EE4B0(AkUInt32 in_uSize, TUnk_9EB7D0* in_pSlot);
    // Reads the bank's media index chunk (in_uSize bytes of 12-byte entries) into the slot's media list: skipped when
    // the slot has media (m_uNumMedia); in place (the reader's data, kept unless the slot has a list) or a copy in
    // pool 0 (AK_InsufficientMemory without it); the entry count goes to m_uIndexSize when there is a list
    // (fn_71009ED660 calls it; inferred the SDK's ProcessMediaIndexChunk).
    AKRESULT fn_71009EE800(TUnk_9EB7D0* in_pSlot, AkUInt32 in_uSize, bool in_bInPlace);
    // Reports a command's end: keeps the result (m_uState) and calls its callback with the id it names (by kind)
    // and, for an in-memory load, the bank's data (inlined in the handlers of fn_71009EC270; inferred the SDK's
    // NotifyCompletion, the name is not the original's).
    void NotifyCompletion(const TUnk_9EFBA0Item& in_rItem, AKRESULT in_eResult) {
        AkUInt32 uID;
        switch (in_rItem.m_eType) {
        case 2:
        case 3:
        case 12:
        case 13:
            uID = in_rItem.m_uNumItems == 1 ? in_rItem.m_uItemID : 0;
            break;
        case 7:
        case 8:
            uID = in_rItem.m_uBankID;
            break;
        case 10:
        case 11:
            uID = in_rItem.m_uMediaID;
            break;
        case 0:
        case 1:
            uID = in_rItem.m_uBankID;
            break;
        default:
            uID = 0;
            break;
        }
        // the item is read before the result is kept (the original loads it all before the store)
        const void* pInMemoryData = in_rItem.m_eLoadKind == 2 ? in_rItem.m_pInMemoryData : 0;
        TUnk_9F0040Notify callback = in_rItem.m_callback;
        m_uState = in_eResult;
        m_aux.fn_71009F6DF0(callback.m_pFunc, uID, pInMemoryData, in_eResult, callback.m_pCookie);
    }
    // The command handlers of fn_71009EC270 (unit_71009EBA20): kind 7 prepares a bank (fn_71009EFBA0 with the
    // command's prepare kind), kind 8 releases a prepared bank (inferred the SDK's PrepareBank / UnprepareBank).
    // Kinds 2/3 and 12/13 (fn_71009EC940 .. fn_71009ECC40) prepare / release the command's ids on the game-sync member,
    // kinds 5/6 (fn_71009ECD40 / fn_71009ECE40) its game-sync ids; each frees an id list and reports. The dispatcher
    // fn_71009EC270 passes these a copy of the command (by value in the original); written as references because our
    // clang drops the final store to a by-value copy (dead on return) that the original keeps.
    AKRESULT fn_71009EC940(TUnk_9EFBA0Item& in_rItem);
    void fn_71009ECA40(TUnk_9EFBA0Item& in_rItem);
    AKRESULT fn_71009ECB40(TUnk_9EFBA0Item& in_rItem);
    void fn_71009ECC40(TUnk_9EFBA0Item& in_rItem);
    AKRESULT fn_71009ECD40(TUnk_9EFBA0Item& in_rItem);
    void fn_71009ECE40(TUnk_9EFBA0Item& in_rItem);
    // Kind 11: drops a reference on the command's media (under the lock; at 0 the bank manager's release list takes
    // its id): AK_Fail while other references remain, else AK_Success; reported under the lock.
    AKRESULT fn_71009ED3C0(TUnk_9EFBA0Item& in_rItem);
    AKRESULT fn_71009ED1E0(TUnk_9EFBA0Item& in_rItem);
    AKRESULT fn_71009ED2C0(TUnk_9EFBA0Item& in_rItem);
    // Reads a media file whole (unit_71009EBA20; fn_71009F35C0 calls it): opens it by id in the bank reader, takes its
    // size from the stream when io_uSize is ~0 (AK_InvalidParameter for an empty one), allocates it from in_iPool
    // (16-aligned; AK_InsufficientMemory) into out_pData and reads it (AK_Fail when fewer bytes came); the reader is
    // reset before and after (inferred the SDK's LoadMediaFile).
    AKRESULT fn_71009ED530(AkUInt32 in_uFileID, AkUInt32 in_uCodecID, bool in_bIsLanguageSpecific, AkInt32 in_iPool,
                           AkUInt32& io_uSize, AkUInt8*& out_pData);
    void fn_71009F35C0(AkUInt32* in_pArg);
    void fn_71009F3240(AkUInt32 in_uID);
    // Does nothing in this build: TUnk_E5E8A0's slot 8 (fn_7100A908A0) calls it with the queued command (a report
    // stub, role inferred).
    void fn_71009ED520(TUnk_9EFBA0Item* in_pItem);
    void fn_71009EBF40();
    // Frees the bank names (pool 0) and tears their list down (fn_71009EBEC0 calls it; inferred the SDK's
    // FlushFileNameTable; an 8-word near miss with a hash-list iterator is kept by lane s65 v82).
    void fn_71009EC140();
    // Drops a bank slot's media references (when it holds them), under the lock.
    void fn_71009EBBE0(TUnk_9EB7D0* in_pSlot);
    // Prepares a bank (kind 7, fn_71009ED1E0): under the bank list's lock, a listed slot gets a reference (and a prepare
    // count when in_bArg4) and is done for kind 2 or when its media are prepared, else it is loaded again as kind 3;
    // an unlisted bank loads as in_eArg (fn_71009ED660) and is listed on success. A failed load drops its new slot
    // unless the result is AK_BankAlreadyLoaded (inferred the SDK's PrepareBank).
    AKRESULT fn_71009EFBA0(TUnk_9EFBA0Item* in_pItem, AkUInt32 in_eArg, bool in_bArg4, bool in_bArg5);
    // Loads a bank for a command into a new slot (out_ppSlot) as in_eLoadType (not written; 1656 bytes: the chunks
    // go to fn_71009EE4B0 / fn_71009EE800 / fn_71009EFA20 ...; inferred the SDK's LoadBank).
    AKRESULT fn_71009ED660(TUnk_9EFBA0Item* in_pItem, TUnk_9EB7D0** out_ppSlot, AkUInt32 in_eLoadType, bool in_bArg4,
                           bool in_bArg5);
    // Reads one object of kind T from the bank: finds it in the index by the id its data starts with, else makes it
    // (AkIndexItem::fn_71009F3FA0) and has it read its data (TUnk_9F3FA0Traits<T>::SetInitialValues), then adds it to
    // the slot's loaded objects and hands it out. AK_BankReadError when the data cannot be read, AK_InsufficientMemory
    // when it cannot be made; the id held by another kind (91) is not an error. One copy per kind (fn_71009F0760 ..
    // fn_71009F2C00, called by fn_71009EE920); inferred the SDK's CAkBankMgr::StdBankRead, named after the first copy.
    template <class T>
    AKRESULT fn_71009F0760(const TUnk_9EE920Section& in_rSection, TUnk_9EB7D0* in_pSlot, TUnk_A1F340*& out_pObject);
    // Reads one sound (TUnk_E5D688) from the bank: the index's node, else a new one, which reads its data under the
    // engine's lock even when it was already there (inferred the SDK's CAkBankMgr::ReadSourceParent<CAkSound>). Not
    // written (a 46-word near miss is kept by lane v11).
    // One copy per kind, like fn_71009F0760: 0x71009F09C0 (T = TUnk_E5D688) and 0x7100978920 (T = TUnk_E55D50, the
    // music bank reader fn_7100978870's chunk type 11; same size and shape, T's maker and its five-argument data read).
    template <class T>
    AKRESULT fn_71009F09C0(const TUnk_9EE920Section& in_rSection, TUnk_9EB7D0* in_pSlot);
    // Adds an object to the slot's loaded objects; the array was sized for the bank's objects before (fn_71009EE920),
    // so it does not grow (inferred the SDK's CAkBankMgr::AddLoadedItem; inlined in this unit, called by the node
    // readers of unit_71009743E0).
    void fn_71009F0260(TUnk_9EB7D0* in_pSlot, TUnk_A1F340* in_pItem);
    // Does nothing in this build: the node readers of unit_71009743E0 call it when the index already holds the id
    // (the id, 0, 9; a report stub, role inferred).
    void fn_71009F3080(AkUInt32 in_uID, AkUInt32 in_uArg, AkUInt32 in_eKind);

    // Fills a handle with the media of a source id under the lock (nothing for id ~0 or type 2); the two flags are
    // not read in this build.
    void fn_71009F3320(AkUInt32 in_uSourceId, AkUInt32 in_eType, TUnk_9EB340* io_pHandle, bool in_bFlag4,
                       bool in_bFlag5);
    // Whether the media of a source id is loaded (or flagged at +0x27 bit 6).
    bool fn_71009F3540(AkUInt32 in_uSourceId);
    // Releases a slot's media under the lock (unit_71009EB7D0; callers TUnk_9EB7D0::fn_71009EB4A0, fn_71009EE560): pops
    // each media id off the slot, unlinks and frees the entry's type 2 data items of that slot, drops a reference on
    // the entry and, at 0, removes it from the bank manager's media table (role inferred from the body).
    void fn_71009EB880(TUnk_9EB7D0* in_pSlot);

    TUnk_9F8B00 m_reader;                      // +0x8
    CAkLock m_lock;                            // +0x60
    TUnk_9F3E60 m_media;                       // +0x80: the media entries by id
    TUnk_9F6480 m_bankList;                    // +0xA0
    AkIdHashList<const char*> m_bankNames;     // +0xC0: bank names by id (fn_71009F0040 loads a bank by name from it)
    AkUInt32 m_uState;                         // +0xD8: 1 on construction (role unproven)
    TUnk_9F6DB0 m_aux;                         // +0xE0 (role unproven)
    TUnk_A5B150 m_gameSync;                    // +0xE8

private:
    AkUInt8 pad_170[8];
};

// The bank manager (lbl_71011CA630; inferred the SDK's g_pBankManager).
extern TUnk_9F3320* g_pBankManager;

class TUnk_A56450;
// lbl_71011CA658: the playing-id registry (TUnk_A56450, unit_7100A54B80); the source plug-in node looks voices up in
// it by playing id (the name is not the original's).
extern TUnk_A56450* g_pPlayingIdRegistry;
// lbl_71011CA628: the object registry (TUnk_1CA628, unit_7100A66EA0; objects hand themselves to it, unit_71009F6DB0.h;
// the audio manager's ProcessPlayCmds job updates it; proposed name).
class TUnk_1CA628;
extern TUnk_1CA628* g_pObjectRegistry;
// lbl_71011CA640: an array the audio manager's ProcessAllCommands job hands the next buffer tick (TUnk_1CA640,
// unit_7100A54B80; proposed name, role unproven).
class TUnk_1CA640;
extern TUnk_1CA640* g_pTickedArray;
// lbl_71011CA668: the object the ProcessAllCommands and EndRender jobs call (TUnk_1CA668, unit_7100A34280; proposed
// name, role unproven).
class TUnk_1CA668;
extern TUnk_1CA668* g_pRenderHook;

class TUnk_A70410;
class TUnk_A4BE10;

// A counted block a MIDI context shares (fn_71009D02E0, unit_71009CF7B0, drops a reference: at 0 it gives the block of
// each 0x20-byte entry from +0x10 back to pool 0, then the block itself). The names are not the original's.
// An entry of TUnk_9D02E0 (0x20 bytes; lead, inferred: the SDK's AkExternalSourceInfo). Role names, not the original's.
struct TUnk_9D02E0Entry {
    AkUInt32 m_uCookie;     // +0x0 (role unproven)
    AkUInt32 m_uCodecID;    // +0x4 (role unproven)
    char* m_pszFile;        // +0x8: given back to pool 0 with the block
    void* m_pInMemory;      // +0x10 (role unproven)
    AkUInt32 m_uMemorySize; // +0x18 (role unproven)
    AkUInt32 m_uFileID;     // +0x1C (role unproven)
};

struct TUnk_9D02E0 {
    AkInt32 m_iRef;           // +0x0
    AkUInt32 m_uNumEntries;   // +0x4
    TUnk_9D02E0Entry m_entries[1];  // +0x8: m_uNumEntries entries

    void fn_71009D02E0();
};

// What a MIDI context is made from (0x18 bytes; copied into TUnk_E57C70::m_source, adding a reference to m_pData).
// 4-byte packed: it sits at +0x1C of a pending action (AkActionPending) and +0x25C of a voice. Only m_pData has an
// initializer: the MIDI context's constructor stores 0 there alone (a constructor zeroing every field adds stores
// there), while the pending action's constructor zeroes all 0x18 bytes (value-initialization). The names are not the
// original's.
#pragma pack(push, 4)
struct TUnk_E57C70Source {
    ~TUnk_E57C70Source() {
        if (m_pData) {
            m_pData->fn_71009D02E0();
        }
    }
    TUnk_E57C70Source& operator=(const TUnk_E57C70Source& in_other) {
        m_uC = in_other.m_uC;
        m_uA = in_other.m_uA;
        m_uB = in_other.m_uB;
        TUnk_9D02E0* pData = in_other.m_pData;
        if (pData) {
            ++pData->m_iRef;
        }
        m_pData = pData;
        return *this;
    }

    TUnk_9D02E0* m_pData = 0;  // +0x0
    AkUInt64 m_uA;         // +0x8 (role unproven)
    AkUInt32 m_uB;         // +0x10 (role unproven)
    AkUInt32 m_uC;         // +0x14 (role unproven)
};
#pragma pack(pop)

// What an action's slot 9 runs on (lead: the SDK's AkPendingAction; inferred): the playing id and the game object the
// action was posted with. Table lbl_7100E58260 (slot 0 fn_71009E3980, destructor fn_71009E3870, D0 fn_71009E3930
// deletes 0x48 bytes); constructor fn_71009E3820 (unit_71009DB180). Role names, not the original's.
class TUnk_E58508;
struct AkNodeObjectKey;  // unit_71009743E0.h
class AkActionPending {
public:
    // Takes a reference on in_pGameObj (when set); the playing id and the source block start at 0.
    AkActionPending(TUnk_A70410* in_pGameObj);
    // Slot 0 (lead: the SDK's ITransitionable::TransUpdateValue; inferred from the 0x1000000-step targets and the
    // last-step flag); not written.
    virtual void fn_71009E3980(AkUInt32 in_eTarget, AkReal32 in_fValue, bool in_bIsTerminated);
    // Drops the reference on m_pGameObj.
    virtual ~AkActionPending();

    // The game object's id, or -1 for a global action (fn_71009E3960; lead: the SDK's GameObjID()).
    AkUInt64 fn_71009E3960();

    // +0x8: the action that runs (the audio manager's fn_71009E36E0 reads its type at +0x34 and casts a 0x503 one
    // to the play-and-continue action; lead: the SDK's pAction)
    TUnk_E58508* m_pAction;
    // +0x10 / +0x18: the buffer tick the action is due at and the tick it was paused at (the audio manager's
    // fn_71009E2300 moves the due tick on by the paused time; inferred the SDK's LaunchTick / PausedTick)
    AkUInt32 m_uLaunchTick;
    AkUInt32 m_uLaunchFrameOffset;  // +0x14 (inferred, role unproven)
    AkUInt32 m_uPausedTick;
    // +0x1C (role unproven); its m_uC (+0x30) is the playing id the audio manager's fn_71009E0D20 matches
    TUnk_E57C70Source m_source;
    // +0x34: the pauses still to resume (fn_71009E0D20 counts it down; inferred the SDK's ulPauseCount)
    AkUInt32 m_uPauseCount;
    AkUInt32 m_playingID;         // +0x38
    TUnk_A70410* m_pGameObj;  // +0x40: null for a global action
};

// A property's 4-byte value, a float or an integer by property id (lead: the SDK's AkPropValue). Role names, not the
// original's.
union TUnk_C44958Value {
    AkReal32 fValue;
    AkInt32 iValue;
};
// The properties' default values by property id (proposed name, lbl_7100C44958, 0x130 bytes: 76 values, 50.0f at id
// 6, 1.0f at id 7; lead: the SDK's g_AkPropDefault). The name is not the original's.
extern const TUnk_C44958Value g_akPropDefaults[76];

// A random range of an action's range bundle (TUnk_E58508::m_rangeProps: 8 bytes per id, the minimum, then the
// maximum; lead: the SDK's RANGED_MODIFIERS). Role names, not the original's.
template <class T>
struct TUnk_E58508Range {
    T m_min;
    T m_max;
};

// An indexed object of index 3 (vtable lbl_7100E58508, 0x38 bytes, type number 16; constructor fn_71009E59C0 out of
// line, destructor inline: the 25 derived destructors here and in unit_7100A02D00 inline it). Slot 6 fn_71009E5AB0
// stores the id at +0x30 and a flag bit; fn_71009E5AE0 / fn_71009E5D80 fill the property bundles (defaults from
// lbl_7100C44958). Named after its table; the name is not the original's. Slot parameters are not read yet.
class TUnk_E58508 : public TUnk_A1F340 {
public:
    TUnk_E58508(AkUInt16 in_uArg);  // fn_71009E59C0 (stored at +0x34)
    // A new action of the kind in in_eActionType's high byte (fn_71009E5A10: one factory per kind, null for an unknown
    // kind; lead: the SDK's CAkAction::Create).
    static TUnk_E58508* fn_71009E5A10(AkUInt32 in_eActionType);
    // fn_71009E6790, D0 fn_71009E67F0.
    virtual ~TUnk_E58508() {
        if (m_rangeProps) {
            fn_710096C3B0(1, m_rangeProps);
        }
        m_rangeProps = 0;
        if (m_props) {
            fn_710096C3B0(1, m_props);
        }
        m_props = 0;
    }
    virtual AkUInt32 fn_7100A083C0();  // fn_71009E55A0: 2
    virtual AkUInt32 fn_7100A083D0();  // fn_71009E55B0: 16
    virtual void fn_7100A083E0();      // fn_71009E55C0: destructor, then pool 1
    virtual void fn_7100A08420();      // fn_71009E5600: index 3
    // Slot 6: stores the target's key (id at +0x30, bus flag at +0x36 bit 6; lead: SetElementID).
    virtual void fn_71009E5AB0(AkNodeObjectKey in_key);
    virtual void fn_71009E5AE0();
    virtual AKRESULT fn_71009E5D80(AkUInt8 in_id, AkInt32 in_iValue, AkInt32 in_iMin = 0, AkInt32 in_iMax = 0);
    // Slot 9: runs the action (lead: Execute), named after TUnk_E5A180's.
    virtual AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) = 0;
    // Slot 10: reads the action's parameters from a bank stream (lead: SetActionParams); AK_Success here.
    virtual AKRESULT fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize);
    // Slot 11: reads the action-specific part (lead: SetActionSpecificParams); AK_Success here.
    virtual AKRESULT fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize);

    // The target node, its reference count raised, or null (fn_71009E6540, unit_71009E6540; lead: GetAndRefTarget).
    TUnk_A4BE10* fn_71009E6540();
    // The transition time of the action (fn_71009E6000, unit_71009E5A10; read from the property bundles).
    AkInt32 fn_71009E6000();
    // The delay of the action (fn_71009E6120, unit_71009E5A10: property 0x3A plus a random offset in its range; the
    // pending-action scheduler fn_71009DF360 calls it; lead: GetDelayTime).
    AkInt32 fn_71009E6120();

    // The value of in_id in the bundle in_pProps (a count byte, that many ids, then from the next 4-byte boundary
    // one T per id), or null; the first id is compared even when the count is 0 (inferred the SDK's
    // AkPropBundle::FindProp; the name is not the original's).
    template <class T>
    static T* FindProp(AkUInt8* in_pProps, AkUInt8 in_id) {
        if (in_pProps) {
            AkUInt8 cProps = in_pProps[0];
            AkUInt32 i = 0;
            do {
                if (in_pProps[i + 1] == in_id)
                    return (T*)(in_pProps + ((cProps & ~3) + 4) + i * sizeof(T));
            } while (++i < cProps);
        }
        return 0;
    }
    // Adds a random offset within in_id's range (m_rangeProps), when it has one, to io_iValue (inferred the SDK's
    // CAkAction::ApplyRange with RandomizerModifier::GetModValue; the name is not the original's).
    void ApplyRange(AkUInt8 in_id, AkInt32& io_iValue) {
        TUnk_E58508Range<AkInt32>* pRange = FindProp<TUnk_E58508Range<AkInt32> >(m_rangeProps, in_id);
        if (pRange) {
            AkInt32 iRange = pRange->m_max - pRange->m_min;
            AkInt32 iRandom = 0;
            if (iRange != 0) {
                iRandom = (AkInt32)((double)AkRandomNext() / 2147483647.0 * iRange + 0.5);
            }
            io_iValue += pRange->m_min + iRandom;
        }
    }

    // +0x18: the next action of its event's list (TUnk_E5A598::m_pFirstItem; fn_7100A0E140 walks it, the event's
    // destructor fn_7100A0DE20 unlinks and releases each). The name is not the original's.
    TUnk_E58508* m_pNextEventAction;
    // +0x20: a property bundle in pool 1 (a count byte, the ids, then 4-byte aligned values; the name is not the
    // original's).
    AkUInt8* m_props;
    AkUInt8* m_rangeProps;  // +0x28: a second bundle in pool 1 (the name is not the original's)
    AkUInt32 m_ulElementID;  // +0x30: the target's id (the name is not the original's)
    AkUInt16 m_eActionType;  // +0x34: the constructor's argument (high byte the kind, low byte the scope)
    AkUInt8 m_eFadeCurve : 5;  // +0x36 bits 0..4 (the name is not the original's)
    // +0x36 bit 5: set once the play action's own parameters are read (fn_71009E5970); role unproven.
    AkUInt8 m_bPlayParamsRead : 1;
    AkUInt8 m_bIsBus : 1;  // +0x36 bit 6: the target is a bus (fn_71009E5AB0; the name is not the original's)
    AkUInt8 pad_36_7 : 1;
    unsigned char pad_37[1];
};

// The release build's stub of the monitor's string post (inferred AK::Monitor::PostString: message, error level,
// playing id, game object, node id, bus flag); it answers 4 without reading them. The name is not the original's.
AKRESULT fn_71009D4340(const char* in_pszError, AkUInt32 in_eErrorLevel, AkUInt32 in_playingID, AkUInt64 in_gameObjID,
                       AkUInt32 in_nodeID, bool in_bIsBus);

// The chained hash of one index entry (0x18 bytes): the objects themselves are the chain (TUnk_A1F340: next item +8,
// key +0x10), the buckets a pool-0 array; a key's bucket is the key modulo the bucket count (inferred the SDK's
// AkHashListBare). Role names, not the original's.
struct AkIndexHashList {
    AkIndexHashList() : m_uCount(0) {}

    // The object with the key, or null.
    TUnk_A1F340* Exists(AkUInt32 in_key) {
        if (!m_buckets.m_length) {
            return 0;
        }
        AkUInt32 uBucket = in_key % m_buckets.m_length;
        TUnk_A1F340* pItem = m_buckets.m_items[uBucket];
        while (pItem) {
            if (pItem->m_key == in_key) {
                return pItem;
            }
            pItem = pItem->m_pNextItem;
        }
        return 0;
    }
    // Takes the object with the key out of its chain.
    void Remove(AkUInt32 in_key) {
        if (!m_buckets.m_length) {
            return;
        }
        TUnk_A1F340** ppBucket = &m_buckets.m_items[in_key % m_buckets.m_length];
        TUnk_A1F340* pPrev = 0;
        for (TUnk_A1F340* pItem = *ppBucket; pItem; pItem = pItem->m_pNextItem) {
            if (pItem->m_key == in_key) {
                if (pPrev) {
                    pPrev->m_pNextItem = pItem->m_pNextItem;
                } else {
                    *ppBucket = pItem->m_pNextItem;
                }
                --m_uCount;
                return;
            }
            pPrev = pItem;
        }
    }

    // Empties it and sizes the buckets to in_uSize, all null (false when they cannot be allocated; the index's
    // fn_71009DB790 passes 11; inferred the SDK's AkHashListBare::Init).
    bool fn_71009DBE60(AkUInt32 in_uSize);
    // Grows the buckets to the first prime of g_akHashPrimes above in_uSize, the current count (unit_71009743E0; the
    // adds below call it when the hash is empty or more than 0.9 full, then give up when it is still empty; inferred
    // AkHashListBare::Resize). Not written.
    void fn_7100979480(AkUInt32 in_uSize);
    // Chains in_pItem in under its key, null when the key is already there (out_bExisted set) or the buckets cannot
    // grow (inferred AkHashListBare::Set with its existence out-parameter).
    TUnk_A1F340* Set(TUnk_A1F340* in_pItem, bool& out_bExisted) {
        out_bExisted = false;
        if (!m_buckets.m_length ||
            static_cast<AkReal32>(m_uCount) / static_cast<AkReal32>(m_buckets.m_length) > 0.9f) {
            fn_7100979480(m_buckets.m_length);
            if (!m_buckets.m_length) {
                return 0;
            }
        }
        AkUInt32 uIdx = in_pItem->m_key % m_buckets.m_length;
        TUnk_A1F340* pFirst = m_buckets.m_items[uIdx];
        for (TUnk_A1F340* pItem = pFirst; pItem; pItem = pItem->m_pNextItem) {
            if (pItem->m_key == in_pItem->m_key) {
                out_bExisted = true;
                return 0;
            }
        }
        in_pItem->m_pNextItem = pFirst;
        m_buckets.m_items[uIdx] = in_pItem;
        ++m_uCount;
        return in_pItem;
    }

    AkNodeArray<TUnk_A1F340*> m_buckets;  // +0x0
    AkUInt32 m_uCount;                    // +0x10
};

// The SDK's forced inlining (inferred AkForceInline; as in unit_7100A61E00.h).
#ifndef AkForceInline
#define AkForceInline inline __attribute__((always_inline))
#endif

// One entry of the engine's index (0x78 bytes): the objects of one kind by key, under a reader/writer lock (inferred
// the SDK's CAkIndexItem). Role names, not the original's.
struct AkIndexItem {
    // The object with the key as its kind T, its reference count raised, or null (read-locked; inferred the SDK's
    // CAkIndexItem::GetPtrAndAddRef). A member template: the entries are one array (fn_7100A1F340 indexes them by
    // number), yet two out-of-line copies return different kinds: fn_71009E04C0 (T = TUnk_E5A980, entry 9; the
    // indexable at +0) and 0x71009E0600 (T = TUnk_A4BE10, the node entries 0 / 1; the indexable at +0x10). Named after
    // the first copy. Inline (not forced): the node lookup fn_7100978260 (and its callers), fn_7100A969E0 and the bank
    // readers TUnk_9F3320::fn_71009F0760<T> inline it, only the long queue processing fn_71009DD060 calls the copies.
    // Forced inlining makes the bank readers test a flag after the unlock where the original tests the object.
    template <class T>
    inline T* fn_71009E04C0(AkUInt32 in_key) {
        m_lock.LockRead();
        TUnk_A1F340* pItem = m_list.Exists(in_key);
        if (pItem) {
            pItem->AddRef();
        }
        m_lock.UnlockRead();
        return static_cast<T*>(pItem);
    }
    // Makes a T for the key and adds it (write-locked); when the key is already there (out_bExisted set) the object
    // found instead, its count raised, if its type number (slot 3) is T's, else null. The bank readers of
    // unit_71009EBA20 call one copy per kind (16 in unit_71009F3E60, fn_71009F3FA0 .. fn_71009F5EA0); T's maker and
    // type number come from TUnk_9F3FA0Traits<T> (unit_71009F3E60.h). Inferred an SDK index helper; named after the
    // first copy, the name is not the original's.
    template <class T>
    T* fn_71009F3FA0(AkUInt32 in_key, bool& out_bExisted);

    TUnk_96A5E0 m_lock;      // +0x0
    AkIndexHashList m_list;  // +0x60
};

// What AkIndexItem::fn_71009F3FA0 needs of a kind: `static T* Create()` (its maker) and `static const AkUInt32 kType`
// (the type number its slot 3 answers); specialized in unit_71009F3E60.h. The name is not the original's.
template <class T>
struct TUnk_9F3FA0Traits;

template <class T>
T* AkIndexItem::fn_71009F3FA0(AkUInt32 in_key, bool& out_bExisted) {
    m_lock.fn_710096A5E0();
    out_bExisted = false;
    T* pObj = 0;
    if (in_key) {
        T* pNew = TUnk_9F3FA0Traits<T>::Create();
        if (pNew) {
            pNew->m_key = in_key;
            if (m_list.Set(pNew, out_bExisted)) {
                pObj = pNew;
            } else {
                pNew->m_key = 0;
                pNew->Release();
            }
        }
    }
    if (!pObj && out_bExisted) {
        TUnk_A1F340* pItem = m_list.Exists(in_key);
        if (pItem) {
            pItem->AddRef();
            if (pItem->fn_7100A083D0() == TUnk_9F3FA0Traits<T>::kType) {
                pObj = static_cast<T*>(pItem);
            } else {
                pItem->Release();
            }
        }
    }
    m_lock.UnlockWrite();
    return pObj;
}

// The engine's index of its objects by kind (0x618 bytes from pool 16, zeroed, then constructed by fn_71009D43F0 and
// destroyed by fn_71009D47D0, both implicit: the sound engine's init fn_71009D1520 and term fn_71009D1AC0 make and
// delete it). Entry 0 holds the audio nodes, entry 1 the busses (fn_7100978260); fn_7100A1F340 takes an object out of
// the entry its kind names (2, 3, 5, 9, 10, 11 seen). Inferred the SDK's CAkAudioLibIndex; named after its
// constructor, the name is not the original's.
class TUnk_9D43F0 {
public:
    // Sizes every entry's hash to 11 buckets; false when one fails (the sound engine's init fn_71009D1520; inferred
    // CAkAudioLibIndex::Init).
    bool fn_71009DB790();

    AkIndexItem m_items[13];
};

// lbl_71011CA610: the engine's index (a proposed name: the SDK's g_pIndex, inferred).
extern TUnk_9D43F0* g_pIndex;

// The bank readers' body (in the header: unit_71009EBA20 and the music engine's reader fn_7100978870 in unit_71009743E0
// instantiate it).
template <class T>
AKRESULT TUnk_9F3320::fn_71009F0760(const TUnk_9EE920Section& in_rSection, TUnk_9EB7D0* in_pSlot,
                                    TUnk_A1F340*& out_pObject) {
    AkUInt32 uSize = in_rSection.m_uSectionSize;
    AkUInt8* pData = static_cast<AkUInt8*>(const_cast<void*>(m_reader.fn_71009F8DC0(uSize)));
    if (!pData) {
        return AK_BankReadError;
    }
    AkUInt32 ulID = *reinterpret_cast<AkUInt32*>(pData);
    AkIndexItem& rIndex = g_pIndex->m_items[TUnk_9F3FA0Traits<T>::kIndex];
    AKRESULT eResult = AK_Success;
    TUnk_A1F340* pFound = rIndex.fn_71009E04C0<TUnk_A1F340>(ulID);
    T* pObject = static_cast<T*>(pFound);
    if (!pFound) {
        TUnk_A1F540 lock;
        bool bExisted = false;
        pObject = rIndex.fn_71009F3FA0<T>(ulID, bExisted);
        if (!pObject) {
            // 91: no SDK enumerator is declared for it yet (inferred AK_DuplicateUniqueID)
            eResult = bExisted ? static_cast<AKRESULT>(91) : AK_InsufficientMemory;
        } else if (!bExisted) {
            eResult = TUnk_9F3FA0Traits<T>::SetInitialValues(pObject, pData, uSize);
            if (eResult != AK_Success) {
                pObject->Release();
            }
        }
    }
    if (eResult == AK_Success) {
        fn_71009F0260(in_pSlot, pObject);
        out_pObject = pObject;
    }
    m_reader.fn_71009F91B0();
    if (eResult == static_cast<AKRESULT>(91)) {
        // The report stub is empty and inlined away in unit_71009EBA20; the music engine's copies call it.
        fn_71009F3080(ulID, 0, TUnk_9F3FA0Traits<T>::kType);
        eResult = AK_Success;
    }
    return eResult;
}

// lbl_71011CA660: the object the sound engine's init builds before the object registry (TUnk_1CA660,
// unit_7100A5A300.h; fn_7100A9DE40 stores the frame tick into it while it has items; proposed name, role unproven).
extern TUnk_1CA660* g_pFrameTicked;

// The sound-engine API calls of this unit that post a message to the audio manager's queue (placeholders; each
// answers 102 (AK_NotInitialized) before the engine runs; the SDK names are inferred from the arguments).
// A state group's state (inferred AK::SoundEngine::SetState, the ids form).
AKRESULT fn_71009D2830(AkUInt32 in_stateGroup, AkUInt32 in_state, bool in_bSkipTransition, bool in_bSkipExtension);
// A switch of a game object by the names' ids; 14 (AK_InvalidID) for a name without one (inferred
// AK::SoundEngine::SetSwitch, the names form).
AKRESULT fn_71009D26E0(const char* in_pszSwitchGroup, const char* in_pszSwitchState, AkUInt64 in_gameObjectID);
// Registers / unregisters a game object; 31 (AK_InvalidParameter) for the reserved ids from ~0x20 up (inferred
// AK::SoundEngine::RegisterGameObj / UnregisterGameObj).
AKRESULT fn_71009D32B0(AkUInt64 in_gameObjectID);
AKRESULT fn_71009D3340(AkUInt64 in_gameObjectID);
// Seeds the random generator (g_akRandomSeed; inferred AKRANDOM::AkRandomInit).
void fn_71009D11F0(AkUInt64 in_uSeed);
// Installs the external state handler g_pExternalStateHandler (unit_7100A89490.h; inferred).
void fn_71009D3E10(bool (*in_pHandler)(AkUInt32 in_groupID, AkUInt32 in_stateID));

// Moves the sound an event plays on a game object to a position in milliseconds, by the event's id (inferred
// AK::SoundEngine::SeekOnEvent; fn_71009D3180 is its by-name form).
int fn_71009D2FC0(unsigned int eventId, unsigned long gameObject, int positionMs, bool seekToNearestMarker,
                  unsigned int playingId);
// Drops a playing id's callback, waiting for one running on another thread (g_pPlayingIdRegistry; inferred
// AK::SoundEngine::CancelEventCallback).
void fn_71009D31E0(AkUInt32 in_playingID);

// A game object's position as fn_71009D20D0 takes it (0x30 bytes, copied whole into the message): the orientation's
// front and top vectors (each must be near unit length and the two near perpendicular), then the 64-bit position
// (inferred the SDK's AkSoundPosition, AkTransform with an AkVector64 position). The names are not the original's.
struct TUnk_9D20D0Position {
    AkReal32 orientationFront[3];  // +0x0
    AkReal32 orientationTop[3];    // +0xC
    double position[3];            // +0x18
};
// Sets a game object's position; 31 (AK_InvalidParameter) for the reserved ids from ~0x20 up (inferred
// AK::SoundEngine::SetPosition; fw::SoundLibrary calls it), else posts it with fn_71009D20D0.
AKRESULT fn_71009D20B0(AkUInt64 in_gameObjectID, const TUnk_9D20D0Position& in_position, AkUInt8 in_eFlags);
// Posts the position (type 13); 31 for no emitter/listener flag (bits 0-1), a position that is not finite or an
// orientation that is not orthonormal (inferred the SDK's internal SetPosition).
AKRESULT fn_71009D20D0(AkUInt64 in_gameObjectID, const TUnk_9D20D0Position& in_position, AkUInt8 in_eFlags);
// Stops a playing id over a transition (type 33; nothing for playing id 0; fn_710072F600 passes 0 ms and fade curve
// 4, the SDK's AkCurveInterpolation_Linear: inferred AK::SoundEngine::StopPlayingID).
void fn_71009D3E50(AkUInt32 in_playingID, AkInt32 in_uTransitionDuration, AkInt32 in_eFadeCurve);
// Posts whether the system's audio output is the TV / external one (type 47; fn_7100AD06C0 passes true for the
// outputs named "AudioTvOutput" / "AudioExternalOutput", and output device 0; role inferred).
AKRESULT fn_71009D2B00(bool in_bExternalOutput, AkUInt64 in_outputDeviceID);
// Hooks the game may install (AkMeterManager's fn_710096F480 sets all three; .bss of this unit; proposed names, the
// SDK roles are unproven):
// lbl_71011CAA18: asked by the bank reader fn_71009EE920 for a chunk it does not know (the chunk's header, the bank,
// two results out); 3 answers "not handled".
// The music engine's reader fn_7100978870 (unit_71009743E0) is the one installed: it reads the chunk as a HIRC section
// into the bank slot and hands the object out through the fourth argument.
extern AKRESULT (*g_pBankChunkHook)(const TUnk_9EE920Section& in_rSection, TUnk_9EB7D0* in_pSlot,
                                    AkUInt32* out_pResult, TUnk_A1F340*& out_pObject);
// lbl_71011CAA20 / lbl_71011CAA28: told of the audio manager's messages 26 and 27 (their item) before it handles them.
extern void (*g_pMsg26Hook)(void* in_pItem);
extern void (*g_pMsg27Hook)(void* in_pItem, void* in_pArg2, void* in_pArg3);
// Sets g_pBankChunkHook.
void fn_71009D3E20(AKRESULT (*in_pHook)(const TUnk_9EE920Section&, TUnk_9EB7D0*, AkUInt32*, TUnk_A1F340*&));
void fn_71009D3E30(void (*in_pHook)(void*));                                    // sets g_pMsg26Hook
void fn_71009D3E40(void (*in_pHook)(void*, void*, void*));                      // sets g_pMsg27Hook

// The priority of whoever last set the volume threshold (lbl_7100E90028) and voice limits (lbl_7100E9002C /
// lbl_7100E90030, 3 after the engine's init fn_71009D1200; the bank reader fn_71009EF140 sets them with 2): a set
// from a lower priority value wins, a higher one is ignored. Proposed names, not the original's.
extern AkInt32 g_iVolumeThresholdPriority;
extern AkInt32 g_iMaxVoicesPriority;
extern AkInt32 g_iMaxDangerousVoicesPriority;
// Sets the engine's volume threshold in dB (clamped to [-96.3, 0.0]); 31 for out of range (inferred the SDK's
// SetVolumeThreshold).
AKRESULT fn_71009D2990(AkInt32 in_iPriority, AkReal32 in_fThresholdDB);
// Enumerates audio devices for a plug-in company/ID or share set (inferred AK::SoundEngine::GetDeviceList).
struct AkDeviceDescription;
AKRESULT fn_71009D3F60(AkUInt32 in_uCompanyID, AkUInt32 in_uPluginID, AkUInt32& io_maxNumDevices,
                       AkDeviceDescription* out_deviceDescriptions);
AKRESULT fn_71009D40E0(AkUInt32 in_audioDeviceShareSetID, AkUInt32& io_maxNumDevices,
                       AkDeviceDescription* out_deviceDescriptions);

// Sets the most voices of the global limiter; 31 (AK_InvalidParameter) for 0 (inferred the SDK's
// SetMaxNumVoicesLimit with a priority).
AKRESULT fn_71009D2AC0(AkUInt16 in_uMaxVoices, AkInt32 in_iPriority);
// Sets TUnk_1CBA30::s_uMaxDangerousVoices (inferred the SDK's SetMaxNumDangerousVirtVoicesLimit with a priority).
AKRESULT fn_71009D2B70(AkUInt16 in_uMaxVoices, AkInt32 in_iPriority);

// What a synchronous bank call waits on (the result, then the event the callback signals; inferred the SDK's
// AkSyncCaller). The name is not the original's.
struct TUnk_9D33D0SyncCaller {
    AKRESULT m_eResult;            // +0x0
    nn::os::EventType m_hEvent;    // +0x8
};
// The bank callback the synchronous bank calls pass (lbl_71011CAA30; the engine's init fn_71009D1520 sets it; proposed
// name g_pDefaultBankCallback, not the original's).
extern TUnk_9F0040NotifyFunc g_pDefaultBankCallback;
// The bank callback of the synchronous calls: stores the result and signals the caller (inferred the SDK's
// DefaultBankCallbackFunc).
void fn_71009D33D0(AkUInt32 in_bankID, const void* in_pInMemoryBankPtr, AKRESULT in_eLoadResult,
                   TUnk_9D33D0SyncCaller* in_pCookie);

// The default init settings (the output's and the job pool's from fn_7100AD0300 / fn_7100A21190; fn_71009D1200 inlines
// it without settings; inferred AK::SoundEngine::GetDefaultInitSettings, fn_710072EA60 calls it before the engine's
// init).
void fn_71009D1490(TUnk_1CA690& out_settings);

// The default platform init settings (fn_7100AD0220 fills them; inferred
// AK::SoundEngine::GetDefaultPlatformInitSettings; fn_710072EA60 calls it before the engine's init).
void fn_71009D1FF0(TUnk_1CB120& out_settings);

#endif
