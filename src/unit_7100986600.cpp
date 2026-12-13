#include "unit_7100986600.h"

TUnk_E56578::~TUnk_E56578() {
    for (TUnk_PlaylistNode** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        TUnk_PlaylistNode* pChild = *it;
        if (pChild) {
            pChild->~TUnk_PlaylistNode();
            fn_710096C3B0(2, pChild);
        }
    }
    m_children.term();
}

void TUnk_E56578::fn_71009866E0() {
    if (!m_bMarked && m_pParent) {
        m_pParent->fn_71009866E0();
    }
    m_bMarked = true;
}

AkUInt32 TUnk_E56578::fn_710097AFB0() {
    return 0;
}

TUnk_986F70::~TUnk_986F70() {}

void TUnk_986F70::fn_71009878C0() {}
