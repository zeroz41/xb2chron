// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/Common/DelayLine.cpp".
#include "Plugins/Effects/Common/DelayLine.h"

AKRESULT DelayLine::fn_71009C67E0(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uDelayLineLength) {
    uDelayLineLength = in_uDelayLineLength > 4 ? in_uDelayLineLength : 4;
    // The buffer holds the length rounded up to a multiple of 4 frames.
    AkUInt32 uBufferSize = ((uDelayLineLength + 3) & ~3) * sizeof(AkReal32);
    pfDelay = (AkReal32*)in_pAllocator->Malloc(uBufferSize,
                                               "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/Common/DelayLine.cpp", 41);
    if (!pfDelay)
        return AK_InsufficientMemory;
    uCurOffset = 0;
    return AK_Success;
}
