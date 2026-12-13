#include "unit_71009E81B0.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"

TUnk_E58798::TUnk_E58798(AkUInt16 in_eActionType)
    : TUnk_E585E8(in_eActionType), m_uSlotIndex(0), m_fxID(0), m_bIsShared(false), m_bIsAudioDeviceElement(false) {}

TUnk_E58798::~TUnk_E58798() {}

TUnk_E58798* TUnk_E58798::fn_71009E8230(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58798(in_eActionType);
}

AKRESULT TUnk_E58798::fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    m_bIsAudioDeviceElement = AK::ReadBankData<AkUInt8>(io_rpData) != 0;
    m_uSlotIndex = AK::ReadBankData<AkUInt8>(io_rpData);
    m_fxID = AK::ReadBankData<AkUInt32>(io_rpData);
    m_bIsShared = AK::ReadBankData<AkUInt8>(io_rpData) != 0;
    return fn_71009E7360(io_rpData, io_rulDataSize);
}

TUnk_E58808::TUnk_E58808(AkUInt16 in_eActionType) : TUnk_E586F8(in_eActionType) {}

TUnk_E58808::~TUnk_E58808() {}

TUnk_E58808* TUnk_E58808::fn_71009E8EA0(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58808(in_eActionType);
}

void TUnk_E58808::fn_71009E8BC0(TUnk_A4BE10* in_pNode) {
    in_pNode->fn_7100A492F0(NULL, m_eFadeCurve, fn_71009E6000());
}

void TUnk_E58808::fn_71009E8C10(TUnk_A4BE10* in_pNode, AkNodeGameObject* in_pGameObj) {
    in_pNode->fn_7100A492F0(in_pGameObj, m_eFadeCurve, fn_71009E6000());
}

void TUnk_E58808::fn_71009E8C60(TUnk_A4BE10* in_pNode) {
    in_pNode->fn_7100A51460(NULL, m_eFadeCurve, fn_71009E6000());
}

void TUnk_E58808::fn_71009E8CB0(TUnk_A4BE10* in_pNode, AkNodeGameObject* in_pGameObj) {
    in_pNode->fn_7100A51460(in_pGameObj, m_eFadeCurve, fn_71009E6000());
}

// Every object but the excepted ones (the node's key and whether it is a bus, slot 2 answering 4).
void TUnk_E58808::fn_71009E8D00(TUnk_A4BE10* in_pNode) {
    for (AkNodeObjectKey* it = m_exceptList.Begin(); it != m_exceptList.End(); ++it) {
        AkNodeObjectKey key;
        key.m_id = in_pNode->m_key;
        key.m_bIsBus = in_pNode->fn_7100A083C0() == 4;
        if (*it == key) {
            return;
        }
    }
    in_pNode->fn_7100A49450(m_eFadeCurve, fn_71009E6000());
}

void TUnk_E58808::fn_71009E8DC0(TUnk_A4BE10* in_pNode, AkNodeGameObject* in_pGameObj) {
    for (AkNodeObjectKey* it = m_exceptList.Begin(); it != m_exceptList.End(); ++it) {
        AkNodeObjectKey key;
        key.m_id = in_pNode->m_key;
        key.m_bIsBus = in_pNode->fn_7100A083C0() == 4;
        if (*it == key) {
            return;
        }
    }
    in_pNode->fn_7100A51460(in_pGameObj, m_eFadeCurve, fn_71009E6000());
}

TUnk_E588A8::TUnk_E588A8(AkUInt16 in_eActionType)
    : TUnk_E586F8(in_eActionType), m_fValue(0), m_fValueMin(0), m_fValueMax(0), m_eValueMeaning(2),
      m_bBypassTransition(false) {}

TUnk_E588A8::~TUnk_E588A8() {}

TUnk_E588A8* TUnk_E588A8::fn_71009E8F60(AkUInt16 in_eActionType) {
    return new (1) TUnk_E588A8(in_eActionType);
}

void TUnk_E588A8::fn_71009E8D00(TUnk_A4BE10* in_pNode) {}

void TUnk_E588A8::fn_71009E8DC0(TUnk_A4BE10* in_pNode, AkNodeGameObject* in_pGameObj) {}

AKRESULT TUnk_E588A8::fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    m_bBypassTransition = AK::ReadBankData<AkUInt8>(io_rpData) != 0;
    AkUInt8 eValueMeaning = AK::ReadBankData<AkUInt8>(io_rpData);
    AkReal32 fValue = AK::ReadBankData<AkReal32>(io_rpData);
    AkReal32 fValueMin = AK::ReadBankData<AkReal32>(io_rpData);
    AkReal32 fValueMax = AK::ReadBankData<AkReal32>(io_rpData);
    m_eValueMeaning = eValueMeaning;
    m_fValue = fValue;
    m_fValueMin = fValueMin;
    m_fValueMax = fValueMax;
    return AK_Success;
}

TUnk_E58948::TUnk_E58948(AkUInt16 in_eActionType) : TUnk_E58508(in_eActionType) {}

TUnk_E58948::~TUnk_E58948() {}

TUnk_E58948* TUnk_E58948::fn_71009E9490(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58948(in_eActionType);
}

AKRESULT TUnk_E58948::fn_7100A02DD0(AkActionPending* in_pAction) {
    TUnk_A4BE10* pNode = fn_71009E6540();
    if (pNode) {
        pNode->fn_7100A87CF0(m_eActionType == 0x1002);
        pNode->Release();
    }
    return AK_Success;
}

TUnk_E589B8::TUnk_E589B8(AkUInt16 in_eActionType) : TUnk_E58508(in_eActionType) {}

TUnk_E589B8::~TUnk_E589B8() {}

TUnk_E589B8* TUnk_E589B8::fn_71009E95E0(AkUInt16 in_eActionType) {
    return new (1) TUnk_E589B8(in_eActionType);
}

AKRESULT TUnk_E589B8::fn_7100A02DD0(AkActionPending* in_pAction) {
    g_pStateMgr->fn_7100A8A960(m_ulElementID, in_pAction->m_pGameObj);
    return AK_Success;
}

TUnk_E58A28::TUnk_E58A28(AkUInt16 in_eActionType) : TUnk_E58AA0(in_eActionType) {}

TUnk_E58A28::~TUnk_E58A28() {}

TUnk_E58A28* TUnk_E58A28::fn_71009E96A0(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58A28(in_eActionType);
}

AKRESULT TUnk_E58A28::fn_7100A02DD0(AkActionPending* in_pAction) {
    if ((m_eActionType & 0xFFFE) != 0x1F02) {
        return AK_Fail;
    }
    AkNodeGameObject* pGameObj = in_pAction->m_pGameObj;
    TUnk_A4BE10* pNode = fn_71009E6540();
    if (!pNode) {
        return AK_Fail;
    }
    AKRESULT eResult = fn_71009E9890(5, pGameObj, in_pAction->m_playingID);
    pNode->Release();
    return eResult;
}

AKRESULT TUnk_E58A28::fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    return AK_Success;
}

void TUnk_E58AA0::fn_71009E97A0(AkNodeActionParams& io_params) {}
