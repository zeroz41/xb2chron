#include "unit_7100AD42F0.h"

#include "unit_710096A780.h"
#include "classes/TUnk_1CA628.h"  // g_pObjectRegistry's class
#include "TUnk_E60558.h"        // TUnk_ADCB20
#include "unit_7100B49580.h"    // TUnk_E60BB0 (SpatialPathSet::m_paths' items)
#include "unit_71009DB180.h"    // g_pAudioMgr
#include "unit_7100A64F90.h"    // TUnk_E5D3F0

#include <math.h>
#include <new>

AkReal32 fn_7100AD42F0() {
    // degrees to radians: 0x3C8EFA36, one ulp above pi / 180 rounded to float (the original constant)
    return g_spatialSettings.m_fMaxAngleDegrees * 0.0174532942f;
}

AkReal32 fn_7100AD4310() {
    return g_spatialSettings.m_fMaxAngleDegrees * (1.f / 180.f);
}

AkReal32 fn_7100AD4330(AkReal32 in_fAngle) {
    AkReal32 fMax = fn_7100AD4310();
    AkReal32 fRange = fmaxf(fMax - 1.f, 0.25f);
    AkReal32 fStart = fmaxf(fMax - fRange, 0.f);
    AkReal32 fOffset = in_fAngle - fStart;
    AkReal32 fRatio = 0.f;
    if (fOffset >= 0.f) {
        fRatio = fminf(fOffset, fRange) / fRange;
    }
    return 1.f - fRatio * fRatio;
}

AkJobResult fn_7100AD4390() {
    return fn_7100AD43A0(g_pSpatialManager);
}

void fn_7100AD6A50(void* in_pMsg) {}

AkJobResult fn_7100AD69B0() {
    return AkJobResult::AkMakeJobNow(
        [pMgr = g_pSpatialManager] {
            fn_7100A1F4B0();
            SpatialManager* pManager = pMgr;
            bool bChanged = false;
            for (SpatialListedComponent<TUnk_E60678>* pComp = TUnk_E60678::s_list.m_pLast; pComp; pComp = pComp->m_pPrev) {
                TUnk_E60678* pSubject = static_cast<TUnk_E60678*>(pComp);
                bool bUpdated = pSubject->m_blocks.fn_7100B0F1A0();
                if (bUpdated)
                    pSubject->m_pGameObj->m_pPositions->m_bFlag = 1;
                bChanged |= bUpdated;
            }
            for (SpatialListedComponent<TUnk_E5E070>* pComp = TUnk_E5E070::s_list.m_pLast; pComp; pComp = pComp->m_pPrev) {
                TUnk_E5E048* pTracker = pComp->m_pGameObj->m_pTracker;
                if (!pTracker)
                    continue;
                AkUInt64 id = pTracker->m_pGameObj->m_id;
                SpatialNodeOwner* pOwner = pManager->fn_7100B15380(id == (AkUInt64)-4 ? (AkUInt64)-1 : id);
                if (!pOwner)
                    continue;
                bool bUpdated = pOwner->m_blocks.fn_7100B0F1A0();
                if (bUpdated)
                    pTracker->m_pGameObj->m_pPositions->m_bFlag = 1;
                bChanged |= bUpdated;
            }
            if (bChanged) {
                TUnk_E60420* pAction = AkNew(1, TUnk_E60420());
                if (pAction) {
                    AkActionPending* pPending = AkNew(0, AkActionPending(0));
                    if (pPending) {
                        pPending->m_pAction = pAction;
                        g_pAudioMgr->fn_71009DF360(pPending, static_cast<AkUInt16>(g_uNumSamplesPerFrame), false);  // the original loads it with ldrh
                    }
                    pAction->Release();
                }
            }
            AkJobResult result;
            fn_7100A1F4F0();
            return result;
        },
        0, 17);
}

// The game object's tracker, built (pool 4) when it has none; null when it cannot be built. Inline in the message
// handlers (the steps fn_7100ADAA20 takes for its component).
static inline TUnk_E5E048* GetTracker(TUnk_A70410* in_pGameObj) {
    TUnk_E5E048* pTracker = in_pGameObj->m_pTracker;
    if (!pTracker) {
        pTracker = AkNew(4, TUnk_E5E048);
        if (!pTracker)
            return NULL;
        in_pGameObj->m_pTracker = pTracker;
        pTracker->m_pGameObj = in_pGameObj;
        if (pTracker->fn_71009DA480(in_pGameObj->m_id) != AK_Success) {
            AkDelete(4, pTracker);
            in_pGameObj->m_pTracker = NULL;
            return NULL;
        }
    }
    return pTracker;
}

void fn_7100AD7720(TUnk_AD7720* in_pMsg) {
    if (in_pMsg->m_gameObjID != (AkUInt64)-1) {
        TUnk_A70410* pGameObj = g_pObjectRegistry->fn_7100A67720(in_pMsg->m_gameObjID);
        if (pGameObj && GetTracker(pGameObj)) {
            TUnk_E60678* pComp = fn_7100ADAA20(pGameObj);
            if (pComp)
                pComp->fn_7100B3CEE0(in_pMsg->m_uKey, in_pMsg->m_uId, in_pMsg->m_settings, in_pMsg->GetName());
        }
    } else {
        fn_7100B2AB60(in_pMsg->m_uId, in_pMsg->m_settings, in_pMsg->GetName());
    }
    in_pMsg->m_buffer.Term();
}

void fn_7100AD7830(TUnk_AD7720* in_pMsg) {
    in_pMsg->m_buffer.Term();
}

void fn_7100AD7880(const TUnk_AD7720* in_pMsg) {
    if (in_pMsg->m_gameObjID != (AkUInt64)-1) {
        TUnk_A70410* pGameObj = g_pObjectRegistry->fn_7100A67720(in_pMsg->m_gameObjID);
        if (pGameObj && pGameObj->m_pLateComponents[0])
            static_cast<TUnk_E60678*>(pGameObj->m_pLateComponents[0])->fn_7100B3CF20(in_pMsg->m_uKey, in_pMsg->m_uId);
    } else {
        fn_7100B2AC60(in_pMsg->m_uId);
    }
}

void fn_7100AD7900(const TUnk_AD7720* in_pMsg) {
    if (in_pMsg->m_gameObjID != (AkUInt64)-1) {
        TUnk_A70410* pGameObj = g_pObjectRegistry->fn_7100A67720(in_pMsg->m_gameObjID);
        if (pGameObj && pGameObj->m_pLateComponents[0])
            static_cast<TUnk_E60678*>(pGameObj->m_pLateComponents[0])->fn_7100B3CF60(in_pMsg->m_uKey);
    } else {
        fn_7100B2AC80();
        for (SpatialListedComponent<TUnk_E60678>* pComp = TUnk_E60678::s_list.m_pLast; pComp; pComp = pComp->m_pPrev)
            static_cast<TUnk_E60678*>(pComp)->fn_7100B3CF60(in_pMsg->m_uKey);
    }
}

void fn_7100AD7990(const TUnk_AD7990* in_pMsg) {
    g_pSpatialManager->m_uDirtyFlags |= 8;
    fn_7100ADABC0();
    SpatialNodeShape* pShape = g_pSpatialManager->fn_7100B16820(in_pMsg->m_shapeID);
    if (!pShape)
        return;
    AkReal32 fValueA = in_pMsg->m_fValueA;
    AkReal32 fValueB = in_pMsg->m_fValueB;
    pShape->m_fValueA = fValueA;
    pShape->m_fEdgeValue = fValueB;
    for (int i = 0; i < 4; ++i)
        pShape->m_sideA.m_edges[i].m_fShapeValue = fValueB;
    for (int i = 0; i < 4; ++i)
        pShape->m_sideB.m_edges[i].m_fShapeValue = fValueB;
}

void fn_7100AD7A10(const TUnk_AD7A10* in_pMsg) {
    TUnk_A70410* pGameObj = g_pObjectRegistry->fn_7100A67720(in_pMsg->m_gameObjID);
    if (!pGameObj)
        return;
    g_pSpatialManager->m_uDirtyFlags |= 8;
    fn_7100ADABC0();
    SpatialNodeShape* pShape = g_pSpatialManager->fn_7100B16820(in_pMsg->m_shapeID);
    if (!pShape)
        return;
    pShape->fn_7100AEE600(in_pMsg->m_gameObjID);
    TUnk_E5E048* pTracker = GetTracker(pGameObj);
    if (pTracker)
        pTracker->fn_7100A744E0(in_pMsg->m_shapeID, in_pMsg->m_fValue);
}

void fn_7100AD7B20(const TUnk_AD7B20* in_pMsg) {
    fn_7100ADAB70(8)->fn_7100B198E0(in_pMsg->m_idA, in_pMsg->m_idB, in_pMsg->m_fValue);
}

void fn_7100AD7B70(TUnk_AD7B70* in_pMsg) {
    fn_7100ADAB70(2)->fn_7100B13DA0(in_pMsg->m_id, &in_pMsg->m_params);
}

void fn_7100AD7BC0(TUnk_AD7B70* in_pMsg) {
    TUnk_B13DA0& params = in_pMsg->m_params;
    if (params.m_pTriangles)
        fn_710096C3B0(10, params.m_pTriangles);
    if (params.m_pVertices)
        fn_710096C3B0(10, params.m_pVertices);
    if (params.m_pSurfaces) {
        for (AkUInt32 i = 0; i < params.m_uNumSurfaces; ++i) {
            if (params.m_pSurfaces[i].m_pName)
                fn_710096C3B0(10, params.m_pSurfaces[i].m_pName);
        }
        fn_710096C3B0(10, params.m_pSurfaces);
    }
    params.m_uNumTriangles = 0;
    params.m_pTriangles = NULL;
    params.m_uNumVertices = 0;
    params.m_pVertices = NULL;
    params.m_uNumSurfaces = 0;
    params.m_pSurfaces = NULL;
}

void fn_7100AD7C80(const AkUInt64* in_pID) {
    AkUInt64 id = *in_pID;  // read before the manager is posted
    fn_7100ADAB70(2)->fn_7100B14680(id);
}

void fn_7100AD7CD0(TUnk_AD7CD0* in_pMsg) {
    fn_7100ADAB70(1)->fn_7100B142C0(in_pMsg->m_id, &in_pMsg->m_params);
}

void fn_7100AD7D20(const AkUInt64* in_pID) {
    AkUInt64 id = *in_pID;  // read before the manager is posted
    fn_7100ADAB70(2)->fn_7100B14780(id);
}

void fn_7100AD7EF0(TUnk_AD7D70* in_pMsg) {
    in_pMsg->m_buffer.Term();
}

void fn_7100AD7F40(const AkUInt64* in_pID) {
    AkUInt64 id = *in_pID;
    g_pSpatialManager->m_uDirtyFlags |= 2;
    fn_7100ADABC0();
    if (id != (AkUInt64)-1)
        g_pSpatialManager->fn_7100B18E40(id);
    else
        g_pSpatialManager->fn_7100B19090();
}

void fn_7100AD7FA0(const TUnk_AD7FA0* in_pMsg) {
    TUnk_A70410* pGameObj = g_pObjectRegistry->fn_7100A67720(in_pMsg->m_gameObjID);
    if (!pGameObj)
        return;
    TUnk_E5E048* pTracker = GetTracker(pGameObj);
    if (pTracker) {
        pTracker->m_uLastId = in_pMsg->m_uValue;
        pTracker->m_bFlagD = true;
    }
}

void fn_7100AD8070(const AkUInt64* in_pGameObjID) {
    TUnk_A70410* pGameObj = g_pObjectRegistry->fn_7100A67720(*in_pGameObjID);
    if (!pGameObj)
        return;
    TUnk_E5E048* pTracker = GetTracker(pGameObj);
    if (pTracker)
        pTracker->m_bFlagD = false;
}

void fn_7100AD8120(const TUnk_AD7B20* in_pMsg) {
    fn_7100ADAB70(2)->fn_7100B15950(in_pMsg->m_idA, in_pMsg->m_idB, in_pMsg->m_fValue);
}

void fn_7100AD8170(const AkUInt64* in_pID) {
    AkUInt64 id = *in_pID;  // read before the manager is posted
    fn_7100ADAB70(2)->fn_7100B15A20(id);
}

void fn_7100AD81C0(TUnk_AD81C0* in_pMsg) {
    g_pSpatialManager->m_uDirtyFlags |= 4;
    fn_7100ADABC0();
    g_pSpatialManager->fn_7100B153C0(in_pMsg->m_id, &in_pMsg->m_params, in_pMsg->m_buffer.m_pData);
    in_pMsg->m_buffer.Term();
}

void fn_7100AD8240(TUnk_AD81C0* in_pMsg) {
    in_pMsg->m_buffer.Term();
}

void fn_7100AD8290(const AkUInt64* in_pID) {
    AkUInt64 id = *in_pID;  // read before the manager is posted
    fn_7100ADAB70(2)->fn_7100B18B00(id);
}

void fn_7100AD82E0(const TUnk_AD82E0* in_pMsg) {
    TUnk_A70410* pGameObj = g_pObjectRegistry->fn_7100A67720(in_pMsg->m_gameObjID);
    if (!pGameObj)
        return;
    TUnk_E5E048* pTracker = GetTracker(pGameObj);
    if (pTracker)
        pTracker->fn_7100A71280(in_pMsg->m_uKey);
}

void fn_7100AD83C0(const TUnk_AD83C0* in_pMsg) {
    TUnk_A70410* pGameObj = g_pObjectRegistry->fn_7100A67720(in_pMsg->m_gameObjID);
    if (!pGameObj)
        return;
    TUnk_E5E048* pTracker = GetTracker(pGameObj);
    if (pTracker)
        pTracker->fn_7100A71400(in_pMsg->m_fLevel);
}

void fn_7100ADA550(const SpatialLimitMsg* in_pMsg) {
    if (in_pMsg->m_gameObjID == (AkUInt64)-1) {
        g_spatialSettings.m_uDefaultLimit = in_pMsg->m_iValue;
        return;
    }
    g_pSpatialManager->m_uDirtyFlags |= 8;
    fn_7100ADABC0();
    AkUInt64 key = in_pMsg->m_gameObjID;
    if (key == (AkUInt64)-4) {
        key = (AkUInt64)-1;
    }
    SpatialNodeOwner* pEntry = g_pSpatialManager->fn_7100B15380(key);
    if (pEntry) {
        pEntry->m_iLimit = in_pMsg->m_iValue;
        return;
    }
    TUnk_E60678* pComponent = fn_7100ADAA20(g_pObjectRegistry->fn_7100A67720(in_pMsg->m_gameObjID));
    if (pComponent) {
        pComponent->m_iLimit = in_pMsg->m_iValue;
    }
}

void fn_7100ADA610(const AkUInt32* in_pValue) {
    g_spatialSettings.m_uBudget = *in_pValue;
}

void fn_7100ADA630(const TUnk_ADA630* in_pMsg) {
    TUnk_A70410* pGameObj = g_pObjectRegistry->fn_7100A67720(in_pMsg->m_gameObjID);
    if (!pGameObj)
        return;
    TUnk_E5E048* pTracker = GetTracker(pGameObj);
    TUnk_E60678* pComp = fn_7100ADAA20(pGameObj);
    if (pTracker && pComp) {
        AkReal32 fCurOffset = pComp->m_fOffset;
        AkReal32 fOffset = in_pMsg->m_fOffset;
        AkReal32 fValueA = in_pMsg->m_fValueA;
        if (fOffset != fCurOffset || fValueA != pComp->m_fValueA) {
            pComp->m_fValueA = fValueA;
            pComp->m_fOffset = fOffset;
            pTracker->fn_7100A737C0();
        }
    }
}

void fn_7100ADA740(const AkUInt8* in_pValue) {
    g_spatialSettings.m_uFlag3A = *in_pValue;
}

void fn_7100ADA760(const TUnk_ADA760* in_pMsg) {
    if (in_pMsg->m_gameObjID == (AkUInt64)-1) {
        g_spatialSettings.m_fTimeConstant = in_pMsg->m_fTimeConstant;
        return;
    }
    g_pSpatialManager->m_uDirtyFlags |= 8;
    fn_7100ADABC0();
    AkUInt64 key = in_pMsg->m_gameObjID;
    if (key == (AkUInt64)-4) {
        key = (AkUInt64)-1;
    }
    SpatialNodeOwner* pOwner = g_pSpatialManager->fn_7100B15380(key);
    if (pOwner) {
        pOwner->m_blocks.SetTimeConstant(in_pMsg->m_fTimeConstant);
        return;
    }
    TUnk_A70410* pGameObj = g_pObjectRegistry->fn_7100A67720(in_pMsg->m_gameObjID);
    if (!pGameObj)
        return;
    TUnk_E60678* pComp = fn_7100ADAA20(pGameObj);
    if (!pComp)
        return;
    pComp->m_blocks.SetTimeConstant(in_pMsg->m_fTimeConstant);
    if (pGameObj->m_pPositions)
        pGameObj->m_pPositions->m_bFlag = 1;
}

AKRESULT fn_7100ADA840() {
    if (g_pSpatialRefTable == NULL) {
        g_pSpatialRefTable = static_cast<TUnk_1CE6C0*>(fn_710096C370(9, sizeof(TUnk_1CE6C0)));
        if (g_pSpatialRefTable) {
            new (g_pSpatialRefTable) TUnk_1CE6C0();
            return AK_Success;
        }
    }
    return AK_Fail;
}

TUnk_E606A0* fn_7100ADA8B0(TUnk_A70410* in_pGameObj) {
    if (in_pGameObj->m_pLateComponents[1])
        return static_cast<TUnk_E606A0*>(in_pGameObj->m_pLateComponents[1]);
    TUnk_E606A0* pComp = AkNew(4, TUnk_E606A0);
    if (!pComp)
        return 0;
    in_pGameObj->m_pLateComponents[1] = pComp;
    pComp->m_pGameObj = in_pGameObj;
    if (pComp->fn_71009DA480(in_pGameObj->m_id) != AK_Success) {
        AkDelete(4, pComp);
        in_pGameObj->m_pLateComponents[1] = 0;
        return 0;
    }
    return pComp;
}

TUnk_E60678* fn_7100ADAA20(TUnk_A70410* in_pGameObj) {
    if (in_pGameObj->m_pLateComponents[0])
        return static_cast<TUnk_E60678*>(in_pGameObj->m_pLateComponents[0]);
    TUnk_E60678* pComp = AkNew(4, TUnk_E60678);
    if (!pComp)
        return 0;
    in_pGameObj->m_pLateComponents[0] = pComp;
    pComp->m_pGameObj = in_pGameObj;
    if (pComp->fn_71009DA480(in_pGameObj->m_id) != AK_Success) {
        AkDelete(4, pComp);
        in_pGameObj->m_pLateComponents[0] = 0;
        return 0;
    }
    return pComp;
}

SpatialManager* fn_7100ADAB70(AkUInt8 in_uFlags) {
    g_pSpatialManager->m_uDirtyFlags |= in_uFlags;
    fn_7100ADABC0();
    return g_pSpatialManager;
}

SpatialManager* fn_7100ADABB0() {
    return g_pSpatialManager;
}

bool fn_7100ADACD0() {
    return g_pSpatialManager->m_uDirtyFlags != 0;
}

void TUnk_E606A0::fn_7100ADAE00() {
    m_paths.Reset(false);
    m_queues[0].m_items.RemoveAll();
    m_queues[1].m_items.RemoveAll();
}

void TUnk_E606A0::fn_7100ADAEE0(bool in_bPairs) {
    m_paths.Reset(in_bPairs);
    m_queues[0].m_items.RemoveAll();
    m_queues[1].m_items.RemoveAll();
    for (TUnk_ADCB20** it = m_children.m_pItems; it != m_children.m_pItems + m_children.m_uLength; ++it) {
        if (*it)
            AkDelete(11, *it);
    }
    m_children.Term();
}

// fn_7100AD43A0 (not written yet) starts the components' tasks through SpatialTaskSlot::fn_7100ADB1E0: its instances
// are spelled out here until it is (fn_7100ADB1E0, fn_7100ADC2B0, fn_7100ADC3F0,
// fn_7100ADC530, fn_7100ADC670 in address order).
template bool SpatialTaskSlot::fn_7100ADB1E0<TUnk_E60970>(SpatialManager* in_pManager, TUnk_E606A0* const& in_pEmitter);
template bool SpatialTaskSlot::fn_7100ADB1E0<TUnk_E60838>(SpatialManager* in_pManager, TUnk_E60678* const& in_pSubject);
template bool SpatialTaskSlot::fn_7100ADB1E0<TUnk_E607D0>(SpatialManager* in_pManager, TUnk_E60678* const& in_pSubject);
template bool SpatialTaskSlot::fn_7100ADB1E0<TUnk_E608A0>(SpatialManager* in_pManager, TUnk_E60678* const& in_pSubject);
template bool SpatialTaskSlot::fn_7100ADB1E0<TUnk_E60908>(SpatialManager* in_pManager, TUnk_E606A0* const& in_pQueues,
                                                          const AkUInt32& in_uNumTasks);

TUnk_96A5E0 g_spatialPairLock;

void SpatialPairIter::fn_7100ADDA00(const TUnk_AE0560* in_pKey, SpatialPairStore* in_pStore, AkInt32 in_bSecond) {
    m_pArray = 0;
    g_spatialPairLock.LockRead();
    SpatialPairRecord* pRecord = in_pStore->fn_7100AE0560(in_pKey);
    if (pRecord) {
        fn_7100ADDB50(in_bSecond ? &pRecord->m_second.m_array : &pRecord->m_first.m_array);
    }
}

void fn_7100ADDB00() {
    g_spatialPairLock.UnlockRead();
}

void SpatialPairIter::fn_7100ADDB50(SpatialPairArray* in_pArray) {
    m_pArray = in_pArray;
    m_pEntry = in_pArray->m_pItems;
    if (in_pArray->m_uLength != 0) {
        m_pValue = m_pEntry->m_values.m_pItems;
        if (m_pEntry->m_values.m_uLength == 0) {
            ++m_pEntry;
        }
    }
}

bool SpatialPairIter::fn_7100ADDB90() {
    if (m_pArray == NULL) {
        return true;
    }
    SpatialPairEntry* pEnd = m_pArray->m_pItems + m_pArray->m_uLength;
    return m_pEntry == pEnd;
}

bool SpatialPairIter::fn_7100ADDBC0() {
    AkUInt64* pEnd = m_pEntry->m_values.m_pItems + m_pEntry->m_values.m_uLength;
    return m_pValue == pEnd || m_pValue == NULL;
}

void SpatialPairIter::fn_7100ADDBE0() {
    ++m_pValue;
    if (m_pValue == m_pEntry->m_values.m_pItems + m_pEntry->m_values.m_uLength) {
        fn_7100ADDC40();
    }
}

void SpatialPairIter::fn_7100ADDC30() {
    ++m_pValue;
}

void SpatialPairIter::fn_7100ADDC40() {
    ++m_pEntry;
    if (m_pEntry != m_pArray->m_pItems + m_pArray->m_uLength) {
        m_pValue = m_pEntry->m_values.m_pItems;
    }
}

AkUInt64 SpatialPairIter::fn_7100ADDC70() {
    return m_pEntry->m_key;
}

AkUInt64 SpatialPairIter::fn_7100ADDC80() {
    return *m_pValue;
}

SpatialPair SpatialPairIter::fn_7100ADDC90() {
    SpatialPair pair;
    pair.m_value = *m_pValue;
    pair.m_key = m_pEntry->m_key;
    return pair;
}

void TUnk_ADE120::fn_7100ADE120() {
    for (SpatialPairEntry* it = m_array.m_pItems; it != m_array.m_pItems + m_array.m_uLength; ++it) {
        it->m_values.Term();
    }
    m_array.Term();
    m_uCount = 0;
}

void SpatialPairRecord::fn_7100ADF110() {
    g_spatialPairLock.fn_710096A5E0();
    m_first.fn_7100ADE120();
    m_second.fn_7100ADE120();
    g_spatialPairLock.UnlockWrite();
}

void SpatialPairRecord::fn_7100ADF2D0(const TUnk_AEDA30* in_pSide) {
    m_first.fn_7100ADE220(in_pSide);
    m_second.fn_7100ADE220(in_pSide);
}

SpatialVec3f TUnk_ADF580::fn_7100ADF760(const SpatialVec3f& in_v) const {
    const SpatialScaledTransform* p = m_pTransform;
    SpatialVec3f scale = p->m_scale;
    // the inverse rotation: by the conjugate (-X, -Y, -Z)
    AkReal32 ux = -p->m_rotation.X, uy = -p->m_rotation.Y, uz = -p->m_rotation.Z;
    AkReal32 tx = uy * in_v.Z - uz * in_v.Y;
    AkReal32 ty = uz * in_v.X - ux * in_v.Z;
    AkReal32 tz = ux * in_v.Y - uy * in_v.X;
    tx += tx;
    ty += ty;
    tz += tz;
    SpatialVec3f r;
    r.X = (in_v.X + (p->m_rotation.W * tx + (uy * tz - uz * ty))) / scale.X;
    r.Y = (in_v.Y + (p->m_rotation.W * ty + (uz * tx - ux * tz))) / scale.Y;
    r.Z = (in_v.Z + (p->m_rotation.W * tz + (ux * ty - uy * tx))) / scale.Z;
    return r;
}

void SpatialPathSet::fn_7100ADCBE0() {
    if (m_paths.m_pItems) {
        for (TUnk_E60BB0** it = m_paths.m_pItems, **end = m_paths.m_pItems + m_paths.m_uLength; it != end; ++it) {
            if (*it) {
                (*it)->fn_7100B496C0();
                *it = 0;
            }
        }
        // AkPoolArray::Term over counted holds: the items are released above, so the block goes back unchecked
        // (the original frees it without testing m_pItems again).
        m_paths.m_uLength = 0;
        fn_710096C3B0(11, m_paths.m_pItems);
        m_paths.m_pItems = 0;
        m_paths.m_uReserved = 0;
    }
    m_table.fn_7100ADCCA0();
    m_table.m_buckets.Term();
    m_pairs.fn_7100ADE120();
    m_uState = 0;
}

TUnk_ADCB20::~TUnk_ADCB20() {
    m_shapePaths.m_paths.term();
    m_second.Term();
    m_paths.fn_7100ADCBE0();
    m_slot.fn_7100B3E0C0();
}
