#ifndef UNIT_7100986600_H
#define UNIT_7100986600_H

#include "unit_7100979E10.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100986600 with no symbols or RTTI: known by its table only; the field
// names are roles, none is the original's.

// table 0x7100E56578 (destructor fn_7100986600; built inline by fn_710097A6E0 from pool 2); 0x40 bytes: a playlist
// node with children (they are deleted through their slot 0 and given back to pool 2).
class TUnk_E56578 : public TUnk_PlaylistNode {
public:
    ~TUnk_E56578() override;
    AkUInt32 fn_710097AFB0() override;  // slot 2: fn_7100989A50 (0)

    // Sets m_bMarked here and, the first time, up the parents (called by fn_710097A6E0).
    void fn_71009866E0();

private:
    AkNodeArray<TUnk_PlaylistNode*> m_children;  // +0x20
    AkUInt8 pad_30[0x6];
    bool m_bMarked;  // +0x36 (role unproven; the name is not the original's)
    AkUInt8 pad_37[0x9];
};

#endif
