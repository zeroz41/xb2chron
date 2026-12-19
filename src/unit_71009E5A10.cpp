// Wwise (Audiokinetic) 2024.1 action base TUnk_E58508 (no symbols, no RTTI; lead: the SDK's CAkAction): the action
// factory, the target key, the property bundles and the default bank readers. The names are not the original's.
#include "unit_71009CF7B0.h"
#include "unit_71009E50F0.h"
#include "unit_71009E6540.h"
#include "unit_71009E7C30.h"
#include "unit_71009E81B0.h"
#include "unit_71009E9980.h"

TUnk_E58508* TUnk_E58508::fn_71009E5A10(AkUInt32 in_eActionType) {
    switch (in_eActionType & 0xFF00) {
    case 0x0100:
        return TUnk_E58BF8::fn_71009EA2F0(in_eActionType);
    case 0x0200:
        return TUnk_E58CE8::fn_71009EA730(in_eActionType);
    case 0x0300:
        return TUnk_E58C70::fn_71009EA500(in_eActionType);
    case 0x0400:
        return TUnk_E58490::fn_71009E5920(in_eActionType);
    case 0x0600:
    case 0x0700:
        return TUnk_E58808::fn_71009E8EA0(in_eActionType);
    case 0x0800:
    case 0x0900:
        return TUnk_E58658::fn_71009E7B90(in_eActionType, 1);
    case 0x0A00:
    case 0x0B00:
        return TUnk_E58658::fn_71009E7B90(in_eActionType, 0);
    case 0x0C00:
    case 0x0D00:
        return TUnk_E58658::fn_71009E7B90(in_eActionType, 4);
    case 0x0E00:
    case 0x0F00:
        return TUnk_E58658::fn_71009E7B90(in_eActionType, 2);
    case 0x1000:
    case 0x1100:
        return TUnk_E58948::fn_71009E9490(in_eActionType);
    case 0x1200:
        return TUnk_E58D60::fn_71009EA9D0(in_eActionType);
    case 0x1300:
    case 0x1400:
        return TUnk_E588A8::fn_71009E8F60(in_eActionType);
    case 0x1900:
        return TUnk_E58B88::fn_71009EA200(in_eActionType);
    case 0x1A00:
        return TUnk_E58DD0::fn_71009EAA40(in_eActionType);
    case 0x1B00:
        return TUnk_E589B8::fn_71009E95E0(in_eActionType);
    case 0x1E00:
        return TUnk_E58B18::fn_71009E9CA0(in_eActionType);
    case 0x1F00:
        return TUnk_E58A28::fn_71009E96A0(in_eActionType);
    case 0x2000:
    case 0x3000:
        return TUnk_E58658::fn_71009E7B90(in_eActionType, 3);
    case 0x2100:
        return TUnk_E58EB8::fn_71009EB050(in_eActionType);
    case 0x2200:
        return TUnk_E58E40::fn_71009EACB0(in_eActionType);
    case 0x3100:
    case 0x3200:
        return TUnk_E58798::fn_71009E8230(in_eActionType);
    case 0x3300:
    case 0x3400:
    case 0x3500:
    case 0x3600:
    case 0x3700:
        return TUnk_E58578::fn_71009E71C0(in_eActionType);
    }
    return 0;
}

void TUnk_E58508::fn_71009E5AB0(AkNodeObjectKey in_key) {
    m_ulElementID = in_key.m_id;
    m_bIsBus = in_key.m_bIsBus;
}

// fn_71009E5AE0 / fn_71009E5D80 (set a float / integer property and its range) are not written yet.

AkInt32 TUnk_E58508::fn_71009E6000() {
    AkInt32 iTime = g_akPropDefaults[0x3B].iValue;
    AkInt32* pValue = FindProp<AkInt32>(m_props, 0x3B);
    if (pValue) {
        iTime = *pValue;
    }
    ApplyRange(0x3B, iTime);
    return iTime;
}

AkInt32 TUnk_E58508::fn_71009E6120() {
    AkInt32 iDelay = g_akPropDefaults[0x3A].iValue;
    AkInt32* pValue = FindProp<AkInt32>(m_props, 0x3A);
    if (pValue) {
        iDelay = *pValue;
    }
    ApplyRange(0x3A, iDelay);
    return iDelay;
}

// fn_71009E6240 (reads the action's header and bundles from a bank) is not written yet.

AKRESULT TUnk_E58508::fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    return AK_Success;
}

AKRESULT TUnk_E58508::fn_71009E6530(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    return AK_Success;
}
