#ifndef AKAUDIOLIB_COMMON_TUNK_A28B20_H
#define AKAUDIOLIB_COMMON_TUNK_A28B20_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

class TUnk_E5BE80;  // the voice (unit_7100979E10.h)

// Its code is in unit AkAudiolib/Common/AkHashTable (fn_7100A28B20..fn_7100A292C0).
// One cue of TUnk_A28B20 (0x18 bytes; inferred Wwise AkAudioMarker: identifier, position, label, label size). The
// names are not the original's.
struct TUnk_A28B20Cue {
    AkUInt32 m_uId;
    AkUInt32 m_uPosition;
    char* m_pLabel;  // from pool 5, freed with the array
    AkUInt32 m_uLabelSize;
};

// A source's cue list (constructor fn_7100A28B20, destructor fn_7100A28B30; a member at +0x48 of the source node
// bases lbl_7100E5EF18 and lbl_7100E5E160; inferred Wwise CAkMarkers: count, then the array). Named after its
// constructor (no vtable); the names are not the original's.
class TUnk_A28B20 {
public:
    TUnk_A28B20();
    ~TUnk_A28B20();
    // Takes an array of in_uCount cues from pool 5 (fn_7100A0E300 calls it); AK_InsufficientMemory (count 0) without one.
    AKRESULT fn_7100A28B40(AkUInt32 in_uCount);
    // Frees each cue's label and the array (pool 5), then clears the count.
    void fn_7100A28BA0();
    // Posts the cues between in_uStart and in_uEnd for in_pCtx when its m_uRegisteredNotif asks for markers (bit 2;
    // through TUnk_A56450::fn_7100A57240; callers: the sources' slot 15; body not written).
    void fn_7100A292C0(TUnk_E5BE80* in_pCtx, AkUInt32 in_uStart, AkUInt32 in_uEnd);

    AkUInt32 m_uCount;
    TUnk_A28B20Cue* m_pCues;
};

#endif
