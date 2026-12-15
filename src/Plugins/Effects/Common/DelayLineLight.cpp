// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/Common/DelayLineLight.cpp".
#include "Plugins/Effects/Common/DelayLineLight.h"

#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "Plugins/Common/CircularBuffer.h"

// CircularBuffer's Term, Reset, read and skip sit in this unit's split range (they follow its Init, which the split
// gives to CircularBuffer.cpp): split lead, see CircularBuffer.h.
void CircularBuffer::fn_710095E830(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (m_pfBuffer) {
        in_pAllocator->Free(m_pfBuffer);
        m_pfBuffer = NULL;
    }
    m_uFramesUsed = 0;
}

void CircularBuffer::fn_710095E880() {
    if (m_pfBuffer)
        AKPLATFORM::AkMemSet(m_pfBuffer, 0, m_uSize * sizeof(AkReal32));
    m_uFramesUsed = 0;
    m_uWritePos = 0;
    m_uReadPos = 0;
}

bool CircularBuffer::fn_710095E8C0(AkReal32* out_pfBuffer, AkUInt32 in_uNumFrames, bool in_bZeroPad) {
    if (!out_pfBuffer || !in_uNumFrames)
        return false;
    AkReal32* pfBuffer = m_pfBuffer;
    AkUInt32 uFramesUsed = m_uFramesUsed;
    if (in_bZeroPad) {
        if (!uFramesUsed)
            return false;
        AkUInt32 uFramesToRead = AkMin(uFramesUsed, in_uNumFrames);
        if (uFramesUsed < in_uNumFrames) {
            AkUInt32 uFramesToPad = in_uNumFrames - uFramesToRead;
            AKPLATFORM::AkMemSet(out_pfBuffer + uFramesToRead, 0, uFramesToPad * sizeof(AkReal32));
        }
        in_uNumFrames = uFramesToRead;
    } else if (uFramesUsed < in_uNumFrames) {
        return false;
    }
    AkUInt32 uFramesBeforeWrap = m_uSize - m_uReadPos;
    AkUInt32 uFirstCopy = AkMin(in_uNumFrames, uFramesBeforeWrap);
    AKPLATFORM::AkMemCpy(out_pfBuffer, pfBuffer + m_uReadPos, uFirstCopy * sizeof(AkReal32));
    if (in_uNumFrames > uFramesBeforeWrap) {
        AkUInt32 uSecondCopy = in_uNumFrames - uFirstCopy;
        AKPLATFORM::AkMemCpy(out_pfBuffer + uFirstCopy, pfBuffer, uSecondCopy * sizeof(AkReal32));
    }
    return true;
}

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
