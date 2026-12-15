#include "unit_71009E6540.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"

TUnk_A4BE10* TUnk_E58508::fn_71009E6540() {
    TUnk_A1F340* pItem;
    if (!m_bIsBus) {
        pItem = g_pIndex->m_items[0].fn_71009E04C0<TUnk_A1F340>(m_ulElementID);
    } else {
        pItem = g_pIndex->m_items[1].fn_71009E04C0<TUnk_A1F340>(m_ulElementID);
    }
    return static_cast<TUnk_A4BE10*>(pItem);
}

TUnk_E58578::TUnk_E58578(AkUInt16 in_eActionType) : TUnk_E585E8(in_eActionType), m_bOption(false), m_uMode(0) {}

TUnk_E58578::~TUnk_E58578() {}

TUnk_E58578* TUnk_E58578::fn_71009E71C0(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58578(in_eActionType);
}

AKRESULT TUnk_E58578::fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    m_bOption = AK::ReadBankData<AkUInt8>(io_rpData) != 0;
    m_uMode = AK::ReadBankData<AkUInt8>(io_rpData);
    return fn_71009E7360(io_rpData, io_rulDataSize);
}
