#ifndef PLUGINS_EFFECTS_AKFLANGER_AKFLANGERFX_H
#define PLUGINS_EFFECTS_AKFLANGER_AKFLANGERFX_H

#include "AK/Plugin/PluginServices/AkFXTailHandler.h"
#include "Plugins/Effects/AkFlanger/AkFlangerFXParams.h"
#include "Plugins/Effects/Common/UniComb.h"

// The flanger's modulator (16 bytes, allocated by Init from the effect's file at line 139): per-channel state block and
// its channel count. Init fn_710094A000 sets it up from the allocator, the global context, the channel count, the
// sample rate and the parameters' modulator block (waveform...phase mode); fn_710094A500 applies new parameters.
// Term frees the block and clears the count. The type and member names are not the original's.
struct AkFlangerLFO {
    AkFlangerLFO() : pChannels(NULL), uNumChannels(0) {}

    void Term(AK::IAkPluginMemAlloc* in_pAllocator) {
        if (pChannels) {
            in_pAllocator->Free(pChannels);
            pChannels = NULL;
        }
        uNumChannels = 0;
    }

    // Allocates the per-channel state ("../../Common\LFOMultiChannel.h" line 67: the SDK's multi-channel LFO template
    // is inferred) and sets it up from the parameters.
    AKRESULT fn_710094A000(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkGlobalPluginContext* in_pGlobalContext,
                           AkChannelConfig in_channelConfig, AkUInt32 in_uSampleRate,
                           const AkFlangerModParams& in_params);

    void* pChannels;
    AkUInt32 uNumChannels;
};

// What the effect keeps from Init and the parameters (0x18..0xB0 of the effect): zeroed by the constructor's body
// (its stores follow the tail handler's).
struct AkFlangerFXInfo {
    CAkFlangerFXParams* pParams;
    AK::IAkPluginMemAlloc* pAllocator;
    AK::IAkEffectPluginContext* pFXCtx;
    AkFlangerFXParams Params;      // Init copies the shared parameters here
    AkFlangerFXParams PrevParams;  // and here; Execute compares the two
};

// Wwise effect AkFlanger (plug-in id 125): the in-place effect (vtable lbl_7100E53BE0, 0xC0 bytes: the factory's
// Malloc size), from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkFlanger/AkFlangerFX.cpp". Named after the SDK
// convention, as CAkPeakLimiterFX. Slots: fn_7100949C30 (D1 = D2), fn_7100949C40 (D0), fn_710094A180 (Term),
// fn_710094B7A0 (Reset), fn_710094A280 (GetPluginInfo), fn_7100949C70 (Init), fn_710094A6A0 (Execute), fn_710094B810.
// Member names are roles (not the original's).
class CAkFlangerFX : public AK::IAkInPlaceEffectPlugin {
public:
    CAkFlangerFX();
    virtual ~CAkFlangerFX();

    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Reset();
    virtual AKRESULT GetPluginInfo(AkPluginInfo& out_rPluginInfo);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkEffectPluginContext* in_pEffectPluginContext,
                          AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat);
    virtual void Execute(AkAudioBuffer* io_pBuffer);
    virtual AKRESULT fn_710094B810();  // slot after Execute, returns 45 (AK_DataReady); inferred TimeSkip

    // Allocates one UniComb per processed channel (Malloc at line 104) and sets them up; Init and fn_710094A2C0
    // call it.
    AKRESULT fn_7100949E80(AkChannelConfig in_channelConfig);
    // Execute's re-setup when the parameters changed (fn_710094A2C0): rebuilds the modulator when it was switched on or
    // off or the processed channel count changed, and the combs when the delay time or channel count changed.
    AKRESULT fn_710094A2C0(AkAudioBuffer* io_pBuffer);
    // Init's modulator setup, inlined (the channel count is tested on the by-value config); the name is a role.
    AKRESULT InitLFO(AkChannelConfig in_channelConfig);

    UniComb* m_pUniCombs;              // 0x08: one per processed channel
    AkFlangerLFO* m_pLFO;              // 0x10: only when the parameters enable the modulator
    AkFlangerFXInfo m_FXInfo;          // 0x18
    AkFXTailHandler m_FXTailHandler;   // 0xB0
    AkUInt32 m_uNumProcessedChannels;  // 0xB8: channels less LFE / center unless processed
    AkUInt32 m_uSampleRate;            // 0xBC
};

// AK_PLUGIN_NEW(allocator, CAkFlangerFX()): the effect factory the registration (plug-in id 125) holds.
AK::IAkPlugin* CreateAkFlangerFX(AK::IAkPluginMemAlloc* in_pAllocator);

#endif
