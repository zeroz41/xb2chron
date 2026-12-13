#ifndef PLUGINS_EFFECTS_AKROOMVERB_AKROOMVERBFX_H
#define PLUGINS_EFFECTS_AKROOMVERB_AKROOMVERBFX_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "Plugins/Effects/AkRoomVerb/AkRoomVerbFXParams.h"

// Wwise effect AkRoomVerb (plug-in id 118): the in-place effect (vtable lbl_7100E574A8, 0x200 bytes: the factory's
// Malloc size), from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkRoomVerb/AkRoomVerbFX.cpp" (the factory's
// AK_PLUGIN_NEW at line 54). Named after the SDK convention, as CAkFDNReverbFX. Slots: fn_71009BECE0 (D1 = D2),
// fn_71009BECF0 (D0), fn_71009C0020 (Term), fn_71009C0200 (Reset), fn_71009C0360 (GetPluginInfo), fn_71009BED20
// (Init), fn_71009C0EE0 (Execute), fn_71009C5F00. The constructor is fn_71009BEC20 (out of line, called by the
// factory). The members are not recovered yet.
class CAkRoomVerbFX : public AK::IAkInPlaceEffectPlugin {
public:
    CAkRoomVerbFX();
    virtual ~CAkRoomVerbFX();

    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Reset();
    virtual AKRESULT GetPluginInfo(AkPluginInfo& out_rPluginInfo);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkEffectPluginContext* in_pEffectPluginContext,
                          AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat);
    virtual void Execute(AkAudioBuffer* io_pBuffer);
    virtual AKRESULT fn_71009C5F00();  // slot after Execute, returns 45 (AK_DataReady); inferred TimeSkip

private:
    AkUInt8 pad_8[0x1F8];
};

// AK_PLUGIN_NEW(allocator, CAkRoomVerbFX()): the effect factory the registration (plug-in id 118) holds.
AK::IAkPlugin* CreateAkRoomVerbFX(AK::IAkPluginMemAlloc* in_pAllocator);

// The qsort comparison of two floats (-1, 0, 1 by the sign of the difference). Placeholder.
int fn_71009C5F10(const void* in_pA, const void* in_pB);

#endif
