#include "unit_7100979E10.h"
#include "AK/SoundEngine/unit_710098CF00.h"  // TUnk_E56BF8
#include "unit_710097EF80.h"  // TUnk_97EF00
#include "unit_7100A5D500.h"  // TUnk_E5CD48Visitor

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"

#include <new>

TUnk_E54A90::TUnk_E54A90() : m_playlistRoot(0) {}

TUnk_E54A90::~TUnk_E54A90() {
    flushPlaylist();
    m_infos.Term();
}

TUnk_E54A90* TUnk_E54A90::fn_710097A0A0() {
    void* block = fn_710096C370(2, sizeof(TUnk_E54A90));
    if (!block) {
        return 0;
    }
    return new (block) TUnk_E54A90;
}

AKRESULT TUnk_E54A90::fn_710097A0E0(AkUInt8* in_pData, AkUInt32 in_uDataSize) {
    if (fn_7100A083D0() != 11) {
        return (AKRESULT)91;
    }
    AKRESULT eResult = fn_71009852A0(in_pData, in_uDataSize, false);
    if (eResult != AK_Success) {
        return eResult;
    }
    AkUInt32 uNumItems = AK::ReadBankData<AkUInt32>(in_pData);
    if (uNumItems) {
        TUnk_97A2A0Item* pItems =
            static_cast<TUnk_97A2A0Item*>(fn_710096C370(0, uNumItems * sizeof(TUnk_97A2A0Item)));
        if (!pItems) {
            return AK_InsufficientMemory;
        }
        for (AkUInt32 i = 0; i < uNumItems; ++i) {
            pItems[i].m_segmentID = AK::ReadBankData<AkUInt32>(in_pData);
            pItems[i].m_playlistItemID = AK::ReadBankData<AkUInt32>(in_pData);
            pItems[i].m_uNumChildren = AK::ReadBankData<AkUInt32>(in_pData);
            pItems[i].m_eMode = AK::ReadBankData<AkUInt32>(in_pData);
            pItems[i].m_loop.m_iLoop = AK::ReadBankData<AkInt16>(in_pData);
            pItems[i].m_loop.m_iLoopMin = AK::ReadBankData<AkInt16>(in_pData);
            pItems[i].m_loop.m_iLoopMax = AK::ReadBankData<AkInt16>(in_pData);
            pItems[i].m_uWeight = AK::ReadBankData<AkUInt32>(in_pData);
            pItems[i].m_uAvoidRepeatCount = AK::ReadBankData<AkUInt16>(in_pData);
            pItems[i].m_bUsingWeight = AK::ReadBankData<AkUInt8>(in_pData) != 0;
            pItems[i].m_bShuffle = AK::ReadBankData<AkUInt8>(in_pData) != 0;
        }
        fn_710097A2A0(pItems);
        fn_710096C3B0(0, pItems);
    }
    return AK_Success;
}

bool TUnk_E54A90::fn_7100977330(AkNodeActionParams& io_params) {
    if (io_params.m_eType == 4) {
        return false;
    }
    return TUnk_E54108::fn_7100977330(io_params);
}

// Slot 91: whether child may be added: as TUnk_E551D8's, for category 10 children.
AKRESULT TUnk_E54A90::fn_71009F7340(TUnk_A4BE10* child) {
    AkUInt32 category = child->fn_7100A083D0();
    if (fn_71009771A0() >= 0xFFFF) {
        return AK_MaxReached;
    }
    if (category != 10) {
        return AK_NotCompatible;
    }
    if (child->fn_7100975EB0()) {
        return AK_ChildAlreadyHasAParent;
    }
    AkUInt32 key = child->m_key;
    bool bFound;
    BinarySearchChild(key, bFound);
    if (bFound) {
        return AK_AlreadyConnected;
    }
    if (m_key == key) {
        return AK_CannotAddItseflAsAChild;
    }
    return AK_Success;
}

TUnk_E54930* TUnk_E54A90::fn_710097A540(TUnk_E565A0* in_pParent, TUnk_A70410* in_pGameObj,
                                         TUnk_E57C70Source& in_rUserParams) {
    TUnk_E56A60* pCtx = AkNew(0, TUnk_E56A60(this, in_pParent));
    if (pCtx) {
        pCtx->AddRef();
        if (pCtx->fn_710098DF50(in_pGameObj, in_rUserParams) != AK_Success) {
            pCtx->fn_7100974030();
            pCtx->fn_7100973740();
            pCtx = 0;
        } else {
            pCtx->fn_7100973740();
        }
    }
    return pCtx;
}

AKRESULT TUnk_E54A90::fn_71009F7400(TUnk_97A5F0Params& in_rParams) {
    TUnk_E54930* pCtx = TUnk_E54A90::fn_710097A540(0, in_rParams.m_pGameObj, in_rParams.m_userParams);
    if (!pCtx) {
        return AK_Fail;
    }
    pCtx->fn_71009785B0();
    TUnk_CtxFade fade;
    fade.m_iTime = in_rParams.m_pTransition->m_iTime;
    fade.m_eCurve = in_rParams.m_pTransition->m_eCurve;
    fade.m_iOffset = pCtx->fn_71009785C0();
    pCtx->fn_7100973D70(&fade);
    return AK_Success;
}

TUnk_PlaylistInfo* TUnk_E54A90::fn_710097ABE0(AkUInt32 in_key) {
    TUnk_97ACE0Ptr* ppInfo = m_infos.Exists(in_key);
    return ppInfo ? *ppInfo : nullptr;
}

bool TUnk_E54A90::fn_710097AC40(AkUInt32 in_key, TUnk_PlaylistInfo* in_pInfo, AkUInt16 in_uCount) {
    TUnk_PlaylistInfo* pCopy = in_pInfo->fn_7100A610B0(in_uCount);
    if (!pCopy) {
        return false;
    }
    TUnk_97ACE0Ptr* ppInfo = m_infos.Set(in_key);
    if (ppInfo) {
        if (*ppInfo) {
            (*ppInfo)->fn_7100A60260();
        }
        *ppInfo = pCopy;
    } else {
        pCopy->fn_7100A60260();
        return false;
    }
    return true;
}

AkUInt32 TUnk_E54A90::fn_7100A083C0() {
    return 3;
}

AkUInt32 TUnk_E54A90::fn_7100A083D0() {
    return 11;
}

TUnk_E551D8::TUnk_E551D8() : m_count(0) {}

TUnk_E551D8::~TUnk_E551D8() {
    m_items.term();
}

TUnk_E551D8* TUnk_E551D8::fn_710097C3A0() {
    void* block = fn_710096C370(2, sizeof(TUnk_E551D8));
    if (!block) {
        return 0;
    }
    return new (block) TUnk_E551D8;
}

// Slot 91 (fn_710097CB00): whether child may be added (TUnk_E5B198::fn_71009F7340's check for this class): not past
// 0xFFFF children, only category 9, not while it has a parent, not when m_children already holds its key, not itself.
AKRESULT TUnk_E551D8::fn_71009F7340(TUnk_A4BE10* child) {
    AkUInt32 category = child->fn_7100A083D0();
    if (fn_71009771A0() >= 0xFFFF) {
        return AK_MaxReached;
    }
    if (category != 9) {
        return AK_NotCompatible;
    }
    if (child->fn_7100975EB0()) {
        return AK_ChildAlreadyHasAParent;
    }
    AkUInt32 key = child->m_key;
    bool bFound;
    BinarySearchChild(key, bFound);
    if (bFound) {
        return AK_AlreadyConnected;
    }
    if (m_key == key) {
        return AK_CannotAddItseflAsAChild;
    }
    return AK_Success;
}

// Slot 21: a seek (kind 4) runs here, by time or by fraction (clamped to [0, 1]); other kinds go to the base.
bool TUnk_E551D8::fn_7100977330(AkNodeActionParams& io_params) {
    if (io_params.m_eType == 4) {
        AkNodeSeekActionParams& seek = static_cast<AkNodeSeekActionParams&>(io_params);
        if (!seek.m_bIsSeekRelativeToDuration) {
            return fn_7100970380(this, seek.m_pGameObj, seek.m_playingID, seek.m_iSeekTime,
                                 seek.m_bSnapToNearestMarker);
        }
        AkReal32 fPercent =
            seek.m_fSeekPercent < 0.0f ? 0.0f : (seek.m_fSeekPercent > 1.0f ? 1.0f : seek.m_fSeekPercent);
        return fn_71009705E0(this, fPercent, seek.m_pGameObj, seek.m_playingID, seek.m_bSnapToNearestMarker);
    }
    return TUnk_E54108::fn_7100977330(io_params);
}

// Slot 22: as slot 21.
bool TUnk_E551D8::fn_71009772D0(AkNodeActionParams& io_params) {
    if (io_params.m_eType == 4) {
        AkNodeSeekActionParams& seek = static_cast<AkNodeSeekActionParams&>(io_params);
        if (!seek.m_bIsSeekRelativeToDuration) {
            return fn_7100970380(this, seek.m_pGameObj, seek.m_playingID, seek.m_iSeekTime,
                                 seek.m_bSnapToNearestMarker);
        }
        AkReal32 fPercent =
            seek.m_fSeekPercent < 0.0f ? 0.0f : (seek.m_fSeekPercent > 1.0f ? 1.0f : seek.m_fSeekPercent);
        return fn_71009705E0(this, fPercent, seek.m_pGameObj, seek.m_playingID, seek.m_bSnapToNearestMarker);
    }
    return TUnk_E54108::fn_71009772D0(io_params);
}

TUnk_E54930* TUnk_E551D8::fn_710097A540(TUnk_E565A0* in_pParent, TUnk_A70410* in_pGameObj,
                                         TUnk_E57C70Source& in_rUserParams) {
    if (!m_items.m_length) {
        return 0;
    }
    TUnk_E568C8* pCtx = AkNew(0, TUnk_E568C8(this, in_pParent));
    if (pCtx) {
        pCtx->AddRef();
        if (pCtx->fn_710098D740(in_pGameObj, in_rUserParams) != AK_Success) {
            pCtx->fn_7100974030();
            pCtx->fn_7100973740();
            pCtx = 0;
        } else {
            pCtx->fn_7100973740();
        }
    }
    return pCtx;
}

TUnk_E56738* TUnk_E551D8::fn_710097CA50(TUnk_E565A0* in_pParent, TUnk_A70410* in_pGameObj,
                                         TUnk_E57C70Source& in_rUserParams) {
    if (!m_items.m_length) {
        return 0;
    }
    TUnk_E56738* pCtx = AkNew(0, TUnk_E56738(this, in_pParent));
    if (pCtx) {
        pCtx->AddRef();
        if (pCtx->fn_710098BB60(in_pGameObj, in_rUserParams) != AK_Success) {
            pCtx->fn_7100974030();
            pCtx->fn_7100973740();
            pCtx = 0;
        }
    }
    return pCtx;
}

AKRESULT TUnk_E551D8::fn_71009F7400(TUnk_97A5F0Params& in_rParams) {
    TUnk_E54930* pCtx = TUnk_E551D8::fn_710097A540(0, in_rParams.m_pGameObj, in_rParams.m_userParams);
    if (!pCtx) {
        return AK_Fail;
    }
    TUnk_CtxFade fade;
    fade.m_iTime = in_rParams.m_pTransition->m_iTime;
    fade.m_eCurve = in_rParams.m_pTransition->m_eCurve;
    fade.m_iOffset = pCtx->fn_71009785C0();
    pCtx->fn_7100973D70(&fade);
    return AK_Success;
}

TUnk_E55D50* TUnk_E551D8::fn_710097CD10(AkUInt16 in_uIndex) {
    if (in_uIndex < m_children.m_length) {
        return static_cast<TUnk_E55D50*>(m_children.m_items[in_uIndex]);
    }
    return 0;
}

AkUInt32 TUnk_E551D8::fn_710097D390() {
    return m_items.m_items[0].m_uPosition;
}

AkUInt32 TUnk_E551D8::fn_710097D3A0() {
    return m_count - m_items.Last().m_uPosition;
}

AkUInt32 TUnk_E551D8::fn_710097D3C0() {
    return m_items.Last().m_uPosition - m_items.m_items[0].m_uPosition;
}

void TUnk_E551D8::fn_710097D3E0(AkUInt32 in_playingID, TUnk_A56450::SegmentInfo& in_rInfo, AkInt32 in_iRangeStart,
                                 AkUInt32 in_uRangeSize) {
    AkInt32 iRangeStart = in_iRangeStart + fn_710097D390();
    AkInt32 iRangeEnd = iRangeStart + in_uRangeSize;
    if (iRangeStart < 0) {
        if (iRangeEnd <= 0) {
            return;
        }
        iRangeStart = 0;
    }
    // The first and the last item are the entry and the exit, not cues.
    AkUInt32 uNumCues = m_items.m_length - 2;
    for (AkUInt32 i = 1; i <= uNumCues; ++i) {
        AkNodeOwnedBlockItem& cue = m_items.m_items[i];
        if (cue.m_uPosition >= (AkUInt32)iRangeStart) {
            if (cue.m_uPosition >= (AkUInt32)iRangeEnd) {
                break;
            }
            g_pPlayingIdRegistry->fn_7100A57600(in_playingID, in_rInfo, cue.m_pszName);
        }
    }
}

AkInt32 TUnk_E551D8::fn_710097D600(AkInt32 in_iPosition) {
    AkInt32 iMinDistance = 0;
    AkNodeOwnedBlockItem* pClosest = 0;
    AkInt32 iPosition = in_iPosition + fn_710097D390();
    AkUInt32 uNumItems = m_items.m_length - 1;
    for (AkUInt32 i = 0; i < uNumItems; ++i) {
        AkNodeOwnedBlockItem* pItem = &m_items.m_items[i];
        AkInt32 iDistance = pItem->m_uPosition - iPosition;
        if (iDistance < 0) {
            iDistance = -iDistance;
        }
        if (!pClosest || iDistance < iMinDistance) {
            pClosest = pItem;
            iMinDistance = iDistance;
        }
    }
    if (pClosest) {
        return pClosest->m_uPosition - fn_710097D390();
    }
    return in_iPosition;
}

bool TUnk_E551D8::fn_710097D760(AkUInt32 in_id, AkNodeArray<AkUInt32>& io_ids) {
    for (TUnk_A4BE10** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        if ((*it)->fn_7100984100(in_id, io_ids)) {
            return true;
        }
    }
    return fn_7100A51F40(in_id, io_ids, false);
}

// fn_710097D840: out of line, called by fn_710097C680 (the segment's item list; not written yet).
template bool AkNodeArray<AkNodeOwnedBlockItem>::GrowArray(AkUInt32 in_uGrowBy);

AkUInt32 TUnk_E551D8::fn_7100A083C0() {
    return 3;
}

AkUInt32 TUnk_E551D8::fn_7100A083D0() {
    return 10;
}

TUnk_E55600::TUnk_E55600() : m_pArguments(0), m_uArgumentCount(0), m_bContinuePlayback(true) {}

TUnk_E55600::~TUnk_E55600() {
    if (m_pArguments) {
        fn_710096C3B0(2, m_pArguments);
        m_pArguments = 0;
        m_uArgumentCount = 0;
    }
    m_contexts.term();
}

TUnk_E55600* TUnk_E55600::fn_710097DB10() {
    void* block = fn_710096C370(2, sizeof(TUnk_E55600));
    if (!block) {
        return 0;
    }
    return new (block) TUnk_E55600;
}

AKRESULT TUnk_E55600::fn_710097DB50(AkUInt8* in_pData, AkUInt32 in_uDataSize) {
    if (fn_7100A083D0() != 12) {
        return (AKRESULT)91;
    }
    AKRESULT eResult = fn_71009852A0(in_pData, in_uDataSize, false);
    if (eResult != AK_Success) {
        return eResult;
    }
    m_bContinuePlayback = AK::ReadBankData<AkUInt8>(in_pData) != 0;
    AkUInt32 uDepth = AK::ReadBankData<AkUInt32>(in_pData);
    // The sizes are 32-bit (the original adds them zero-extended).
    AkUInt32 uGroupsSize = uDepth * sizeof(AkUInt32);
    eResult = fn_710097DC40(reinterpret_cast<AkUInt32*>(in_pData), in_pData + uGroupsSize, uDepth);
    if (eResult != AK_Success) {
        return eResult;
    }
    AkUInt32 uArgumentsSize = uDepth * (sizeof(AkUInt32) + sizeof(AkUInt8));
    in_pData += uArgumentsSize;
    AkUInt32 uTreeSize = AK::ReadBankData<AkUInt32>(in_pData);
    m_aux.m_value = AK::ReadBankData<AkUInt8>(in_pData);
    return m_aux.fn_7100A075B0(in_pData, uTreeSize, uDepth);
}

// Slot 58: forwards to the base slot unchanged.
void TUnk_E55600::fn_7100A485C0() {
    TUnk_E56158::fn_7100A485C0();
}

void TUnk_E55600::fn_7100A48740(AkUInt32 in_id, AkUInt8 in_value) {
    if (in_id == 0x3D) {
        m_aux.m_value = in_value;
        return;
    }
    TUnk_E56158::fn_7100A48740(in_id, in_value);
}

AKRESULT TUnk_E55600::fn_71009F7400(TUnk_97A5F0Params& in_rParams) {
    TUnk_E54930* pCtx = fn_710097A540(0, in_rParams.m_pGameObj, in_rParams.m_userParams);
    if (!pCtx) {
        return AK_Fail;
    }
    pCtx->fn_71009785B0();
    TUnk_CtxFade fade;
    fade.m_iTime = in_rParams.m_pTransition->m_iTime;
    fade.m_eCurve = in_rParams.m_pTransition->m_eCurve;
    fade.m_iOffset = pCtx->fn_71009785C0();
    pCtx->fn_7100973D70(&fade);
    return AK_Success;
}

// Slot 91: whether child may be added: as TUnk_E551D8's, for segment, play-list and switch children (categories
// 10..12).
AKRESULT TUnk_E55600::fn_71009F7340(TUnk_A4BE10* child) {
    AkUInt32 category = child->fn_7100A083D0();
    if (fn_71009771A0() >= 0xFFFF) {
        return AK_MaxReached;
    }
    if (category != 10 && category != 11 && category != 12) {
        return AK_NotCompatible;
    }
    if (child->fn_7100975EB0()) {
        return AK_ChildAlreadyHasAParent;
    }
    AkUInt32 key = child->m_key;
    bool bFound;
    BinarySearchChild(key, bFound);
    if (bFound) {
        return AK_AlreadyConnected;
    }
    if (m_key == key) {
        return AK_CannotAddItseflAsAChild;
    }
    return AK_Success;
}

void TUnk_E55600::fn_710097E280(TUnk_E55BC0* in_pCtx) {
    AkNodeArray<TUnk_E55BC0*>::Iterator it = m_contexts.FindEx(in_pCtx);
    if (it != m_contexts.EndIt()) {
        m_contexts.EraseSwap(it);
        in_pCtx->fn_7100973740();
    }
}

AKRESULT TUnk_E55600::fn_7100A4CE80(TUnk_E5CD48Visitor* in_pWalker, AkUInt32 in_uKey) {
    AkStateMap<AkUInt32, AkUInt32> nodes;
    if (!m_aux.fn_7100A07E20(nodes)) {
        return AK_InsufficientMemory;
    }
    TUnk_SwitchArg arg = firstArgument();
    AkInt32 iGroupType = arg.m_eGroupType != 2;
    AKRESULT eResult = AK_Success;
    for (AkStateMap<AkUInt32, AkUInt32>::Iterator it = nodes.Begin(); it != nodes.End(); ++it) {
        if ((*it).key == in_uKey) {
            eResult = in_pWalker->fn_7100A5E460(iGroupType, arg.m_groupID, in_uKey, (*it).item);
            break;
        }
    }
    nodes.Term();
    return eResult;
}

AkUInt32 TUnk_E55600::fn_7100A083C0() {
    return 3;
}

AkUInt32 TUnk_E55600::fn_7100A083D0() {
    return 12;
}

AkUInt32 TUnk_E54EB8::fn_710097AFB0() {
    return 1;
}

// A body that compiles to nothing: the original keeps the table stores an empty body would drop.
TUnk_E54EE0::~TUnk_E54EE0() {
    ;
}

void TUnk_E54EE0::fn_7100A425A0(bool in_bFlag) {
    if (m_pParent) {
        // A voice's parent is the track context that plays it (TUnk_E56BF8: fn_710098FE80 drops its rules and list
        // entries for the voice).
        static_cast<TUnk_E56BF8*>(m_pParent)->fn_710098FE80(this);
    }
    fn_7100974430();
    TUnk_E5BE80::fn_7100A425A0(in_bFlag);
}

AKRESULT TUnk_E54EE0::fn_7100A422C0() {
    fn_7100974420();
    return TUnk_E5BE80::fn_7100A422C0();
}

void TUnk_E54EE0::fn_7100A433C0(AkUInt32 in_eReason, bool in_bFlag) {
    // A pending offset of 0 or -1 (none) is tested as one unsigned range, as in the original's compare.
    if (!in_bFlag || m_uPendingOffset + 1 <= 1) {
        TUnk_E5BE80::fn_7100A433C0(in_eReason, false);
    }
}

void TUnk_E54EE0::fn_710097B590(AkUInt32 in_uTime) {
    if (in_uTime != (AkUInt32)-1) {
        AkReal32 fOffset = (AkReal32)in_uTime / m_fRate;
        AkUInt32 uOffset = (AkInt32)(fOffset > 0.0f ? fOffset + 0.5f : fOffset - 0.5f);
        if (uOffset < m_uPendingOffset) {
            m_uPendingOffset = uOffset;
        }
    }
    TUnk_CtxTransition trans;
    trans.m_iTime = 0;
    trans.m_eCurve = 4;
    fn_7100A42E70(trans, m_uPendingOffset == (AkUInt32)-1 || m_bNoPendingOffset);
}

void TUnk_E54EE0::fn_7100A436B0(AkInt32 in_iTimeMs, bool in_bFlag) {}

void TUnk_E54EE0::fn_7100A43720(AkReal32 in_fRatio, bool in_bFlag) {}

void TUnk_E54EE0::fn_710097B6B0() {
    fn_7100A434F0(true);
}

void TUnk_E54EE0::fn_710097B6E0() {
    fn_7100A435C0();
    m_fLevel = 1.0f;
    fn_7100A43C40();
}

void TUnk_E54EE0::fn_710097B780() {}

void TUnk_E54EE0::fn_710097B7A0() {}

void TUnk_E54EE0::fn_710097B7C0(AkUInt32 in_uTime) {
    fn_710097B590(in_uTime);
}

void TUnk_E54EE0::fn_710097B7E0(void* in_pOwner, AkReal32 in_fValue) {
    // The key's value is read and not used (kept: the call stays in the original).
    fn_71009FAC30();
    TUnk_A43A80Arg arg;
    arg.m_pOwner = in_pOwner;
    arg.m_eKind = 0x76;
    fn_7100A43A80(&arg, in_fValue);
}

void TUnk_E54EE0::fn_710097B8A0(AkUInt32 in_paramID, AkReal32 in_fValue) {
    if (in_paramID == 0x21) {
        m_fRate = in_fValue;
        m_bCacheValid = false;
    }
}

void TUnk_E54EE0::fn_7100A43800(AkNodeParamTarget* io_pTarget, AkUInt32 in_paramID, AkUInt32 in_uArg2, AkReal32 in_fValue,
                                AkReal32 in_fArg) {
    if (in_paramID == 0x21) {
        fn_7100970940(false);
        return;
    }
    TUnk_E5BE80::fn_7100A43800(io_pTarget, in_paramID, in_uArg2, in_fValue, in_fArg);
}

AkUInt32 TUnk_E54EE0::fn_7100A099C0() {
    AkUInt32 uOffset = m_uPendingOffset;
    m_uPendingOffset = (AkUInt32)-1;
    return m_bNoPendingOffset ? (AkUInt32)-1 : uOffset;
}

AkUInt64 TUnk_E54EE0::fn_71009FD660() const {
    return 0x0103FFFA47FFFFFDull;
}

void TUnk_E54EE0::fn_710097BC70() {}

void TUnk_E54EE0::fn_710097BC80() {}

TUnk_E55A28::~TUnk_E55A28() {}

void TUnk_E55A28::fn_7100973B40() {
    ++m_uCount;
    if (m_bPending) {
        m_bPending = false;
        fn_7100973740();
    }
    TUnk_E565A0::fn_7100973B40();
    fn_7100973740();
}

TUnk_E54108* TUnk_E55A28::fn_710097EED0() {
    return 0;
}

AkUInt32 TUnk_E55A28::fn_710097EEE0(AkUInt32 in_uValue) {
    if (m_pParent) {
        return m_pParent->fn_710097EEE0(in_uValue);
    }
    return in_uValue;
}

TUnk_E55A28::TUnk_E55A28(TUnk_E565A0* in_pParent) : TUnk_E565A0(in_pParent) {
    m_bPending = false;
}

TUnk_97EF00::TUnk_97EF00(TUnk_E565A0* in_pCtx)
    : m_pNext(0), m_pCtx(in_pCtx), m_iTime(0), m_bStarted(false) {
    m_transition.m_iTime = 0;
    m_transition.m_eCurve = 4;
    m_bFlag0 = false;
    m_bFlag1 = false;
    m_bFlag2 = false;
}

TUnk_97EF00::~TUnk_97EF00() {
    m_pCtx = 0;
}
