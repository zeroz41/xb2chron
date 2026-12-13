#ifndef PLUGINS_EFFECTS_AKHARMONIZER_AKHARMONIZERFXPARAMS_H
#define PLUGINS_EFFECTS_AKHARMONIZER_AKHARMONIZERFXPARAMS_H

#include "AK/Plugin/PluginServices/AkFXParameterChangeHandler.h"
#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise effect AkHarmonizer (plug-in id 138, effect type 3, registered with factory CreateAkHarmonizerFXParams by
// _GLOBAL__sub_I_AkMultiBandEQ.cpp): parameters (vtable lbl_7100E53CE8, 0x58 bytes), from
// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkHarmonizer/AkHarmonizerFXParams.cpp". The class name is the
// SDK's (the IAkPluginParam slot shape and the plug-in id match); field names are roles read from SetParam's ids
// 0..19 and the constructor's defaults (not the original's).

static const AkUInt32 AKHARMONIZER_NUMVOICES = 2;
static const AkUInt32 AKHARMONIZER_NUM_PARAMS = 20;  // SetParam's switch covers ids 0..19

struct AkHarmonizerFilterParams {
    AkUInt32 eFilterType;      // ids 9 / 16, default 0
    AkReal32 fFilterGain;      // ids 10 / 17, -24..24, default 1
    AkReal32 fFilterFrequency; // ids 11 / 18, default 1000
    AkReal32 fFilterQFactor;   // ids 12 / 19, default 1
};

struct AkHarmonizerVoiceParams {
    AkHarmonizerFilterParams Filter;
    AkReal32 fPitchFactor;  // ids 7 / 14, 2^(cents / 1200), default 1
    AkReal32 fGain;         // ids 8 / 15, linear gain (dB, -96..24), default 1
    bool bEnable;           // ids 6 / 13, default false
};

struct AkHarmonizerFXParams {
    AkHarmonizerFXParams() {
        for (AkUInt32 i = 0; i < AKHARMONIZER_NUMVOICES; i++) {
            Voice[i].Filter.eFilterType = 0;
            Voice[i].Filter.fFilterGain = 1.0f;
            Voice[i].Filter.fFilterFrequency = 1000.0f;
            Voice[i].Filter.fFilterQFactor = 1.0f;
            Voice[i].fPitchFactor = 1.0f;
            Voice[i].fGain = 1.0f;
            Voice[i].bEnable = false;
        }
        eInputType = 0;
        fDryLevel = 1.0f;
        fWetLevel = 1.0f;
        uWindowSize = 1024;
        bProcessLFE = false;
        bSyncDry = false;
    }

    AkHarmonizerVoiceParams Voice[AKHARMONIZER_NUMVOICES];
    AkUInt32 eInputType;  // id 0, default 0
    AkReal32 fDryLevel;   // id 3, linear gain (dB, -96..24), default 1
    AkReal32 fWetLevel;   // id 4, linear gain (dB, -96..24), default 1
    AkUInt32 uWindowSize; // id 5, default 1024
    bool bProcessLFE;     // id 1, default false
    bool bSyncDry;        // id 2, default false
};

class CAkHarmonizerFXParams : public AK::IAkPluginParam {
public:
    CAkHarmonizerFXParams();                                       // fn_7100950430
    CAkHarmonizerFXParams(const CAkHarmonizerFXParams& in_rCopy);  // fn_71009504D0
    virtual ~CAkHarmonizerFXParams();                              // fn_7100950490 (D1 = D2)

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    // Copies the parameters out (0x4A bytes; inferred SDK GetParams); the effect's Init calls it. Its code sits in
    // unit_7100950A30.
    void fn_7100950A30(AkHarmonizerFXParams* out_pParams);

    AK::AkFXParameterChangeHandler<AKHARMONIZER_NUM_PARAMS> m_paramChangeHandler;
    AkHarmonizerFXParams m_Params;
};

// AK_PLUGIN_NEW(allocator, CAkHarmonizerFXParams()): the factory the registration (plug-in id 138) holds.
AK::IAkPluginParam* CreateAkHarmonizerFXParams(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
