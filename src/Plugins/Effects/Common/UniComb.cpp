// The AkGuitarDistortionFX registration (id 126; its factory reads "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkGuitarDistortion/AkGuitarDistortionFX.cpp"). The
// SDK places it in AkGuitarDistortionFX.cpp; the current split puts the start of this unit's range on it.
#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "Plugins/Effects/Common/UniComb.h"

#include "AK/Tools/NX/AkPlatformFuncs.h"

AKRESULT UniComb::fn_710094BA90(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uDelayLength,
                                 AkUInt32 in_uMaxBufferLength, AkReal32 in_fFbackGain, AkReal32 in_fFfwdGain,
                                 AkReal32 in_fDryGain, AkReal32 in_fModDepth) {
    if (in_uDelayLength < 8)
        in_uDelayLength = 8;
    uDelayLength = (in_uDelayLength + 3) & ~3;
    fn_710094BB60(in_fFbackGain, in_fFfwdGain, in_fDryGain, in_fModDepth);
    fPrevFbackGain = in_fFbackGain;
    fPrevFfwdGain = in_fFfwdGain;
    fPrevDryGain = in_fDryGain;
    uDelayLineLength = 2 * uDelayLength + 1024;
    pfDelayLine = (AkReal32*)in_pAllocator->Malloc(uDelayLineLength * sizeof(AkReal32),
                                                   "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/Common/UniComb.cpp", 47);
    if (!pfDelayLine)
        return AK_InsufficientMemory;
    uWritePos = 0;
    return AK_Success;
}

void UniComb::fn_710094BB60(AkReal32 in_fFbackGain, AkReal32 in_fFfwdGain, AkReal32 in_fDryGain, AkReal32 in_fModDepth) {
    fFbackGain = in_fFbackGain;
    fFfwdGain = in_fFfwdGain;
    fDryGain = in_fDryGain;
    AkUInt32 uModDepth = (AkUInt32)(uDelayLength * in_fModDepth);
    AkUInt32 uModDepthAligned = uModDepth & ~3;
    // The original's range check is on the 32-bit byte size of a delay line that long.
    if ((2 * uModDepth + 1024) * 4 >= 102400)
        uModDepthAligned = 0x3000;
    if (uModDepthAligned >= uDelayLength)
        uModDepthAligned -= 4;
    uModDepthFrames = uModDepthAligned;
}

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
