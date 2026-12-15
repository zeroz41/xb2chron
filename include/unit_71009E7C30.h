#ifndef UNIT_71009E7C30_H
#define UNIT_71009E7C30_H

#include "unit_71009E7230.h"

// Wwise (Audiokinetic) 2024.1 action classes, no symbols or RTTI: known by their tables only, the names are not the
// original's.

class TUnk_A4BE10;

// An action that sets or resets a value on its target node (table lbl_7100E586F8, 0x48 bytes; constructor
// fn_71009E7C30 and destructor fn_71009E7C70 out of line, D0 fn_71009E7C80 a trap: the class is abstract, slots 12..17
// pure). Lead (inferred, not applied): the SDK's CAkActionSetValue. Its derived actions: unit_71009E81B0's tables
// lbl_7100E58808 and lbl_7100E588A8, and the table lbl_7100E58658 (constructor fn_71009E76F0).
class TUnk_E586F8 : public TUnk_E585E8 {
public:
    TUnk_E586F8(AkUInt16 in_eActionType);  // fn_71009E7C30
    virtual ~TUnk_E586F8();                // fn_71009E7C70

    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;                    // fn_71009E7CA0
    AKRESULT fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;  // fn_71009E8130

    // Slots 12..17, pure here, named after the first implementation (TUnk_E58808's): set the value on a node for all
    // objects or for one, reset it for all or for one, and reset it on every node but the excepted ones, for all or
    // for one (leads: SetValue / ResetValue / ResetAllValues, inferred).
    virtual void fn_71009E8BC0(TUnk_A4BE10* in_pNode) = 0;
    virtual void fn_71009E8C10(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj) = 0;
    virtual void fn_71009E8C60(TUnk_A4BE10* in_pNode) = 0;
    virtual void fn_71009E8CB0(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj) = 0;
    virtual void fn_71009E8D00(TUnk_A4BE10* in_pNode) = 0;
    virtual void fn_71009E8DC0(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj) = 0;
};

// table lbl_7100E58658 (0x58 bytes from pool 1; constructor fn_71009E76F0, D2 fn_71009E7740, D0 fn_71009E7750, maker
// fn_71009E7B90, all in unit_71009E7230): sets a property of its target node (the property id the factory passes) to a
// value with a random range and a meaning. Lead (inferred, not applied): the SDK's CAkActionSetAkProp. Role names, not
// the original's.
class TUnk_E58658 : public TUnk_E586F8 {
public:
    TUnk_E58658(AkUInt16 in_eActionType, AkUInt8 in_ePropID);  // fn_71009E76F0
    virtual ~TUnk_E58658();                                   // fn_71009E7740, D0 fn_71009E7750
    // A new one from pool 1 (fn_71009E5A10, the action factory, calls it).
    static TUnk_E58658* fn_71009E7B90(AkUInt16 in_eActionType, AkUInt8 in_ePropID);

    // Reads the meaning byte and the value with its range (fn_71009E7BE0).
    AKRESULT fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;
    // Set the value (base + a random part of the range) through the node's slot 49 for all objects or for one, reset
    // it (slot 50 for all, slot 49 with 0 for one), reset it on every node but the excepted ones.
    void fn_71009E8BC0(TUnk_A4BE10* in_pNode) override;                            // fn_71009E7780
    void fn_71009E8C10(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj) override;  // fn_71009E7860
    void fn_71009E8C60(TUnk_A4BE10* in_pNode) override;                            // fn_71009E7950
    void fn_71009E8CB0(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj) override;  // fn_71009E79A0
    void fn_71009E8D00(TUnk_A4BE10* in_pNode) override;                            // fn_71009E7A00
    void fn_71009E8DC0(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj) override;  // fn_71009E7AC0

    AkReal32 m_fValue;        // +0x48
    AkReal32 m_fValueMin;     // +0x4C: the random range added to it
    AkReal32 m_fValueMax;     // +0x50
    AkUInt8 m_eValueMeaning;  // +0x54: 2 by default
    AkUInt8 m_ePropID;        // +0x55: the constructor's property id
};

#endif
