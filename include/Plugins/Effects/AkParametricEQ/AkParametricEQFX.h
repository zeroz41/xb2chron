#ifndef PLUGINS_EFFECTS_AKPARAMETRICEQ_AKPARAMETRICEQFX_H
#define PLUGINS_EFFECTS_AKPARAMETRICEQ_AKPARAMETRICEQFX_H

#include "Plugins/Effects/AkParametricEQ/AkParametricEQFXParams.h"

// Per-channel (or per-audio-object) filter memory of the parametric EQ, handed by address to a plug-in service that
// allocates and frees it (Init/Term). Layout from the effect's constructor, Reset (clears count * 0x30 bytes at the
// state block: three bands of four floats per channel) and Execute; the type and member names are not the original's.
struct AkParametricEQFilterMemory {
    AkParametricEQFilterMemory() : uMemoryId(28) { pKeys = NULL; pUsed = NULL; pStates = NULL; uCount = 0; uCapacity = 0; }

    void* pKeys;          // looked up by key when the input carries audio objects
    AkUInt8* pUsed;       // per slot: 1 = in use
    AkReal32* pStates;    // 0x30 bytes per slot (three bands x four floats)
    AkUInt32 uCount;
    AkUInt32 uCapacity;
    AkUInt32 uReserved;   // not written by the constructor
    AkUInt32 uMemoryId;   // 28 from the constructor
};

// One band's biquad coefficients (five floats; the coefficient computation writes them at 0x50 + band * 0x14).
struct AkParametricEQBandCoefs {
    AkReal32 fB0;
    AkReal32 fB1;
    AkReal32 fB2;
    AkReal32 fA1;
    AkReal32 fA2;
};

// Wwise effect AkParametricEQ (plug-in id 105): the in-place effect (vtable lbl_7100E57360, 0x90 bytes: the factory's
// Malloc size), from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkParametricEQ/AkParametricEQFX.cpp". Member
// names are roles (Init stores the allocator, the parameters and the sample rate; Execute tests the band flags).
class CAkParametricEQFX : public AK::IAkInPlaceEffectPlugin {
public:
    CAkParametricEQFX();
    virtual ~CAkParametricEQFX();

    virtual AKRESULT Term(AK::IAkPluginMemAlloc* in_pAllocator);
    virtual AKRESULT Reset();
    virtual AKRESULT GetPluginInfo(AkPluginInfo& out_rPluginInfo);
    virtual AKRESULT Init(AK::IAkPluginMemAlloc* in_pAllocator, AK::IAkEffectPluginContext* in_pEffectPluginContext,
                          AK::IAkPluginParam* in_pParams, AkAudioFormat& io_rFormat);
    virtual void Execute(AkAudioBuffer* io_pBuffer);

private:
    CAkParametricEQFXParams* m_pSharedParams;
    AK::IAkPluginMemAlloc* m_pAllocator;
    AkReal32 m_fSampleRate;
    AkReal32 m_fCurrentGain;  // linear output level (1 from the constructor, Init converts the dB parameter)
    bool m_bBandWasOn[AK_PARAMETRICEQ_NUMBANDS];  // Execute clears a band's memory when it turns on
    AkParametricEQFilterMemory m_FilterMemory;
    AkParametricEQBandCoefs m_Coefs[AK_PARAMETRICEQ_NUMBANDS];
};

#endif
