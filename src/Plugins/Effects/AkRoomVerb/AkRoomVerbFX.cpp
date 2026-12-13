#include "Plugins/Effects/AkRoomVerb/AkRoomVerbFX.h"

AK::IAkPlugin* CreateAkRoomVerbFX(AK::IAkPluginMemAlloc* in_pAllocator) {
    return new (in_pAllocator, "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkRoomVerb/AkRoomVerbFX.cpp", 54)
        CAkRoomVerbFX();
}

CAkRoomVerbFX::~CAkRoomVerbFX() {}

AKRESULT CAkRoomVerbFX::GetPluginInfo(AkPluginInfo& out_rPluginInfo) {
    out_rPluginInfo.eType = AkPluginTypeEffect;
    out_rPluginInfo.bIsInPlace = true;
    out_rPluginInfo.bCanRunOnObjectConfig = false;
    out_rPluginInfo.uBuildVersion = AK_WWISESDK_VERSION_COMBINED;
    return AK_Success;
}

AKRESULT CAkRoomVerbFX::fn_71009C5F00() { return AK_DataReady; }

int fn_71009C5F10(const void* in_pA, const void* in_pB) {
    AkReal32 fDiff = *static_cast<const AkReal32*>(in_pA) - *static_cast<const AkReal32*>(in_pB);
    if (fDiff < 0.0f)
        return -1;
    if (fDiff > 0.0f)
        return 1;
    return 0;
}
