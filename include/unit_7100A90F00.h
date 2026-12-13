#ifndef UNIT_7100A90F00_H
#define UNIT_7100A90F00_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) 2024.1 sound engine: the transition (fader) manager of unit_7100A90F00 and its transitions.
// No symbols or RTTI: the names are not the original's. Lead (inferred, not applied): CAkTransitionManager /
// CAkTransition.

class TUnk_E56720;

// A running transition (named after its member fn_7100A90F80).
class TUnk_A90F80 {
public:
    bool fn_7100A90F80() const;  // its target (+0) is 0x2000000 or 0x4000000
};

// The transition manager (named after its first function); one instance, lbl_71011CA638.
class TUnk_A90F00 {
public:
    // gives a transition back; the user is the music context's +0x28 base (TUnk_E56720)
    void fn_7100A91EC0(TUnk_A90F80* in_pTransition, TUnk_E56720* in_pUser);
    void fn_7100A91F40(TUnk_A90F80* in_pTransition);  // state +0x3C: 0 -> 1, 3 -> 2
    void fn_7100A91F70(TUnk_A90F80* in_pTransition);
    // Advances both transition lists (at +0x0 and +0x10, fn_7100A923A0) to the buffer tick; the audio manager's
    // ProcessAllCommands job calls it with the next tick (inferred ProcessTransitionsList).
    void fn_7100A92350(AkUInt32 in_uBufferTick);
};

// lbl_71011CA638 (.bss of unit_71009CF7B0): the transition manager (proposed name).
extern TUnk_A90F00* g_pTransitionManager;

#endif
