// Wwise (Audiokinetic) 2024.1 sound engine code of unit_7100A34280 (no symbols): what g_pRenderHook (TUnk_1CA668)
// forwards to its engine (TUnk_A35840, unit_7100A35800.h), and the engine's term. Lead (inferred, not applied): the
// SDK's modulator manager (AkModulatorMgr.cpp). The names are not the original's.
#include "unit_7100A34280.h"
#include "unit_7100A35800.h"
#include "unit_71009CF7B0.h"  // g_uNumSamplesPerFrame, g_pIndex
#include "unit_7100A66EA0.h"  // TUnk_A6AAE0
#include "unit_7100A2B760.h"  // TUnk_E5B5A0

void TUnk_1CA668::fn_7100A34280() {
    if (m_pEngine) {
        m_pEngine->fn_7100A35500();
    }
}

void TUnk_1CA668::fn_7100A34460(const TUnk_A34460Subscriber& in_subscriber, TUnk_A6AAE0* in_pEntries,
                                const TUnk_9FA500Record& in_params, TUnk_A39CA0* io_pData) {
    for (TUnk_A6AAE0Item** it = in_pEntries->m_items; it != in_pEntries->m_items + in_pEntries->m_length; ++it) {
        if ((*it)->m_eGroupType == 4) {
            fn_7100A34600(in_subscriber, (*it)->m_groupID, in_params, io_pData);
        }
    }
}

void TUnk_1CA668::fn_7100A34B80() {
    m_pEngine->fn_7100A35840(static_cast<AkUInt16>(g_uNumSamplesPerFrame));  // the original loads it with ldrh
}

void TUnk_1CA668::fn_7100A34BA0() {
    m_pEngine->fn_7100A36B00();
}

void TUnk_1CA668::fn_7100A34EA0(AkUInt32 in_id, TUnk_SwitchRtpcKey* in_pKey, const void* in_pUnused) {}

TUnk_A35840::~TUnk_A35840() {}

void TUnk_A35840::fn_7100A35500() {
    while (TUnk_E5B720* pCtx = m_ctxs.m_pFirst) {
        m_ctxs.RemoveItem(pCtx, 0);
        pCtx->fn_7100A330A0();
        pCtx->fn_7100A32560();
        if (--pCtx->m_iRefCount == 0) {
            AkDelete(0, pCtx);
        }
    }
    m_ctxs.m_ulNumListItems = 0;
    m_ctxs.m_pLast = 0;
    m_ctxs.m_pFirst = 0;
    fn_7100A355C0<TUnk_A35840Job1>(m_jobs1);
    fn_7100A355C0<TUnk_A35840Job0>(m_jobs0);
    fn_7100A355C0<TUnk_A35840Job2>(m_jobs2);
}

template <class TJob>
void TUnk_A35840::fn_7100A355C0(TUnk_A35840NodeList& io_rList) {
    TUnk_A35840Node* pNode = io_rList.m_pFirst;
    while (pNode) {
        TUnk_A35840Node* pNext = pNode->m_pNextItem;
        TJob* pJob = static_cast<TJob*>(pNode);
        pJob->m_params.removeAll();
        pJob->m_outputs.removeAll();
        AkDelete(0, pJob);
        pNode = pNext;
    }
    io_rList.m_ulNumListItems = 0;
    io_rList.m_pLast = 0;
    io_rList.m_pFirst = 0;
}
