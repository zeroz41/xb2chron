#ifndef PLUGINS_EFFECTS_AKFDNREVERB_AKFDNREVERBFX_H
#define PLUGINS_EFFECTS_AKFDNREVERB_AKFDNREVERBFX_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise effect AkFDNReverb (plug-in id 115): the in-place effect (vtable lbl_7100E53DD8, 0x270 bytes:
// CreateAkFDNReverbFX's Malloc size), from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFDNReverb/AkFDNReverbFX.cpp".
// Named after the SDK convention, as CAkMeterFX. Its constructor (fn_71009611A0) and members follow the factory in
// this unit's range; the table's slots are fn_7100961250 (D1), fn_7100961260 (D0), fn_7100961830 (Term),
// fn_7100961920 (Reset), fn_71009619D0 (GetPluginInfo), fn_7100961290 (Init), fn_7100961A00 (Execute) and a last
// slot fn_71009691C0 that returns 45 (the SDK's TimeSkip, inferred; not declared). The members are not recovered.
class CAkFDNReverbFX : public AK::IAkInPlaceEffectPlugin {
public:
    CAkFDNReverbFX();
    virtual ~CAkFDNReverbFX();

    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Reset();
    virtual AKRESULT GetPluginInfo(AkPluginInfo& out_rPluginInfo);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkEffectPluginContext* in_pEffectPluginContext,
                          AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat);
    virtual void Execute(AkAudioBuffer* io_pBuffer);

private:
    AkUInt8 pad_8[0x268];
};

// AK_PLUGIN_NEW(allocator, CAkFDNReverbFX()): the effect factory the registration (plug-in id 115) holds.
AK::IAkPlugin* CreateAkFDNReverbFX(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
