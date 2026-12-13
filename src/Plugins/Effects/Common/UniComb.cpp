// The AkGuitarDistortionFX registration (id 126; its factory reads "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkGuitarDistortion/AkGuitarDistortionFX.cpp"). The
// SDK places it in AkGuitarDistortionFX.cpp; the current split puts the start of this unit's range on it.
#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "Plugins/Effects/Common/UniComb.h"

#include "AK/Tools/NX/AkPlatformFuncs.h"

void UniComb::fn_710094BBB0(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (pfDelayLine) {
        in_pAllocator->Free(pfDelayLine);
        pfDelayLine = NULL;
        uDelayLineLength = 0;
    }
}

void UniComb::fn_710094BC00() {
    if (pfDelayLine) {
        AKPLATFORM::AkMemSet(pfDelayLine, 0, uDelayLineLength * sizeof(AkReal32));
    }
    uWritePos = 0;
}

AK_IMPLEMENT_PLUGIN_FACTORY(AkGuitarDistortionFX, AkPluginTypeEffect, AKCOMPANYID_AUDIOKINETIC, 126)
