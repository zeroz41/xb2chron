#ifndef AKAUDIOLIB_OUNCE_AKSINK_H
#define AKAUDIOLIB_OUNCE_AKSINK_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/unit_7100B66060.h"  // TUnk_ThreadHandle
#include "AkAudiolib/Common/AkSinkPluginParams.h"
#include "nn/audio.h"
#include "nn/os.h"

// "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Ounce/AkSink.cpp": the platform audio sink of plug-ins 174 (main) and
// 175 (DVR), 0x938 bytes, vtable lbl_7100E602F0 (constructor fn_7100AD08E0). It mixes into a main buffer and, on the
// external output, a stereo passthrough buffer, and writes them to two nn::audio output streams; a wakeup thread wakes
// the audio thread whenever the main stream signals its event. Inferred: Wwise's Switch CAkSink (the class name is not
// the original's; slot names follow IAkSinkPlugin).
class TUnk_E602F0 : public AK::IAkSinkPlugin {
public:
    TUnk_E602F0();            // fn_7100AD08E0
    virtual ~TUnk_E602F0();   // fn_7100AD0980 (D0 fn_7100AD09E0)

    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);   // fn_7100AD12C0
    virtual AKRESULT Reset();                                       // fn_7100AD1A50
    virtual AKRESULT GetPluginInfo(AkPluginInfo& out_rPluginInfo);  // fn_7100AD1470
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkSinkPluginContext* in_pSinkPluginContext,
                          AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat);  // fn_7100AD0A20
    // fn_7100AD1A00: the main stream's free frames in buffers; AK_Fail once the main parameters changed.
    virtual AKRESULT IsDataNeeded(AkUInt32& out_uNumFramesNeeded);
    // fn_7100AD15C0, slot 9: notes the streams' underruns and the parameters' changes, writes both buffers out
    // (silence-padded) and empties them. The buffer argument is unused here (lead: the SDK's OnFrameEnd() at this slot).
    virtual void Consume(AkAudioBuffer* in_pInputBuffer);
    virtual bool IsStarved();      // fn_7100AD19E0
    virtual void ResetStarved();   // fn_7100AD19F0
    // fn_7100AD1490: the main buffer's channel configuration, the passthrough flag when the passthrough stream is open
    // (lead: the SDK's Get3DAudioCapabilities).
    virtual void fn_7100A6D7D0(TUnk_ACE5D0Out& out_rRecord);
    // Slot 14 is fn_7100AD14C0 (not written): it mixes the main and passthrough buffers it is given into its own with
    // a gain ramp (s0, s1, through fn_7100AA1810) and writes them out; the base's slot-14 signature lacks those
    // arguments (lead: the SDK's 3D-audio sink Consume(main, passthrough, objects, AkRamp)).
    virtual void fn_7100A6D7F0();

    // The wakeup thread's entry (fn_7100AD0860): until Term asks it to stop, waits for the main stream's event (at
    // most g_iAudioWaitTimeMs) and wakes the audio thread.
    static void fn_7100AD0860(TUnk_E602F0* in_pSink);
    // Opens the main stream on the default virtual output (fn_7100AD1040): float samples of the configuration's
    // channels, g_platformInitSettings' buffers per perform; AK_Success, or AK_Fail without memory or stream.
    AKRESULT fn_7100AD1040(const AkChannelConfig& in_config, bool in_bFlag);
    // Opens the stereo passthrough stream (fn_7100AD1190); AK_Success or AK_Fail.
    AKRESULT fn_7100AD1190();

    AkAudioBuffer m_mainBuffer;                       // +0x8
    AkAudioBuffer m_passthroughBuffer;                // +0x20
    void* m_pMainStreamBuffer;                        // +0x38 (pool 5, page-aligned)
    nn::audio::OutputStreamType m_mainStream;         // +0x40
    void* m_pPassthroughStreamBuffer;                 // +0x390
    nn::audio::OutputStreamType m_passthroughStream;  // +0x398
    TUnk_ThreadHandle m_wakeupThread;                 // +0x6E8
    nn::os::SystemEvent m_mainStreamEvent;            // +0x8C0: the main stream's event
    nn::os::SystemEvent m_passthroughStreamEvent;     // +0x8F0 (only built and destroyed here; role unproven)
    bool m_bStarved;                                  // +0x920
    volatile bool m_bStopWakeupThread;                // +0x921: Term asks the wakeup thread to stop (volatile: stored and tested alone)
    AkSinkParamsMain* m_pMainParams;                  // +0x928: the parameters of plug-in 174, when Init got them
    // +0x930: set once the main parameters changed; IsDataNeeded then fails (role unproven, the name is not the
    // original's)
    bool m_bParamsChanged;
};

// AK_PLUGIN_NEW of the 0x938-byte sink (constructor fn_7100AD08E0): the factory of sink plug-ins 174 and 175.
AK::IAkPlugin* fn_7100AD0800(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
