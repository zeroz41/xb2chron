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
