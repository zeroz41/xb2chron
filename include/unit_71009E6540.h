#ifndef UNIT_71009E6540_H
#define UNIT_71009E6540_H

#include "unit_71009E7230.h"

// Wwise (Audiokinetic) 2024.1 action class of unit_71009E6540, no symbols or RTTI: known by its table only, the name is
// not the original's.

// The action of kinds 0x33..0x37 (table lbl_7100E58578, 0x50 bytes; constructor fn_71009E6800, destructor
// fn_71009E6840 and D0 fn_71009E6850 out of line; the action factory TUnk_E58508::fn_71009E5A10 calls
// fn_71009E71C0). Slot 9 (fn_71009E6880) not written.
class TUnk_E58578 : public TUnk_E585E8 {
public:
    TUnk_E58578(AkUInt16 in_eActionType);  // fn_71009E6800: +0x48 and +0x49 start at 0
    virtual ~TUnk_E58578();                // fn_71009E6840

    // A new one from pool 1 (fn_71009E71C0).
    static TUnk_E58578* fn_71009E71C0(AkUInt16 in_eActionType);

    // Slot 9 (fn_71009E6880, 0x940 bytes).
    AKRESULT fn_7100A02DD0(AkActionPending* in_pAction) override;
    // Slot 10 (fn_71009E7200): a flag byte (stored as bool) and a byte, then the excepted list.
    AKRESULT fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) override;

    bool m_bOption;   // +0x48 (role unproven; the name is not the original's)
    AkUInt8 m_uMode;  // +0x49 (role unproven; the name is not the original's)
};

#endif
