#ifndef PLUGINS_EFFECTS_AKMETER_AKMETERMANAGER_H
#define PLUGINS_EFFECTS_AKMETER_AKMETERMANAGER_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/Tools/Common/AkLock.h"

class CAkMeterFX;

// The meter manager's global callback (registered by fn_710096EBB0 for locations 0xA0): runs Execute.
void fn_710096EC10(AK::IAkGlobalPluginContext* in_pContext, AkGlobalCallbackLocation in_eLocation, void* in_pCookie);

// Wwise effect AkMeter's manager, from "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkMeter/AkMeterManager.cpp"
// (the string Instance allocates with). One instance (0x48 bytes) shared by every meter: the meters register in a
// list sorted by game parameter, game object and node, and the global callback (fn_710096EC10) sets the game
// parameters from them each frame. The class name is the file's; field names are roles (not the original's).
class CAkMeterManager {
public:
    explicit CAkMeterManager(AK::IAkPluginMemAlloc* in_pAllocator);  // 0x710096EC30
    ~CAkMeterManager();                                               // 0x710096EC90

    // The single instance, created on first use with in_pAllocator; NULL when the allocation fails (0x710096F240).
    static CAkMeterManager* Instance(AK::IAkPluginMemAlloc* in_pAllocator);

    void Register(CAkMeterFX* in_pFX);    // 0x710096ECC0: sorted insert, under the lock
    void Unregister(CAkMeterFX* in_pFX);  // 0x710096EDA0
    void Execute();                       // 0x710096EE60: sets the game parameters, deletes terminated meters

    static CAkMeterManager* s_pInstance;  // lbl_71011CA220 (loaded through the GOT: not file-static)

    AK::IAkPluginMemAlloc* m_pAllocator;          // 0x00
    AK::IAkGlobalPluginContext* m_pGlobalContext;  // 0x08: set by the global callback before Execute
    // 0x10..0x27: the SDK's AkListBare with count and last policies (count, last, first).
    AkUInt32 m_uNumMeters;                // 0x10
    CAkMeterFX* m_pLast;                  // 0x18
    CAkMeterFX* m_pFirst;                 // 0x20
    CAkLock m_lock;                       // 0x28
};

#endif
