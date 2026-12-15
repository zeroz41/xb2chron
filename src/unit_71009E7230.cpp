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
