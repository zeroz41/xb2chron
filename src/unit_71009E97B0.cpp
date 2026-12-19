// Wwise (Audiokinetic) 2024.1 action on what plays, TUnk_E58AA0 (no symbols, no RTTI; lead: the SDK's
// CAkActionActive). The names are not the original's.
#include "unit_71009E97B0.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"

TUnk_E58AA0::TUnk_E58AA0(AkUInt16 in_eActionType) : TUnk_E585E8(in_eActionType) {}

TUnk_E58AA0::~TUnk_E58AA0() {}

AKRESULT TUnk_E58AA0::fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    m_eFadeCurve = AK::ReadBankData<AkUInt8>(io_rpData);
    AKRESULT eResult = fn_71009E6530(io_rpData, io_rulDataSize);
    if (eResult != AK_Success) {
        return eResult;
    }
    return fn_71009E7360(io_rpData, io_rulDataSize);
}

AKRESULT TUnk_E58AA0::fn_71009E9890(AkUInt32 in_eType, TUnk_A70410* in_pGameObj, AkUInt32 in_playingID) {
    TUnk_A4BE10* pNode = fn_71009E6540();
    if (!pNode) {
        return AK_IDNotFound;
    }
    AkNodeActionParams params;
    params.m_pTargetNode = 0;
    params.m_bApplyToDynamicSequence = false;
    params.m_eType = in_eType;
    params.m_pGameObj = in_pGameObj;
    params.m_playingID = in_playingID;
    params.m_transParams.m_eCurve = m_eFadeCurve;
    params.m_bIsFromBus = false;
    params.m_bIsMasterCall = false;
    params.m_bIsMasterResume = false;
    params.m_bApplyToStateTransitions = false;
    params.m_transParams.m_iTime = fn_71009E6000();
    fn_71009E97A0(params);
    pNode->fn_7100977330(params);
    pNode->Release();
    return AK_Success;
}
