#ifndef UNIT_7100A34280_H
#define UNIT_7100A34280_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A34280 with no symbols: only what other units call so far.

// The object behind lbl_71011CA668 (g_pRenderHook; named after its global): both members forward to the object at its
// +0x0. The name is not the original's.
class TUnk_1CA668 {
public:
    void fn_7100A34B80();  // passes g_uNumSamplesPerFrame to fn_7100A35840 (the ProcessAllCommands job)
    void fn_7100A34BA0();  // forwards to fn_7100A36B00 (the EndRender job)
};

#endif
