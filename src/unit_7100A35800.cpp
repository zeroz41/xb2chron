// Wwise (Audiokinetic) 2024.1 sound engine code with no symbols: the context list of TUnk_A35840, the context array
// TUnk_A38D40 and the members of TUnk_A39CA0Shared (unit_7100A39CA0.h). The names are not the original's.
#include "unit_7100A35800.h"
#include "unit_710096A780.h"

void TUnk_A35840::fn_7100A35800(TUnk_E5B720* in_pCtx) {
    ++in_pCtx->m_iRefCount;
    in_pCtx->m_pNextItem = 0;
    if (m_pFirst == 0) {
        m_pFirst = in_pCtx;
    } else {
        m_pLast->m_pNextItem = in_pCtx;
    }
    m_pLast = in_pCtx;
    ++m_ulNumListItems;
}

void TUnk_A38D40::fn_7100A38C60() {
    ReleaseAll();
    m_ctxs.term();
}

TUnk_A38D40& TUnk_A38D40::fn_7100A38D40(const TUnk_A38D40& in_rOther) {
    ReleaseAll();
    fn_7100A38E00(in_rOther);
    return *this;
}

AKRESULT TUnk_A38D40::fn_7100A38E00(const TUnk_A38D40& in_rOther) {
    AkUInt32 uLength = in_rOther.m_ctxs.m_length;
    if (m_ctxs.m_reserved < uLength) {
        if (!m_ctxs.GrowArray(uLength - m_ctxs.m_reserved)) {
            return AK_InsufficientMemory;
        }
    }
    for (TUnk_E5B720** it = in_rOther.m_ctxs.m_items; it != in_rOther.m_ctxs.m_items + in_rOther.m_ctxs.m_length;
         ++it) {
        fn_7100A38FC0(*it);
    }
    return AK_Success;
}

bool TUnk_A38D40::fn_7100A391A0(TUnk_E5B720* in_pCtx) {
    return m_ctxs.Exists(in_pCtx) != 0;
}

TUnk_A39CA0Shared::TUnk_A39CA0Shared() : m_iRefCount(1) {}

TUnk_A39CA0Shared::~TUnk_A39CA0Shared() {}

TUnk_A39CA0List::~TUnk_A39CA0List() {
    for (ListItem* pItem = m_pFirst; pItem; pItem = pItem->pNextItem) {
        TUnk_A39CA0Item& entry = pItem->Item;
        TUnk_E5B720* pCtx = entry.m_pCtx;
        if (entry.m_points.m_length != 0 && entry.m_bCounted) {
            --pCtx->m_sCount;
        }
        --pCtx->m_iEnd;
        if (--pCtx->m_iRefCount == 0) {
            AkDelete(0, pCtx);
        }
        entry.m_points.term();
    }
    Term();
}

bool TUnk_A39CA0Shared::fn_7100A39540(TUnk_E5B720* in_pCtx) {
    TUnk_A39CA0List::ListItem* pItem = m_entries.m_pFirst;
    while (pItem && pItem->Item.m_pCtx != in_pCtx) {
        pItem = pItem->pNextItem;
    }
    return pItem != 0;
}

void TUnk_A39CA0Shared::fn_7100A39560(AkInt32 in_iDelta) {
    for (TUnk_A39CA0List::ListItem* pItem = m_entries.m_pFirst; pItem; pItem = pItem->pNextItem) {
        pItem->Item.m_pCtx->fn_7100A32D40(in_iDelta);
    }
}

void TUnk_A39CA0Shared::fn_7100A39600() {
    for (TUnk_A39CA0List::ListItem* pItem = m_entries.m_pFirst; pItem; pItem = pItem->pNextItem) {
        --pItem->Item.m_pCtx->m_iCurrent;
    }
}

void TUnk_A39CA0Shared::fn_7100A39640(const AkUInt64* in_pMask, AkUInt32* out_puBuffered, AkUInt32* out_puScalar) {
    *out_puScalar = 0;
    *out_puBuffered = 0;
    for (TUnk_A39CA0List::ListItem* pItem = m_entries.m_pFirst; pItem; pItem = pItem->pNextItem) {
        TUnk_A39CA0Item& entry = pItem->Item;
        if (entry.m_pCtx && entry.m_points.m_length != 0) {
            for (TUnk_A39CA0Point* pPoint = entry.m_points.Begin(); pPoint != entry.m_points.End(); ++pPoint) {
                AkUInt32 uBit = pPoint->m_uBit;
                if ((*in_pMask >> uBit) & 1) {
                    if (entry.m_pCtx->GetBuffer()) {
                        ++*out_puBuffered;
                    } else {
                        ++*out_puScalar;
                    }
                }
            }
        }
    }
}

void TUnk_A39CA0Shared::fn_7100A39700() {
    for (TUnk_A39CA0List::ListItem* pItem = m_entries.m_pFirst; pItem; pItem = pItem->pNextItem) {
        TUnk_A39CA0Item& entry = pItem->Item;
        if (entry.m_points.m_length != 0 && entry.m_bCounted) {
            --entry.m_pCtx->m_sCount;
            entry.m_bCounted = false;
        }
        entry.m_points.removeAll();
    }
}

void TUnk_A39CA0Shared::fn_7100A39C40(AkInt32 in_eState, TUnk_A38D40* io_pCtxs) {
    for (TUnk_A39CA0List::ListItem* pItem = m_entries.m_pFirst; pItem; pItem = pItem->pNextItem) {
        TUnk_E5B720* pCtx = pItem->Item.m_pCtx;
        if (pCtx->m_eState == in_eState) {
            io_pCtxs->fn_7100A38FC0(pCtx);
        }
    }
}
