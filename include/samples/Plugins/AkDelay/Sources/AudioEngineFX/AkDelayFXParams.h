#ifndef SAMPLES_PLUGINS_AKDELAY_SOURCES_AUDIOENGINEFX_AKDELAYFXPARAMS_H
#define SAMPLES_PLUGINS_AKDELAY_SOURCES_AUDIOENGINEFX_AKDELAYFXPARAMS_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise SDK sample effect AkDelay: parameters (vtable lbl_7100E53B50, 0x20 bytes). The class and field names are the
// SDK sample's (samples/Plugins/AkDelay, the "D:/wwise/SDK/samples/Plugins/AkDelay/Sources/AudioEngineFX/
// AkDelayFXParams.cpp" string of Clone): the vtable has the IAkPluginParam slot shape and SetParam ids 0..5 address
// the delay time, feedback, wet/dry mix, output level, feedback enable and LFE processing in SDK order.

struct AkDelayRTPCParams {
    AkReal32 fFeedback;     // 0..1 (param 1, percent)
    AkReal32 fWetDryMix;    // 0..1 (param 2, percent)
    AkReal32 fOutputLevel;  // linear gain (param 3, dB)
    bool bFeedbackEnabled;  // param 4
    bool bHasChanged;
};

struct AkDelayNonRTPCParams {
    AkReal32 fDelayTime;  // param 0
    bool bProcessLFE;     // param 5
    bool bHasChanged;
};

// All parameters (0x18 bytes): the effect hands its DSP state a pointer to this part of the parameter object (a
// null-checked +8 conversion in fn_7100948530, so it is a base class, not a member) and the DSP state keeps a copy.
struct AkDelayFXParams {
    AkDelayRTPCParams RTPC;
    AkDelayNonRTPCParams NonRTPC;
};

class CAkDelayFXParams : public AK::IAkPluginParam, public AkDelayFXParams {
public:
    CAkDelayFXParams();                                  // fn_71009491D0
    CAkDelayFXParams(const CAkDelayFXParams& in_rCopy);  // fn_7100949230
    virtual ~CAkDelayFXParams();                         // fn_71009491F0 (D1 = D2)

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
};

#endif
