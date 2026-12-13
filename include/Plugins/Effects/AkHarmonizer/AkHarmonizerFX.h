#ifndef PLUGINS_EFFECTS_AKHARMONIZER_AKHARMONIZERFX_H
#define PLUGINS_EFFECTS_AKHARMONIZER_AKHARMONIZERFX_H

#include "Plugins/Effects/AkHarmonizer/AkHarmonizerFXParams.h"

// Wwise effect AkHarmonizer (plug-in id 138): the in-place effect (vtable lbl_7100E53D30, 0x1B8 bytes: the factory's
// Malloc size), from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkHarmonizer/AkHarmonizerFX.cpp". Named after
// the SDK convention, as CAkPeakLimiterFX. Slots: fn_7100950BC0 (D1 = D2), fn_7100950C00 (D0), fn_7100951260 (Term),
// fn_7100951320 (Reset), fn_71009513E0 (GetPluginInfo), fn_7100950C40 (Init), fn_7100951420 (Execute), fn_7100951B40.
// Layout read from the constructor fn_7100950AD0 (not declared as members yet): 0x10 allocator, 0x18 and 0x68 two
// 0x50-byte voice processors (sub-object constructor fn_7100951B50 / destructor fn_7100951B70, the phase vocoder
// unit's first functions), 0xB8 / 0xD8 two voice filters (memory + coefficients, as AkMultiBandEQBand), 0xF8
// per-channel state (0x18 bytes each, count at 0x1A4), 0x100 / 0x14C AkHarmonizerFXParams copies (current, previous),
// 0x198 AkFXTailHandler.
class CAkHarmonizerFX : public AK::IAkInPlaceEffectPlugin {
public:
    CAkHarmonizerFX();
    virtual ~CAkHarmonizerFX();

    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Reset();
    virtual AKRESULT GetPluginInfo(AkPluginInfo& out_rPluginInfo);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkEffectPluginContext* in_pEffectPluginContext,
                          AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat);
    virtual void Execute(AkAudioBuffer* io_pBuffer);
    virtual AKRESULT fn_7100951B40();  // slot after Execute, returns 45 (AK_DataReady); inferred TimeSkip

private:
    AkUInt8 pad_8[0x1B0];
};

// AK_PLUGIN_NEW(allocator, CAkHarmonizerFX()): the effect factory the registration (plug-in id 138) holds.
AK::IAkPlugin* CreateAkHarmonizerFX(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
