#ifndef PLUGINS_EFFECTS_AKMETER_AKMETERFX_H
#define PLUGINS_EFFECTS_AKMETER_AKMETERFX_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

class CAkMeterFXParams;
class CAkMeterManager;

// Wwise effect AkMeter (plug-in id 129): the in-place effect (vtable lbl_7100E53F10, 0x88 bytes: CreateAkMeterFX's
// Malloc size), from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkMeter/AkMeterFX.cpp". Its constructor
// (0x710096D670) and members sit in the AkMeterManager unit's range. Field names are roles from Init, Reset and
// Execute (not the original's).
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

    // The manager's list order: game parameter, then game object, then node. As the original tests it: the node
    // decides whenever the game objects are equal.
    bool operator<(const CAkMeterFX& in_rOther) const {
        return m_uGameParamID < in_rOther.m_uGameParamID ||
               (m_uGameParamID == in_rOther.m_uGameParamID && m_gameObjectID < in_rOther.m_gameObjectID) ||
               (m_gameObjectID == in_rOther.m_gameObjectID && m_uNodeID < in_rOther.m_uNodeID);
    }

    // How many values the hold memory keeps (Execute shifts the eight floats at 0x40).
    static const AkUInt32 HOLD_MEMORY_SIZE = 8;

    CAkMeterFX* pNextItem;                // 0x08: link of the meter manager's sorted list
    CAkMeterFXParams* m_pParams;          // 0x10
    AK::IAkEffectPluginContext* m_pCtx;   // 0x18
    AK::IAkPluginMemAlloc* m_pAllocator;  // 0x20
    CAkMeterManager* m_pMeterManager;     // 0x28: CAkMeterManager::Instance(allocator) from Init
    AkUInt32 m_uSampleRate;               // 0x30
    AkReal32 m_fHoldTime;                 // 0x34: hold time elapsed (Execute adds frames / rate)
    AkReal32 m_fValue;                    // 0x38: Reset sets it to the parameters' minimum
    AkReal32 m_fLastValue;                // 0x3C
    AkReal32 m_fHoldMemory[HOLD_MEMORY_SIZE];  // 0x40
    AkReal32 m_fReportedValue;            // 0x60: the minimum from Init; what the manager reports for an
                                          //       ambisonic meter
    AkUInt32 m_uGameParamID;              // 0x64: the manager's sort key, then game object and node
    AkUInt64 m_gameObjectID;              // 0x68: -1 unless the scope is the game object
    AkUInt32 m_uNodeID;                   // 0x70: the context's slot 13 (+0x68)
    AkUInt32 m_eMode;                     // 0x74: the parameters' mode (1 = the manager's dB average branch)
    bool m_bTerminated;                   // 0x78: Term with a manager defers the delete to the manager
    AkReal32 m_fLastGain;                 // 0x7C: 1.0, then the context's gain (slot +0x50)
    bool m_bFirstTime;                    // 0x80
    bool m_bIsAmbisonic;                  // 0x81: channel config type 3
};

// AK_PLUGIN_NEW(allocator, CAkMeterFX()): the effect factory the registration (plug-in id 129) holds.
AK::IAkPlugin* CreateAkMeterFX(AK::IAkPluginMemAlloc* in_pAllocator);

// The meter's global callback, held by its registration (+0x38): on AkGlobalCallbackLocation_Register it calls the
// global context's slot +0x48 with (effect, company 0, id 129, fn_710096EC10, 0xA0, NULL) and on _Term its slot +0x50
// with (fn_710096EC10, 0xA0): it (un)registers the meter manager's callback. In AkMeterManager's range; not static
// (the registration loads it through the GOT).
void fn_710096EBB0(AK::IAkGlobalPluginContext* in_pContext, AkGlobalCallbackLocation in_eLocation, void* in_pCookie);

#endif
