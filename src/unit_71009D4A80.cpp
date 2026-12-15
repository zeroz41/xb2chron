#include "unit_71009D4A80.h"
#include "unit_7100A276B0.h"  // TUnk_A29DC0 (m_pConnection)

#include <math.h>

#include "AK/Tools/Common/AkMath.h"
#include "unit_71009CF7B0.h"  // g_pObjectRegistry
#include "classes/TUnk_1CA628.h"

AKRESULT TUnk_E58100::fn_71009DA480(AkUInt64 in_id) {
    TUnk_E5D3F0* pPositions = m_pGameObj->m_pPositions;
    if (pPositions && pPositions->m_set.m_uNumPositions) {
        fn_71009D4C00(pPositions->m_set.m_pEmitters[0].m_transform);
        fn_71009D4CA0(pPositions->m_fScaling);
    }
    return AK_Success;
}

TUnk_E58100::~TUnk_E58100() {
    fn_71009D4FD0(0);
    if (m_pBlock) {
        fn_710096C3B0(4, m_pBlock);
        m_pBlock = 0;
    }
}

AKRESULT TUnk_E58100::fn_71009D4CA0(AkReal32 in_fScaling) {
    m_listener.m_fScaling = in_fScaling;
    bool bExists;
    g_listenerChangedIDs.fn_71009DA1E0(m_pGameObj->m_id, bExists);
    return AK_Success;
}

void TUnk_E58100::fn_71009D4D90() { fn_71009D4FD0(0); }

void TUnk_E58100::fn_71009D4FD0(TUnk_A70410* in_pObj) {
    if (m_pFollowed != in_pObj) {
        if (m_pFollowed) {
            m_pFollowed->m_pPositions->fn_7100A66760(m_pGameObj->m_id);
            m_pFollowed->release();
        }
        m_pFollowed = in_pObj;
        if (in_pObj) {
            if (in_pObj->m_pPositions->fn_7100A66710(m_pGameObj->m_id) == AK_Success) {
                m_pFollowed->addRef();
            } else {
                m_pFollowed = 0;
            }
        }
        bool bExists;
        g_listenerChangedIDs.fn_71009DA1E0(m_pGameObj->m_id, bExists);
    }
}

TUnk_9FAD10Pos TUnk_E58100::fn_71009D50F0() {
    TUnk_9FAD10Pos pos = m_listener.m_transform.m_position;
    if (m_pFollowed) {
        TUnk_A66440& positions = m_pFollowed->m_pPositions->m_set;
        if (positions.m_uNumPositions) {
            pos = positions.m_pEmitters[0].m_transform.m_position;
        }
    }
    return pos;
}

TUnk_A70410* TUnk_E58100::fn_71009D5120() { return m_pFollowed; }

TUnk_E601B8* TUnk_E58128::fn_71009D9960() { return m_pConnection->fn_7100A2A3A0(); }

TUnk_E60148* TUnk_E58128::fn_71009D9970() { return m_pConnection->fn_7100A2A3B0(); }

AkUInt32 TUnk_E58128::fn_71009D9980() { return m_pConnection->m_uState; }

void* TUnk_E58128::fn_71009D9990() { return m_pConnection->m_pUserData; }

void TUnk_E58128::fn_71009D99A0(void* in_pUserData) { m_pConnection->m_pUserData = in_pUserData; }

AkReal32 TUnk_E58128::fn_71009D99B0() { return m_pCtx->m_fCenterPct * 0.01f; }

AkUInt32 TUnk_E58128::fn_71009D99D0() { return m_pCtx->m_ePanningType; }

void TUnk_E58128::fn_71009D99E0(TUnk_E58128Pos& out_position) {
    AkReal32 fX = m_pCtx->m_fPannerPos[0] * 0.01f;
    AkReal32 fY = m_pCtx->m_fPannerPos[1] * 0.01f;
    AkReal32 fZ = m_pCtx->m_fPannerPos[2] * 0.01f;
    out_position.X = AK::AkClamp(fX, -1.0f, 1.0f);
    out_position.Y = AK::AkClamp(fY, -1.0f, 1.0f);
    out_position.Z = AK::AkClamp(fZ, -1.0f, 1.0f);
}

bool TUnk_E58128::fn_71009D9A40() { return m_pCtx->m_bTrackable; }

AkUInt8 TUnk_E58128::fn_71009D9A50() { return m_pCtx->m_positioning.m_eKind; }

AkUInt32 TUnk_E58128::fn_71009D9A60() {
    bool bExists;
    AkNodePool4HybridArray<AkUInt64, 0x10> listeners;
    AkUInt64 uListenerID = m_pConnection->m_gameObjID;
    AkUInt64* pKey = listeners.fn_71009D9E80(uListenerID, bExists);
    if (!pKey) {
        return AK_Fail;
    }
    *pKey = uListenerID;
    return m_pCtx->fn_71009FC300(listeners, 0);
}

AKRESULT TUnk_E58128::fn_71009D9B00(AkUInt32 in_uIndex, TUnk_D9B00Out& out_rPair) {
    bool bExists;
    AkNodePool4HybridArray<AkUInt64, 0x10> listeners;
    AkUInt64 uListenerID = m_pConnection->m_gameObjID;
    AkUInt64* pKey = listeners.fn_71009D9E80(uListenerID, bExists);
    if (!pKey) {
        return AK_Fail;
    }
    *pKey = uListenerID;
    TUnk_D9B00Out* pPair = m_pCtx->fn_71009FC560(listeners, 0, in_uIndex);
    if (!pPair) {
        return AK_Fail;
    }
    out_rPair = *pPair;
    return AK_Success;
}

bool TUnk_E58128::fn_71009D9E50(AkReal32& out_fMaxDistance) {
    return m_pCtx->m_pNode->fn_7100A53C40(out_fMaxDistance);
}

AkUInt8 TUnk_E58128::fn_71009D9E70() { return m_pCtx->m_positioning.m_eSpatialMode; }

AKRESULT TUnk_E58100::fn_71009D4C00(const TUnk_9FAD10Out& in_transform) {
    m_listener.m_transform = in_transform;
    UpdateMatrix(in_transform);
    bool bExists;
    g_listenerChangedIDs.fn_71009DA1E0(m_pGameObj->m_id, bExists);
    return AK_Success;
}

void TUnk_E58100::fn_71009D4EE0() {
    for (SpatialListedComponent<TUnk_E58100>* pItem = s_list.m_pLast; pItem; pItem = pItem->m_pPrev) {
        TUnk_E58100* pListener = static_cast<TUnk_E58100*>(pItem);
        pListener->UpdateMatrix(pListener->m_listener.m_transform);
        bool bExists;
        g_listenerChangedIDs.fn_71009DA1E0(pListener->m_pGameObj->m_id, bExists);
    }
}

void fn_71009D4A80() {}

TUnk_E58100* TUnk_E58100::fn_71009D4E50(AkUInt64 in_id) {
    TUnk_A70410* pObj = g_pObjectRegistry->fn_7100A67720(in_id);
    return pObj ? static_cast<TUnk_E58100*>(pObj->m_pMidComponents[0]) : 0;
}

void fn_71009D4E80() {
    if (g_listenerChangedIDs.m_length) {
        g_pObjectRegistry->fn_7100A69B20(g_listenerChangedIDs);
        g_listenerChangedIDs.m_length = 0;
    }
}

AkReal32* TUnk_E58100::fn_71009D4F70(AkUInt64 in_id) {
    TUnk_E58100* pListener = fn_71009D4E50(in_id);
    return pListener ? pListener->m_matrix[0] : 0;
}

void TUnk_E58100::fn_71009D9730(TUnk_E5D3F0* in_pEmitter, TUnk_D9B00Out& io_pair, AkReal32 in_fDistance) {
    AkReal32 fScaling = m_listener.m_fScaling;
    if (in_pEmitter->m_pGameObj->m_id != m_pGameObj->m_id) {
        fScaling = in_pEmitter->m_fScaling * fScaling;
    }
    io_pair.m_fScaling = fScaling;
    io_pair.m_fDistance = in_fDistance / fScaling;
}

template <typename T, AkUInt32 N>
T* AkNodePool4HybridArray<T, N>::fn_71009D9E80(T in_key, bool& out_bExists) {
    T* pItem = BinarySearchAdd(in_key, out_bExists);
    if (pItem) {
        return Insert((AkUInt32)(pItem - m_items));
    }
    return AddLast();
}

// Not identical (fn_71009DA000, 2 words): the original schedules `mov x19, x0` before the add of the new reserve
// (the same scheduling as SpatialTransferKeyArray::GrowArray, unit_7100B28E90.h); kept as the one definition
// fn_71009D9E80 calls.
template <typename T, AkUInt32 N>
bool AkNodePool4HybridArray<T, N>::GrowArray(AkUInt32 in_uGrowBy) {
    AkUInt32 uNewReserve = m_reserved + in_uGrowBy;
    T* pNewItems;
    size_t cItems = m_length;
    if (m_items) {
        pNewItems = static_cast<T*>(ReAlloc(m_items, sizeof(T) * cItems, sizeof(T) * uNewReserve));
        if (!pNewItems) {
            return false;
        }
    } else {
        pNewItems = static_cast<T*>(Alloc(sizeof(T) * uNewReserve));
        if (!pNewItems) {
            return false;
        }
        if (m_items && m_items != pNewItems) {
            for (size_t i = 0; i < cItems; ++i) {
                AkPlacementNew(pNewItems + i) T;
                pNewItems[i] = m_items[i];
                m_items[i].~T();
            }
            Free(m_items);
        }
    }
    m_items = pNewItems;
    m_reserved = uNewReserve;
    return true;
}
