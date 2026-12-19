#include "unit_71009CF7B0.h"

TUnk_9EB7D0::TUnk_9EB7D0(TUnk_9F67C0Key in_key, AkUInt64 in_uMemoryKey, AkInt32 in_iLoadCount, AkInt32 in_iRefCount,
                         AkUInt32 in_uPrepareCount)
    : m_uMemoryKey(in_uMemoryKey), m_pData(0), m_pMedia(0), m_uDataSize(0), m_bUnloadQueued(false), m_uNumMedia(0),
      m_uIndexSize(0), m_unloadCallback() {
    // Assigned here, field by field: the original stores the key's halves after the cleared fields and before the
    // counts.
    m_key.m_uBankID = in_key.m_uBankID;
    m_key.m_eBankType = in_key.m_eBankType;
    m_iLoadCount = in_iLoadCount;
    m_iRefCount = in_iRefCount + in_uPrepareCount;
    m_bFlag0 = in_iLoadCount != 0;
    m_bOwnsMedia = 0;
    m_bMediaPrepared = 0;
    m_uAlignment = 16;
    m_uPrepareCount = in_uPrepareCount;
}

void TUnk_9EB7D0::fn_71009EB820() {
    if (m_bOwnsMedia) {
        fn_710096C3B0(0, m_pMedia);
        m_bOwnsMedia = 0;
    }
    m_pMedia = 0;
}
