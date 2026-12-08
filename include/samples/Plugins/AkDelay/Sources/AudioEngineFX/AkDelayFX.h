#ifndef SAMPLES_PLUGINS_AKDELAY_SOURCES_AUDIOENGINEFX_AKDELAYFX_H
#define SAMPLES_PLUGINS_AKDELAY_SOURCES_AUDIOENGINEFX_AKDELAYFX_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise SDK sample effect AkDelay (plug-in id 106, the registration _GLOBAL__sub_I_AkDelayFX.cpp): the in-place effect
// (vtable lbl_7100E53AF0, 0x60 bytes: CreateAkDelayFX's Malloc size), from
// "D:/wwise/SDK/samples/Plugins/AkDelay/Sources/AudioEngineFX/AkDelayFX.cpp", which also holds both factories. Its
// constructor (fn_71009484A0) builds a member object at 8 (fn_71009487C0) and clears 0x50/0x58; unknown members are
// pad_ ranges.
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

private:
    AkUInt8 pad_8[0x48];    // member object built by fn_71009487C0
    AkUInt8 pad_50[0x10];   // two pointer-sized words cleared by the constructor
};

// AK_PLUGIN_NEW(allocator, CAkDelayFX()): the effect factory the registration (plug-in id 106) holds.
AK::IAkPlugin* CreateAkDelayFX(AK::IAkPluginMemAlloc* in_pAllocator);
// AK_PLUGIN_NEW(allocator, CAkDelayFXParams()): its parameter factory (same file).
AK::IAkPluginParam* CreateAkDelayFXParams(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
