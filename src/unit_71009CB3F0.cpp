#include "unit_71009CCCF0.h"

TUnk_E57CC8::TUnk_E57CC8() : m_pFirstCtx(0), m_pLastNote(0), m_pFirstNote(0) {}

void TUnk_E57CC8::fn_71009CB540(TUnk_E57C70* in_pCtx) {
    if (m_pFirstCtx) {
        in_pCtx->m_pNextCtx = m_pFirstCtx;
        m_pFirstCtx = in_pCtx;
    } else {
        m_pFirstCtx = in_pCtx;
        in_pCtx->m_pNextCtx = 0;
    }
}

void TUnk_E57CC8::fn_71009CB560(TUnk_E57C70* in_pCtx) {
    TUnk_E57C70* pPrev = 0;
    TUnk_E57C70* pCtx = m_pFirstCtx;
    while (pCtx && pCtx != in_pCtx) {
        pPrev = pCtx;
        pCtx = pCtx->m_pNextCtx;
    }
    if (pCtx) {
        TUnk_E57C70* pNext = pCtx->m_pNextCtx;
        if (m_pFirstCtx == pCtx) {
            m_pFirstCtx = pNext;
        } else {
            pPrev->m_pNextCtx = pNext;
        }
    }
}
