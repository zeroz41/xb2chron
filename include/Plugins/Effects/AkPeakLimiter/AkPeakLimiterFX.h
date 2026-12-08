#ifndef PLUGINS_EFFECTS_AKPEAKLIMITER_AKPEAKLIMITERFX_H
#define PLUGINS_EFFECTS_AKPEAKLIMITER_AKPEAKLIMITERFX_H

#include "AK/Plugin/PluginServices/AkFXTailHandler.h"
#include "Plugins/Effects/AkPeakLimiter/AkPeakLimiterFXParams.h"

// One limiter state per side chain, 16 bytes: the DSP routines (fn_71009BC800...) load the four floats at the start of
// a buffer and store them back at its end, Reset zeroes them; their roles are not recovered. Name inferred.
struct AkPeakLimiterSideChain {
    AkReal32 fState[4];
};

// Wwise effect AkPeakLimiter (plug-in id 110): the effect instance (vtable lbl_7100E57400, 0x70 bytes, allocated by
// CreateAkPeakLimiterFX from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkPeakLimiter/AkPeakLimiterFX.cpp").
// Field names are roles from the constructor, Init (fn_71009BBA60), its helper fn_71009BBA80 and Execute.
class CAkPeakLimiterFX : public AK::IAkInPlaceEffectPlugin {
public:
    CAkPeakLimiterFX();
    virtual ~CAkPeakLimiterFX();

    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Reset();
    virtual AKRESULT GetPluginInfo(AkPluginInfo& out_rPluginInfo);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkEffectPluginContext* in_pEffectPluginContext,
                          AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat);
    virtual void Execute(AkAudioBuffer* io_pBuffer);
    virtual AKRESULT fn_71009BDFA0();  // slot after Execute, returns 45 (AK_DataReady); inferred TimeSkip

    // Init's second half (called again from Execute when the parameters' non-RTPC set changes): frees and
    // reallocates the delay line and side chains, picks the DSP routine.
    AKRESULT fn_71009BBA80();

    void (CAkPeakLimiterFX::*m_fpPerformDSP)(AkAudioBuffer* io_pBuffer);  // 0x08: fn_71009BC800/BCFA0/BD780
    CAkPeakLimiterFXParams* m_pSharedParams;                              // 0x18
    AK::IAkPluginMemAlloc* m_pAllocator;                                  // 0x20
    AkReal32 m_fCurrentGain;                                              // 0x28: the parameters' output level
    AkAudioFormat m_Format;                                               // 0x2C
    AkUInt32 m_uNumPeakLimitedChannels;                                   // 0x38: channels less LFE unless processed
    AkUInt32 m_uNumSideChain;                                             // 0x3C: 1 when channels are linked
    AkUInt32 m_uLookAheadFrames;                                          // 0x40: look-ahead time * sample rate
    AkPeakLimiterSideChain* m_pSideChain;                                 // 0x48
    AkReal32* m_pfDelayBuffer;                                            // 0x50: channels * look-ahead frames
    AkUInt32 m_uFramePos;                                                 // 0x58
    AkFXTailHandler m_FXTailHandler;                                      // 0x5C
    AkReal32 m_fReleaseCoef;                                              // 0x64: exp(-2.2 / (release * rate))
    AkReal32 m_fAttackCoef;                                               // 0x68: exp(-4.4 / look-ahead frames)
    bool m_bFirstTime;                                                    // 0x6C: set by Reset
};

#endif
