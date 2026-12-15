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

void TUnk_E57CC8::fn_71009CB5C0(TUnk_9CB180List* io_pList, AkUInt32 in_uFrame) {
    TUnk_9CB180Item* pItem;
    while ((pItem = io_pList->m_pFirst) != 0) {
        io_pList->RemoveFirst(pItem);
        if (pItem->m_uFlags == 2)
            fn_71009CCF80(io_pList, pItem);
        fn_71009CB6A0(pItem->m_pCtx, &pItem->m_event, pItem->m_uFrame, false, false);
        pItem->m_pCtx->fn_71009CB370();
        fn_710096C3B0(0, pItem);
    }
    fn_71009CBA20(in_uFrame);
}

void TUnk_E57CC8::fn_71009CC7C0(TUnk_E57C70* in_pCtx) {
    AkNodeArray<TUnk_E57CC8Entry>::Iterator it = FindEntry(in_pCtx);
    if (it != m_entries.EndIt() && !(*it).m_pFirstNote)
        m_entries.Erase(it);
}

void TUnk_E57CC8::fn_71009CC8C0(TUnk_E57C70* in_pCtx) {
    AkNodeArray<TUnk_E57CC8Entry>::Iterator it = FindEntry(in_pCtx);
    if (it != m_entries.EndIt()) {
        for (TUnk_9CD990* pNote = (*it).m_pFirstNote; pNote; pNote = pNote->m_pNext) {
            if (pNote->m_pCtx == in_pCtx)
                pNote->fn_71009CE960(0);
        }
    }
    for (TUnk_9CD990* pNote = m_pFirstNote; pNote; pNote = pNote->m_pNext) {
        if (pNote->m_pCtx == in_pCtx)
            pNote->fn_71009CE960(0);
    }
}

void TUnk_E57CC8::fn_71009CC9E0(TUnk_E57C70* in_pCtx) {
    AkNodeArray<TUnk_E57CC8Entry>::Iterator it = FindEntry(in_pCtx);
    if (it != m_entries.EndIt()) {
        for (TUnk_9CD990* pNote = (*it).m_pFirstNote; pNote; pNote = pNote->m_pNext) {
            if (pNote->m_pCtx == in_pCtx)
                pNote->fn_71009CEA00(0);
        }
    }
    for (TUnk_9CD990* pNote = m_pFirstNote; pNote; pNote = pNote->m_pNext) {
        if (pNote->m_pCtx == in_pCtx)
            pNote->fn_71009CEA00(0);
    }
}
