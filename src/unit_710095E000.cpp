#include "Plugins/Common/CircularBuffer.h"

AKRESULT TUnk_95E470::fn_710095E470(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_uSize, AkUInt32 in_uValue) {
    m_uValue = in_uValue;
    return fn_710095E7D0(in_pAllocator, in_uSize);
}
