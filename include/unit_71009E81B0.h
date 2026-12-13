#ifndef UNIT_71009E81B0_H
#define UNIT_71009E81B0_H

#include "unit_71009743E0.h"  // AkNodeObjectKey
#include "unit_7100A48490.h"  // the node slots the actions call
#include "unit_7100A89490.h"  // g_pStateMgr (the trigger action)
#include "unit_71009E7C30.h"
#include "unit_71009E97B0.h"

// Wwise (Audiokinetic) 2024.1 action classes, no symbols or RTTI: known by their tables only (lbl_7100E58798 ..
// lbl_7100E58A28), the names are not the original's. Each class has a pool-1 factory (a static member that runs the
// constructor with the action type). The leads name the SDK class each reads like (inferred, not applied).

// table lbl_7100E58798 (0x58 bytes; lead: CAkActionSetFX): an effect slot of the target node or the audio device.
class TUnk_E58798 : public TUnk_E585E8 {
public:
    TUnk_E58798(AkUInt16 in_eActionType);  // fn_71009E81B0
    virtual ~TUnk_E58798();                // fn_71009E81F0, D0 fn_71009E8200
    static TUnk_E58798* fn_71009E8230(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;                    // fn_71009E8280
    AKRESULT fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;  // fn_71009E8AE0

    // Role names, not the original's.
    AkUInt32 m_uSlotIndex;          // +0x48: read from the bank as a byte
    AkUInt32 m_fxID;                // +0x4C
    bool m_bIsShared;               // +0x50
    bool m_bIsAudioDeviceElement;   // +0x51: read first
};

// table lbl_7100E58808 (0x48 bytes; lead: CAkActionMute): sets or resets a node value through the node's slots 51 /
// 52 with the fade curve and the transition time.
class TUnk_E58808 : public TUnk_E586F8 {
public:
    TUnk_E58808(AkUInt16 in_eActionType);  // fn_71009E8B40
    virtual ~TUnk_E58808();                // fn_71009E8B80, D0 fn_71009E8B90
    static TUnk_E58808* fn_71009E8EA0(AkUInt16 in_eActionType);

    void fn_71009E8BC0(TUnk_A4BE10* in_pNode) override;
    void fn_71009E8C10(TUnk_A4BE10* in_pNode, AkNodeGameObject* in_pGameObj) override;
    void fn_71009E8C60(TUnk_A4BE10* in_pNode) override;
    void fn_71009E8CB0(TUnk_A4BE10* in_pNode, AkNodeGameObject* in_pGameObj) override;
    void fn_71009E8D00(TUnk_A4BE10* in_pNode) override;
    void fn_71009E8DC0(TUnk_A4BE10* in_pNode, AkNodeGameObject* in_pGameObj) override;
};

// table lbl_7100E588A8 (0x60 bytes; lead: CAkActionSetGameParameter): a game parameter of the switch manager, with a
// random range.
class TUnk_E588A8 : public TUnk_E586F8 {
public:
    TUnk_E588A8(AkUInt16 in_eActionType);  // fn_71009E8EE0
    virtual ~TUnk_E588A8();                // fn_71009E8F20, D0 fn_71009E8F30
    static TUnk_E588A8* fn_71009E8F60(AkUInt16 in_eActionType);

    AKRESULT fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;  // fn_71009E92F0
    void fn_71009E8BC0(TUnk_A4BE10* in_pNode) override;                               // fn_71009E8FA0
    void fn_71009E8C10(TUnk_A4BE10* in_pNode, AkNodeGameObject* in_pGameObj) override;  // fn_71009E90A0
    void fn_71009E8C60(TUnk_A4BE10* in_pNode) override;                               // fn_71009E91B0
    void fn_71009E8CB0(TUnk_A4BE10* in_pNode, AkNodeGameObject* in_pGameObj) override;  // fn_71009E9240
    void fn_71009E8D00(TUnk_A4BE10* in_pNode) override;                               // fn_71009E92D0: empty
    void fn_71009E8DC0(TUnk_A4BE10* in_pNode, AkNodeGameObject* in_pGameObj) override;  // fn_71009E92E0: empty

    // Role names, not the original's.
    AkReal32 m_fValue;     // +0x48
    AkReal32 m_fValueMin;  // +0x4C: the random range added to it
    AkReal32 m_fValueMax;  // +0x50
    AkUInt32 m_eValueMeaning;     // +0x54: read from the bank as a byte, 2 by default
    bool m_bBypassTransition;     // +0x58
};

// table lbl_7100E58948 (0x38 bytes; lead: CAkActionUseState, types 0x1002 / 0x1102): turns the target node's state
// use on or off.
class TUnk_E58948 : public TUnk_E58508 {
public:
    TUnk_E58948(AkUInt16 in_eActionType);  // fn_71009E9350
    virtual ~TUnk_E58948();                // fn_71009E9390, D0 fn_71009E93F0
    static TUnk_E58948* fn_71009E9490(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;  // fn_71009E9420
};

// table lbl_7100E589B8 (0x38 bytes; lead: CAkActionTrigger): hands its id and the action's object to the state
// manager's trigger (TUnk_A89490::fn_7100A8A960).
class TUnk_E589B8 : public TUnk_E58508 {
public:
    TUnk_E589B8(AkUInt16 in_eActionType);  // fn_71009E94D0
    virtual ~TUnk_E589B8();                // fn_71009E9510, D0 fn_71009E9570
    static TUnk_E589B8* fn_71009E95E0(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;  // fn_71009E95A0
};

// table lbl_7100E58A28 (0x48 bytes; types 0x1F02 / 0x1F03).
class TUnk_E58A28 : public TUnk_E58AA0 {
public:
    TUnk_E58A28(AkUInt16 in_eActionType);  // fn_71009E9620
    virtual ~TUnk_E58A28();                // fn_71009E9660, D0 fn_71009E9670
    static TUnk_E58A28* fn_71009E96A0(AkUInt16 in_eActionType);

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;                    // fn_71009E96E0
    AKRESULT fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;  // fn_71009E9790
};

#endif
