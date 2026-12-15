#ifndef UNIT_7100ACD620_H
#define UNIT_7100ACD620_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "nn/audio.h"
#include "nn/os.h"
#include "unit_7100979E10.h"
#include "unit_7100A66EA0.h"
#include "unit_7100A0C9D0.h"  // TUnk_E5AA88
#include "unit_7100A987D0.h"
#include "unit_7100A227E0.h"
#include "unit_7100ACC4D0.h"
#include "AK/SoundEngine/unit_7100B66060.h"  // TUnk_ThreadHandle

// Wwise (Audiokinetic) code of unit_7100ACD620 with no symbols, no RTTI. The names are not the original's.

// Wwise (Audiokinetic) platform code with no symbols; a placeholder of unit_7100ACD620 used by AkHashTable's job pool
// while it waits for a pool slot: it tail-calls an SDK function with 100000 (a sleep, by its use in wait loops).
void fn_7100AD01F0();

// What the source plug-in node's +0x28 slot 12 clears and the mixing node's mixer-context slot 14 copies from the
// device's +0x80 (14 bytes of data, 4-aligned: both copies move 14 bytes, a channel config first). Lead: the SDK's
// Ak3DAudioSinkCapabilities {channelConfig, uMaxSystemAudioObjects, uAvailableSystemAudioObjects, bPassthrough,
// bMultiChannelObjects}. The names are not the original's.
struct TUnk_ACE5D0Out {
    AkChannelConfig m_channelConfig;
    AkUInt32 m_uValue4;
    AkUInt32 m_uValue8;
    bool m_bFlagC;
    bool m_bFlagD;
};

// The source plug-in node's +0x30 base (sub-table lbl_7100E5FE50+0x2F8): what its +0x28 slot 1 hands out, answered
// from the voice's game object. Slots are named after the node's overriders (lead, not applied: the SDK's
// IAkGameObjectPluginInfo).
class TUnk_E60148 {
protected:
    virtual ~TUnk_E60148() {}

public:
    virtual AkUInt64 fn_7100ACEA20() = 0;  // the game object's id
    virtual AkUInt32 fn_7100ACEA30() = 0;
    virtual AKRESULT fn_7100ACEA40(AkUInt32 in_uIndex, TUnk_9FAEF0Out& out_rRecord) = 0;
    virtual AkUInt16 fn_7100ACEA50() = 0;
    virtual AKRESULT fn_7100ACEAB0(AkUInt32 in_uIndex, TUnk_9FAD10Out& out_rRecord) = 0;
    virtual AkUInt32 fn_7100ACEA70() = 0;
    virtual AkReal32 fn_7100ACEA90() = 0;
    virtual bool fn_7100ACEAC0(AkUInt64* out_aListenerIDs, AkUInt32& io_uSize) = 0;
    virtual AKRESULT fn_7100ACEB50(AkUInt64 in_listenerID, TUnk_9FAD60Out& out_rRecord) = 0;
    virtual AKRESULT fn_7100ACEB60(AkUInt64 in_listenerID, TUnk_9FAE20Out& out_rRecord) = 0;
};

// The source plug-in node's +0x38 base (sub-table lbl_7100E5FE50+0x368): what its +0x28 slot 14 hands out, answered
// from the voice. Slots are named after the node's overriders (lead, not applied: the SDK's IAkVoicePluginInfo).
class TUnk_E601B8 {
protected:
    virtual ~TUnk_E601B8() {}

public:
    virtual AkUInt32 fn_7100ACE9F0() = 0;                       // the voice's playing id
    virtual AkInt32 fn_7100ACEA00() = 0;                        // the voice's priority
    virtual AkInt32 fn_7100ACEA10(AkReal32 in_fDistance) = 0;  // the voice's priority at a distance
};

struct TUnk_E5F870State;  // unit_7100ABA820.h: the state part of a voice (TUnk_E5F870 +0x110)

// table lbl_7100E60248: a pass-through node of the lower engine's voices (0x18 bytes; built inline at +0xB8 of
// TUnk_E5F870 by fn_7100AC52C0, unit_7100ABA820): forwards buffer release, frame skips and going virtual to its
// input and keeps the voice it serves (fn_7100ACEDA0, from fn_7100AC7780). The name is not the original's.
class TUnk_E60248 : public TUnk_ACADC0 {
public:
    virtual ~TUnk_E60248();  // fn_7100ACED60 (D0 fn_7100ACED70)
    void fn_7100993B50(TUnk_ACD4B0State& io_state) override;  // fn_7100ACEF70: does nothing
    void fn_7100AAE5A0() override;  // fn_7100ACEF80
    AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) override;  // fn_7100ACEFA0: no input check
    void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;     // fn_7100ACEFB0

    // Keeps the voice; AK_Success (inferred Init).
    AKRESULT fn_7100ACEDA0(TUnk_E5BE80* in_pCtx);
    // When the state holds data and the voice has its +0x90 object, runs fn_7100ACEDD0 on it (fn_7100A9DBA0 calls it
    // on every voice in state 0x2B; role unproven).
    void fn_7100ACEDB0(TUnk_E5F870State* io_pState);
    // Reads the voice's +0x90 object's values (fn_7100A39640/A39760/A398A0) and processes the state with them
    // through fn_7100ACEFE0 (not written; role unproven).
    void fn_7100ACEDD0(TUnk_E5F870State* io_pState);

    TUnk_E5BE80* m_pCtx;  // +0x10: the voice (the name is not the original's)
};

// After TUnk_E60148/TUnk_E601B8/TUnk_E60248: unit_7100A9FDC0.h reaches unit_7100ABA820.h, whose TUnk_E5F870 derives
// from the first two and holds the last.
#include "unit_7100A9FDC0.h"

// table lbl_7100E601F0 (0xA8 bytes): the source plug-in node's plug-in with its parameters (TUnk_E5AA88): the id the
// node passes to fn_7100A071C0 (-1 when none) and the AK::IAkSourcePlugin it runs. Its destructor is the base's
// (slot 0 is fn_7100A12A50; D0 fn_7100ACE8E0). The name is not the original's.
class TUnk_E601F0 : public TUnk_E5AA88 {
public:
    TUnk_E601F0() : m_uID(-1), m_pEffect(0) {}
    // fn_7100ACDC30: terms the plug-in (with g_pool6PluginAlloc), then the base's (inferred Term).
    void fn_7100A126C0() override;

    AkUInt32 m_uID;                  // +0x98 (role unproven; the name is not the original's)
    AK::IAkSourcePlugin* m_pEffect;  // +0xA0: the plug-in the node runs (the name is not the original's)
};

// table 0x7100E5FE50: the source plug-in node (constructor fn_7100ACD620 over the voice, D2 fn_7100ACD6C0, D0
// fn_7100ACD7D0; 0x110 bytes). Bases: the source node TUnk_E5FD28, the plug-in's context AK::IAkSourcePluginContext at
// +0x28 (Init gets it), TUnk_E60148 at +0x30 and TUnk_E601B8 at +0x38. m_plugin holds the AK::IAkSourcePlugin it runs
// (its slots: Term, Reset, GetDuration, GetEnvelope, StopLooping, Seek, TimeSkip, Execute). Its own primary slots
// 35..68 are declared in order. Lead (inferred, not applied): the SDK's CAkSrcPhysModel.
class TUnk_E5FE50 : public TUnk_E5FD28,
                    public AK::IAkSourcePluginContext,
                    public TUnk_E60148,
                    public TUnk_E601B8 {
public:
    virtual ~TUnk_E5FE50();
    void fn_7100AAE5A0() override;  // slot 3: fn_7100ACDD70 (gives the output block back to pool 5)
    AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) override;  // slot 4: fn_7100ACDDD0
    void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;             // slot 5: fn_7100ACDDB0
    AkReal32 fn_7100AAE050() override;                      // slot 17: fn_7100ACDE40
    AKRESULT fn_7100AADEC0() override;                      // slot 18: fn_7100ACE020
    AKRESULT fn_7100AAF6A0() override;                      // slot 28: fn_7100ACE040
    AkReal32 fn_7100ACD610(AkUInt32 in_uBackFrames) override;  // slot 29: fn_7100ACDE60 (the plug-in's envelope in dB)
    void fn_7100AAE550(TUnk_BufferPosInfo& out_info) override;  // slot 34: fn_7100ACE960 (leaves it as is)
    // slot 13: fn_7100ACD8C0 (inferred Init: creates the plug-in and its parameters; not written)
    AKRESULT fn_7100AAEAD0(AkUInt8* in_pBuffer, AkUInt32 in_uBufferSize) override;
    void fn_7100AADEB0() override;  // slot 14: fn_7100ACDBD0 (releases the output, then terms the plug-in)
    // slot 15: fn_7100ACDC80 (runs the plug-in's Execute on the pipeline buffer it is given; not written)
    void fn_7100992120(TUnk_ACD4B0State& io_state) override;

    void* fn_7100ACDF20() override;  // slot 35
    IAkGrainCodec* fn_7100ACDFE0() override;          // the +0x28 entry fn_7100ACDFF0 is its thunk (body inlined)
    void fn_7100ACE000(IAkGrainCodec* in_pCodec) override;  // the +0x28 entry fn_7100ACE010 is its thunk
    AkUInt16 fn_7100ACE970() override;
    void* fn_7100ACE610() override;
    TUnk_E5BE80Event fn_7100ACE980() override;
    AK::IAkGlobalPluginContext* GlobalContext() const override;  // slot 41: fn_7100ACE9A0
    virtual AkUInt32 fn_7100ACE9B0();                             // slot 42: g_uNumSamplesPerFrame
    AkUInt32 fn_7100ACE9C0() override;
    void fn_7100ACE300(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) override;
    void fn_7100ACE470(void*& out_rpData, AkUInt32& out_rDataSize) override;
    AKRESULT fn_7100ACE530(void* in_pData, AkUInt32 in_uDataSize) override;
    bool fn_7100ACE550() override;
    AKRESULT fn_7100ACE570(const char* in_pszMessage, AkUInt32 in_eLevel) override;
    AkReal32 fn_7100ACE590() override;
    AKRESULT fn_7100ACE5B0(AkUInt32& out_uValue) override;
    AKRESULT fn_7100ACE5D0(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) override;
    TUnk_E601B8* fn_7100ACE9D0() override;
    TUnk_E60148* fn_7100ACE9E0() override;
    TUnk_A6C1C0* fn_7100ACE670() override;
    AkUInt32 fn_7100ACE9F0() override;
    AkInt32 fn_7100ACEA00() override;
    AkInt32 fn_7100ACEA10(AkReal32 in_fDistance) override;
    AkUInt32 fn_7100ACE110() override;
    AkUInt64 fn_7100ACEA20() override;
    AkUInt32 fn_7100ACEA30() override;
    AKRESULT fn_7100ACEA40(AkUInt32 in_uIndex, TUnk_9FAEF0Out& out_rRecord) override;
    AkUInt16 fn_7100ACEA50() override;
    AkUInt32 fn_7100ACEA70() override;
    AkReal32 fn_7100ACEA90() override;
    AKRESULT fn_7100ACEAB0(AkUInt32 in_uIndex, TUnk_9FAD10Out& out_rRecord) override;
    bool fn_7100ACEAC0(AkUInt64* out_aListenerIDs, AkUInt32& io_uSize) override;
    AKRESULT fn_7100ACEB50(AkUInt64 in_listenerID, TUnk_9FAD60Out& out_rRecord) override;
    AKRESULT fn_7100ACEB60(AkUInt64 in_listenerID, TUnk_9FAE20Out& out_rRecord) override;  // slot 68

    TUnk_E5FE50(TUnk_E5BE80* in_pCtx);  // fn_7100ACD620

private:
    // +0x40: the output format (its channel configuration is cleared by the constructor; slot 15 sizes m_pOutput with
    // its block align; the name is not the original's)
    AkAudioFormat m_format;
    TUnk_AA0020 m_media;   // +0x50: the plug-in media (D2 fn_7100ACD6C0 destroys it; the name is not the original's)
    TUnk_E601F0 m_plugin;  // +0x60: the plug-in and its parameters (the name is not the original's)
    void* m_pOutput;       // +0x108: a pool-5 block (the name is not the original's)
};

// The sound engine's audio thread (0x30 bytes, held at +0x90 of the audio manager; inferred the SDK's CAkAudioThread):
// the event that wakes it and a stop request; the nn::os thread itself is the static s_thread. The names are not the
// original's.
class TUnk_ACFFA0 {
public:
    TUnk_ACFFA0();         // fn_7100ACFFA0
    // initializes m_event, creates the thread "AK::EventManager" running fn_7100ACFFE0 with the platform settings'
    // thread settings; AK_Fail when it could not be created (inferred Start)
    AKRESULT fn_7100AD0070();
    void fn_7100ACFFC0();  // signals m_event when it is initialized (inferred WakeupEventsConsumer)
    void fn_7100AD0150();  // requests the stop, joins and frees the thread, finalizes m_event (inferred Stop)
    // the thread's routine: performs the audio manager, then waits on m_event for four quarter buffer ticks, until
    // the stop is requested (inferred EventMgrThreadFunc)
    static void fn_7100ACFFE0(TUnk_ACFFA0* in_pThis);

    // the audio thread (lbl_71011CBDC0, proposed name; inferred m_hEventMgrThread, the name is not the original's)
    static TUnk_ThreadHandle s_thread;
    // the audio thread's id: set by its routine, cleared by fn_7100AD0150 (lbl_71011CBF98, proposed name; inferred
    // m_hEventMgrThreadID, the name is not the original's)
    static nn::os::ThreadType* s_pThreadID;

private:
    nn::os::EventType m_event;  // +0x0 (fn_7100ACFFC0 tests its _state)
    bool m_bStopRequested;      // +0x28: set by fn_7100AD0150, tested by the thread's loop fn_7100ACFFE0
};

// The head of a 'fmt ' chunk (the WAVEFORMATEX fields; inferred the SDK's WaveFormatEx; the names are not the
// original's).
struct TUnk_WaveFormatEx {
    AkUInt16 wFormatTag;
    AkUInt16 nChannels;
    AkUInt32 nSamplesPerSec;
    AkUInt32 nAvgBytesPerSec;
    AkUInt16 nBlockAlign;  // +0xC
    AkUInt16 wBitsPerSample;
    AkUInt16 cbSize;
};
// Whether a format is this platform's ADPCM: format tag 0x8311, channels and 36 bytes a channel in a block (the
// ADPCM codec's slot 2 fn_7100AB7400 asks it next to the standard ADPCM check fn_7100AB7B60; role inferred).
bool fn_7100ACFF60(const TUnk_WaveFormatEx* in_pFormat);

// Answers AK_NotImplemented: the bank loader fn_71009ED660 calls it with a plug-in's library name and no path for a
// plug-in it does not know (inferred AK::SoundEngine::RegisterPluginDLL, which this platform does not implement).
AKRESULT fn_7100AD0210(const char* in_pszDllName, const char* in_pszDllPath);

// The lower engine's init (fn_7100A92540 tail-calls it): the buffer settings from the init settings, the software
// init fn_7100A98850, then the hardware Opus pool fn_7100AD2160 unless the first answered AK_Fail (role inferred).
AKRESULT fn_7100AD0310();

// The ProcessAllCommands job's result (polls the platform output g_pPlatformContext; role unproven).
class AkJobResult;
AkJobResult fn_7100AD04E0();

// The lower engine's ProcessHwVoices job (fn_7100A9EB70, unit_7100A987D0) passes it the voice list
// (lbl_71011CBB38), the voice count (in/out) and its argument; when it answers true the job runs again after the
// voice-graph jobs (role unproven).
class TUnk_E5F870;  // unit_7100ABA820.h
bool fn_7100AD0610(TUnk_E5F870** in_ppVoices, AkUInt32* io_puCount, AkUInt32 in_uArg);

// Runs fn_7100AD2810 when in_uPostProcess differs from g_platformInitSettings' +0xEB flag: the lower engine calls it
// with false in its "CAkLEngine::SendHWSourcesCommands::PreProcess" job and with true in the PostProcess job (role
// unproven). An integer, not a bool: the original tests all 32 bits of it (cmp w0, #0).
void fn_7100AD05E0(AkUInt32 in_uPostProcess);

// Fills the platform init settings with their defaults: zeroes all 0xF8 bytes, then sets the fields (fn_71009D1FF0
// and fn_7100A22860 call it; inferred the lower engine's GetDefaultPlatformInitSettings).
void fn_7100AD0220(TUnk_1CB120& out_settings);

// table lbl_7100E602B8: the platform's audio output (0x110 bytes, pool 16; fn_7100AD0370 makes it and keeps it at
// lbl_71011CBFA0): the active output device's name and channel count as last seen and whether device notifications
// are on (then those cached values answer, else nn::audio is asked). Inferred: Wwise's Switch platform context. The
// names are not the original's.
class TUnk_E602B8 {
public:
    // Built inline by fn_7100AD0370 (defined there): the channel count and name of the active output device, then
    // the device notification when the main output has no usable speaker setup.
    TUnk_E602B8();
    virtual ~TUnk_E602B8() {}  // fn_7100AD0680 (D0 fn_7100AD0690)
    virtual AkUInt32 fn_7100AD06A0();  // the output's channel count
    // fn_7100AD04E0 calls it when the device or its channel count changed: with platform setting +0xF4 set, tells
    // fn_71009D2B00 whether a 2-channel device is the TV or external output (body not written).
    virtual void fn_7100AD06C0(AkUInt32 in_uChannelCount);
    virtual void fn_7100AD07B0(nn::audio::AudioDeviceName* out_pName);  // the output device's name

    nn::audio::AudioDeviceName m_deviceName;  // +0x8
    AkUInt32 m_uChannelCount;                 // +0x108
    bool m_bNotified;                         // +0x10C: device notifications acquired
};

// lbl_71011CBFA8: the output device notification fn_7100AD0370 acquires and fn_7100AD04E0 polls (proposed name).
extern nn::os::SystemEvent g_outputDeviceEvent;
// lbl_71011CBFD8: set once g_outputDeviceEvent is acquired (TUnk_E602B8's constructor; reached through the GOT like
// the other globals, so not a file static; proposed name).
extern bool g_bOutputDeviceEventAcquired;

// Answers the defaults of an output's settings (tail-calls fn_7100A22960; fn_71009D1200 and fn_71009D1490 call it;
// role unproven).
void fn_7100AD0300(TUnk_A22960& out_settings);
// The device list of a device plug-in: AK_NotImplemented for plug-in id 0xAE, else AK_NotCompatible (the third
// factory fn_71009D3F60 calls it for ids 0xAE..0xB4; role unproven).
AKRESULT fn_7100AD0670(AkUInt32 in_pluginID, AkUInt32& io_maxNumDevices, AkDeviceDescription* out_deviceDescriptions);
// Makes the platform output g_pPlatformContext (pool 16; fn_7100A98850, the lower engine's init, calls it);
// AK_InsufficientMemory without memory, else AK_Success.
AKRESULT fn_7100AD0370();
// Deletes g_pPlatformContext (fn_7100A988F0, the lower engine's term).
void fn_7100AD0480();
// Runs fn_7100AD26C0, then terms the lower engine (fn_7100A988F0; fn_7100A92B80 calls it; role unproven).
void fn_7100AD0460();

#endif
