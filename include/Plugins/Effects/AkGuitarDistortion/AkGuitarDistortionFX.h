#ifndef PLUGINS_EFFECTS_AKGUITARDISTORTION_AKGUITARDISTORTIONFX_H
#define PLUGINS_EFFECTS_AKGUITARDISTORTION_AKGUITARDISTORTIONFX_H

#include "Plugins/Common/AkMultiBandEQ.h"
#include "Plugins/Effects/AkGuitarDistortion/AkGuitarDistortionFXParams.h"

// Wwise effect AkGuitarDistortion (plug-in id 126): the in-place effect (vtable lbl_7100E53C88, 0x118 bytes: the
// factory's Malloc size), from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkGuitarDistortion/AkGuitarDistortionFX.cpp".
// Named after the SDK convention, as CAkPeakLimiterFX. Slots: fn_710094D310 (D1 = D2), fn_710094D320 (D0),
// fn_710094D6F0 (Term), fn_710094D780 (Reset), fn_710094D7F0 (GetPluginInfo), fn_710094D360 (Init),
// fn_710094D820 (Execute), fn_710094DC50. Member names are roles from Init, Term, Reset (not the original's).
class CAkGuitarDistortionFX : public AK::IAkInPlaceEffectPlugin {
public:
    CAkGuitarDistortionFX();
    virtual ~CAkGuitarDistortionFX();

    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Reset();
    virtual AKRESULT GetPluginInfo(AkPluginInfo& out_rPluginInfo);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkEffectPluginContext* in_pEffectPluginContext,
                          AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat);
    virtual void Execute(AkAudioBuffer* io_pBuffer);
    virtual AKRESULT fn_710094DC50();  // slot after Execute, returns 45 (AK_DataReady); inferred TimeSkip

    // Sets the coefficients and the on/off state of every pre- and post-EQ band whose parameters changed.
    void fn_710094D530(const AkGuitarDistortionFXParams& in_rParams);

    CAkGuitarDistortionFXParams* m_pSharedParams;  // 0x08
    AK::IAkPluginMemAlloc* m_pAllocator;           // 0x10
    AkDCBlocker* m_pDCBlockers;                    // 0x18: one per channel
    AkMultiBandEQ m_PreEQ;                         // 0x20
    AkMultiBandEQ m_PostEQ;                        // 0x30
    AkDistortionShaper m_Distortion;               // 0x40
    AkDistortionRectifier m_Rectifier;             // 0x5C
    AkGuitarDistortionFXParams m_Params;           // 0x70: Init copies the shared parameters here
    AkUInt32 m_uNumChannels;                       // 0x104
    AkUInt32 m_uSampleRate;                        // 0x108
    AkReal32 m_fCurrentGain;                       // 0x10C: the parameters' output level
    AkReal32 m_fCurrentWetDry;                     // 0x110
};

// AK_PLUGIN_NEW(allocator, CAkGuitarDistortionFX()): the effect factory the registration (plug-in id 126) holds.
AK::IAkPlugin* CreateAkGuitarDistortionFX(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
