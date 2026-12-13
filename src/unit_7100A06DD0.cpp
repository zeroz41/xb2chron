#include "unit_7100A02D00.h"

#include <string.h>

#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_710096A780.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A987D0.h"

TUnk_E5A308* TUnk_E5A308::fn_7100A080F0() {
    return AkNew(1, TUnk_E5A308());
}

TUnk_E5A308::TUnk_E5A308() : m_pBlock30(0), m_pBlock38(0) {}

AkUInt32 TUnk_E5A308::fn_7100A083C0() {
    return 0;
}

AkUInt32 TUnk_E5A308::fn_7100A083D0() {
    return 14;
}

void TUnk_E5A308::fn_7100A083E0() {
    AkDelete(1, this);
}

void TUnk_E5A308::fn_7100A08420() {
    fn_7100A1F340(this, 8);
}
