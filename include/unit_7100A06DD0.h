#ifndef UNIT_7100A06DD0_H
#define UNIT_7100A06DD0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_71009743E0.h"
#include "unit_7100A90F00.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100A06DD0, no symbols or RTTI: the names are not the original's.

class TUnk_E59980;

// table 0x7100E5A348 (one slot, fn_7100A084A0, over TUnk_E56720's; 0x20 bytes): a fade of a bus (TUnk_E59980) that a
// transition drives. unit_71009F7060's fn_7100A006E0 makes one in the bus's lists at +0x138 / +0x160 and starts its
// transition (fn_7100A919A0); the bus's destructor stops every one (fn_7100A08430). Role names, not the original's.
class TUnk_E5A348 : public TUnk_E56720 {
public:
    // Gives the running transition back to the transition manager and clears it; AK_Success.
    AKRESULT fn_7100A08430();

    TUnk_E59980* m_pBus;          // +0x8 (role unproven)
    TUnk_A90F80* m_pTransition;   // +0x10
    AkReal32 m_fValue;            // +0x18: slot fn_7100A084A0 stores the new value (role unproven)
    bool m_bActive;               // +0x1C (role unproven)
};

#endif
