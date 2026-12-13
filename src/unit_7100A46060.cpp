// Wwise (Audiokinetic) 2024.1 code of unit_7100A46060 (no symbols, no RTTI): the node root's +0x10 base
// (TUnk_E54428, unit_7100A48490.h). The names are not the original's.
#include "unit_7100A48490.h"
#include "unit_7100979E10.h"  // TUnk_E5BE80

TUnk_E5BE80* TUnk_E54428::fn_7100A466E0(AkNodeVoiceSound* in_pSound, AkNodeVoiceSource* in_pSource,
                                       AkNodeVoiceParams& in_rParams, const AkNodeVoicePriority& in_rPriority) {
    return AkNew(0, TUnk_E5BE80(in_rParams, in_pSound, in_pSource, in_rPriority, 0));
}

// fn_7100A466C0 (its D0 fn_7100A466D0 traps: the class is abstract).
TUnk_E54428::~TUnk_E54428() {}
