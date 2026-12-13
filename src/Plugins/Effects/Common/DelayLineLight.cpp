// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/Common/DelayLineLight.cpp".
#include "Plugins/Effects/Common/DelayLineLight.h"

#include "AK/Tools/NX/AkPlatformFuncs.h"

AKRESULT DelayLineLight::fn_710095E9E0(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uDelayLineLength) {
    uDelayLineLength = in_uDelayLineLength & ~3;
    if (uDelayLineLength) {
        pfDelay = (AkReal32*)in_pAllocator->Malloc(
            uDelayLineLength * sizeof(AkReal32), "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/Common/DelayLineLight.cpp",
            27);
        if (!pfDelay)
            return AK_InsufficientMemory;
    }
    uCurOffset = 0;
    return AK_Success;
}

void DelayLineLight::fn_710095EA50(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (pfDelay) {
        in_pAllocator->Free(pfDelay);
        pfDelay = NULL;
    }
    uDelayLineLength = 0;
}

void DelayLineLight::fn_710095EAA0() {
    if (pfDelay)
        AKPLATFORM::AkMemSet(pfDelay, 0, uDelayLineLength * sizeof(AkReal32));
    uCurOffset = 0;
}
