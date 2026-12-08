#ifndef PLUGINS_EFFECTS_AKMETER_AKMETERFX_H
#define PLUGINS_EFFECTS_AKMETER_AKMETERFX_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise effect AkMeter (plug-in id 129): the in-place effect (vtable lbl_7100E53F10, 0x88 bytes: CreateAkMeterFX's
// Malloc size), from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkMeter/AkMeterFX.cpp". Its constructor
// (fn_710096D670) and members sit in the AkMeterManager unit's range. Unknown members are pad_ ranges; what the
// constructor sets is noted on them.
class CAkMeterFX : public AK::IAkInPlaceEffectPlugin {
public:
    CAkMeterFX();
    virtual ~CAkMeterFX();

    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Reset();
    virtual AKRESULT GetPluginInfo(AkPluginInfo& out_rPluginInfo);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkEffectPluginContext* in_pEffectPluginContext,
                          AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat);
    virtual void Execute(AkAudioBuffer* io_pBuffer);

private:
    AkUInt8 pad_8[0x8];
    AkUInt8 pad_10[0x20];   // zeroed by the constructor (four pointer-sized words)
    AkUInt8 pad_30[0x48];
    AkUInt8 pad_78[0x4];    // byte at 0x78 cleared by the constructor
    AkUInt8 pad_7C[0x4];    // float 1.0 from the constructor
    AkUInt8 pad_80[0x8];    // 16-bit 1 at 0x80 from the constructor
};

// AK_PLUGIN_NEW(allocator, CAkMeterFX()): the effect factory the registration (plug-in id 129) holds.
AK::IAkPlugin* CreateAkMeterFX(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
