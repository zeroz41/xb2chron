// The resampling circular buffer of the Wwise plug-ins' common code (inferred; see TUnk_95F7A0 in CircularBuffer.h).
#include "Plugins/Common/CircularBuffer.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"

void TUnk_95F7A0::fn_710095F7A0(AkUInt32 in_uInitialFrames) {
    fn_710095E880();
    m_fPastValue = 0.0f;
    m_dReadIndex = 0.0;
    m_uFramesUsed = in_uInitialFrames;
    m_uWritePos = in_uInitialFrames % m_uSize;
}

AkUInt16 TUnk_95F7A0::fn_710095F7F0(AkReal32* in_pfInput, AkUInt32 in_uNumFrames, AkReal32 in_fResamplingFactor) {
    return fn_710095F800(in_pfInput, in_uNumFrames, in_fResamplingFactor, m_pfBuffer);
}

// fn_710095F800 (the push itself) is not written yet: the near miss is in wip/unit_710095F7A0_with_F800.cpp.
