#include "AK/SoundEngine/unit_7100B28E90.h"
#include "unit_7100A64F90.h"  // TUnk_E5D3F0 (TUnk_A70410::m_pPositions)
#include "unit_71009D4A80.h"  // g_listenerChangedIDs
#include "unit_7100AD42F0.h"  // SpatialManager
#include "TUnk_E60558.h"  // TUnk_E604D8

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

void TUnk_E60908::fn_7100B403A0(SpatialManager* in_pManager) {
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
                                   in_pManager->m_lastItem, g_spatialSettings.m_fProcessorValue, 0.0f, 0.0f);
    processor.fn_7100B509F0(g_spatialSettings.m_uProcessorValue);
    processor.fn_7100B50A10(g_spatialSettings.m_uBudget);
    SpatialItemQueue* pQueue = &m_pQueues->m_queues[m_pQueues->m_uCurrent];
    uLimit = g_spatialSettings.m_uBudget / m_uNumTasks;
    if (uLimit < 2)
        uLimit = 1;
    processor.fn_7100B4F640(pQueue, in_pManager, uLimit);
    for (SpatialListedComponent<TUnk_E60678>* pComp = TUnk_E60678::s_list.m_pLast; pComp; pComp = pComp->m_pPrev)
        static_cast<TUnk_E60678*>(pComp)->m_bProcessed = 0;
    m_pQueues->fn_7100B3D700(m_uNumTasks);
}

void TUnk_E607D0::fn_7100B3F7F0(SpatialManager* in_pManager) {
    TUnk_E606A0* pEmitter = m_pSubject->m_pLinked;
    if (pEmitter) {
        AkUInt32 uNumPositions = m_pSubject->m_pGameObj->m_pPositions->m_set.m_uNumPositions;
        for (AkUInt32 i = 0; i < uNumPositions; ++i)
            m_pSubject->fn_7100B3FFC0(i, pEmitter, in_pManager);
        m_pSubject->m_pGameObj->m_pPositions->m_bFlag = 1;
    }
}

void TUnk_E609D8::fn_7100B3E140(AkUInt32 in_uValue) {
    TUnk_E60718::fn_7100B3E140(in_uValue);
    if (m_uNotify == 1) {
        bool bExists;
        g_listenerChangedIDs.fn_71009DA1E0(m_pEmitter->m_pGameObj->m_id, bExists);
    }
}

void TUnk_E60AA8::fn_7100B3F7F0(SpatialManager* in_pManager) {
    SpatialNodeShape* pFirst = in_pManager->fn_7100B16820(m_firstShapeID);
    SpatialNodeShape* pSecond = in_pManager->fn_7100B16820(m_secondShapeID);
    SpatialNodeOwner* pOwner = in_pManager->fn_7100B15380(m_ownerKey);
    if (pFirst && pSecond && pOwner) {
        fn_7100B40160(pFirst, pSecond, pOwner, in_pManager, m_pPaths);
        m_pPaths->fn_7100AFAFC0(pFirst, pSecond);
    }
}

void TUnk_E60838::fn_7100B3F7F0(SpatialManager* in_pManager) {
    TUnk_E606A0* pEmitter = m_pSubject->m_pLinked;
    if (pEmitter) {
        AkUInt32 uNumPositions = m_pSubject->m_pGameObj->m_pPositions->m_set.m_uNumPositions;
        for (AkUInt32 i = 0; i < uNumPositions; ++i)
            m_pSubject->fn_7100B3FFC0(i, pEmitter, in_pManager);
        m_pSubject->m_pGameObj->m_pPositions->m_bFlag = 1;
    }
}

void TUnk_E607D0::fn_7100B403A0(SpatialManager* in_pManager) {
    TUnk_E606A0* pEmitter = m_pSubject->m_pLinked;
    if (pEmitter) {
        AkUInt32 uNumPositions = m_pSubject->m_pGameObj->m_pPositions->m_set.m_uNumPositions;
        for (AkUInt32 i = 0; i < uNumPositions; ++i) {
            if (!m_pSubject->fn_7100B3FFC0(i, pEmitter, in_pManager))
                continue;
            if (!m_pSubject->fn_7100B3CE60() || m_pSubject->m_bSecondFlag != 1)
                continue;
            m_pSubject->m_records.m_pItems[i].m_pathList.fn_7100AFA120();
            SpatialItemProcessor processor(g_spatialProcessorValue, g_spatialSettings.m_uTrackerTest,
                                           g_spatialSettings.m_uSecond, in_pManager->m_lastItem,
                                           g_spatialSettings.m_fProcessorValue, 0.0f, 0.0f);
            processor.fn_7100B50A00(g_spatialSettings.m_bProcessorFlag &&
                                    m_pSubject->m_pGameObj->m_pTracker->m_stateBlock.m_state.m_uSecondKey ==
                                        pEmitter->m_pGameObj->m_pTracker->m_stateBlock.m_state.m_uSecondKey);
            processor.fn_7100B50A20(m_pSubject->fn_7100B3CC80());
            processor.fn_7100B4EFD0(pEmitter, m_pSubject, i);
            m_pSubject->m_records.m_pItems[i].m_pathList.fn_7100AFA600(
                pEmitter->m_pGameObj->m_pTracker->m_stateBlock.m_state.m_uSecondKey);
        }
        m_pSubject->m_bSecondFlag = 0;
        m_pSubject->m_pGameObj->m_pPositions->m_bFlag = 1;
    }
}

void TUnk_E60838::fn_7100B403A0(SpatialManager* in_pManager) {
    TUnk_E606A0* pEmitter = m_pSubject->m_pLinked;
    if (pEmitter) {
        AkUInt32 uNumPositions = m_pSubject->m_pGameObj->m_pPositions->m_set.m_uNumPositions;
        for (AkUInt32 i = 0; i < uNumPositions; ++i) {
            if (!m_pSubject->fn_7100B3FFC0(i, pEmitter, in_pManager))
                continue;
            TUnk_E60678* pSubject = m_pSubject;
            if (!pSubject->fn_7100B3CFA0() && !pSubject->fn_7100B3CE60())
                continue;
            m_pSubject->m_records.m_pItems[i].m_pathList.fn_7100AFA120();
            m_pSubject->m_records.m_pItems[i].m_third.RemoveAll();
            SpatialItemProcessor processor(g_spatialProcessorValue, g_spatialSettings.m_uTrackerTest,
                                           g_spatialSettings.m_uSecond, in_pManager->m_lastItem,
                                           g_spatialSettings.m_fProcessorValue, 0.0f, 0.0f);
            processor.fn_7100B509F0(g_spatialSettings.m_uProcessorValue);
            processor.fn_7100B50A00(g_spatialSettings.m_bProcessorFlag &&
                                    m_pSubject->m_pGameObj->m_pTracker->m_stateBlock.m_state.m_uSecondKey ==
                                        pEmitter->m_pGameObj->m_pTracker->m_stateBlock.m_state.m_uSecondKey);
            processor.fn_7100B50A20(m_pSubject->fn_7100B3CC80());
            processor.fn_7100B4ECB0(pEmitter, m_pSubject, i);
            m_pSubject->m_records.m_pItems[i].m_pathList.fn_7100AFA600(
                pEmitter->m_pGameObj->m_pTracker->m_stateBlock.m_state.m_uSecondKey);
        }
        m_pSubject->m_pGameObj->m_pPositions->m_bFlag = 1;
    }
}

void TUnk_B42840::fn_7100B42840() {
    switch (g_spatialSettings.m_uFlag3A) {
    case 0:
        fn_7100B428A0(m_from, m_to, m_pData);
        break;
    case 1:
        fn_7100B42C50(m_from, m_to, m_pData);
        break;
    case 2:
        fn_7100B43010(m_from, m_to, m_pData);
        break;
    }
}

void TUnk_E60AA8::fn_7100B403A0(SpatialManager* in_pManager) {
    SpatialNodeShape* pFirst = in_pManager->fn_7100B16820(m_firstShapeID);
    SpatialNodeShape* pSecond = in_pManager->fn_7100B16820(m_secondShapeID);
    SpatialNodeOwner* pOwner = in_pManager->fn_7100B15380(m_ownerKey);
    if (pFirst && pSecond && pOwner) {
        m_pPaths->Reset();
        fn_7100B40160(pFirst, pSecond, pOwner, in_pManager, m_pPaths);
        {
            SpatialItemProcessor processor(g_spatialProcessorValue, g_spatialSettings.m_uTrackerTest,
                                           g_spatialSettings.m_uSecond, in_pManager->m_lastItem,
                                           g_spatialSettings.m_fProcessorValue, 0.0f, 0.0f);
            processor.fn_7100B509F0(g_spatialSettings.m_uProcessorValue);
            processor.fn_7100B50A00(g_spatialSettings.m_bProcessorFlag);
            if (m_pSideItem == pFirst->fn_7100AEE500(pFirst->fn_7100AEC9F0(pOwner))) {
                processor.fn_7100B4F450(pFirst, pSecond, pOwner, m_pPaths);
                m_pPaths->fn_7100AFB3C0();
            } else {
                processor.fn_7100B4F450(pSecond, pFirst, pOwner, m_pPaths);
            }
        }
        m_pPaths->fn_7100AFAFC0(pFirst, pSecond);
    }
}

void TUnk_E60970::fn_7100B403A0(SpatialManager* in_pManager) {
    SpatialNodeOwner* pOwner =
        in_pManager->fn_7100B15380(m_pEmitter->m_pGameObj->m_pTracker->m_stateBlock.m_state.m_uOwnerKey);
    AkReal32 fValue = g_spatialSettings.m_fProcessorValue;
    if (pOwner)
        fValue = pOwner->fn_7100B08DE0(in_pManager, fValue);
    SpatialItemProcessor processor(g_spatialProcessorValue, g_spatialSettings.m_uTrackerTest, g_spatialSettings.m_uSecond,
                                   in_pManager->m_lastItem, g_spatialSettings.m_fProcessorValue,
                                   g_spatialSettings.m_fProcessorValue, fValue);
    processor.fn_7100B509F0(g_spatialSettings.m_uProcessorValue);
    processor.fn_7100B50A00(g_spatialSettings.m_bProcessorFlag);
    TUnk_E60B78 sampler(2.0f, 6.2831855f, &m_pEmitter->m_paths.m_masksA);
    processor.fn_7100B4DBA0(m_pEmitter, &sampler);
}

void TUnk_E609D8::fn_7100B403A0(SpatialManager* in_pManager) {
    SpatialNodeOwner* pOwner =
        in_pManager->fn_7100B15380(m_pEmitter->m_pGameObj->m_pTracker->m_stateBlock.m_state.m_uOwnerKey);
    if (pOwner) {
        SpatialItemProcessor processor(g_spatialProcessorValue, g_spatialSettings.m_uTrackerTest, g_spatialSettings.m_uSecond,
                                       in_pManager->m_lastItem, g_spatialSettings.m_fProcessorValue,
                                       g_spatialSettings.m_fProcessorValue, g_spatialSettings.m_fProcessorValue);
        processor.fn_7100B509F0(g_spatialSettings.m_uProcessorValue);
        processor.fn_7100B50A00(g_spatialSettings.m_bProcessorFlag);
        SpatialNodeShape* pShape = in_pManager->fn_7100B16820(m_pChild->m_key);
        m_pChild->ResetPaths();
        if (fn_7100B3F920(m_pEmitter, pOwner, m_pChild, pShape, in_pManager))
            processor.fn_7100B4F250(m_pEmitter, m_pChild, pShape, pOwner);
        m_pChild->m_shapePaths.fn_7100AFAFC0(pShape, 0);
        m_pChild->m_fTracedRange = m_pChild->m_fRange;
        m_uNotify = 1;
    }
}

void TUnk_E60B10::fn_7100B40E40(AkUInt32 in_uFirst, AkUInt32 in_uSecond) {
    m_uFirst = m_uFirst > in_uFirst ? m_uFirst : in_uFirst;
    m_uSecond = m_uSecond > in_uSecond ? m_uSecond : in_uSecond;
}

void TUnk_E609D8::fn_7100B3F7F0(SpatialManager* in_pManager) {
    SpatialNodeOwner* pOwner =
        in_pManager->fn_7100B15380(m_pEmitter->m_pGameObj->m_pTracker->m_stateBlock.m_state.m_uOwnerKey);
    if (pOwner) {
        SpatialNodeShape* pShape = in_pManager->fn_7100B16820(m_pChild->m_key);
        fn_7100B3F920(m_pEmitter, pOwner, m_pChild, pShape, in_pManager);
        m_pChild->m_shapePaths.fn_7100AFAFC0(pShape, 0);
    }
}

void TUnk_E60A40::fn_7100B3F7F0(SpatialManager* in_pManager) {
    SpatialNodeOwner* pOwner =
        in_pManager->fn_7100B15380(m_pSubject->m_pGameObj->m_pTracker->m_stateBlock.m_state.m_uOwnerKey);
    SpatialNodeShape* pShape = in_pManager->fn_7100B16820(m_pChild->m_key);
    fn_7100B3FB20(m_pSubject, m_uIndex, pOwner, m_pChild, pShape, in_pManager);
    m_pChild->m_shapePaths.fn_7100AFAFC0(0, pShape);
    m_pSubject->m_pGameObj->m_pPositions->m_bFlag = 1;
}

void TUnk_E60A40::fn_7100B403A0(SpatialManager* in_pManager) {
    SpatialNodeOwner* pOwner =
        in_pManager->fn_7100B15380(m_pSubject->m_pGameObj->m_pTracker->m_stateBlock.m_state.m_uOwnerKey);
    m_pChild->ResetPaths();
    SpatialNodeShape* pShape = in_pManager->fn_7100B16820(m_pChild->m_key);
    if (pShape && pShape->m_bEnabled && pShape->fn_7100AECC00(pOwner)) {
        if (fn_7100B3FB20(m_pSubject, m_uIndex, pOwner, m_pChild, pShape, in_pManager)) {
            TUnk_E60678* pSubject = m_pSubject;
            if (pSubject->fn_7100B3CFA0() || pSubject->fn_7100B3CE60()) {
                SpatialItemProcessor processor(g_spatialProcessorValue, g_spatialSettings.m_uTrackerTest,
                                               g_spatialSettings.m_uSecond, in_pManager->m_lastItem,
                                               g_spatialSettings.m_fProcessorValue, g_spatialSettings.m_fProcessorValue,
                                               g_spatialSettings.m_fProcessorValue);
                processor.fn_7100B509F0(g_spatialSettings.m_uProcessorValue);
                processor.fn_7100B50A00(g_spatialSettings.m_bProcessorFlag);
                processor.fn_7100B50A20(m_pSubject->fn_7100B3CC80());
                processor.fn_7100B4F310(pShape, m_pChild, pOwner, m_pSubject, m_uIndex);
            }
        }
        m_pChild->m_shapePaths.fn_7100AFAFC0(0, pShape);
        m_pChild->m_fTracedRange = m_pChild->m_fRange;
        m_pSubject->m_pGameObj->m_pPositions->m_bFlag = 1;
    }
}
SpatialVec3f TUnk_E60B78::fn_7100B49480() {
    AkUInt32 uHeight = NextRandom(m_pRandom->m_uFirst);
    AkReal32 fHeight = uHeight * (m_fHeightRange * (1.0f / 2147483648.0f)) - 1.0f;
    AkUInt32 uAngle = NextRandom(m_pRandom->m_uSecond);
    AkReal32 fAngle = uAngle * (m_fAngleRange * (1.0f / 2147483648.0f));
    AkReal32 fRadius = sqrtf(1.0f - fHeight * fHeight);
    SpatialVec3f dir;
    dir.X = cosf(fAngle) * fRadius;
    dir.Y = sinf(fAngle) * fRadius;
    dir.Z = fHeight;
    m_pRandom->m_uThird = m_pRandom->m_uFirst ^ m_pRandom->m_uSecond;
    return dir;
}

AkReal32 TUnk_E60B78::fn_7100B49550() {
    return NextRandom(m_pRandom->m_uThird) * (1.0f / 2147483648.0f);
}
