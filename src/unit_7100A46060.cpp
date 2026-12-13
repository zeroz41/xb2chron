// Wwise (Audiokinetic) 2024.1 code of unit_7100A46060 (no symbols, no RTTI): the node root's +0x10 base
// (TUnk_E54428, unit_7100A48490.h). The names are not the original's.
#include "unit_7100A48490.h"
#include "unit_7100979E10.h"  // TUnk_E5BE80
#include "unit_71009F6DB0.h"  // TUnk_E5BF98, TUnk_NodeContextTable

TUnk_E5BE80* TUnk_E54428::fn_7100A466E0(AkNodeVoiceSound* in_pSound, AkNodeVoiceSource* in_pSource,
                                       AkNodeVoiceParams& in_rParams, const AkNodeVoicePriority& in_rPriority) {
    return AkNew(0, TUnk_E5BE80(in_rParams, in_pSound, in_pSource, in_rPriority, 0));
}

// fn_7100A466C0 (its D0 fn_7100A466D0 traps: the class is abstract).
TUnk_E54428::~TUnk_E54428() {}

TUnk_E54470::TUnk_E54470() : m_pBlock(0) {}

TUnk_E54470::~TUnk_E54470() {
    if (m_pBlock) {
        fn_7100A86F80();
        TUnk_NodeStateBlock* pBlock = m_pBlock;
        if (pBlock) {
            pBlock->m_pTarget = 0;
            pBlock->m_entries.term();
            fn_710096C3B0(2, pBlock);
        }
        m_pBlock = 0;
    }
}

bool TUnk_E54470::fn_7100A13410() {
    if (!m_pBlock) {
        m_pBlock = AkNew(2, TUnk_NodeStateBlock());
    }
    return GetNode()->fn_7100A4F060() && m_pBlock;
}

bool TUnk_E54470::fn_7100A12E00() {
    if (!GetNode()->fn_7100A52050(1)) {
        return false;
    }
    return GetNode()->fn_7100A4D340() == AK_Success;
}

void TUnk_E54470::fn_7100A135A0() {
    fn_7100A135E0();
}

void TUnk_E54470::fn_7100A135E0() {
    if (m_pBlock) {
        GetNode()->fn_7100A4F380(false, m_pBlock->m_uMask);
    }
}

// The node -> listed contexts table (lbl_71011CB4A0; the name is not the original's): internal, the code reaches it
// by adrp/add, not through the GOT. Its static constructor is this unit's _GLOBAL__sub_I_.
static TUnk_NodeContextTable g_akNodeContexts;

TUnk_E5BF98::TUnk_E5BF98(const TUnk_SwitchRtpcKey& in_key) : TUnk_E5ACA8(), m_pNode(0) {
    m_rtpcKey = in_key;
}

TUnk_E5BF98::~TUnk_E5BF98() {
    AkUInt64 uMask = ~0ULL;
    fn_7100A47790(&uMask, true);
    m_entries.term();
}

void TUnk_E5BF98::fn_7100A47160(TUnk_A4BE10* in_pNode) {
    if (m_pNode) {
        return;
    }
    m_pNode = in_pNode;
    g_akNodeContexts.fn_7100A471A0(this);
}

void TUnk_E5BF98::fn_7100A47620(TUnk_A4BE10* in_pNode, const AkUInt64* in_pMask, bool in_bFlag) {
    if (in_pNode) {
        in_pNode->fn_7100A519C0(this, in_pMask, in_bFlag);
        fn_7100A47160(in_pNode);
    }
}

void TUnk_E5BF98::fn_7100A47790(const AkUInt64* in_pMask, bool in_bFlag) {
    if (m_pNode) {
        g_akNodeContexts.fn_7100A47800(this);
        m_pNode->fn_7100A51D60(this, in_pMask, in_bFlag);
        m_pNode = 0;
    }
}

void TUnk_E5BF98::fn_710097BCA0(bool in_bFlag, AkUInt32 in_uValue) {}

void TUnk_E5BF98::fn_710097BCB0(bool in_bFlag, const AkUInt64& in_uMask) {}
