#include "unit_7100AD42F0.h"

#include "unit_710096A780.h"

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

void fn_7100AD7B20(const TUnk_AD7B20* in_pMsg) {
    fn_7100ADAB70(8)->fn_7100B198E0(in_pMsg->m_idA, in_pMsg->m_idB, in_pMsg->m_fValue);
}

void fn_7100AD7B70(TUnk_AD7B70* in_pMsg) {
    fn_7100ADAB70(2)->fn_7100B13DA0(in_pMsg->m_id, &in_pMsg->m_params);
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

void fn_7100AD8120(const TUnk_AD7B20* in_pMsg) {
    fn_7100ADAB70(2)->fn_7100B15950(in_pMsg->m_idA, in_pMsg->m_idB, in_pMsg->m_fValue);
}

void fn_7100AD8170(const AkUInt64* in_pID) {
    AkUInt64 id = *in_pID;  // read before the manager is posted
    fn_7100ADAB70(2)->fn_7100B15A20(id);
}

void fn_7100AD8290(const AkUInt64* in_pID) {
    AkUInt64 id = *in_pID;  // read before the manager is posted
    fn_7100ADAB70(2)->fn_7100B18B00(id);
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

void fn_7100ADA740(const AkUInt8* in_pValue) {
    g_spatialSettings.m_uFlag3A = *in_pValue;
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
