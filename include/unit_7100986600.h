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

// What TUnk_986F70::fn_7100988FC0 returns: a counted block, released when it goes (the original returns it through
// x8, so it has a destructor; TUnk_E56A60's slot 39 inlines it). Role name, not the original's.
struct TUnk_988FC0Ref {
    ~TUnk_988FC0Ref() {
        if (m_block.m_pBlock && --*m_block.m_pBlock == 0) {
            fn_710096C3B0(m_block.m_pool, m_block.m_pBlock);
        }
    }

    TUnk_CtxBlock m_block;
};

// A playlist walker (constructor fn_7100986F70, destructor fn_7100986FA0, both out of line in this unit); 0x58 bytes,
// held by the sequence context TUnk_E56A60 at +0x98 (lead, inferred: the SDK's CAkRSIterator). Placeholder members
// keep their addresses; role names, not the original's.
class TUnk_986F70 {
public:
    TUnk_986F70();
    ~TUnk_986F70();
    void fn_71009875C0();  // empties the walker (TUnk_E56A60's destructor calls it first)
    void fn_71009878C0();  // TUnk_E56A60's slot 17 forwards to it
    // The current item's block, counted up ({0, 0, -1} when the walker is empty; 0x138 bytes, not written; TUnk_E56A60's
    // slot 39 hands it to its parent's slot 20).
    TUnk_988FC0Ref fn_7100988FC0();

private:
    AkUInt8 pad_0[0x30];

public:
    bool m_bValid;  // +0x30: cleared by the constructor and TUnk_E56A60's slot 37 (role unproven)

private:
    AkUInt8 pad_31[0x27];
};

#endif
