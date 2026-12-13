#ifndef PLUGINS_EFFECTS_AKFDNREVERB_AKFDNREVERBFX_H
#define PLUGINS_EFFECTS_AKFDNREVERB_AKFDNREVERBFX_H

#include <arm_neon.h>

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "Plugins/Effects/AkFDNReverb/AkFDNReverbFXParams.h"

// Wwise effect AkFDNReverb (plug-in id 115): the in-place effect (vtable lbl_7100E53DD8, 0x270 bytes:
// CreateAkFDNReverbFX's Malloc size), from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFDNReverb/AkFDNReverbFX.cpp".
// Named after the SDK convention, as CAkMeterFX. Its constructor (fn_71009611A0) and members follow the factory in
// this unit's range; the table's slots are fn_7100961250 (D1), fn_7100961260 (D0), fn_7100961830 (Term),
// fn_7100961920 (Reset), fn_71009619D0 (GetPluginInfo), fn_7100961290 (Init), fn_7100961A00 (Execute) and a last
// slot fn_71009691C0 that returns 45 (the SDK's TimeSkip, inferred). Member names are roles (not the original's); the
// rest of the layout is not recovered yet.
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
    virtual AKRESULT fn_71009691C0();  // slot after Execute, returns 45 (AK_DataReady); inferred TimeSkip

    AkUInt8 pad_8[0x10];
    CAkFDNReverbFXParams* m_pParams;       // 0x018: Init's parameters
    AK::IAkPluginMemAlloc* m_pAllocator;   // 0x020: Init's allocator; Term frees the buffers below with it
    AkUInt8 pad_28[0x8];
    AkReal32* m_pBuffer;                   // 0x030: Reset clears m_uBufferLength floats
    AkUInt8 pad_38[0x10];
    AkUInt32 m_uBufferLength;              // 0x048
    AkUInt8 pad_4C[0x8];
    AkUInt32 m_uBufferPos;                 // 0x054: Reset rewinds it
    AkUInt32 m_uDelayLengths[4][4];        // 0x058: per group of four delays; the last is the group's longest
    AkUInt8 pad_98[0x80];
    void* m_pDelayLines[4];                // 0x118: per group, four interleaved floats per frame of its longest delay
    AkUInt8 pad_138[0xC8];
    float32x4_t m_vFilterMem[4];           // 0x200: per group, cleared by Reset
    AkReal32 m_fDCxn1;                     // 0x240: Init's 10 Hz DC filter (coefficient 1 - 20 pi / rate at 0x248)
    AkReal32 m_fDCyn1;                     // 0x244
    AkUInt8 pad_248[0x28];
};

// The qsort comparison of two 32-bit values (the next one's minus the first one's order). Placeholder.
int fn_71009691B0(const void* in_pA, const void* in_pB);

// AK_PLUGIN_NEW(allocator, CAkFDNReverbFX()): the effect factory the registration (plug-in id 115) holds.
AK::IAkPlugin* CreateAkFDNReverbFX(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
