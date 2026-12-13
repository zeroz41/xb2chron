// Wwise (Audiokinetic) 2024.1 code of unit_7100A867D0 (no symbols, no RTTI): a source's media stream
// (TUnk_A867D0, unit_7100A867D0.h). The names are not the original's.
#include "unit_7100A867D0.h"

#include "AK/SoundEngine/unit_7100B66060.h"

AKRESULT TUnk_A867D0::fn_7100A86BE0() {
    m_uStreamLoopCount = 1;
    if (m_bTwoBlocks && m_bMemoryStream) {
        if (m_pStream) {
            AkUInt64 uOffset = m_uLoopEndOffset;
            if (m_pStream->fn_7100B68860(uOffset, TUnk_MoveBegin) != AK_Success) {
                return AK_Fail;
            }
            m_uBlockOffset = uOffset;
            m_bEndReached = m_uLoopEndOffset == m_uDataEndOffset;
            m_bTwoBlocks = false;
        }
    }
    if (m_pStream) {
        TUnk_AutoStmHeuristics heuristics;
        m_pStream->fn_7100B67FE0(heuristics);
        heuristics.m_loopEnd = 0;
        m_pStream->fn_7100B68040(heuristics);
    }
    return AK_Success;
}
