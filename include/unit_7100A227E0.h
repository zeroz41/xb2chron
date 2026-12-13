#ifndef UNIT_7100A227E0_H
#define UNIT_7100A227E0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A227E0 with no symbols, no RTTI.

// Called where the engine's performing ends: by the audio thread's loop fn_7100ACFFE0 once it is asked to stop, and by
// the audio manager's fn_71009E3800 when the engine has no audio thread; tail-calls fn_7100A3E540.
void fn_7100A22850();

class TUnk_1CBB20Item;  // unit_7100A987D0.h

// Deletes a lower-engine voice: fn_7100AC54B0 (in_uArg), the voice's slot 0, then gives it back to pool 5. Every
// caller passes 0, 0; the second argument is not read (roles unproven).
void fn_7100A228D0(TUnk_1CBB20Item* in_pVoice, AkUInt32 in_uUnused, AkUInt32 in_uArg);

#endif
