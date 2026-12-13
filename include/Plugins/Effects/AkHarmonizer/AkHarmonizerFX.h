#ifndef PLUGINS_EFFECTS_AKHARMONIZER_AKHARMONIZERFX_H
#define PLUGINS_EFFECTS_AKHARMONIZER_AKHARMONIZERFX_H

#include "AK/Plugin/PluginServices/AkFXTailHandler.h"
#include "Plugins/Common/AkMultiBandEQ.h"
#include "Plugins/Common/AkPhaseVocoderClassic.h"
#include "Plugins/Effects/AkHarmonizer/AkHarmonizerFXParams.h"
#include "Plugins/Effects/Common/DelayLineLight.h"

// Wwise effect AkHarmonizer (plug-in id 138): the in-place effect (vtable lbl_7100E53D30, 0x1B8 bytes: the factory's
// Malloc size), from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkHarmonizer/AkHarmonizerFX.cpp". Named after
// the SDK convention, as CAkPeakLimiterFX. Slots: fn_7100950BC0 (D1 = D2), fn_7100950C00 (D0), fn_7100951260 (Term),
// fn_7100951320 (Reset), fn_71009513E0 (GetPluginInfo), fn_7100950C40 (Init), fn_7100951420 (Execute), fn_7100951B40.
// Layout read from the constructor fn_7100950AD0 and Init: 0x18 and 0x68 the two voices' phase vocoders
// (AkPhaseVocoderClassic, set up by fn_710095ED20 from fn_7100951080).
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

    // Sets m_ProcessedConfig from the input configuration, the input type and bProcessLFE.
    void fn_7100950EB0(AkChannelConfig in_channelConfig);
    // Sets up the enabled voices (phase vocoder fn_710095ED20, filter) with in_uArg passed on to the vocoder.
    AKRESULT fn_7100951080(AkUInt32 in_uArg);
    // Frees each voice's filter memory and coefficients, then terminates its phase vocoder (Term calls it).
    void fn_71009511A0();

    CAkHarmonizerFXParams* m_pSharedParams;  // 0x08
    AK::IAkPluginMemAlloc* m_pAllocator;     // 0x10
    AkPhaseVocoderClassic m_PhaseVocoders[AKHARMONIZER_NUMVOICES];  // 0x18
    AkMultiBandEQBand m_VoiceFilters[AKHARMONIZER_NUMVOICES];  // 0xB8
    DelayLineLight* m_pDryDelays;            // 0xF8: one per channel (the dry path's delay when bSyncDry)
    AkHarmonizerFXParams m_Params;           // 0x100: Init copies the shared parameters here
    AkHarmonizerFXParams m_PrevParams;       // 0x14C
    AkFXTailHandler m_FXTailHandler;         // 0x198
    AkChannelConfig m_ProcessedConfig;       // 0x1A0: set by fn_7100950EB0
    AkUInt32 m_uNumChannels;                 // 0x1A4
    AkUInt32 m_uSampleRate;                  // 0x1A8
    bool m_bProcessedInInput;                // 0x1AC: a voice is enabled and the processed channels are in the input
    AkUInt32 m_uVocoderArg;                  // 0x1B0: fn_7100951080's argument; Init zeroes it
};

// AK_PLUGIN_NEW(allocator, CAkHarmonizerFX()): the effect factory the registration (plug-in id 138) holds.
AK::IAkPlugin* CreateAkHarmonizerFX(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
