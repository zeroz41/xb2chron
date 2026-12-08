#ifndef PLUGINS_EFFECTS_AKFDNREVERB_AKFDNREVERBFXPARAMS_H
#define PLUGINS_EFFECTS_AKFDNREVERB_AKFDNREVERBFXPARAMS_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise effect AkFDNReverb (plug-in id 115, effect type 3): parameters (vtable lbl_7100E53D90, 0x70 bytes), from
// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFDNReverb/AkFDNReverbFXParams.cpp". Class and factory are named
// after the SDK convention (CAk<plug-in>FXParams, Create<plug-in>Params; the slot shape and the id match the public
// SDK's Matrix Reverb); field names are roles from SetParam's ids (not the original's).

static const AkUInt32 AK_FDNREVERB_MAXNUMDELAYS = 16;

// The copy constructor copies 0x8..0x17 and 0x18..0x6b as two blocks: the RTPC ids (0, 1, 3, 4) leave the
// changed flag alone, the others set it.
struct AkFDNReverbRTPCParams {
    AkReal32 fReverbTime;                         // param 0, default 4
    AkReal32 fHFRatio;                            // param 1, default 2
    AkReal32 fDryLevel;                           // param 3, linear gain (dB clamped -96.3..0), default -3 dB
    AkReal32 fWetLevel;                           // param 4, linear gain (dB clamped -96.3..0), default -10 dB
};

struct AkFDNReverbNonRTPCParams {
    AkUInt32 uNumberOfDelays;                     // param 2, default 8
    AkReal32 fPreDelay;                           // param 5, default 0
    AkUInt32 uProcessLFE;                         // param 6 (one byte), default 1
    AkUInt32 uDelayLengthsMode;                   // param 7; 1 = the block carries the delay times
    AkReal32 fDelayTime[AK_FDNREVERB_MAXNUMDELAYS];  // params 8..23
    bool bHasChanged;                             // not set by the RTPC ids 0, 1, 3, 4
};

class CAkFDNReverbFXParams : public AK::IAkPluginParam {
public:
    CAkFDNReverbFXParams();                                      // fn_7100960CB0
    CAkFDNReverbFXParams(const CAkFDNReverbFXParams& in_rCopy);  // fn_7100960D10
    virtual ~CAkFDNReverbFXParams();                             // fn_7100960CD0 (D1 = D2)

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    AkFDNReverbRTPCParams m_ParamsRTPC;
    AkFDNReverbNonRTPCParams m_ParamsNonRTPC;
};

// AK_PLUGIN_NEW(allocator, CAkFDNReverbFXParams()): the factory the registration (plug-in id 115) holds.
AK::IAkPluginParam* CreateAkFDNReverbFXParams(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
