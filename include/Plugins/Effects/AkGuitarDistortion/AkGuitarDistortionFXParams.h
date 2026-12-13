#ifndef PLUGINS_EFFECTS_AKGUITARDISTORTION_AKGUITARDISTORTIONFXPARAMS_H
#define PLUGINS_EFFECTS_AKGUITARDISTORTION_AKGUITARDISTORTIONFXPARAMS_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise effect AkGuitarDistortion (plug-in id 126, effect type 3, registered with factory
// CreateAkGuitarDistortionFXParams by _GLOBAL__sub_I_UniComb.cpp): parameters (vtable lbl_7100E53C40, 0xA0 bytes),
// from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkGuitarDistortion/AkGuitarDistortionFXParams.cpp". The class
// name is the SDK's (the IAkPluginParam slot shape and the plug-in id match); field names are roles read from
// SetParam's ids (0..29 pre-EQ bands, 30..59 post-EQ bands, id % 10 the band field, 60..65 the rest) and the
// constructor's defaults (not the original's).

static const AkUInt32 AKGUITARDISTORTION_NUMEQBANDS = 3;

// One EQ band (0x14 bytes); every field change sets bHasChanged.
struct AkGuitarDistortionFilterBand {
    AkGuitarDistortionFilterBand()
        : eFilterType(0), fGain(0.0f), fFrequency(1000.0f), fQFactor(1.0f), bOnOff(false), bHasChanged(true) {}

    AkUInt32 eFilterType;  // band field 0
    AkReal32 fGain;        // band field 1, -48..48
    AkReal32 fFrequency;   // band field 2
    AkReal32 fQFactor;     // band field 3
    bool bOnOff;           // band field 4 (value != 0)
    bool bHasChanged;
};

struct AkGuitarDistortionParams {
    AkGuitarDistortionParams()
        : eDistortionType(0), fDrive(50.0f), fTone(50.0f), fRectification(0.0f), bHasChanged(true) {}

    AkUInt32 eDistortionType;  // id 60
    AkReal32 fDrive;           // id 61, 0..100
    AkReal32 fTone;            // id 62, 0..100
    AkReal32 fRectification;   // id 63, 0..100
    bool bHasChanged;
};

// All parameters (0x94 bytes at +0x8): the copy constructor copies them as one block.
struct AkGuitarDistortionFXParams {
    AkGuitarDistortionFXParams() : fOutputLevel(1.0f), fWetDryMix(100.0f) {}

    AkGuitarDistortionFilterBand PreEQ[AKGUITARDISTORTION_NUMEQBANDS];   // ids 0..29
    AkGuitarDistortionFilterBand PostEQ[AKGUITARDISTORTION_NUMEQBANDS];  // ids 30..59
    AkGuitarDistortionParams Distortion;
    AkReal32 fOutputLevel;  // id 64, linear gain (dB, -24..24)
    AkReal32 fWetDryMix;    // id 65, 0..100
};

class CAkGuitarDistortionFXParams : public AK::IAkPluginParam {
public:
    CAkGuitarDistortionFXParams();                                             // fn_710094C8A0
    CAkGuitarDistortionFXParams(const CAkGuitarDistortionFXParams& in_rCopy);  // fn_710094C9A0
    virtual ~CAkGuitarDistortionFXParams();                                    // fn_710094C960 (D1 = D2)

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    // Copies the parameters out (0x94 bytes) and clears every change flag (inferred SDK GetParams); the effect's
    // Init calls it. Its code sits in unit_710094D180.
    void fn_710094D180(AkGuitarDistortionFXParams* out_pParams);

    AkGuitarDistortionFXParams m_Params;
};

// AK_PLUGIN_NEW(allocator, CAkGuitarDistortionFXParams()): the factory the registration (plug-in id 126) holds.
AK::IAkPluginParam* CreateAkGuitarDistortionFXParams(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
