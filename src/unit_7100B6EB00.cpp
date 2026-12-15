// Wwise (Audiokinetic) 2024.1 Vorbis decoder state with no symbols (see unit_7100B6EB00.h; the names are not the
// original's).
#include "unit_7100B6EB00.h"

AkInt32 TUnk_B6F070Vorbis::fn_7100B6EEA0(AkUInt32 in_uA, AkUInt32 in_uLoopCount) {
    m_uRestartSkip = in_uA;
    m_uLoopCountCopy = in_uLoopCount;
    m_iOutBegin = -1;
    m_iOutEnd = -1;
    return 0;
}

void TUnk_B6F070Vorbis::fn_7100B6F070() {
    if (m_ppWork) {
        if (m_ppSaved[0]) {
            fn_710096C3B0(5, m_ppSaved[0]);
            m_ppSaved[0] = 0;
        }
        fn_710096C3B0(5, m_ppWork);
        m_ppWork = 0;
        m_ppSaved = 0;
    }
}
