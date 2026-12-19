// Wwise (Audiokinetic) 2024.1 code with no symbols: unit_7100A66EA0 (see unit_7100A66EA0.h; the names are not the
// original's).
#include "unit_7100A66EA0.h"
#include "classes/TUnk_1CA628.h"

#include "unit_71009CF7B0.h"  // g_pObjectRegistry
#include "unit_71009F6DB0.h"  // TUnk_A70410
#include "classes/TUnk_E5D488.h"
#include "unit_71009D4A80.h"  // TUnk_E58100
#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "classes/TUnk_E59930.h"
#include "unit_7100A987D0.h"  // fn_7100A9A6F0

// No caller and no data pointer reaches it (declared in unit_7100A66EA0.h).
void fn_7100A66EA0() {}

TUnk_1CA628::~TUnk_1CA628() {}

AKRESULT TUnk_1CA628::fn_7100A66F80() {
    m_lock.fn_710096A5E0();
    AKRESULT eResult = m_list.Init(8);
    if (eResult == AK_Success) {
        eResult = g_objectSet.fn_7100A67060(0x80) ? AK_Success : AK_InsufficientMemory;
    }
    m_lock.UnlockWrite();
    return eResult;
}

TUnk_A70410* TUnk_1CA628::fn_7100A67720(AkUInt64 in_id) {
    m_lock.LockRead();
    TUnk_A70410** ppObj = m_objects.Exists(in_id);
    TUnk_A70410* pObj = ppObj ? *ppObj : 0;
    m_lock.UnlockRead();
    return pObj;
}

void TUnk_1CA628::fn_7100A69DC0() {
    for (SpatialListedComponent<TUnk_E58100>* pItem = SpatialListedComponent<TUnk_E58100>::s_list.m_pLast; pItem;
         pItem = pItem->m_pPrev) {
        TUnk_A70410* pGameObj = pItem->m_pGameObj;
        if (pGameObj && pGameObj->m_pPositions) {
            pGameObj->m_pPositions->fn_7100A66110();
        }
    }
    for (TUnk_1CB540::Iterator it = g_objectSet.Begin(); it != g_objectSet.End(); ++it) {
        (*it)->fn_7100A66110();
    }
}

TUnk_A6AAE0::~TUnk_A6AAE0() {
    fn_7100A6ABC0();
}

void TUnk_A6AAE0::fn_7100A6ABC0() {
    for (TUnk_A6AAE0Item** it = m_items; it != m_items + m_length;) {
        TUnk_A6AAE0Item* pItem = *it;
        // Erase by swap: the last entry moves into this place.
        if (it < m_items + m_length - 1) {
            *it = *(m_items + m_length - 1);
        }
        --m_length;
        if (pItem) {
            pItem->reset();
            AkDelete(2, pItem);
        }
    }
    if (m_items) {
        m_length = 0;
        fn_710096C3B0(0, m_items);
        m_items = 0;
        m_reserved = 0;
    }
}

bool TUnk_A6AAE0::fn_7100A6B120(AkUInt32 in_id, TUnk_A6AAE0Item*& out_pItem) {
    TUnk_A6AAE0Item** it = m_items;
    for (TUnk_A6AAE0Item** itEnd = m_items + m_length; it != itEnd; ++it) {
        if ((*it)->m_id == in_id) {
            break;
        }
    }
    if (it == m_items + m_length) {
        return false;
    }
    out_pItem = *it;
    // Erase: the later entries move down.
    TUnk_A6AAE0Item** pLastItem = m_items + (m_length - 1);
    if (it < pLastItem) {
        AKPLATFORM::AkMemMove(it, it + 1, (AkUInt32)(pLastItem - it) * sizeof(TUnk_A6AAE0Item*));
    }
    --m_length;
    return true;
}

TUnk_A70410* TUnk_1CA628::fn_7100A69EB0(AkUInt64 in_id) {
    return g_pObjectRegistry->fn_7100A67720(in_id);
}

// Not identical yet (4 words: the inlined SpatialListedComponent constructor's zeroing store is scheduled before the
// s_list GOT load; the original stores after it). Kept because it is the only function that emits the E5D488 and
// SpatialListedComponent<E5D488> destructors and AkStateMap<AkUInt32, TUnk_E5D488Value>::GrowArray, all identical.
AKRESULT TUnk_1CA628::fn_7100A69700(TUnk_A70410* in_pObj, AkUInt32 in_key, const TUnk_E5D488Value& in_value) {
    if (!in_pObj) {
        return AK_Fail;
    }
    TUnk_E5D488* pComp = in_pObj->m_pKeyedValues;
    if (!pComp) {
        pComp = AkNew(4, TUnk_E5D488);
        if (!pComp) {
            return AK_Fail;
        }
        in_pObj->m_pKeyedValues = pComp;
        pComp->m_pGameObj = in_pObj;
        if (pComp->fn_71009DA480(in_pObj->m_id) != AK_Success) {
            AkDelete(4, pComp);
            in_pObj->m_pKeyedValues = 0;
            return AK_Fail;
        }
    }
    return pComp->m_values.Set(in_key, in_value) ? AK_Success : AK_Fail;
}

void TUnk_1CA628::fn_7100A68CC0(AkUInt64 in_id) {
    m_lock.LockRead();
    TUnk_A70410** ppObj = m_objects.Exists(in_id);
    if (ppObj) {
        TUnk_A70410* pObj = *ppObj;
        pObj->GetOrCreateComponent(pObj->m_pListener);
    }
    m_lock.UnlockRead();
}

AKRESULT TUnk_1CA628::fn_7100A69240(AkUInt64 in_id, AkUInt64 in_listenerId, AkReal32 in_fValue0,
                                    AkReal32 in_fValue1) {
    m_lock.LockRead();
    AKRESULT eResult;
    TUnk_A70410** ppObj = m_objects.Exists(in_id);
    if (ppObj) {
        eResult = fn_7100A69380(*ppObj, in_listenerId, in_fValue0, in_fValue1);
    } else {
        eResult = AK_Fail;
    }
    m_lock.UnlockRead();
    return eResult;
}

AKRESULT TUnk_1CA628::fn_7100A69380(TUnk_A70410* in_pObj, AkUInt64 in_listenerId, AkReal32 in_fValue0,
                                    AkReal32 in_fValue1) {
    fn_7100A68CC0(in_listenerId);
    TUnk_E5D3F0* pPositions = in_pObj->GetOrCreateComponent(in_pObj->m_pPositions);
    if (!pPositions) {
        return AK_Fail;
    }
    return pPositions->fn_7100A66240(in_listenerId, in_fValue0, in_fValue1);
}

void TUnk_1CA628::fn_7100A69A20(TUnk_A4BE10* in_pNode) {
    AkNodeObjectKey key;
    key.m_id = in_pNode->m_key;
    key.m_bIsBus = in_pNode->fn_7100A083C0() == 4;
    for (TUnk_A659C0Node* it = m_list.m_pFirst; it; it = it->m_pNext) {
        if (it->m_key == key) {
            return;
        }
    }
    AkNodeObjectKey* pKey = m_list.AddLast();
    if (pKey) {
        *pKey = key;
    }
}

AKRESULT TUnk_1CA628::fn_7100A69460(AkUInt64 in_id, AkUInt64 in_listenerId, const TUnk_A66440Pair* in_pPairs,
                                    AkUInt32 in_uNumPairs) {
    m_lock.LockRead();
    AKRESULT eResult;
    TUnk_A70410** ppObj = m_objects.Exists(in_id);
    if (ppObj) {
        eResult = fn_7100A695A0(*ppObj, in_listenerId, in_pPairs, in_uNumPairs);
    } else {
        eResult = AK_Fail;
    }
    m_lock.UnlockRead();
    return eResult;
}

AKRESULT TUnk_1CA628::fn_7100A695A0(TUnk_A70410* in_pObj, AkUInt64 in_listenerId, const TUnk_A66440Pair* in_pPairs,
                                    AkUInt32 in_uNumPairs) {
    fn_7100A68CC0(in_listenerId);
    TUnk_E5D3F0* pPositions = in_pObj->GetOrCreateComponent(in_pObj->m_pPositions);
    if (!pPositions) {
        return AK_Fail;
    }
    return pPositions->fn_7100A666F0(in_listenerId, in_pPairs, in_uNumPairs);
}

AKRESULT TUnk_1CA628::fn_7100A67E00(AkUInt64 in_id, const TUnk_A70410PositionEntry* in_pPositions,
                                    AkUInt32 in_uNumPositions, AkUInt8 in_eMultiPositionType, AkUInt8 in_uFlags) {
    m_lock.LockRead();
    AKRESULT eResult = AK_Fail;
    TUnk_A70410** ppObj = m_objects.Exists(in_id);
    if (ppObj) {
        if ((in_uFlags & 1) && (*ppObj)->m_pPositions) {
            (*ppObj)->m_pPositions->fn_7100A65E20(in_pPositions, in_uNumPositions, in_eMultiPositionType);
        }
        if (in_uNumPositions && (in_uFlags & 2) && (*ppObj)->m_pListener) {
            (*ppObj)->m_pListener->fn_71009D4C00(in_pPositions->m_transform);
        }
        eResult = AK_Success;
    }
    m_lock.UnlockRead();
    return eResult;
}

AKRESULT TUnk_1CA628::fn_7100A690C0(AkUInt64 in_id, AkReal32 in_fScaling) {
    m_lock.LockRead();
    AKRESULT eResult = AK_Fail;
    TUnk_A70410** ppObj = m_objects.Exists(in_id);
    if (ppObj) {
        // The object is read through ppObj for each component: the flag's byte store may alias it.
        if (TUnk_E5D3F0* pPositions = (*ppObj)->m_pPositions) {
            pPositions->m_fScaling = in_fScaling;
            pPositions->m_bFlag = true;
            eResult = AK_Success;
        }
        if (TUnk_E58100* pListener = (*ppObj)->m_pListener) {
            pListener->fn_71009D4CA0(in_fScaling);
            eResult = AK_Success;
        }
    }
    m_lock.UnlockRead();
    return eResult;
}

void TUnk_1CA628::fn_7100A68980(AkUInt64 in_id, const TUnk_A68AE0Listener* in_pListeners, AkUInt32 in_uNumListeners) {
    m_lock.LockRead();
    TUnk_A70410** ppObj = m_objects.Exists(in_id);
    if (ppObj) {
        fn_7100A68AE0(*ppObj, in_pListeners, in_uNumListeners, true);
    }
    m_lock.UnlockRead();
}

AKRESULT TUnk_1CA628::fn_7100A67F80(AkUInt64 in_id, AkUInt64 in_followedId) {
    m_lock.LockRead();
    AKRESULT eResult = AK_Fail;
    TUnk_A70410** ppObj = m_objects.Exists(in_id);
    if (ppObj) {
        TUnk_A70410* pObj = *ppObj;
        TUnk_E58100* pListener = pObj->GetOrCreateComponent(pObj->m_pListener);
        if (pListener) {
            if (in_followedId == ~(AkUInt64)0 || in_followedId == in_id) {
                pListener->fn_71009D4D90();
                eResult = AK_Success;
            } else {
                TUnk_A70410** ppFollowed = m_objects.Exists(in_followedId);
                if (ppFollowed) {
                    pListener->fn_71009D4FD0(*ppFollowed);
                    eResult = AK_Success;
                }
            }
        }
    }
    m_lock.UnlockRead();
    return eResult;
}

void TUnk_1CA628::fn_7100A687C0(AkUInt64 in_id) {
    m_lock.LockRead();
    TUnk_A70410** ppObj = m_objects.Exists(in_id);
    TUnk_A70410* pObj = ppObj ? *ppObj : 0;
    if (pObj) {
        TUnk_E59930* pListeners = pObj->m_pOtherComponent;
        if (pListeners) {
            pListeners->fn_7100A06150();
            fn_7100A9A6F0(false);
            TUnk_E5D3F0* pPositions = (*ppObj)->GetOrCreateComponent((*ppObj)->m_pPositions);
            if (pPositions) {
                pPositions->m_bFlag = true;
                pPositions->m_set.fn_7100A68480(pListeners->m_listC);
            }
        }
    }
    m_lock.UnlockRead();
}

void TUnk_1CA628::fn_7100A685E0(const SpatialHybridArray<AkUInt64, 2, 4>& in_ids, AkUInt32 in_eOperation) {
    if (in_eOperation != 2) {
        for (AkUInt64* it = in_ids.Begin(); it != in_ids.End(); ++it) {
            fn_7100A68CC0(*it);
        }
    }
    TUnk_E59930* pShared = TUnk_E59930::GetShared();
    if (!pShared) {
        return;
    }
    switch (in_eOperation) {
    case 0:
        pShared->fn_7100A05DC0(in_ids);
        break;
    case 1:
        pShared->fn_7100A05E20(in_ids);
        break;
    case 2:
        pShared->fn_7100A06000(in_ids);
        break;
    }
    fn_7100A9A6F0(false);
    for (SpatialListedComponent<TUnk_E5D3F0>* pItem = SpatialListedComponent<TUnk_E5D3F0>::s_list.m_pLast; pItem;
         pItem = pItem->m_pPrev) {
        TUnk_E5D3F0* pPositions = static_cast<TUnk_E5D3F0*>(pItem);
        TUnk_E59930* pListeners = pPositions->m_pGameObj->m_pOtherComponent;
        if (!pListeners || !pListeners->m_bActive) {
            pPositions->m_bFlag = true;
            pPositions->m_set.fn_7100A68480(pShared->m_listC);
        }
    }
}

void TUnk_1CA628::fn_7100A67220() {
    m_lock.fn_710096A5E0();
    fn_7100A67340(0);
    fn_7100A675E0(~(AkUInt64)1);
    m_objects.Term();
    m_list.fn_7100A659C0();
    g_objectSet.m_buckets.term();
    m_lock.UnlockWrite();
}

