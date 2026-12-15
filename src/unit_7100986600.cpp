#include "unit_7100986600.h"
#include "unit_710097EF80.h"  // TUnk_97EF00
#include "unit_7100A02D00.h"  // TUnk_E5A270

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

TUnk_PlaylistInfo* fn_7100986E80(AkUInt32 in_eMode, AkUInt16 in_uCount, AkUInt16 in_uValue) {
    switch (in_eMode) {
    case 2:
    case 3: {
        if (in_uCount == 0) {
            return 0;
        }
        TUnk_E5CE20* pInfo = AkNew(0, TUnk_E5CE20(in_uCount));
        if (pInfo && pInfo->fn_7100A602E0(in_uValue) != AK_Success) {
            pInfo->fn_7100A60260();
            return 0;
        }
        return pInfo;
    }
    case 0:
    case 1:
        if (in_uCount == 0) {
            return 0;
        }
        return AkNew(0, TUnk_E5CE68());
    }
    return 0;
}

TUnk_986F70::TUnk_986F70()
    : m_pTrack(0), m_uValue(0), m_iTime(-1), m_uSegmentID(0), m_uPlaylistItemID(0), m_bValid(false), m_iLoopCount(0) {}

TUnk_986F70::~TUnk_986F70() {}

void TUnk_986F70::fn_71009878C0() {}

bool TUnk_986F70::fn_7100989290(const TUnk_CtxBlock& in_block) {
    TUnk_E5A270 reader(in_block.m_pBlock, in_block.m_uSize);
    return fn_71009892F0(&reader) == AK_Success;
}

TUnk_989F50::TUnk_989F50(bool in_bFlag)
    : m_uDepth(0), m_iter(), m_uLevel(0), m_iTimeLeft(0), m_bUnbounded(true), m_bSkipCurrent(false), m_bInverse(false),
      m_bFlag(in_bFlag) {}

TUnk_989F50::TUnk_989F50(TUnk_E54930* in_pCtx, bool in_bFlag)
    : m_uDepth(0), m_iter(), m_uLevel(0), m_iTimeLeft(0), m_bUnbounded(true), m_bSkipCurrent(false), m_bInverse(false),
      m_bFlag(in_bFlag) {
    in_pCtx->fn_710098B2E0(this, false);
    m_bInverse = !in_bFlag;
}

TUnk_989F50::~TUnk_989F50() {}

AkInt64 TUnk_989F50::fn_710098A0A0() {
    if (!m_iter.m_pItem) {
        return 0x7FFFFFFFFFFFFFFF;
    }
    AkInt64 iOffset = stackOffset();
    return m_iter.fn_710098AD20() + iOffset;
}

TUnk_E551D8* TUnk_989F50::fn_710098A000(TUnk_E54108** out_ppParentNode) {
    TUnk_E56738* pSegmentCtx = m_iter.m_pItem->m_pCtx;
    if (pSegmentCtx) {
        TUnk_E551D8* pNode = pSegmentCtx->m_pNode;
        if (out_ppParentNode) {
            *out_ppParentNode = static_cast<TUnk_E54108*>(pNode->fn_7100975EB0());
        }
        return pNode;
    }
    if (out_ppParentNode) {
        *out_ppParentNode = m_iter.m_pCtx->fn_710097EED0();
        if (!*out_ppParentNode) {
            *out_ppParentNode = m_iter.m_pCtx->parentCtx()->fn_710097EED0();
        }
    }
    return 0;
}

void TUnk_989F50::fn_710098A720(AkListBareLight<TUnk_ChainCmd>& io_list, AkInt64 in_iTime) {
    in_iTime -= stackOffset();
    in_iTime -= m_iter.fn_710098AD20();
    m_iter.m_pItem->fn_7100971C80(io_list, in_iTime);
}

void TUnk_989F50::fn_710098A9E0(const TUnk_ChainIter& in_it) {
    m_bSkipCurrent = !in_it.m_pCtx->fn_710098DCB0();
    m_iter = in_it;
    m_bInverse = false;
}

void TUnk_989F50::fn_710098AA30(TUnk_97EF00* const& in_pItem) {
    AkUInt32 uLevel = m_uLevel - 1;
    if (uLevel != m_uDepth) {
        if (m_stack[uLevel] == in_pItem) {
            return;
        }
        m_iter = TUnk_ChainIter();
        // pops the stack down to the level
        for (AkInt32 i = m_uDepth - 1; i >= (AkInt32)uLevel; --i) {
            --m_uDepth;
        }
    } else {
        m_iter = TUnk_ChainIter();
    }
    m_stack[m_uDepth] = in_pItem;
    ++m_uDepth;
}

TUnk_97EF00* TUnk_989F50::fn_710098AAA0() {
    AkUInt32 uLevel = m_uLevel - 1;
    if (uLevel == m_uDepth) {
        return 0;
    }
    return m_stack[uLevel];
}

void TUnk_989F50::fn_710098AAD0(AkInt64 in_iTimeLeft, bool in_bUnbounded) {
    m_iTimeLeft = in_iTimeLeft;
    m_bUnbounded = in_bUnbounded;
}
