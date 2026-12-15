// Wwise (Audiokinetic) 2024.1 code with no symbols: unit_7100A66EA0 (see unit_7100A66EA0.h; the names are not the
// original's).
#include "unit_7100A66EA0.h"
#include "classes/TUnk_1CA628.h"

#include "unit_71009CF7B0.h"  // g_pObjectRegistry
#include "unit_71009F6DB0.h"  // TUnk_A70410
#include "classes/TUnk_E5D488.h"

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
    TUnk_A70410* pObj = m_objects.Exists(in_id);
    m_lock.UnlockRead();
    return pObj;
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
