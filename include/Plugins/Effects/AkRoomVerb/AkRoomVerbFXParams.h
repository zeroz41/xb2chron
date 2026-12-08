#ifndef PLUGINS_EFFECTS_AKROOMVERB_AKROOMVERBFXPARAMS_H
#define PLUGINS_EFFECTS_AKROOMVERB_AKROOMVERBFXPARAMS_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise effect AkRoomVerb (plug-in id 118, effect type 3, registered with factory CreateAkRoomVerbFXParams by
// _GLOBAL__sub_I_AkPeakLimiterFX.cpp): parameters (vtable lbl_7100E57460, 0xC8 bytes), from
// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkRoomVerb/AkRoomVerbFXParams.cpp". The class name is the SDK's
// (the IAkPluginParam slot shape and the plug-in id match); the groups are the copy constructor's three copies, the
// field names are roles read from SetParamsBlock's block order and Init's defaults (not the original's).

// Real-time parameters (0x54 bytes at +0x8), defaults from Init.
struct AkRoomVerbRTPCParams {
    AkReal32 fDecayTime;     // 1.2
    AkReal32 fHFDamping;     // 2.25
    AkReal32 fDiffusion;     // 100
    AkReal32 fStereoWidth;   // 180
    AkReal32 fFilter1Gain;   // 0
    AkReal32 fFilter1Freq;   // 100
    AkReal32 fFilter1Q;      // 1
    AkReal32 fFilter2Gain;   // 0
    AkReal32 fFilter2Freq;   // 1000
    AkReal32 fFilter2Q;      // 1
    AkReal32 fFilter3Gain;   // 0
    AkReal32 fFilter3Freq;   // 10000
    AkReal32 fFilter3Q;      // 1
    AkReal32 fFrontLevel;    // linear gain (dB in the block)
    AkReal32 fRearLevel;     // linear gain (dB in the block)
    AkReal32 fCenterLevel;   // linear gain (dB in the block)
    AkReal32 fLFELevel;      // linear gain (dB in the block), default -96 dB
    AkReal32 fDryLevel;      // linear gain (dB in the block)
    AkReal32 fERLevel;       // linear gain (dB in the block), default -20 dB
    AkReal32 fReverbLevel;   // linear gain of (dB - 3) from the block, default -23 dB
    bool bDirty;
};

// Parameters read once (0x40 bytes at +0x5C), defaults from Init.
struct AkRoomVerbInvariantParams {
    AkUInt32 uERPattern;          // 23
    AkReal32 fReverbDelay;        // 25
    AkReal32 fRoomSize;           // 0
    AkReal32 fERFrontBackDelay;   // 40
    AkReal32 fDensity;            // 80
    AkReal32 fRoomShape;          // 100
    AkUInt32 uNumReverbUnits;     // 8
    AkReal32 fInputCenterLevel;   // linear gain (dB in the block), default 1
    AkReal32 fInputLFELevel;      // linear gain (dB in the block), default -96 dB
    AkUInt32 eFilter1Pos;         // 3
    AkUInt32 eFilter1Curve;       // 0
    AkUInt32 eFilter2Pos;         // 3
    AkUInt32 eFilter2Curve;       // 1
    AkUInt32 eFilter3Pos;         // 3
    AkUInt32 eFilter3Curve;       // 2
    bool bEnableToneControls;     // false
    bool bEnableEarlyReflections; // true
    bool bDirty;
};

// Algorithm tunings (0x2C bytes at +0x9C); Init copies them from the constant lbl_7100C3E13C.
struct AkRoomVerbAlgoTunings {
    AkReal32 fDensityDelayMin;              // 8
    AkReal32 fDensityDelayMax;              // 50
    AkReal32 fDensityDelayRdmPerc;          // 2
    AkReal32 fRoomShapeMin;                 // 0.1
    AkReal32 fRoomShapeMax;                 // 0.8
    AkReal32 fDiffusionDelayScalePerc;      // 66
    AkReal32 fDiffusionDelayMax;            // 15
    AkReal32 fDiffusionDelayRdmPerc;        // 5
    AkReal32 fDCFilterCutFreq;              // 40
    AkReal32 fReverbUnitInputDelay;         // 0.5
    AkReal32 fReverbUnitInputDelayRmdPerc;  // 50
};

struct AkRoomVerbFXParams {
    AkRoomVerbRTPCParams sRTPCParams;
    AkRoomVerbInvariantParams sInvariantParams;
    AkRoomVerbAlgoTunings sAlgoTunings;
};

class CAkRoomVerbFXParams : public AK::IAkPluginParam {
public:
    CAkRoomVerbFXParams();                                     // fn_71009BE060
    CAkRoomVerbFXParams(const CAkRoomVerbFXParams& in_rCopy);  // fn_71009BE0C0
    virtual ~CAkRoomVerbFXParams();                            // fn_71009BE080 (D1 = D2)

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    AkRoomVerbFXParams m_Params;
};

// AK_PLUGIN_NEW(allocator, CAkRoomVerbFXParams()): the factory the registration (plug-in id 118) holds.
AK::IAkPluginParam* CreateAkRoomVerbFXParams(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
