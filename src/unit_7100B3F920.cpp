#include "AK/SoundEngine/unit_7100B28E90.h"
#include "unit_7100A64F90.h"  // TUnk_E5D3F0 (TUnk_A70410::m_pPositions)

void TUnk_E607D0::fn_7100B3F800(SpatialTaskTally* io_pTally) {
    TUnk_E60678* pSubject = m_pSubject;
    if (pSubject->fn_7100B3CFA0() || pSubject->fn_7100B3CE60())
        io_pTally->m_counts[2] += m_pSubject->m_pGameObj->m_pPositions->m_set.m_uNumPositions;
}

void TUnk_E60838::fn_7100B3F800(SpatialTaskTally* io_pTally) {
    TUnk_E60678* pSubject = m_pSubject;
    if (pSubject->fn_7100B3CFA0() || pSubject->fn_7100B3CE60())
        io_pTally->m_counts[2] += m_pSubject->m_pGameObj->m_pPositions->m_set.m_uNumPositions;
}

void TUnk_E60970::fn_7100B3F800(SpatialTaskTally* io_pTally) { ++io_pTally->m_counts[0]; }

void TUnk_E609D8::fn_7100B3F800(SpatialTaskTally* io_pTally) { ++io_pTally->m_counts[4]; }

void TUnk_E60A40::fn_7100B3F800(SpatialTaskTally* io_pTally) { ++io_pTally->m_counts[3]; }

void TUnk_E60AA8::fn_7100B3F800(SpatialTaskTally* io_pTally) { ++io_pTally->m_counts[5]; }

void TUnk_E60B10::fn_7100B3F800(SpatialTaskTally* io_pTally) { ++io_pTally->m_counts[1]; }

void TUnk_E60908::fn_7100B403A0(SpatialTaskContext* in_pCtx) {
    AkUInt32 uLimit = g_spatialSettings.m_uBudget / m_uNumTasks;
    if (uLimit < 2)
        uLimit = 1;
    SpatialItemQueue& rQueue = m_pQueues->m_queues[m_pQueues->m_uCurrent];
    AkUInt32 uLength = rQueue.m_items.m_uLength;
    if (uLimit < uLength) {
        for (AkUInt32 i = 1; i < uLength; ++i) {
            AkUInt32 j = i;
            do {
                AkUInt32 uParent = j >> 1;
                SpatialQueueItem& rChild = rQueue.m_items.m_pItems[j];
                SpatialQueueItem& rUp = rQueue.m_items.m_pItems[uParent];
                if (rChild.m_fKey >= rUp.m_fKey)
                    break;
                SpatialQueueItem tmp;
                tmp = rChild;
                rChild = rUp;
                rUp = tmp;
                j = uParent;
            } while (j != 0);
        }
        rQueue.m_uHeapSize = uLength;
    }

    SpatialItemProcessor processor(g_spatialProcessorValue, g_spatialSettings.m_uTrackerTest, g_spatialSettings.m_uSecond,
                                   in_pCtx->m_pData, g_spatialSettings.m_fProcessorValue, 0.0f, 0.0f);
    processor.fn_7100B509F0(g_spatialSettings.m_uProcessorValue);
    processor.fn_7100B50A10(g_spatialSettings.m_uBudget);
    SpatialItemQueue* pQueue = &m_pQueues->m_queues[m_pQueues->m_uCurrent];
    uLimit = g_spatialSettings.m_uBudget / m_uNumTasks;
    if (uLimit < 2)
        uLimit = 1;
    processor.fn_7100B4F640(pQueue, in_pCtx, uLimit);
    for (SpatialListedComponent<TUnk_E60678>* pComp = TUnk_E60678::s_list.m_pLast; pComp; pComp = pComp->m_pPrev)
        static_cast<TUnk_E60678*>(pComp)->m_bProcessed = 0;
    m_pQueues->fn_7100B3D700(m_uNumTasks);
}
