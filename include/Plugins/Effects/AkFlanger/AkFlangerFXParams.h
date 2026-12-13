#ifndef PLUGINS_EFFECTS_AKFLANGER_AKFLANGERFXPARAMS_H
#define PLUGINS_EFFECTS_AKFLANGER_AKFLANGERFXPARAMS_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise effect AkFlanger (plug-in id 125, registered with factory CreateAkFlangerFXParams): parameters (vtable
// lbl_7100E53B98, 0x48 bytes), from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFlanger/AkFlangerFXParams.cpp".
// The class name is the SDK's (the IAkPluginParam slot shape and the plug-in id match); the field names are roles
// read from SetParamsBlock's block order and Init's defaults (not the original's).

// The modulator's parameters: the effect's Init hands their address to the modulator's setup (fn_710094A000).
// Inferred SDK name DSP::ModulatorParams; the name is not the original's.
struct AkFlangerModParams {
    AkUInt32 eWaveform;     // default 0
    AkReal32 fFrequency;    // default 1
    AkReal32 fPWM;          // 0..1 (percent in the block)
    AkReal32 fSmooth;       // 0..1 (percent in the block)
    AkReal32 fPhaseOffset;  // default 0
    AkReal32 fPhaseSpread;  // default 0
    AkUInt32 ePhaseMode;    // default 0
};

struct AkFlangerRTPCParams {
    AkReal32 fDryLevel;     // default 0
    AkReal32 fFfwdLevel;    // default 0
    AkReal32 fFbackLevel;   // default 0
    AkReal32 fModDepth;     // 0..1 (percent in the block), default 0.5
    AkFlangerModParams modParams;
    AkReal32 fOutputLevel;  // linear gain (dB in the block), default 1
    AkReal32 fWetDryMix;    // 0..1 (percent in the block), default 1
    bool bHasChanged;
};

struct AkFlangerNonRTPCParams {
    AkReal32 fDelayTime;  // default 3
    bool bEnableLFO;      // default true
    bool bProcessCenter;  // default false
    bool bProcessLFE;     // default false
    bool bHasChanged;
};

// All parameters: the copy constructor copies them as one 0x40-byte block.
struct AkFlangerFXParams {
    AkFlangerRTPCParams RTPC;
    AkFlangerNonRTPCParams NonRTPC;
};

class CAkFlangerFXParams : public AK::IAkPluginParam {
public:
    CAkFlangerFXParams();                                    // fn_7100949600
    CAkFlangerFXParams(const CAkFlangerFXParams& in_rCopy);  // fn_7100949660
    virtual ~CAkFlangerFXParams();                          // fn_7100949620 (D1 = D2)

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    // Sets both change flags (non-RTPC first); called by the effect (AkFlangerFX.cpp) after it reads the parameters.
    void fn_71009496A0(bool in_bDirty);

    AkFlangerFXParams m_Params;
};

// AK_PLUGIN_NEW(allocator, CAkFlangerFXParams()): the factory the registration (plug-in id 125) holds.
AK::IAkPluginParam* CreateAkFlangerFXParams(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
