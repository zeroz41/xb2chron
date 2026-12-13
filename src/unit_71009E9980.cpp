#include "unit_71009E9980.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A61E00.h"
#include "unit_7100A89490.h"

TUnk_E58B18::TUnk_E58B18(AkUInt16 in_eActionType)
    : TUnk_E585E8(in_eActionType), m_fSeekValue(0), m_fSeekMin(0), m_fSeekMax(0), m_bIsSeekRelativeToDuration(false),
      m_bSnapToNearestMarker(false) {}

TUnk_E58B18::~TUnk_E58B18() {}

TUnk_E58B18* TUnk_E58B18::fn_71009E9CA0(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58B18(in_eActionType);
}

AKRESULT TUnk_E58B18::fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    m_bIsSeekRelativeToDuration = AK::ReadBankData<AkUInt8>(io_rpData) != 0;
    AkReal32 fSeekValue = AK::ReadBankData<AkReal32>(io_rpData);
    AkReal32 fSeekValueMin = AK::ReadBankData<AkReal32>(io_rpData);
    AkReal32 fSeekValueMax = AK::ReadBankData<AkReal32>(io_rpData);
    m_fSeekValue = fSeekValue;
    m_fSeekMin = fSeekValueMin;
    m_fSeekMax = fSeekValueMax;
    m_bSnapToNearestMarker = AK::ReadBankData<AkUInt8>(io_rpData) != 0;
    return fn_71009E7360(io_rpData, io_rulDataSize);
}

TUnk_E58B88::TUnk_E58B88(AkUInt16 in_eActionType) : TUnk_E58508(in_eActionType), m_groupID(0), m_uValue(0) {}

TUnk_E58B88::~TUnk_E58B88() {}

TUnk_E58B88* TUnk_E58B88::fn_71009EA200(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58B88(in_eActionType);
}

AKRESULT TUnk_E58B88::fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    m_groupID = AK::ReadBankData<AkUInt32>(io_rpData);
    m_uValue = AK::ReadBankData<AkUInt32>(io_rpData);
    return AK_Success;
}

TUnk_E58BF8::TUnk_E58BF8(AkUInt16 in_eActionType) : TUnk_E58AA0(in_eActionType) {
    m_bApplyToStateTransitions = false;
    m_bApplyToDynamicSequence = false;
}

TUnk_E58BF8::~TUnk_E58BF8() {}

TUnk_E58BF8* TUnk_E58BF8::fn_71009EA2F0(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58BF8(in_eActionType);
}

AKRESULT TUnk_E58BF8::fn_7100A02DD0(AkActionPending* in_pAction) {
    AkNodeGameObject* pGameObj = in_pAction->m_pGameObj;
    switch (m_eActionType) {
    case 0x0102:
    case 0x0103: {
        TUnk_A4BE10* pNode = fn_71009E6540();
        if (pNode) {
            AKRESULT eResult = fn_71009E9890(0, pGameObj, in_pAction->m_playingID);
            g_pAudioMgr->fn_71009E1280(pNode, pGameObj, in_pAction->m_playingID);
            pNode->Release();
            return eResult;
        }
        break;
    }
    case 0x0104:
    case 0x0105:
        fn_71009E9B80(0, pGameObj, in_pAction->m_playingID);
        g_pAudioMgr->fn_71009E2BA0(pGameObj, &m_exceptList, in_pAction->m_playingID);
        break;
    }
    return AK_Success;
}

AKRESULT TUnk_E58BF8::fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    AkUInt8 uFlags = AK::ReadBankData<AkUInt8>(io_rpData);
    m_bApplyToStateTransitions = (uFlags >> 1) & 1;
    m_bApplyToDynamicSequence = (uFlags >> 2) & 1;
    return AK_Success;
}

void TUnk_E58BF8::fn_71009E97A0(AkNodeActionParams& io_params) {
    io_params.m_bApplyToStateTransitions = m_bApplyToStateTransitions;
    io_params.m_bApplyToDynamicSequence = m_bApplyToDynamicSequence;
}

TUnk_E58C70::TUnk_E58C70(AkUInt16 in_eActionType) : TUnk_E58AA0(in_eActionType) {}

TUnk_E58C70::~TUnk_E58C70() {}

TUnk_E58C70* TUnk_E58C70::fn_71009EA500(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58C70(in_eActionType);
}

AKRESULT TUnk_E58C70::fn_7100A02DD0(AkActionPending* in_pAction) {
    AkNodeGameObject* pGameObj = in_pAction->m_pGameObj;
    switch (m_eActionType) {
    case 0x0302:
    case 0x0303: {
        TUnk_A4BE10* pNode = fn_71009E6540();
        if (pNode) {
            AKRESULT eResult = fn_71009E9890(2, pGameObj, in_pAction->m_playingID);
            g_pAudioMgr->fn_71009E18C0(pNode, pGameObj, m_bIsMasterResume, in_pAction->m_playingID);
            pNode->Release();
            return eResult;
        }
        break;
    }
    case 0x0304:
    case 0x0305:
        fn_71009E9B80(2, pGameObj, in_pAction->m_playingID);
        g_pAudioMgr->fn_71009E3240(pGameObj, &m_exceptList, m_bIsMasterResume, in_pAction->m_playingID);
        break;
    }
    return AK_Success;
}

AKRESULT TUnk_E58C70::fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    AkUInt8 uFlags = AK::ReadBankData<AkUInt8>(io_rpData);
    m_bIsMasterResume = uFlags & 1;
    m_bApplyToStateTransitions = (uFlags >> 1) & 1;
    m_bApplyToDynamicSequence = (uFlags >> 2) & 1;
    return AK_Success;
}

void TUnk_E58C70::fn_71009E97A0(AkNodeActionParams& io_params) {
    io_params.m_bIsMasterResume = m_bIsMasterResume;
    io_params.m_bApplyToStateTransitions = m_bApplyToStateTransitions;
    io_params.m_bApplyToDynamicSequence = m_bApplyToDynamicSequence;
}

TUnk_E58CE8::TUnk_E58CE8(AkUInt16 in_eActionType) : TUnk_E58AA0(in_eActionType) {
    m_bIncludePendingResume = true;
}

TUnk_E58CE8::~TUnk_E58CE8() {}

TUnk_E58CE8* TUnk_E58CE8::fn_71009EA730(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58CE8(in_eActionType);
}

AKRESULT TUnk_E58CE8::fn_7100A02DD0(AkActionPending* in_pAction) {
    AkNodeGameObject* pGameObj = in_pAction->m_pGameObj;
    AKRESULT eResult = AK_Success;
    switch (m_eActionType) {
    case 0x0202:
    case 0x0203: {
        TUnk_A4BE10* pNode = fn_71009E6540();
        if (pNode) {
            eResult = fn_71009E9890(1, pGameObj, in_pAction->m_playingID);
            g_pAudioMgr->fn_71009E1560(pNode, pGameObj, m_bIncludePendingResume, in_pAction->m_playingID);
            pNode->Release();
        }
        break;
    }
    case 0x0204:
    case 0x0205:
        fn_71009E9B80(1, pGameObj, in_pAction->m_playingID);
        g_pAudioMgr->fn_71009E2760(pGameObj, &m_exceptList, m_bIncludePendingResume, in_pAction->m_playingID);
        break;
    }
    return eResult;
}

AKRESULT TUnk_E58CE8::fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    AkUInt8 uFlags = AK::ReadBankData<AkUInt8>(io_rpData);
    m_bIncludePendingResume = uFlags & 1;
    m_bApplyToStateTransitions = (uFlags >> 1) & 1;
    m_bApplyToDynamicSequence = (uFlags >> 2) & 1;
    return AK_Success;
}

void TUnk_E58CE8::fn_71009E97A0(AkNodeActionParams& io_params) {
    io_params.m_bApplyToStateTransitions = m_bApplyToStateTransitions;
    io_params.m_bApplyToDynamicSequence = m_bApplyToDynamicSequence;
}

TUnk_E58D60::TUnk_E58D60(AkUInt16 in_eActionType) : TUnk_E58508(in_eActionType), m_groupID(0), m_stateID(0) {}

TUnk_E58D60::~TUnk_E58D60() {}

AKRESULT TUnk_E58D60::fn_7100A02DD0(AkActionPending* in_pAction) {
    g_pStateMgr->fn_7100A8A1C0(m_groupID, m_stateID, false, false);
    return AK_Success;
}

TUnk_E58D60* TUnk_E58D60::fn_71009EA9D0(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58D60(in_eActionType);
}

AKRESULT TUnk_E58D60::fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    m_groupID = AK::ReadBankData<AkUInt32>(io_rpData);
    m_stateID = AK::ReadBankData<AkUInt32>(io_rpData);
    return AK_Success;
}

TUnk_E58DD0* TUnk_E58DD0::fn_71009EAA40(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58DD0(in_eActionType);
}

TUnk_E58DD0::TUnk_E58DD0(AkUInt16 in_eActionType) : TUnk_E58508(in_eActionType) {}

TUnk_E58DD0::~TUnk_E58DD0() {}

TUnk_E58E40::TUnk_E58E40(AkUInt16 in_eActionType) : TUnk_E58AA0(in_eActionType) {}

TUnk_E58E40::~TUnk_E58E40() {}

TUnk_E58E40* TUnk_E58E40::fn_71009EACB0(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58E40(in_eActionType);
}

AKRESULT TUnk_E58E40::fn_7100A02DD0(AkActionPending* in_pAction) {
    AkNodeGameObject* pGameObj;
    switch (m_eActionType) {
    case 0x2202:
        pGameObj = 0;
        break;
    case 0x2203:
        pGameObj = in_pAction->m_pGameObj;
        break;
    default:
        return AK_Success;
    }
    TUnk_A4BE10* pNode = fn_71009E6540();
    if (pNode) {
        if (pNode->fn_7100A083D0() == 5) {
            static_cast<TUnk_E5CEB0*>(pNode)->fn_7100A63760(pGameObj);
        }
        pNode->Release();
    }
    return AK_Success;
}

AKRESULT TUnk_E58E40::fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    return AK_Success;
}

TUnk_E58EB8::TUnk_E58EB8(AkUInt16 in_eActionType) : TUnk_E58508(in_eActionType) {}

TUnk_E58EB8::~TUnk_E58EB8() {}

TUnk_E58EB8* TUnk_E58EB8::fn_71009EB050(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58EB8(in_eActionType);
}

AKRESULT TUnk_E58EB8::fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    return AK_Success;
}
