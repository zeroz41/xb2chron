// Wwise (Audiokinetic) 2024.1 action classes of unit_71009E7230 (no symbols, no RTTI): the excepting action base
// TUnk_E585E8 and the property-setting action TUnk_E58658. The names are not the original's.
#include "unit_71009E7C30.h"
#include "AK/SoundEngine/Common/AkBankReadHelpers.h"

TUnk_E585E8::TUnk_E585E8(AkUInt16 in_eActionType) : TUnk_E58508(in_eActionType) {}

TUnk_E585E8::~TUnk_E585E8() {
    m_exceptList.term();
}

TUnk_E58658::TUnk_E58658(AkUInt16 in_eActionType, AkUInt8 in_ePropID)
    : TUnk_E586F8(in_eActionType), m_fValue(0), m_fValueMin(0), m_fValueMax(0), m_eValueMeaning(2),
      m_ePropID(in_ePropID) {}

TUnk_E58658::~TUnk_E58658() {}

void TUnk_E58658::fn_71009E8BC0(TUnk_A4BE10* in_pNode) {
    AkReal32 fValue = m_fValue;
    AkUInt8 eValueMeaning = m_eValueMeaning;
    fValue += AkRandomInRange(m_fValueMax - m_fValueMin) + m_fValueMin;
    in_pNode->fn_7100A49250(m_ePropID, NULL, eValueMeaning, fValue, m_eFadeCurve, fn_71009E6000());
}

void TUnk_E58658::fn_71009E8C10(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj) {
    AkReal32 fValue = m_fValue;
    AkUInt8 eValueMeaning = m_eValueMeaning;
    fValue += AkRandomInRange(m_fValueMax - m_fValueMin) + m_fValueMin;
    in_pNode->fn_7100A49250(m_ePropID, in_pGameObj, eValueMeaning, fValue, m_eFadeCurve, fn_71009E6000());
}

void TUnk_E58658::fn_71009E8C60(TUnk_A4BE10* in_pNode) {
    in_pNode->fn_7100A512A0(m_ePropID, m_eFadeCurve, fn_71009E6000());
}

void TUnk_E58658::fn_71009E8CB0(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj) {
    in_pNode->fn_7100A49250(m_ePropID, in_pGameObj, 0, 0.0f, m_eFadeCurve, fn_71009E6000());
}

// Every object but the excepted ones (the node's key and whether it is a bus, slot 2 answering 4).
void TUnk_E58658::fn_71009E8D00(TUnk_A4BE10* in_pNode) {
    for (AkNodeObjectKey* it = m_exceptList.Begin(); it != m_exceptList.End(); ++it) {
        AkNodeObjectKey key;
        key.m_id = in_pNode->m_key;
        key.m_bIsBus = in_pNode->fn_7100A083C0() == 4;
        if (*it == key) {
            return;
        }
    }
    fn_71009E8C60(in_pNode);
}

void TUnk_E58658::fn_71009E8DC0(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj) {
    for (AkNodeObjectKey* it = m_exceptList.Begin(); it != m_exceptList.End(); ++it) {
        AkNodeObjectKey key;
        key.m_id = in_pNode->m_key;
        key.m_bIsBus = in_pNode->fn_7100A083C0() == 4;
        if (*it == key) {
            return;
        }
    }
    fn_71009E8CB0(in_pNode, in_pGameObj);
}

TUnk_E58658* TUnk_E58658::fn_71009E7B90(AkUInt16 in_eActionType, AkUInt8 in_ePropID) {
    return new (1) TUnk_E58658(in_eActionType, in_ePropID);
}

AKRESULT TUnk_E58658::fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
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
