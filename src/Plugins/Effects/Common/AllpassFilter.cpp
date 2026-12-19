// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/Common/AllpassFilter.cpp".
#include "Plugins/Effects/Common/AllpassFilter.h"

#include <string.h>

void TUnk_9C7090::fn_71009C7090(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (pfBuffer) {
        in_pAllocator->Free(pfBuffer);
        pfBuffer = NULL;
    }
    uBufferLength = 0;
}

void TUnk_9C7090::fn_71009C70E0() {
    if (pfBuffer)
        memset(pfBuffer, 0, uBufferLength * sizeof(AkReal32));
}

void TUnk_9C7A40::fn_71009C7A40(AK::IAkPluginMemAlloc* in_pAllocator) {
    for (AkUInt32 i = 0; i < 4; i++)
        delayLines[i].fn_71009C6860(in_pAllocator);
}

void TUnk_9C7A40::fn_71009C7A90() {
    for (AkUInt32 i = 0; i < 4; i++)
        delayLines[i].fn_71009C68B0();
    for (AkUInt32 i = 0; i < 4; i++)
        lowpassStates[i].fMem = 0.0f;
}

void TUnk_9C7A40::fn_71009C7AE0(AkReal32* io_pfBuffer, AkReal32* out_pfBuffer, AkUInt32 in_uNumFrames) {
    fn_71009C7B00(io_pfBuffer, in_uNumFrames, out_pfBuffer);
}

void TUnk_9C7A40::fn_71009C7EF0(AkReal32* io_pfBuffer, AkReal32* out_pfBuffer1, AkReal32* out_pfBuffer2,
                                AkUInt32 in_uNumFrames) {
    fn_71009C7F20(io_pfBuffer, in_uNumFrames, out_pfBuffer1, out_pfBuffer2);
}

void TUnk_9C7A40::fn_71009C8340(AkReal32* io_pfBuffer, AkReal32* out_pfBuffer1, AkReal32* out_pfBuffer2,
                                AkReal32* out_pfBuffer3, AkUInt32 in_uNumFrames) {
    TUnk_9C8380Outputs outputs = {{out_pfBuffer1, out_pfBuffer2, out_pfBuffer3}};
    fn_71009C8380(io_pfBuffer, in_uNumFrames, outputs);
}

AKRESULT AllpassFilter::fn_71009C8810(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uDelayLineLength,
                                      AkReal32 in_fG) {
    uDelayLineLength = in_uDelayLineLength > 1 ? in_uDelayLineLength : 1;
    pfDelay = (AkReal32*)in_pAllocator->Malign(uDelayLineLength * sizeof(AkReal32) * 2, 16,
                                               "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/Common/AllpassFilter.cpp",
                                               41);
    if (!pfDelay)
        return AK_InsufficientMemory;
    uCurOffset = 0;
    fG = in_fG;
    return AK_Success;
}
