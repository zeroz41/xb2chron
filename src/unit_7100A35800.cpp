// Wwise (Audiokinetic) 2024.1 sound engine code with no symbols: the context list and per-kind job lists of
// TUnk_A35840, the context array TUnk_A38D40 and the members of TUnk_A39CA0Shared (unit_7100A39CA0.h). The names are not
// the original's.
#include "unit_7100A35800.h"
#include "unit_710096A780.h"

void TUnk_A35840::fn_7100A35800(TUnk_E5B720* in_pCtx) {
    ++in_pCtx->m_iRefCount;
    m_ctxs.AddLast(in_pCtx);
}

template <class TJob, class TCtx>
AKRESULT TUnk_A35840::fn_7100A35C90(TUnk_A35840NodeList& io_rList, TUnk_A35840NodeList::IteratorEx& io_rIt,
                                    TCtx* in_pCtx) {
    TUnk_A35840Node* pPrev = io_rIt.pItem;
    TJob* pJob = static_cast<TJob*>(pPrev);
    if (pJob && pJob->m_params.m_length == pJob->m_params.m_reserved) {
        ++io_rIt;
        pJob = static_cast<TJob*>(io_rIt.pItem);
    }
    if (!pJob) {
        pJob = AkNew(0, TJob());
        if (!pJob) {
            return AK_InsufficientMemory;
        }
        if (pJob->fn_7100A36C20(16) != AK_Success) {
            AkDelete(0, pJob);
            return AK_InsufficientMemory;
        }
        io_rList.AddLast(pJob);
        io_rIt.pItem = pJob;
        io_rIt.pPrevItem = pPrev;
    }
    pJob->m_params.AddLast()->Set(in_pCtx);
    return AK_Success;
}

template <class TJob>
void TUnk_A35840::fn_7100A361A0(TUnk_A35840NodeList& io_rList, TUnk_A35840NodeList::IteratorEx& io_rIt) {
    TUnk_A35840Node* pLast = io_rIt.pItem;
    TJob* pLastJob = static_cast<TJob*>(pLast);
    if (pLastJob && pLastJob->m_params.m_length < pLastJob->m_params.m_reserved / 2) {
        TUnk_A35840Node* pNode = pLast->m_pNextItem;
        while (pNode) {
            TJob* pJob = static_cast<TJob*>(pNode);
            pJob->m_params.removeAll();
            pJob->m_outputs.removeAll();
            io_rList.RemoveItem(pNode, pLast);
            TUnk_A35840Node* pNext = pLast->m_pNextItem;
            AkDelete(0, pJob);
            pNode = pNext;
        }
    }
}

// The per-frame pass fn_7100A35840 that instantiates these is not written yet (3 words off): instantiated here.
template AKRESULT TUnk_A35840::fn_7100A35C90<TUnk_A35840Job0, TUnk_E5B780>(TUnk_A35840NodeList&,
                                                                          TUnk_A35840NodeList::IteratorEx&, TUnk_E5B780*);
template AKRESULT TUnk_A35840::fn_7100A35C90<TUnk_A35840Job1, TUnk_E5B7E0>(TUnk_A35840NodeList&,
                                                                          TUnk_A35840NodeList::IteratorEx&, TUnk_E5B7E0*);
template AKRESULT TUnk_A35840::fn_7100A35C90<TUnk_A35840Job2, TUnk_E5B840>(TUnk_A35840NodeList&,
                                                                          TUnk_A35840NodeList::IteratorEx&, TUnk_E5B840*);
template void TUnk_A35840::fn_7100A361A0<TUnk_A35840Job0>(TUnk_A35840NodeList&, TUnk_A35840NodeList::IteratorEx&);
template void TUnk_A35840::fn_7100A361A0<TUnk_A35840Job1>(TUnk_A35840NodeList&, TUnk_A35840NodeList::IteratorEx&);
template void TUnk_A35840::fn_7100A361A0<TUnk_A35840Job2>(TUnk_A35840NodeList&, TUnk_A35840NodeList::IteratorEx&);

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

void TUnk_A38D40::fn_7100A38FC0(TUnk_E5B720* in_pCtx) {
    TUnk_E5B720** ppCtx = m_ctxs.AddLast();
    if (ppCtx) {
        *ppCtx = in_pCtx;
        ++in_pCtx->m_iRefCount;
        ++(*ppCtx)->m_iEnd;
    }
}

bool TUnk_A38D40::fn_7100A391A0(TUnk_E5B720* in_pCtx) {
    for (AkNodeArray<TUnk_E5B720*>::Iterator it = m_ctxs.BeginIt(); it != m_ctxs.EndIt(); ++it) {
        if (*it == in_pCtx) {
            return true;
        }
    }
    return false;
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

void TUnk_A35840::fn_7100A36B00() {
    TUnk_E5B720* pDone = 0;
    TUnk_A35840List<TUnk_E5B720>::IteratorEx it = m_ctxs.BeginEx();
    while (it != m_ctxs.EndEx()) {
        TUnk_E5B720* pCtx = it.pItem;
        if (pCtx->IsFinished()) {
            it = m_ctxs.Erase(it);
            pCtx->m_pNextItem = pDone;
            pDone = pCtx;
        } else {
            ++it;
        }
    }
    while (pDone) {
        TUnk_E5B720* pTerm = pDone;
        pDone = pTerm->m_pNextItem;
        pTerm->fn_7100A32560();
        if (--pTerm->m_iRefCount == 0) {
            AkDelete(0, pTerm);
        }
    }
}

AkReal32 TUnk_A39CA0Shared::fn_7100A398A0(const AkUInt64& in_uMask) {
    AkReal32 fProduct = 1.0f;
    for (TUnk_A39CA0List::ListItem* pItem = m_entries.m_pFirst; pItem; pItem = pItem->pNextItem) {
        TUnk_A39CA0Item& entry = pItem->Item;
        for (TUnk_A39CA0Point* pPoint = entry.m_points.Begin(); pPoint != entry.m_points.End(); ++pPoint) {
            if ((in_uMask >> pPoint->m_uBit) & 1) {
                fProduct *= entry.m_pCtx->m_fOutput * pPoint->m_scale.m_fScale + pPoint->m_scale.m_fBase;
            }
        }
    }
    return fProduct;
}

AkReal32 TUnk_A39CA0Shared::fn_7100A39A80(const AkUInt64& in_uMask) {
    AkReal32 fProduct = 1.0f;
    for (TUnk_A39CA0List::ListItem* pItem = m_entries.m_pFirst; pItem; pItem = pItem->pNextItem) {
        TUnk_A39CA0Item& entry = pItem->Item;
        for (TUnk_A39CA0Point* pPoint = entry.m_points.Begin(); pPoint != entry.m_points.End(); ++pPoint) {
            if ((in_uMask >> pPoint->m_uBit) & 1) {
                fProduct *= entry.m_pCtx->GetOutput() * pPoint->m_scale.m_fScale + pPoint->m_scale.m_fBase;
            }
        }
    }
    return fProduct;
}
