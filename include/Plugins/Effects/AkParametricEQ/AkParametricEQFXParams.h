#ifndef PLUGINS_EFFECTS_AKPARAMETRICEQ_AKPARAMETRICEQFXPARAMS_H
#define PLUGINS_EFFECTS_AKPARAMETRICEQ_AKPARAMETRICEQFXPARAMS_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise effect AkParametricEQ (plug-in id 105, effect type 3): parameters (vtable lbl_7100E57318, 0x50 bytes), from
// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkParametricEQ/AkParametricEQFXParams.cpp". Class and factory are
// named after the SDK convention (CAk<plug-in>FXParams, Create<plug-in>Params; the slot shape and the id match the
// public SDK's Parametric EQ); field names are roles from SetParam's ids (band = id / 5, ids 15 and 16 global).

static const AkUInt32 AK_PARAMETRICEQ_NUMBANDS = 3;

struct AkParametricEQBandParams {
    AkInt32 eFilterType;  // param band*5 + 0 (a float in SetParam); defaults 4, 6, 5
    AkReal32 fGain;       // param band*5 + 1, dB, clamped -24..24
    AkReal32 fFrequency;  // param band*5 + 2, Hz; defaults 120, 2000, 5000
    AkReal32 fQFactor;    // param band*5 + 3, default 5
    bool bOnOff;          // param band*5 + 4 (a float, non-zero = on)
};

struct AkParametricEQFXParams {
    AkParametricEQBandParams Band[AK_PARAMETRICEQ_NUMBANDS];
    AkReal32 fOutputLevel;  // param 15, dB, clamped -24..24
    bool bProcessLFE;       // param 16
};

class CAkParametricEQFXParams : public AK::IAkPluginParam {
public:
    CAkParametricEQFXParams();                                         // fn_71009B8E30
    CAkParametricEQFXParams(const CAkParametricEQFXParams& in_rCopy);  // fn_71009B8EA0
    virtual ~CAkParametricEQFXParams();                                // fn_71009B8E60 (D1 = D2)

    virtual AKRESULT SetParam(AkPluginParamID in_paramID, const void* in_pValue, AkUInt32 in_uParamSize);
    virtual AK::IAkPluginParam* Clone(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);
    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT SetParamsBlock(const void* in_pParamsBlock, AkUInt32 in_ulBlockSize);

    AkParametricEQFXParams m_Params;
    bool m_bBandHasChanged[AK_PARAMETRICEQ_NUMBANDS];  // per band, set by SetParam's band ids
};

// AK_PLUGIN_NEW(allocator, CAkParametricEQFXParams()): the factory the registration (plug-in id 105) holds.
AK::IAkPluginParam* CreateAkParametricEQFXParams(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
