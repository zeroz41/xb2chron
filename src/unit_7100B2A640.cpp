// Wwise spatial audio: SpatialComponentPart's keyed lists, the shared list g_spatialImageSources, SpatialItemB8's
// set-up and hash list.
#include "AK/SoundEngine/unit_7100B28E90.h"
#include "source/SpatialAudio/Common/AkGeometrySet.h"

TUnk_B29D00 g_spatialImageSources;

void SpatialComponentPart::fn_7100B2A640(TUnk_E60678* in_pOwner) {
    for (TUnk_B2A600* pItem = m_byKey.m_pItems; pItem != m_byKey.m_pItems + m_byKey.m_uLength; ++pItem) {
        pItem->fn_7100B2A520(in_pOwner);
    }
    m_byKey.Term();
    m_default.Term();
}

void SpatialComponentPart::fn_7100B2A8C0(AkUInt32 in_uKey, AkUInt32 in_uId) {
    if (in_uKey == 0) {
        m_default.fn_7100B29D00(in_uId);
        return;
    }
    TUnk_B2A600* pItem = m_byKey.Exists(in_uKey);
    if (pItem) {
        pItem->m_items.fn_7100B29D00(in_uId);
    }
}

void SpatialComponentPart::fn_7100B2A940(AkUInt32 in_uKey) {
    if (in_uKey == 0) {
        m_default.Term();
        for (TUnk_B2A600* pList = m_byKey.m_pItems; pList != m_byKey.m_pItems + m_byKey.m_uLength; ++pList) {
            pList->m_items.Term();
        }
    } else {
        TUnk_B2A600* pList = m_byKey.Exists(in_uKey);
        if (pList) {
            pList->m_items.Term();
        }
    }
}

void fn_7100B2AB60(AkUInt32 in_uId, const SpatialImageSettings& in_settings, const char* in_pName) {
    TUnk_B29D00Item* pItem = g_spatialImageSources.Set(in_uId);
    if (pItem) {
        pItem->m_settings.m_params = in_settings.m_params;
        pItem->m_settings.m_texture = in_settings.m_texture;
        pItem->m_name = in_pName;
    }
}

void fn_7100B2AC60(AkUInt32 in_uId) {
    g_spatialImageSources.fn_7100B29D00(in_uId);
}

void fn_7100B2AC80() {
    g_spatialImageSources.Term();
}

void SpatialComponentPart::fn_7100B2AD20(TUnk_E60678* in_pOwner) {
    TUnk_E5E048* pTracker = in_pOwner->m_pGameObj->m_pTracker;
    for (TUnk_TrackerKeyRef* pRef = pTracker->m_keyRefs.m_pItems;
         pRef != pTracker->m_keyRefs.m_pItems + pTracker->m_keyRefs.m_uLength; ++pRef) {
        if (pRef->m_bActive) {
            TUnk_B2A600* pList = m_byKey.Set(pRef->m_uKey);
            if (pList) {
                pList->m_bActive = true;
            }
        }
    }
    for (TUnk_B2A600* pList = m_byKey.m_pItems; pList != m_byKey.m_pItems + m_byKey.m_uLength; ++pList) {
        pList->fn_7100B29E80(in_pOwner, &m_default, &g_spatialImageSources);
    }
}

// Each tree that cannot get its root terms everything; only the last one's result is answered.
int SpatialItemB8::fn_7100B2B720() {
    AKRESULT res = m_treeA.Init();
    if (res != AK_Success) {
        fn_7100B2BAB0();
    }
    res = m_treeB.Init();
    if (res != AK_Success) {
        fn_7100B2BAB0();
    }
    res = m_treeC.Init();
    if (res != AK_Success) {
        fn_7100B2BAB0();
    }
    return res;
}

void SpatialItemB8::fn_7100B2BAB0() {
    m_buckets.Term();
    m_treeA.Term();
    m_treeB.Term();
    m_treeC.Term();
}

bool SpatialItemB8::fn_7100B2C140() const {
    return m_uNumEntries != 0;
}

// as SpatialManager::fn_7100B15380 over its owners
SpatialItemEntry* SpatialItemB8::fn_7100B2C160(unsigned long in_id) {
    if (HashSize() > 0) {
        AkUInt32 uiTable = (AkUInt32)in_id % HashSize();
        SpatialItemEntry* pItem = m_buckets.m_pItems[uiTable];
        while (pItem) {
            if (pItem->m_key == in_id) {
                return pItem;
            }
            pItem = pItem->m_pNextItem;
        }
    }
    return 0;
}

void SpatialItemB8::fn_7100B2D420(const TUnk_AEDA30* in_pSide) {
    if (!in_pSide->m_pTransform) {
        return;
    }
    for (Iterator it = Begin(); it != End(); ++it) {
        (*it)->fn_7100AE0A20(in_pSide);
    }
}
