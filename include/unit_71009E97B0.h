#ifndef UNIT_71009E97B0_H
#define UNIT_71009E97B0_H

#include "unit_71009E7230.h"

// Wwise (Audiokinetic) 2024.1 action classes, no symbols or RTTI: known by their tables only, the names are not the
// original's.

// An action on what plays (table lbl_7100E58AA0, 0x48 bytes; constructor fn_71009E97B0 and destructor fn_71009E97F0
// out of line, D0 fn_71009E9800). Lead (inferred, not applied): the SDK's CAkActionActive (the stop, pause, resume
// and reset-playlist actions of unit_71009E9980 derive from it).
class TUnk_E58AA0 : public TUnk_E585E8 {
public:
    TUnk_E58AA0(AkUInt16 in_eActionType);  // fn_71009E97B0
    virtual ~TUnk_E58AA0();                // fn_71009E97F0

    // Slot 10 (fn_71009E9810): the fade curve byte, then slot 11, then the excepted list.
    AKRESULT fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;
    // Slot 12 (fn_71009E97A0, empty here): sets the flags of the derived action in the parameters it hands to the
    // nodes.
    virtual void fn_71009E97A0(AkNodeActionParams& io_params);

    // Runs the action's kind on a node for one object (fn_71009E9890; the stop, pause and resume actions call it
    // before the audio manager's own call).
    AKRESULT fn_71009E9890(AkUInt32 in_eType, AkNodeGameObject* in_pGameObj, AkUInt32 in_playingID);
    // The same on every object but the excepted ones (fn_71009E9B80: it sits in unit_71009E9980's range, after this
    // unit's; a placement lead for this unit).
    void fn_71009E9B80(AkUInt32 in_eType, AkNodeGameObject* in_pGameObj, AkUInt32 in_playingID);
    // Runs the parameters on the objects the engine's registry lists when their dynamic-sequence flag is set
    // (fn_71009E9980, unit_71009E9980; not written).
    static void fn_71009E9980(AkNodeActionParams in_params);
};

#endif
