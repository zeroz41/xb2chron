// Wwise (Audiokinetic) 2024.1 code with no symbols: switch watchers (see unit_7100A31FE0.h; the names are not the
// original's).
#include "unit_7100A31FE0.h"

bool TUnk_E5B840::fn_7100A33230(AkUInt32 in_paramID, AkReal32 in_fValue) {
    switch (in_paramID) {
    case 0x13:
        m_fValue = in_fValue;
        return true;
    case 0x14:
        return true;
    }
    return false;
}

void TUnk_E5B780::fn_7100A33610() {
    if (m_uFrames == 0) {
        bool bFlag;
        m_osc.fn_7100A33660(&m_fOutput, 1, &bFlag, m_fDepth, m_fDepth, m_fPWM);
    }
}

void TUnk_E5B840::fn_7100A33370() {
    m_uFrames = m_sCount > 0 ? (AkUInt16)g_uNumSamplesPerFrame : 0;
}

void TUnk_E5B7E0::fn_7100A33610() {
    if (m_fLevel != 0.0f) {
        m_uIdle = 0;
    }
    if (m_uAttack == 0) {
        m_fLevel = 1.0f;
        if (m_uDecay == 0) {
            m_fLevel = m_fSustain;
        }
    }
}
