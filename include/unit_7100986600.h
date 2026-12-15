#ifndef UNIT_7100986600_H
#define UNIT_7100986600_H

#include "unit_7100979E10.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100986600 with no symbols or RTTI: known by its table only; the field
// names are roles, none is the original's.

// TUnk_E56578 (the play-list node with children) is declared in unit_7100979E10.h (the track holds one).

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
