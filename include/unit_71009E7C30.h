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
    virtual void fn_71009E8C10(TUnk_A4BE10* in_pNode, AkNodeGameObject* in_pGameObj) = 0;
    virtual void fn_71009E8C60(TUnk_A4BE10* in_pNode) = 0;
    virtual void fn_71009E8CB0(TUnk_A4BE10* in_pNode, AkNodeGameObject* in_pGameObj) = 0;
    virtual void fn_71009E8D00(TUnk_A4BE10* in_pNode) = 0;
    virtual void fn_71009E8DC0(TUnk_A4BE10* in_pNode, AkNodeGameObject* in_pGameObj) = 0;
};

#endif
