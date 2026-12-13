#ifndef UNIT_71009E9980_H
#define UNIT_71009E9980_H

#include "unit_71009E97B0.h"
#include "unit_71009DB180.h"  // the audio manager (TUnk_1CA618, g_pAudioMgr)

// Wwise (Audiokinetic) 2024.1 action classes, no symbols or RTTI: known by their tables only (lbl_7100E58B18 ..
// lbl_7100E58EB8), the names are not the original's. Each class has a pool-1 factory (a static member that runs the
// constructor with the action type). The leads name the SDK class each reads like, from the action types its slot 9
// tests (inferred, not applied).

// A random value in [0, in_fRange] from the engine's generator, 0 for an empty range (the seek action's randomized
// position; lead: the SDK's RandomizerModifier, inferred). The name is not the original's.
inline AkReal32 AkRandomInRange(AkReal32 in_fRange) {
    if (in_fRange == 0.0f) {
        return 0.0f;
    }
    g_akRandomSeed = g_akRandomSeed * 6364136223846793005ULL + 1;
    return (AkReal32)(in_fRange * (1.0 / 2147483647.0) * (AkUInt32)(g_akRandomSeed >> 33));
}

// table lbl_7100E58B18 (0x58 bytes; lead: CAkActionSeek, types 0x1E02..0x1E05): a seek position, relative to the
// duration or not, with a random range.
class TUnk_E58B18 : public TUnk_E585E8 {
public:
    TUnk_E58B18(AkUInt16 in_eActionType);  // fn_71009E9C20
    virtual ~TUnk_E58B18();                // fn_71009E9C60, D0 fn_71009E9C70
    static TUnk_E58B18* fn_71009E9CA0(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;                    // fn_71009E9D50
    AKRESULT fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;  // fn_71009E9CE0
    // Seeks the target node for one object (fn_71009E9DB0; AK_IDNotFound without a node).
    AKRESULT fn_71009E9DB0(AkNodeGameObject* in_pGameObj, AkUInt32 in_playingID);
    // Seeks every playing object but the excepted ones (fn_71009E9F60, through the renderer).
    void fn_71009E9F60(AkNodeGameObject* in_pGameObj, AkUInt32 in_playingID);

    // Role names, not the original's.
    AkReal32 m_fSeekValue;  // +0x48
    AkReal32 m_fSeekMin;    // +0x4C: the random range added to it
    AkReal32 m_fSeekMax;    // +0x50
    bool m_bIsSeekRelativeToDuration;  // +0x54: the value is a fraction of the duration (else milliseconds)
    bool m_bSnapToNearestMarker;       // +0x55
};

// table lbl_7100E58B88 (0x40 bytes): sets a value of the switch manager's group kind 2 (an id and a float) on the
// action's game object.
class TUnk_E58B88 : public TUnk_E58508 {
public:
    TUnk_E58B88(AkUInt16 in_eActionType);  // fn_71009EA0B0
    virtual ~TUnk_E58B88();                // fn_71009EA0F0, D0 fn_71009EA150
    static TUnk_E58B88* fn_71009EA200(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;                    // fn_71009EA180
    AKRESULT fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;  // fn_71009EA240

    AkUInt32 m_groupID;  // +0x38 (the name is not the original's)
    // +0x3C: read from the bank as a 32-bit word, handed to the switch manager as a float (its bits). Role names, not
    // the original's.
    union {
        AkUInt32 m_uValue;
        AkReal32 m_fValue;
    };
};

// table lbl_7100E58BF8 (0x50 bytes; lead: CAkActionStop, types 0x0102..0x0105).
class TUnk_E58BF8 : public TUnk_E58AA0 {
public:
    TUnk_E58BF8(AkUInt16 in_eActionType);  // fn_71009EA270
    virtual ~TUnk_E58BF8();                // fn_71009EA2B0, D0 fn_71009EA2C0
    static TUnk_E58BF8* fn_71009EA2F0(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;                    // fn_71009EA330
    AKRESULT fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;  // fn_71009EA440
    void fn_71009E97A0(AkNodeActionParams& io_params) override;                       // fn_71009EA460

    // +0x48: the two flags it hands to the nodes (+0x1F / +0x20 of the parameters). Role names, not the original's.
    AkUInt8 m_bApplyToStateTransitions : 1;
    AkUInt8 m_bApplyToDynamicSequence : 1;
};

// table lbl_7100E58C70 (0x50 bytes; lead: CAkActionResume, types 0x0302..0x0305).
class TUnk_E58C70 : public TUnk_E58AA0 {
public:
    TUnk_E58C70(AkUInt16 in_eActionType);  // fn_71009EA480
    virtual ~TUnk_E58C70();                // fn_71009EA4C0, D0 fn_71009EA4D0
    static TUnk_E58C70* fn_71009EA500(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;                    // fn_71009EA540
    AKRESULT fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;  // fn_71009EA660
    void fn_71009E97A0(AkNodeActionParams& io_params) override;                       // fn_71009EA680

    // +0x48: three flags (+0x1E / +0x1F / +0x20 of the parameters); the first also goes to the audio manager.
    // Role names, not the original's.
    AkUInt8 m_bIsMasterResume : 1;
    AkUInt8 m_bApplyToStateTransitions : 1;
    AkUInt8 m_bApplyToDynamicSequence : 1;
};

// table lbl_7100E58CE8 (0x50 bytes; lead: CAkActionPause, types 0x0202..0x0205).
class TUnk_E58CE8 : public TUnk_E58AA0 {
public:
    TUnk_E58CE8(AkUInt16 in_eActionType);  // fn_71009EA6B0
    virtual ~TUnk_E58CE8();                // fn_71009EA6F0, D0 fn_71009EA700
    static TUnk_E58CE8* fn_71009EA730(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;                    // fn_71009EA770
    AKRESULT fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;  // fn_71009EA880
    void fn_71009E97A0(AkNodeActionParams& io_params) override;                       // fn_71009EA8A0

    // +0x48: three flags; the constructor sets the first, which goes to the audio manager; the other two go to the
    // nodes (+0x1F / +0x20 of the parameters). Role names, not the original's.
    AkUInt8 m_bIncludePendingResume : 1;
    AkUInt8 m_bApplyToStateTransitions : 1;
    AkUInt8 m_bApplyToDynamicSequence : 1;
};

// table lbl_7100E58D60 (0x40 bytes; lead: CAkActionSetState): hands a group id and a state id to the state manager
// (lbl_71011CA620, fn_7100A8A1C0; unit_7100A89490).
class TUnk_E58D60 : public TUnk_E58508 {
public:
    TUnk_E58D60(AkUInt16 in_eActionType);  // fn_71009EA8C0
    virtual ~TUnk_E58D60();                // fn_71009EA900, D0 fn_71009EA960
    static TUnk_E58D60* fn_71009EA9D0(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;                    // fn_71009EA990
    AKRESULT fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;  // fn_71009EAA10

    AkUInt32 m_groupID;  // +0x38 (the name is not the original's)
    AkUInt32 m_stateID;  // +0x3C (the name is not the original's)
};

// table lbl_7100E58DD0 (0x38 bytes; lead: CAkActionBreak): kind 3 on its node, then the audio manager.
class TUnk_E58DD0 : public TUnk_E58508 {
public:
    TUnk_E58DD0(AkUInt16 in_eActionType);  // fn_71009EAA80
    virtual ~TUnk_E58DD0();                // fn_71009EAAC0, D0 fn_71009EAB20
    static TUnk_E58DD0* fn_71009EAA40(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;  // fn_71009EAB50
};

// table lbl_7100E58E40 (0x48 bytes; lead: CAkActionResetPlaylist, types 0x2202/0x2203): resets the random/sequence
// container node's play list (type 5, TUnk_E5CEB0::fn_7100A63760).
class TUnk_E58E40 : public TUnk_E58AA0 {
public:
    TUnk_E58E40(AkUInt16 in_eActionType);  // fn_71009EAC30
    virtual ~TUnk_E58E40();                // fn_71009EAC70, D0 fn_71009EAC80
    static TUnk_E58E40* fn_71009EACB0(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;                    // fn_71009EACF0
    AKRESULT fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;  // fn_71009EADB0
};

// table lbl_7100E58EB8 (0x38 bytes; lead: CAkActionPlayEvent): looks its event up and posts it.
class TUnk_E58EB8 : public TUnk_E58508 {
public:
    TUnk_E58EB8(AkUInt16 in_eActionType);  // fn_71009EADC0
    virtual ~TUnk_E58EB8();                // fn_71009EAE00, D0 fn_71009EAE60
    static TUnk_E58EB8* fn_71009EB050(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;                    // fn_71009EAEA0
    AKRESULT fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;  // fn_71009EB090
};

#endif
