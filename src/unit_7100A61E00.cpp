// Wwise (Audiokinetic) 2024.1 code with no symbols: the random / sequence container's play logic and the random
// play list (see unit_7100A61E00.h; the names are not the original's).
#include "unit_7100A61E00.h"

AkUInt32 TUnk_E5CEB0::fn_7100A63620() const {
    return m_uMode;
}

void TUnk_E5CEB0::fn_7100A63760(AkNodeGameObject* in_pGameObj) {
    if (m_bInfosLocked) {
        return;
    }
    if (in_pGameObj == 0) {
        for (TUnk_RanSeqInfoEntry* it = m_infos.m_items; it != m_infos.m_items + m_infos.m_length; ++it) {
            it->m_pInfo->fn_7100A60260();
        }
        m_infos.m_length = 0;
        if (m_pGlobalInfo) {
            m_pGlobalInfo->fn_7100A60260();
            m_pGlobalInfo = 0;
        }
        return;
    }
    if (m_bGlobal) {
        return;
    }
    TUnk_RanSeqInfoEntry* pEntry = m_infos.Exists(in_pGameObj);
    if (pEntry) {
        pEntry->m_pInfo->fn_7100A60260();
        m_infos.Unset(in_pGameObj);
    }
}

AkUInt32 TUnk_E5CEB0::fn_7100A638D0() {
    if (m_pPlayList) {
        return m_pPlayList->fn_7100A64B00();
    }
    return 0;
}

AkUInt32 TUnk_E5CEB0::fn_710097AF50() const {
    return 1;
}

AkUInt32 TUnk_E5CEB0::fn_710097AF60() const {
    return 5;
}

TUnk_E5D2D0::TUnk_E5D2D0() {}

// The items are given back by slot 3 before the destructor runs.
TUnk_E5D2D0::~TUnk_E5D2D0() {
    AKASSERT(m_items.m_items == 0);
}

AKRESULT TUnk_E5D2D0::fn_7100A64A90() {
    return AK_Success;
}

void TUnk_E5D2D0::fn_7100A64AA0() {
    m_items.term();
    AkDelete(2, this);
}

AkUInt32 TUnk_E5D2D0::fn_7100A64B00() {
    return m_items.m_length;
}

AkUInt32 TUnk_E5D2D0::fn_7100A64B10(AkUInt16 in_uIndex) {
    return m_items.m_items[in_uIndex].m_uId;
}

void TUnk_E5D2D0::fn_7100A64D20(AkUInt32 in_uId) {
    AkNodeGrowArray<TUnk_PlayListRandomItem>::Iterator it = m_items.Begin();
    while (it != m_items.End()) {
        if ((*it).m_uId == in_uId) {
            it = m_items.Erase(it);
        } else {
            ++it;
        }
    }
}

void TUnk_E5D2D0::fn_7100A64DF0() {
    m_items.m_length = 0;
}

void TUnk_E5D2D0::fn_7100A64E00(AkUInt16 in_uIndex, AkUInt32 in_uWeight) {
    m_items.m_items[in_uIndex].m_uWeight = in_uWeight;
}

AkUInt32 TUnk_E5D2D0::fn_7100A64E10(AkUInt16 in_uIndex) {
    return m_items.m_items[in_uIndex].m_uWeight;
}

AkUInt32 TUnk_E5D2D0::fn_7100A64E20() {
    AkUInt32 uTotal = 0;
    for (TUnk_PlayListRandomItem *it = m_items.m_items, *end = m_items.m_items + m_items.m_length; it != end; ++it) {
        uTotal += it->m_uWeight;
    }
    return uTotal;
}

bool TUnk_E5D2D0::fn_7100A64EE0(AkUInt32 in_uId) {
    for (TUnk_PlayListRandomItem *it = m_items.m_items, *end = m_items.m_items + m_items.m_length; it != end; ++it) {
        if (it->m_uId == in_uId) {
            return true;
        }
    }
    return false;
}

bool TUnk_E5D2D0::fn_7100A64F40(AkUInt32 in_uId, AkUInt16& out_uIndex) {
    AkUInt16 uIndex = 0;
    for (TUnk_PlayListRandomItem *it = m_items.m_items, *end = m_items.m_items + m_items.m_length; it != end; ++it) {
        if (it->m_uId == in_uId) {
            out_uIndex = uIndex;
            return true;
        }
        ++uIndex;
    }
    return false;
}

TUnk_E5BE80* TUnk_E5CEB0::fn_7100A466E0(AkNodeVoiceSound* in_pSound, AkNodeVoiceSource* in_pSource,
                                       AkNodeVoiceParams& in_rParams, const AkNodeVoicePriority& in_rPriority) {
    if (in_rParams.m_eKind == 1) {
        return AkNew(0, TUnk_E5A360(in_rParams, in_pSound, in_pSource, in_rPriority));
    }
    return TUnk_E54428::fn_7100A466E0(in_pSound, in_pSource, in_rParams, in_rPriority);
}

bool TUnk_E5CEB0::fn_7100A53120(TUnk_E54428* in_pNode) {
    if (m_bInfosLocked && m_uAvoidRepeatCount == 0) {
        return true;
    }
    return TUnk_E5B198::fn_7100A53120(in_pNode);
}
