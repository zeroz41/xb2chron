// TUnk_E5F058 (streamed source base): its own translation unit after TUnk_E5EF18's (unit_7100AA8E90): its destructor
// and slot 14 call TUnk_E5EF18's out of line (fn_7100AADE80, fn_7100AADEB0), which one file holding both classes
// inlines.
#include "unit_7100AA8E90.h"
#include "unit_710096A780.h"

TUnk_E5F058::TUnk_E5F058(TUnk_E5BE80* in_pCtx)
    : TUnk_E5EF18(in_pCtx), m_pStream(0), m_pReadCursor(0), m_uBytesLeft(0), m_uReadOffset(0), m_uBlockOffset(0),
      m_uLoopStartOffset(0), m_uLoopEndOffset(0), m_uStreamLoopCount(m_uLoopCount), m_bEndReached(false),
      m_bSkipRelease(false), m_bFlag2(false), m_bPrefetch(false), m_bNotOwned(false), m_bMemoryStream(false),
      m_bLooped(false) {}

TUnk_E5F058::~TUnk_E5F058() {
    if (m_pAnalysis && !m_bNotOwned) {
        fn_710096C3B0(5, m_pAnalysis);
    }
    if (m_pStream) {
        fn_7100AADEB0();
    }
}

bool TUnk_E5F058::fn_7100AAE5D0() {
    return true;
}

bool TUnk_E5F058::fn_7100AAE5F0() {
    return m_pAnalysis && m_bNotOwned;
}

AKRESULT TUnk_E5F058::fn_7100AAEB90(AkUInt64 in_uOffset) {
    if (m_pStream->fn_7100B68860(in_uOffset, TUnk_MoveBegin) == AK_Success) {
        m_uBlockOffset = in_uOffset;
        return AK_Success;
    }
    return AK_Fail;
}

void TUnk_E5F058::fn_7100AADEB0() {
    if (m_pStream) {
        m_pStream->fn_7100B67BE0();
        m_pStream = 0;
    }
    TUnk_E5EF18::fn_7100AADEB0();
}

void TUnk_E5F058::fn_7100AAF680(bool in_bLooping, TUnk_AutoStmHeuristics& out_heuristics) {
    if (in_bLooping) {
        out_heuristics.m_loopStart = m_uLoopStartOffset;
        out_heuristics.m_loopEnd = m_uLoopEndOffset;
    } else {
        out_heuristics.m_loopStart = 0;
        out_heuristics.m_loopEnd = 0;
    }
}

TUnk_AAF810::~TUnk_AAF810() {}
