#ifndef PLUGINS_EFFECTS_AKPEAKLIMITER_AKPEAKLIMITERFXPARAMS_H
#define PLUGINS_EFFECTS_AKPEAKLIMITER_AKPEAKLIMITERFXPARAMS_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise effect AkPeakLimiter (plug-in id 110, effect type 3): parameters (vtable lbl_7100E573B8, 0x28 bytes), from
// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkPeakLimiter/AkPeakLimiterFXParams.cpp". Class and factory are
// named after the SDK convention (CAk<plug-in>FXParams, Create<plug-in>Params; the slot shape and the id match the
// public SDK's Peak Limiter); field names are roles from SetParam's ids 0..6 (not the original's).

struct AkPeakLimiterRTPCParams {
    AkReal32 fThreshold;    // param 0, dB, default -12
    AkReal32 fRatio;        // param 1, default 10
    AkReal32 fRelease;      // param 3, default 0.2
    AkReal32 fOutputLevel;  // param 4, linear gain (dB in the block)
    bool bHasChanged;
};

struct AkPeakLimiterNonRTPCParams {
    AkReal32 fLookAhead;  // param 2, default 0.01
    bool bProcessLFE;     // param 5, default true
    bool bChannelLink;    // param 6, default true
    bool bHasChanged;
};

class CAkPeakLimiterFXParams : public AK::IAkPluginParam {
public:
    CAkPeakLimiterFXParams();                                        // fn_71009BB630
    CAkPeakLimiterFXParams(const CAkPeakLimiterFXParams& in_rCopy);  // fn_71009BB690
    virtual ~CAkPeakLimiterFXParams();                               // fn_71009BB650 (D1 = D2)

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    AkPeakLimiterRTPCParams m_ParamsRTPC;
    AkPeakLimiterNonRTPCParams m_ParamsNonRTPC;
};

// AK_PLUGIN_NEW(allocator, CAkPeakLimiterFXParams()): the factory the registration (plug-in id 110) holds.
AK::IAkPluginParam* CreateAkPeakLimiterFXParams(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
