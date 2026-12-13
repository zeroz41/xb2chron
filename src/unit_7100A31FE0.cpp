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

void TUnk_E5B840::fn_7100A33370() {
    m_uFrames = m_sCount > 0 ? (AkUInt16)g_uNumSamplesPerFrame : 0;
}
