#include "unit_7100A6FA10.h"
#include "unit_7100A6DF60.h"
#include "unit_7100979E10.h"

// Wwise (Audiokinetic) 2024.1 code of TUnk_E5DA90's file (no symbols, no RTTI;
// 0x7100A6EE80.., .data 0x7100E5DA90..): its constructor and destructor, sound-node slots shared by three tables
// (not written yet) and the source description's constructor.

// Its own file: TUnk_E5D688's constructor and destructor (unit_7100A6DF60) call these out of line.
TUnk_E5DA90::TUnk_E5DA90() {}

TUnk_E5DA90::~TUnk_E5DA90() {}

bool TUnk_E5DA90::fn_7100A6EF40(AkNodeActionParams& io_params) {
    bool bResult = false;
    for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
        if (pVoice->GetVoice()->fn_7100A42B20(io_params)) {
            bResult = true;
        }
    }
    return bResult;
}

// Slot 23: slot 8 of the voices of in_pGameObj (all for null) with in_playingID (all for 0).
void TUnk_E5DA90::fn_71009764A0(TUnk_A70410* in_pGameObj, TUnk_A4BE10* in_pNode, AkUInt32 in_playingID) {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            TUnk_E5BE80* pPBI = pVoice->GetVoice();
            if ((!in_pGameObj || pVoice->m_rtpcKey.GameObj() == in_pGameObj) &&
                (!in_playingID || pPBI->GetPlayingID() == in_playingID)) {
                pPBI->fn_7100A43650(in_pNode);
            }
        }
    }
}

// Slot 24: the property change to every pending voice context.
void TUnk_E5DA90::fn_7100975180(TUnk_975C60Params& in_rParams) {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            pVoice->fn_71009FA540(in_rParams);
        }
    }
}

// Slot 26: the gain of in_pItem on every voice (not from a bus).
void TUnk_E5DA90::fn_7100976540(AkReal32 in_fMuteRatio, const TUnk_A43A80Arg* in_pItem, bool in_bIsFromBus) {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            pVoice->GetVoice()->fn_7100A43A30(in_pItem, in_fMuteRatio, false);
        }
    }
}

// Slot 27: the gain of in_pItem on the voices of in_pGameObj (all for null).
void TUnk_E5DA90::fn_7100976700(AkReal32 in_fMuteRatio, TUnk_A70410* in_pGameObj, const TUnk_A43A80Arg* in_pItem,
                                bool in_bFlag) {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            if (!in_pGameObj || pVoice->m_rtpcKey.GameObj() == in_pGameObj) {
                pVoice->GetVoice()->fn_7100A43A30(in_pItem, in_fMuteRatio, in_bFlag);
            }
        }
    }
}

// Slot 28: adds in_fValue to property in_id of the contexts of in_pGameObj (all for null).
void TUnk_E5DA90::fn_7100976840(AkUInt32 in_id, TUnk_A70410* in_pGameObj, AkReal32 in_fValue) {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            if (!in_pGameObj || pVoice->m_rtpcKey.GameObj() == in_pGameObj) {
                pVoice->fn_71009FA770(in_id, in_fValue);
            }
        }
    }
}

// Slot 54: both flags to every pending voice context (TUnk_9FA300::fn_71009FAA50).
void TUnk_E5DA90::fn_7100977340(bool in_bA, bool in_bB) {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            pVoice->fn_71009FAA50(in_bA, in_bB);
        }
    }
}

// Slot 31: in_pFunc on the key's voice when it names one, else on every voice whose key fits in_key.
void TUnk_E5DA90::fn_7100976A80(TUnk_976A80Func in_pFunc, const TUnk_SwitchRtpcKey& in_key, void* in_pCookie) {
    if (m_pChildData) {
        if (in_key.Voice() != nullptr) {
            in_pFunc(static_cast<TUnk_E5BE80*>(in_key.Voice()), in_key, in_pCookie);
        } else {
            for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
                if (pVoice->m_rtpcKey.MatchValidFields(in_key)) {
                    in_pFunc(pVoice->GetVoice(), in_key, in_pCookie);
                }
            }
        }
    }
}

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
            if (!in_pGameObj || pVoice->m_rtpcKey.GameObj() == in_pGameObj) {
                pVoice->GetVoice()->fn_7100A43E70();
            }
        }
    }
}

// Slot 2: fn_7100A45820 with the index on the voices of in_pGameObj (all of them for null).
void TUnk_E5DA90::fn_7100A10380(AkUInt32 in_index, const TUnk_A70410* in_pGameObj) {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            if (!in_pGameObj || pVoice->m_rtpcKey.GameObj() == in_pGameObj) {
                pVoice->GetVoice()->fn_7100A45820(in_index);
            }
        }
    }
}

// Slot 32: fn_7100A43E40 with the flag on the voices of in_pGameObj (all of them for null).
void TUnk_E5DA90::fn_7100976BA0(bool in_bFlag, TUnk_A70410* in_pGameObj) {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            if (!in_pGameObj || pVoice->m_rtpcKey.GameObj() == in_pGameObj) {
                pVoice->GetVoice()->fn_7100A43E40(in_bFlag);
            }
        }
    }
}

// Slot 33: fn_7100A43E50 with the value and flag on the voices of in_pGameObj (all of them for null).
void TUnk_E5DA90::fn_7100976CE0(AkUInt32 in_uValue, bool in_bFlag, TUnk_A70410* in_pGameObj) {
    if (m_pChildData) {
        for (TUnk_A44420* pVoice = m_pChildData->m_pPendingList; pVoice; pVoice = pVoice->m_pNextVoice) {
            if (!in_pGameObj || pVoice->m_rtpcKey.GameObj() == in_pGameObj) {
                pVoice->GetVoice()->fn_7100A43E50(in_uValue, in_bFlag);
            }
        }
    }
}
