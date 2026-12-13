#include "unit_7100A6FA10.h"
#include "unit_7100A6DF60.h"
#include "unit_7100979E10.h"

// Wwise (Audiokinetic) 2024.1 code of TUnk_E5DA90's file (no symbols, no RTTI;
// 0x7100A6EE80.., .data 0x7100E5DA90..): its constructor and destructor, sound-node slots shared by three tables
// (not written yet) and the source description's constructor.

// Its own file: TUnk_E5D688's constructor and destructor (unit_7100A6DF60) call these out of line.
TUnk_E5DA90::TUnk_E5DA90() {}

TUnk_E5DA90::~TUnk_E5DA90() {}

TUnk_A6F9E0::TUnk_A6F9E0() : m_pData(NULL), m_uKey(~0u) {
    m_media.m_uId = 0;
    m_media.m_uFile = ~0u;
    m_media.m_uSize = 0;
    m_media.m_bFlag0 = false;
    m_media.m_bFlag1 = false;
    m_media.m_eType = 0;
    m_media.m_bSet = false;
    m_media.m_bByName = false;
    m_media.m_bFlag9 = false;
    m_media.m_bOwnsData = false;
    m_media.m_bFlag11 = false;
}

// Slot 30: fn_7100A45F40 on every voice of the node.
void TUnk_E5DA90::fn_7100976980() {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            pVoice->GetVoice()->fn_7100A45F40();
        }
    }
}

// Slot 3: fn_7100A45830 on every voice of the node.
void TUnk_E5DA90::fn_7100977320() {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            pVoice->GetVoice()->fn_7100A45830();
        }
    }
}

// Slot 34: fn_7100A43E70 on the voices of in_pGameObj (all of them for null).
void TUnk_E5DA90::fn_7100976E20(TUnk_A70410* in_pGameObj) {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            if (!in_pGameObj || pVoice->m_rtpcKey.m_pGameObj == in_pGameObj) {
                pVoice->GetVoice()->fn_7100A43E70();
            }
        }
    }
}

// Slot 2: fn_7100A45820 with the index on the voices of in_pGameObj (all of them for null).
void TUnk_E5DA90::fn_7100A10380(AkUInt8 in_index, const void* in_pGameObj) {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            if (!in_pGameObj || pVoice->m_rtpcKey.m_pGameObj == in_pGameObj) {
                pVoice->GetVoice()->fn_7100A45820(in_index);
            }
        }
    }
}

// Slot 32: fn_7100A43E40 with the flag on the voices of in_pGameObj (all of them for null).
void TUnk_E5DA90::fn_7100976BA0(bool in_bFlag, TUnk_A70410* in_pGameObj) {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            if (!in_pGameObj || pVoice->m_rtpcKey.m_pGameObj == in_pGameObj) {
                pVoice->GetVoice()->fn_7100A43E40(in_bFlag);
            }
        }
    }
}

// Slot 33: fn_7100A43E50 with the value and flag on the voices of in_pGameObj (all of them for null).
void TUnk_E5DA90::fn_7100976CE0(AkUInt32 in_uValue, bool in_bFlag, TUnk_A70410* in_pGameObj) {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            if (!in_pGameObj || pVoice->m_rtpcKey.m_pGameObj == in_pGameObj) {
                pVoice->GetVoice()->fn_7100A43E50(in_uValue, in_bFlag);
            }
        }
    }
}
