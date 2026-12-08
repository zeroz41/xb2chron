#ifndef PLUGINS_EFFECTS_AKMETER_AKMETERFXPARAMS_H
#define PLUGINS_EFFECTS_AKMETER_AKMETERFXPARAMS_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise effect AkMeter (plug-in id 129, effect type 3): parameters (vtable lbl_7100E53EC8, 0x30 bytes), from
// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkMeter/AkMeterFXParams.cpp". Class and factory are named after
// the SDK convention (CAk<plug-in>FXParams, Create<plug-in>Params; the slot shape and the id match the public SDK's
// Meter); field names are roles from SetParam's ids (not the original's).

// The copy constructor copies 0x8..0x1f and 0x20..0x2f as two blocks: two parameter structs.
struct AkMeterRTPCParams {
    AkReal32 fAttack;               // param 0, seconds, clamped 0..10, default 0
    AkReal32 fRelease;              // param 1, seconds, clamped 0..10, default 0.1
    AkReal32 fMin;                  // param 4, dB, clamped -93.3..0, default -48
    AkReal32 fMax;                  // param 5, dB, clamped -93.3..12, default 6
    AkReal32 fHold;                 // param 6, seconds, clamped 0..10, default 0
    bool bInfiniteHold;             // param 9 (a float, non-zero = on)
};

struct AkMeterNonRTPCParams {
    AkUInt32 eMode;                 // param 2 (one byte in the block)
    AkUInt32 eScope;                // param 8 (one byte in the block)
    bool bApplyDownstreamVolume;    // param 7
    AkUInt32 uGameParamID;          // param 0x7fff
};

class CAkMeterFXParams : public AK::IAkPluginParam {
public:
    CAkMeterFXParams();                                  // fn_710096D2D0
    CAkMeterFXParams(const CAkMeterFXParams& in_rCopy);  // fn_710096D330
    virtual ~CAkMeterFXParams();                         // fn_710096D2F0 (D1 = D2)

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    AkMeterRTPCParams m_ParamsRTPC;
    AkMeterNonRTPCParams m_ParamsNonRTPC;
};

// AK_PLUGIN_NEW(allocator, CAkMeterFXParams()): the factory the registration (plug-in id 129) holds.
AK::IAkPluginParam* CreateAkMeterFXParams(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
