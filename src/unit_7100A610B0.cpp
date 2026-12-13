#include "unit_7100A61E00.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100A610B0 (no symbols, no RTTI): the sequence play-list state's copy and
// history slots, then the random / sequence container's constructor and destructor (its table is this unit's .data).

TUnk_PlaylistInfo* TUnk_E5CE68::fn_7100A610B0(AkUInt16 in_uCount) {
    TUnk_E5CE68* pClone = AkNew(0, TUnk_E5CE68());
    if (pClone) {
        pClone->m_bForward = m_bForward;
        pClone->m_iLastIndex = m_iLastIndex;
    }
    return pClone;
}

AKRESULT TUnk_E5CE68::fn_7100A61100(AK::IWriteBytes* in_pBytes, AkUInt16 in_uCount) {
    if (!in_pBytes->Write<bool>(m_bForward)) {
        return AK_Fail;
    }
    return in_pBytes->Write<AkInt16>(m_iLastIndex) ? AK_Success : AK_Fail;
}

AKRESULT TUnk_E5CE68::fn_7100A61190(AK::IReadBytes* in_pBytes, AkUInt16 in_uCount) {
    if (!in_pBytes->Read<bool>(m_bForward)) {
        return AK_Fail;
    }
    return in_pBytes->Read<AkInt16>(m_iLastIndex) ? AK_Success : AK_Fail;
}

TUnk_E5CEB0::TUnk_E5CEB0()
    : m_pPlayList(NULL), m_pGlobalInfo(NULL), m_uAvoidRepeatCount(0), m_uMode(0), m_uRandomMode(0), m_uPlayType(1),
      m_bListFilled(false), m_bFlag12(true), m_bFlag13(false), m_bInfosLocked(false), m_bExtraFlag(false) {
    m_loopCount.m_base = 1;
    m_bGlobal = true;
}

TUnk_E5CEB0::~TUnk_E5CEB0() {
    for (AkNodeGrowArray<TUnk_RanSeqInfoEntry>::Iterator it = m_infos.Begin(); it != m_infos.End(); ++it) {
        (*it).m_pInfo->fn_7100A60260();
    }
    m_infos.removeAll();
    if (m_pGlobalInfo) {
        m_pGlobalInfo->fn_7100A60260();
        m_pGlobalInfo = NULL;
    }
    if (m_pPlayList) {
        if (m_pPlayList->fn_7100A64B00()) {
            m_pPlayList->fn_7100A64DF0();
            m_bListFilled = false;
        }
        m_pPlayList->fn_7100A64AA0();
        m_pPlayList = NULL;
    }
    m_infos.term();
}

TUnk_E5CEB0* TUnk_E5CEB0::fn_7100A61CA0() {
    return AkNew(2, TUnk_E5CEB0());
}

void TUnk_E5CEB0::fn_7100A4CA80(TUnk_A70410* in_pGameObj) {
    TUnk_E5B198::fn_7100A4CA80(in_pGameObj);
    TUnk_RanSeqInfoEntry* pEntry = m_infos.Exists(in_pGameObj);
    if (pEntry) {
        pEntry->m_pInfo->fn_7100A60260();
        m_infos.Unset(in_pGameObj);
    }
}

AKRESULT TUnk_E5CEB0::fn_7100A61800(AkUInt32 in_uPlayType) {
    if (m_uPlayType == in_uPlayType) {
        if (!m_pPlayList) {
            return fn_7100A61B60();
        }
        return AK_Success;
    }
    m_uPlayType = in_uPlayType;
    if (m_pPlayList) {
        m_pPlayList->fn_7100A64AA0();
    }

    AKRESULT eResult;
    TUnk_PlayList* pList;
    if (m_uPlayType == 1) {
        pList = AkNew(2, TUnk_E5D350());
    } else {
        pList = AkNew(2, TUnk_E5D2D0());
    }
    if (pList) {
        m_pPlayList = pList;
        eResult = m_pPlayList->fn_7100A64A90();
        if (eResult != AK_Success) {
            m_pPlayList->fn_7100A64AA0();
            m_pPlayList = NULL;
        }
    } else {
        eResult = AK_Fail;
        m_pPlayList = NULL;
    }

    for (AkNodeGrowArray<TUnk_RanSeqInfoEntry>::Iterator it = m_infos.Begin(); it != m_infos.End(); ++it) {
        (*it).m_pInfo->fn_7100A60260();
    }
    m_infos.removeAll();
    if (m_pGlobalInfo) {
        m_pGlobalInfo->fn_7100A60260();
        m_pGlobalInfo = NULL;
    }
    return eResult;
}

AKRESULT TUnk_E5CEB0::fn_7100A61B60() {
    if (m_uPlayType == 1) {
        m_pPlayList = AkNew(2, TUnk_E5D350());
    } else {
        m_pPlayList = AkNew(2, TUnk_E5D2D0());
    }
    if (!m_pPlayList) {
        return AK_InsufficientMemory;
    }
    if (m_pPlayList->fn_7100A64A90() == AK_Success) {
        return AK_Success;
    }

    for (AkNodeGrowArray<TUnk_RanSeqInfoEntry>::Iterator it = m_infos.Begin(); it != m_infos.End(); ++it) {
        (*it).m_pInfo->fn_7100A60260();
    }
    m_infos.removeAll();
    if (m_pGlobalInfo) {
        m_pGlobalInfo->fn_7100A60260();
        m_pGlobalInfo = NULL;
    }
    if (m_pPlayList) {
        if (m_pPlayList->fn_7100A64B00()) {
            m_pPlayList->fn_7100A64DF0();
            m_bListFilled = false;
        }
        m_pPlayList->fn_7100A64AA0();
        m_pPlayList = NULL;
    }
    return AK_Fail;
}
