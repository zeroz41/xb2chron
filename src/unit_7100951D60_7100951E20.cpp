#include "Plugins/Common/AkPhaseVocoder.h"

#include "AK/Tools/NX/AkPlatformFuncs.h"

AkUInt32 fn_71009539D0(const AkFFTState* in_pState) {
    return in_pState->m_uSize * sizeof(AkFFTComplex);
}

void fn_7100953EF0(const AkFFTComplex* in_pIn, AkFFTComplex* io_pA, AkFFTComplex* io_pB, const AkFFTState* in_pState) {
    fn_7100953C80(in_pIn, io_pA, io_pB, 1, in_pState);
}
