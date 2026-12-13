#ifndef UNIT_71009487C0_H
#define UNIT_71009487C0_H

#include "AK/DSP/AkDelayLineMemory.h"
#include "AK/Plugin/PluginServices/AkFXTailHandler.h"
#include "samples/Plugins/AkDelay/Sources/AudioEngineFX/AkDelayFXParams.h"

// The delay effect's DSP state (0x48 bytes, the CAkDelayFX member at 8 that its constructor builds through
// fn_71009487C0): the delay lines, the tail bookkeeping, a copy of the parameters, the processed channel count and
// the sample rate. Inferred SDK sample class CAkDelayFXDSP (AkDelayFXDSP.cpp); the name is not the original's.
class TUnk_9487C0 {
public:
    TUnk_9487C0();
    ~TUnk_9487C0();

    // Keeps the parameters and the sample rate; the feedback counts as 0 while it is disabled (inferred Setup).
    void fn_71009487F0(AkDelayFXParams* in_pInitialParams, AkUInt32 in_uSampleRate);
    // Frees the lines, then allocates one per processed channel (the LFE only when the parameters process it) for the
    // delay time at the sample rate: AK_Fail with no channel (inferred InitDelay).
    AKRESULT fn_7100948820(AK::IAkPluginMemAlloc* in_pAllocator, AkDelayFXParams* in_pParams,
                           AkChannelConfig in_channelConfig);
    void fn_71009489C0();                                   // clears the lines (inferred ResetDelay)
    void fn_7100948A40(AK::IAkPluginMemAlloc* in_pAllocator);  // frees the lines (inferred TermDelay)
    // The tail: the delay length times the repeats until the feedback decays by 60 dB (inferred ComputeTailLength).
    void fn_7100948AF0(bool in_bFeedbackEnabled, AkReal32 in_fFeedbackValue);
    void fn_7100948B80(AkAudioBuffer* io_pBuffer, AkDelayFXParams* in_pCurrentParams);  // inferred Process

    AK::DSP::CAkDelayLineMemory<AkReal32> m_DelayMem;  // 0x00
    AkFXTailHandler m_FXTailHandler;                   // 0x18
    AkDelayFXParams m_PrevParams;                      // 0x20: the parameters of the last call
    AkUInt32 m_uNumProcessedChannels;                  // 0x38
    AkUInt32 m_uSampleRate;                            // 0x3C
    AkUInt32 m_uTailLength;                            // 0x40: frames
    bool m_bProcessLFE;                                // 0x44
};

#endif
