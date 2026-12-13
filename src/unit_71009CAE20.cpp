#include "unit_71009CAE20.h"
#include "unit_71009CB3F0.h"

AkUInt32 TUnk_E57C70::fn_71009CB140() {
    return fn_71009CA980() ? 1 : 2;
}

void TUnk_E57C70::fn_71009CB300() {
    TUnk_E57CC8* pMgr = fn_71009C9E50();
    if (pMgr && m_pNode) {
        pMgr->fn_71009CBE00(this);
    }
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

AkUInt32 TUnk_E57C70::fn_71009CB3D0() {
    return 0;
}

bool TUnk_E57C70::fn_71009CB3E0() {
    return false;
}
