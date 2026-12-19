// "D:/wwise/SDK/source/SoundEngine/Plugins/Effects/AkRoomVerb/ERUnitDual.cpp" (unit name from the split).
#include "Plugins/Effects/Common/DelayLine.h"

#include "AK/Tools/NX/AkPlatformFuncs.h"

// DelayLine's Term and Reset follow its Init in the binary; the split puts them in this unit (split lead, see
// DelayLine.h).
void DelayLine::fn_71009C6860(AK::IAkPluginMemAlloc* in_pAllocator) {
    if (pfDelay) {
        in_pAllocator->Free(pfDelay);
        pfDelay = NULL;
    }
    uDelayLineLength = 0;
}

void DelayLine::fn_71009C68B0() {
    if (pfDelay)
        AKPLATFORM::AkMemSet(pfDelay, 0, uDelayLineLength * sizeof(AkReal32));
}
