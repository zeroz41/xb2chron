#include "unit_71009DA7F0.h"

TUnk_E581E0::TUnk_E581E0() {
    g_pMidiDeviceMgr = this;
    m_uFrameBase = 0;
}

TUnk_E581E0::~TUnk_E581E0() {
    g_pMidiDeviceMgr = 0;
}

void TUnk_E581E0::fn_71009CCF80(TUnk_9CB180List* io_pList, TUnk_9CB180Item* in_pItem) {}

void TUnk_E581E0::fn_71009DAD60(AkUInt32 in_uFrames) {
    if (!g_pMidiDeviceMgr) {
        return;
    }
    TUnk_9CB180List list = {};
    TUnk_E57C70* pNext = m_pFirstCtx;
    while (pNext) {
        TUnk_E58200* pCtx = static_cast<TUnk_E58200*>(pNext);
        pNext = pCtx->m_pNextCtx;
        pCtx->fn_71009DB5A0(&list, in_uFrames);
        if (pCtx->fn_71009DB6A0()) {
            RemoveCtx(pCtx);
        }
    }
    fn_71009CB5C0(&list, in_uFrames);
}
