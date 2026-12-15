// Wwise spatial audio: SpatialItemB8's hash lookups (and SpatialComponentPart's functions, not written yet).
#include "source/SpatialAudio/Common/AkGeometrySet.h"

// as SpatialManager::fn_7100B15380 over its owners
SpatialItemEntry* SpatialItemB8::fn_7100B2C160(unsigned long in_id) {
    if (m_uNumBuckets > 0) {
        AkUInt32 uiTable = (AkUInt32)in_id % m_uNumBuckets;
        SpatialItemEntry* pItem = m_ppBuckets[uiTable];
        while (pItem) {
            if (pItem->m_key == in_id) {
                return pItem;
            }
            pItem = pItem->m_pNextItem;
        }
    }
    return 0;
}
