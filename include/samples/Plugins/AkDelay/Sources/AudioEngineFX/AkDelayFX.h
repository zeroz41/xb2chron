#ifndef SAMPLES_PLUGINS_AKDELAY_SOURCES_AUDIOENGINEFX_AKDELAYFX_H
#define SAMPLES_PLUGINS_AKDELAY_SOURCES_AUDIOENGINEFX_AKDELAYFX_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "samples/Plugins/AkDelay/Sources/AudioEngineFX/AkDelayFXParams.h"
#include "unit_71009487C0.h"

// Wwise SDK sample effect AkDelay (plug-in id 106, the registration _GLOBAL__sub_I_AkDelayFX.cpp): the in-place effect
// (vtable lbl_7100E53AF0, 0x60 bytes: CreateAkDelayFX's Malloc size), from
// "D:/wwise/SDK/samples/Plugins/AkDelay/Sources/AudioEngineFX/AkDelayFX.cpp", which also holds both factories. Its
// constructor (fn_71009484A0) builds the DSP state at 8 (fn_71009487C0) and clears 0x50/0x58: Init
// (fn_7100948530) stores the parameters and the allocator there.
class CAkDelayFX : public AK::IAkInPlaceEffectPlugin {
public:
    CAkDelayFX();
    virtual ~CAkDelayFX();

    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Reset();
    virtual AKRESULT GetPluginInfo(AkPluginInfo& out_rPluginInfo);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkEffectPluginContext* in_pEffectPluginContext,
                          AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat);
    virtual void Execute(AkAudioBuffer* io_pBuffer);
    // Slot after Execute, returns 45 (AK_DataReady); inferred TimeSkip. Defined in the class: emitted after the
    // IAkPlugin media-relocation defaults, as in the original.
    virtual AKRESULT fn_7100948750() { return AK_DataReady; }

private:
    TUnk_9487C0 m_FXState;             // 0x08: inferred SDK CAkDelayFXDSP
    CAkDelayFXParams* m_pParams;       // 0x50
    AK::IAkPluginMemAlloc* m_pAllocator;  // 0x58
};

// AK_PLUGIN_NEW(allocator, CAkDelayFX()): the effect factory the registration (plug-in id 106) holds.
AK::IAkPlugin* CreateAkDelayFX(AK::IAkPluginMemAlloc* in_pAllocator);
// AK_PLUGIN_NEW(allocator, CAkDelayFXParams()): its parameter factory (same file).
AK::IAkPluginParam* CreateAkDelayFXParams(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
