#ifndef PLUGINS_EFFECTS_AKROOMVERB_AKROOMVERBFX_H
#define PLUGINS_EFFECTS_AKROOMVERB_AKROOMVERBFX_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "Plugins/Effects/AkRoomVerb/AkRoomVerbFXParams.h"
#include "Plugins/Effects/Common/AllpassFilter.h"
#include "Plugins/Effects/Common/DelayLine.h"

// Wwise effect AkRoomVerb (plug-in id 118): the in-place effect (vtable lbl_7100E574A8, 0x200 bytes: the factory's
// Malloc size), from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkRoomVerb/AkRoomVerbFX.cpp" (the factory's
// AK_PLUGIN_NEW at line 54). Named after the SDK convention, as CAkFDNReverbFX. Slots: fn_71009BECE0 (D1 = D2),
// fn_71009BECF0 (D0), fn_71009C0020 (Term), fn_71009C0200 (Reset), fn_71009C0360 (GetPluginInfo), fn_71009BED20
// (Init), fn_71009C0EE0 (Execute), fn_71009C5F00. The constructor is fn_71009BEC20 (out of line, called by the
// factory). Members from the constructor, Term and Reset; their names are roles (not the original's).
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

    // A reverb unit (0xA8 bytes): a four-line group and its input delay (Term/Reset in that order).
    struct ReverbUnit {
        TUnk_9C7A40 fdn;        // +0x0
        DelayLine inputDelay;   // +0x90
    };
    // A tone-control filter (0xA0 bytes); Reset clears its first 16 bytes (the memories).
    struct ToneFilter {
        AkReal32 fMem[4];       // +0x0
        AkUInt8 pad_10[0x90];
    };
    // A one-pole filter memory pair and its coefficient (Reset clears the memories).
    struct FilterState {
        AkReal32 fMem[2];
        AkReal32 fCoef;
    };

    AllpassFilter m_allpassFilters[4];      // 0x008
    AllpassFilter* m_pDiffusionFilters;     // 0x068: m_uNumDiffusionFilters of them
    FilterState m_filterStates[6];          // 0x070
    DelayLine m_delayLines[4];              // 0x0B8
    AkUInt32 m_uState;                      // 0x118: -1 from the constructor (role unproven)
    AkUInt32 m_uStateCount;                 // 0x11C: 0 from the constructor (role unproven)
    AkUInt32 m_uReverbDelayFrames;          // 0x120: Init: (unit delay + spread) * rate
    AkUInt8 pad_124[0x4];
    AkUInt32 m_uNumReverbUnits;             // 0x128
    AkUInt32 m_uNumDiffusionFilters;        // 0x12C
    AkUInt32 m_uSampleRate;                 // 0x130
    AkUInt8 m_uNumToneFilters;              // 0x134
    AkUInt8 pad_135[0x3];
    AkUInt8 m_uUseBlock;                    // 0x138: m_pBlock is only termed when set (Term tests the byte with cbz; role unproven)
    AkUInt8 pad_139[0x7];
    ReverbUnit* m_pReverbUnits;             // 0x140
    ToneFilter* m_pToneFilters;             // 0x148
    TUnk_9C7090* m_pBlock;                  // 0x150: allocated by Init (0x320 bytes)
    CAkRoomVerbFXParams* m_pParams;         // 0x158
    AkUInt8 pad_160[0xA0];
};

// AK_PLUGIN_NEW(allocator, CAkRoomVerbFX()): the effect factory the registration (plug-in id 118) holds.
AK::IAkPlugin* CreateAkRoomVerbFX(AK::IAkPluginMemAlloc* in_pAllocator);

// The qsort comparison of two floats (-1, 0, 1 by the sign of the difference). Placeholder.
int fn_71009C5F10(const void* in_pA, const void* in_pB);

#endif
