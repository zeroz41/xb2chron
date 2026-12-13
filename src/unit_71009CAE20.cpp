#include "unit_71009CAE20.h"

AkUInt32 TUnk_E57C70::fn_71009CB140() {
    return fn_71009CA980() ? 1 : 2;
}

AkUInt32 TUnk_E57C70::fn_71009CB350() {
    return ++m_iRef;
}

AkUInt32 TUnk_E57C70::fn_71009CB370() {
    AkUInt32 iRef = --m_iRef;
    if (iRef == 0) {
        this->~TUnk_E57C70();
        fn_710096C3B0(0, this);
    }
    return iRef;
}

bool TUnk_E57C70::fn_71009CB3D0() {
    return false;
}

bool TUnk_E57C70::fn_71009CB3E0() {
    return false;
}
