// Wwise (Audiokinetic) code of unit_7100A6C1C0 with no symbols or RTTI: the object fn_7100A6C150 hands out, the
// per-node objects and their map (TUnk_A6C680 / TUnk_A6C5A0) and the buffer settings. The names are not the original's.
#include "unit_7100A6C1C0.h"
#include "unit_7100A02D00.h"  // TUnk_A6C680, TUnk_A0B8D0
#include "unit_7100A48490.h"  // AkNodeArray, TUnk_A0B2C0
#include "unit_7100A66EA0.h"  // TUnk_A6C1C0
#include "unit_7100A90F00.h"  // g_pTransitionManager
#include "unit_71009CF7B0.h"  // g_uSampleRate, g_uNumSamplesPerFrame, g_uQuarterBufferTickMs
#include "unit_7100A3BD60.h"  // g_iAudioWaitTimeMs
#include "unit_7100A13620.h"  // TUnk_SwitchRtpcKey

TUnk_A6C1C0::TUnk_A6C1C0() : m_uFlags(0), m_uFirstLimit(0x400000), m_uSecondLimit(0x40) {}

bool TUnk_A6C1C0::fn_7100A6C1E0(AkUInt32 in_uMask) const {
    return (m_uFlags & in_uMask) != 0;
}

AkUInt32 TUnk_A6C1C0::fn_7100A6C1F0() const {
    return m_uFirstLimit;
}

AkUInt32 TUnk_A6C1C0::fn_7100A6C200() const {
    return m_uSecondLimit;
}

void TUnk_A6C1C0::fn_7100A6C210() {
    delete this;
}

void TUnk_A6C1C0::fn_7100A6C220() {}

TUnk_A6C680::~TUnk_A6C680() {
    if (m_values.m_pProps) {
        AkUInt32 cProps = m_values.m_pProps[0];
        TUnk_A6C680Value* pValues = m_values.Values();
        for (AkUInt32 i = 0; i < cProps; ++i) {
            if (pValues[i].m_pTransition) {
                g_pTransitionManager->fn_7100A91EC0(pValues[i].m_pTransition, this);
            }
        }
    }
    m_list.m_entries.term();
}

TUnk_A6C5A0::~TUnk_A6C5A0() {
    if (m_pMap) {
        for (AkNodeArray<TUnk_A6C5A0Item>::Iterator it = m_pMap->BeginIt(); it != m_pMap->EndIt(); ++it) {
            if ((*it).m_pObject) {
                AkDelete(4, (*it).m_pObject);
            }
        }
        m_pMap->term();
        if (m_pMap) {
            AkDelete(4, m_pMap);
        }
        m_pMap = 0;
    }
    if (m_pTarget) {
        AkDelete(4, m_pTarget);
        m_pTarget = 0;
    }
}

AkInt32 TUnk_A6C5A0::fn_7100A6CD20(TUnk_A70410* in_pGameObj, TUnk_A4BE10* in_pNode) {
    if (in_pNode && in_pNode->HasOwnValue(0x31)) {
        TUnk_SwitchRtpcKey key;
        key.GameObj() = in_pGameObj;
        return in_pNode->fn_7100A4B320(TUnk_StateKey(0x31), key);
    }
    if (m_pMap) {
        TUnk_A6C680** ppObject = m_pMap->Exists(in_pGameObj);
        if (ppObject) {
            return (*ppObject)->m_list.m_bFlag;
        }
    }
    if (m_pTarget) {
        return m_pTarget->m_list.m_bFlag;
    }
    return m_pOwner->fn_7100A0B7D0();
}

AkInt32 TUnk_A6C5A0::fn_7100A6CE60(AkUInt8 in_index, TUnk_A70410* in_pGameObj, TUnk_A4BE10* in_pNode) {
    if (in_pNode && m_pOwner->fn_7100A0B800(in_index)) {
        AkUInt32 uKey = (in_index << 8) | 0x30;
        if (in_pNode->HasOwnValue(uKey)) {
            // A named key made before the game-object key: the original stores it first (fn_7100A6CD20 passes a
            // temporary, stored last).
            TUnk_StateKey stateKey(uKey);
            TUnk_SwitchRtpcKey key;
            key.GameObj() = in_pGameObj;
            return in_pNode->fn_7100A4B320(stateKey, key);
        }
    }
    TUnk_A0B8D0Entry* pEntry = fn_7100A6D080(in_index, in_pGameObj);
    return pEntry ? pEntry->m_value : 0;
}

TUnk_A0B8D0* TUnk_A6C5A0::fn_7100A6D000(const void* in_pKey) {
    if (m_pMap) {
        TUnk_A6C680** ppObject = m_pMap->Exists(in_pKey);
        if (ppObject) {
            return &(*ppObject)->m_list;
        }
    }
    if (m_pTarget) {
        return &m_pTarget->m_list;
    }
    TUnk_A0B320* pBlock = m_pOwner->m_pBlock;
    return pBlock ? &pBlock->m_list : 0;
}

TUnk_A0B8D0Entry* TUnk_A6C5A0::fn_7100A6D080(AkUInt8 in_index, const void* in_pKey) {
    if (m_pMap) {
        TUnk_A6C680** ppObject = m_pMap->Exists(in_pKey);
        if (ppObject) {
            return (*ppObject)->m_list.fn_7100A0B760(in_index);
        }
    }
    if (m_pTarget) {
        return m_pTarget->m_list.fn_7100A0B760(in_index);
    }
    TUnk_A0B320* pBlock = m_pOwner->m_pBlock;
    if (pBlock) {
        return pBlock->m_list.fn_7100A0B760(in_index);
    }
    return 0;
}

AKRESULT TUnk_A6C5A0::fn_7100A6D240(bool in_bFlag) {
    if (m_pTarget) {
        m_pTarget->m_list.m_bFlag = in_bFlag;
    }
    if (m_pMap) {
        for (AkNodeArray<TUnk_A6C5A0Item>::Iterator it = m_pMap->BeginIt(); it != m_pMap->EndIt(); ++it) {
            (*it).m_pObject->m_list.m_bFlag = in_bFlag;
        }
    }
    return AK_Success;
}

AKRESULT TUnk_A6C5A0::fn_7100A6D2A0(bool in_bFlag, bool* out_pbChanged) {
    *out_pbChanged = false;
    if (m_pTarget) {
        if (m_pTarget->m_list.m_bFlag != in_bFlag) {
            *out_pbChanged = true;
        }
        m_pTarget->m_list.m_bFlag = in_bFlag;
    }
    if (m_pMap) {
        for (AkNodeArray<TUnk_A6C5A0Item>::Iterator it = m_pMap->BeginIt(); it != m_pMap->EndIt(); ++it) {
            if ((*it).m_pObject->m_list.m_bFlag != in_bFlag) {
                *out_pbChanged = true;
            }
            (*it).m_pObject->m_list.m_bFlag = in_bFlag;
        }
    }
    return AK_Success;
}

AKRESULT TUnk_A6C5A0::fn_7100A6D330(AkUInt8 in_index, bool in_bValue) {
    bool bChanged;
    return fn_7100A6D360(in_index, in_bValue, &bChanged);
}

AKRESULT TUnk_A6C5A0::fn_7100A6D360(AkUInt8 in_index, bool in_bValue, bool* out_pbChanged) {
    *out_pbChanged = false;
    if (m_pTarget) {
        TUnk_A0B8D0Entry* pEntry = m_pTarget->m_list.fn_7100A0B900(in_index, in_bValue);
        if (pEntry) {
            if (pEntry->m_value != in_bValue) {
                *out_pbChanged = true;
            }
            pEntry->m_value = in_bValue;
        } else if (in_bValue) {
            return AK_InsufficientMemory;
        }
    }
    if (m_pMap) {
        for (AkNodeArray<TUnk_A6C5A0Item>::Iterator it = m_pMap->BeginIt(); it != m_pMap->EndIt(); ++it) {
            TUnk_A0B8D0Entry* pEntry = (*it).m_pObject->m_list.fn_7100A0B900(in_index, in_bValue);
            if (pEntry) {
                if (pEntry->m_value != in_bValue) {
                    *out_pbChanged = true;
                }
                pEntry->m_value = in_bValue;
            } else if (in_bValue) {
                return AK_InsufficientMemory;
            }
        }
    }
    return AK_Success;
}

