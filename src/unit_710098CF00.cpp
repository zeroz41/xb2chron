// The end of the Opus decoder unit: the two Opus codecs' descriptors and registrations (ids 19 and 20).
#include "AK/SoundEngine/unit_710098CF00.h"
#include "ogg/ogg.h"
#include "unit_7100971C80.h"  // TUnk_971F40 (m_pShared's time and speed)
#include "unit_71009F6DB0.h"  // TUnk_9FA500Record (slot 46's parameters)
#include "unit_7100971350.h"  // SamplesToMs
#include "unit_7100990A50.h"  // TUnk_E56E60 (the Opus source)

// lbl_7100E8FFA8 / lbl_7100E8FFC8; lbl_71011CA338 / lbl_71011CA3A8 (the names are not the original's).
AkCodecDescriptor AkOpusCodecDescriptor = {fn_7100990860, fn_7100990860, fn_71009908A0, NULL};
AkCodecDescriptor AkOpusWemCodecDescriptor = {fn_71009908E0, fn_71009908E0, fn_7100990930, NULL};

AK::PluginRegistration AkOpusCodecRegistration(AKCOMPANYID_AUDIOKINETIC, 19, AkOpusCodecDescriptor);
AK::PluginRegistration AkOpusWemCodecRegistration(AKCOMPANYID_AUDIOKINETIC, 20, AkOpusWemCodecDescriptor);

void TUnk_CtxRuleList::fn_710098CF00(TUnk_E54098* in_pChild) {
    TUnk_CtxRuleBase* pPrev = 0;
    TUnk_CtxRuleBase* pRule = m_pFirst;
    while (pRule) {
        TUnk_E56858* pChildRule = static_cast<TUnk_E56858*>(pRule);
        if (pRule->fn_710098CCC0() == 1 && pChildRule->m_pChild == in_pChild) {
            TUnk_CtxRuleBase* pNext = pRule->m_pNext;
            if (m_pFirst == pRule) {
                m_pFirst = pNext;
            } else {
                pPrev->m_pNext = pNext;
            }
            if (m_pLast == pRule) {
                m_pLast = pPrev;
            }
            pRule->~TUnk_CtxRuleBase();
            fn_710096C3B0(0, pRule);
            pRule = pNext;
        } else {
            pPrev = pRule;
            pRule = pRule->m_pNext;
        }
    }
}

TUnk_98D0C0::TUnk_98D0C0() {}

TUnk_98D0C0::~TUnk_98D0C0() {}

void TUnk_98D0C0::fn_710098D0F0() {}

void TUnk_98D0C0::fn_710098D100() {
    m_table.term();
}

AKRESULT TUnk_98D0C0::fn_710098D140(AkUInt32 in_playingID) {
    AkAutoLock<CAkLock> lock(m_lock);
    TUnk_98D0C0Info* pEntry = m_table.Set(in_playingID);
    if (!pEntry) {
        return AK_Fail;
    }
    pEntry->m_info = TUnk_A56450::SegmentInfo();
    pEntry->m_iTick = nn::os::GetSystemTick().GetInt64Value();
    return AK_Success;
}

void TUnk_98D0C0::fn_710098D240(AkUInt32 in_playingID, const TUnk_A56450::SegmentInfo& in_info) {
    AkAutoLock<CAkLock> lock(m_lock);
    TUnk_98D0C0Info* pEntry = m_table.Exists(in_playingID);
    if (pEntry) {
        pEntry->m_info = in_info;
        pEntry->m_iTick = nn::os::GetSystemTick().GetInt64Value();
    }
}

void TUnk_98D0C0::fn_710098D320(AkUInt32 in_playingID) {
    AkAutoLock<CAkLock> lock(m_lock);
    m_table.Unset(in_playingID);
}

TUnk_E568C8::TUnk_E568C8(TUnk_E551D8* in_pNode, TUnk_E565A0* in_pParent) : TUnk_E565A0(in_pParent), m_pNode(in_pNode) {
    if (m_pNode) {
        m_pNode->AddRef();
        m_pNode->fn_7100975C20();
    }
}

TUnk_E568C8::~TUnk_E568C8() {
    if (m_pNode) {
        m_pNode->fn_7100975C30();
        m_pNode->Release();
    }
}

AKRESULT TUnk_E568C8::fn_710098D740(TUnk_A70410* in_pGameObj, TUnk_E57C70Source& in_rUserParams) {
    AKRESULT eResult = fn_7100978530(in_pGameObj, in_rUserParams);
    if (eResult == AK_Success) {
        AkInt32 iOffset;
        eResult = fn_710098D7B0(in_pGameObj, in_rUserParams, -m_pNode->fn_710097D390(), &iOffset);
        m_uOffset = iOffset;
    }
    return eResult;
}

AKRESULT TUnk_E568C8::fn_7100978600(AkInt32& io_iSeekTime, bool in_bSnap) {
    AkInt32 iPosition = (AkInt32)((AkInt64)io_iSeekTime * g_uSampleRate / 1000);
    if (iPosition < -(AkInt32)m_pNode->fn_710097D390()) {
        iPosition = -(AkInt32)m_pNode->fn_710097D390();  // no earlier than the pre-entry (read again)
    }
    if (in_bSnap) {
        iPosition = m_pNode->fn_710097D600(iPosition);
        io_iSeekTime = SamplesToMs(iPosition);
    }
    return fn_710098D9E0(iPosition);
}

AKRESULT TUnk_E568C8::fn_710098D9E0(AkInt32 in_iPosition) {
    if (state() & 0xE) {
        return AK_Fail;
    }
    AddRef();
    TUnk_E54098* pChild = m_pFirstChild;
    while (pChild) {
        TUnk_E54098* pNext = pChild->m_pNextSibling;
        static_cast<TUnk_E53FC0*>(pChild)->fn_7100974030();
        pChild = pNext;
    }
    fn_710098B040();
    AkInt32 iOffset;
    AKRESULT eResult = fn_710098D7B0(m_pShared->m_pGameObj, m_pShared->m_params, in_iPosition, &iOffset);
    if (eResult == AK_Success) {
        m_uOffset = m_pShared->m_iTime - globalOffset() + iOffset;
    } else {
        TUnk_CtxTransition trans;
        trans.m_iTime = 0;
        trans.m_eCurve = 4;
        fn_7100973EC0(&trans, 0);
    }
    fn_7100973740();
    return eResult;
}

AkUInt32 TUnk_E568C8::fn_710097EEE0(AkUInt32 in_uValue) {
    if (m_pNode) {
        in_uValue = m_pNode->m_key;
    }
    if (m_pParent) {
        return m_pParent->fn_710097EEE0(in_uValue);
    }
    return in_uValue;
}

TUnk_E54108* TUnk_E568C8::fn_710097EED0() {
    return m_pNode;
}

AKRESULT TUnk_E568C8::fn_7100978620(TUnk_A56450::SegmentInfo* out_pInfo) {
    TUnk_989F50 window(this, true);
    AKRESULT eResult;
    TUnk_ChainItem* pItem = window.m_iter.m_pItem;
    if (pItem) {
        AkInt64 iNow = m_pShared->m_iTime;
        AkInt64 iOffset = globalOffset();
        AkInt32 iPosition = 0;
        if (pItem->m_pCtx) {
            iPosition = window.m_iter.fn_710098AD40(iNow - window.fn_710098AC20(0) - iOffset);
        }
        eResult = pItem->fn_7100971620(iPosition, m_pShared->m_fSpeed, out_pInfo);
    } else {
        eResult = AK_Fail;
    }
    return eResult;
}

bool TUnk_E568C8::fn_710098DCB0() {
    return true;
}

TUnk_E56A60::TUnk_E56A60(TUnk_E54108* in_pNode, TUnk_E565A0* in_pParent)
    : TUnk_E565A0(in_pParent), m_pNode(in_pNode), m_bSlot34(true) {
    if (m_pNode) {
        m_pNode->AddRef();
        m_pNode->fn_7100975C20();
    }
}

TUnk_E56A60::~TUnk_E56A60() {
    m_iterator.fn_71009875C0();
    if (m_pNode) {
        m_pNode->fn_7100975C30();
        m_pNode->Release();
    }
}

void TUnk_E56A60::fn_710097B7E0(void* in_pOwner, AkReal32 in_fValue) {
    TUnk_E53FC0::fn_710097B7E0(in_pOwner, in_fValue);
}

AkUInt32 TUnk_E56A60::fn_710097EEE0(AkUInt32 in_uValue) {
    if (m_pNode) {
        in_uValue = m_pNode->m_key;
    }
    if (m_pParent) {
        return m_pParent->fn_710097EEE0(in_uValue);
    }
    return in_uValue;
}

void TUnk_E56A60::fn_71009785B0() {
    m_iterator.fn_71009878C0();
}

TUnk_E54108* TUnk_E56A60::fn_710097EED0() {
    return m_pNode;
}

bool TUnk_E56A60::fn_710098DCB0() {
    return m_bSlot34;
}

bool TUnk_E56A60::fn_710098B4E0() {
    if (m_iterator.m_bValid) {
        TUnk_ChainItem* pLast = m_pLastItem;
        bool bFlag;
        TUnk_ChainItem* pItem = fn_710098E090(bFlag);
        return pItem != pLast && pItem;
    }
    return false;
}

TUnk_ChainItem* TUnk_E56A60::fn_710098B960() {
    m_iterator.m_bValid = false;
    m_bSlot34 = false;
    return TUnk_E565A0::fn_710098B960();
}

void TUnk_E56A60::fn_7100982560(TUnk_ChainItem* in_pItem) {}

TUnk_E56BF8* TUnk_E56BF8::fn_710098EBF0(TUnk_E56738* in_pParent, TUnk_E55D50* in_pTrack, AkUInt32 in_uIndex) {
    return AkNew(0, TUnk_E56BF8(in_pParent, in_pTrack, in_uIndex));
}

TUnk_E56BF8::TUnk_E56BF8(TUnk_E56738* in_pParent, TUnk_E55D50* in_pTrack, AkUInt32 in_uIndex)
    : TUnk_E53FC0(in_pParent), m_pFirstItem(0), m_pTrack(in_pTrack), m_uIndex(in_uIndex) {
    m_iOffset = 0;
    m_bStarted = false;
    m_bStopped = false;
    if (m_pTrack) {
        m_pTrack->AddRef();
    }
}

TUnk_E56BF8::~TUnk_E56BF8() {
    m_rules.m_pFirst = 0;
    m_rules.m_pLast = 0;
    if (m_pTrack) {
        m_pTrack->Release();
    }
}

void TUnk_E56BF8::fn_710098EE00() {
    fn_7100973680();
}

void TUnk_E56BF8::fn_710098EE10(AkInt32 in_iOffset) {
    m_iOffset = in_iOffset;
}

void TUnk_E56BF8::fn_71009739F0() {
    TUnk_E53FC0::fn_71009739F0();
    TUnk_9FA500Record params;
    params.m_pGameObj = parentCtx()->fn_710098BC20();
    params.m_playingID = parentCtx()->fn_710098CB20();
    params.m_eKind = 1;
    params.m_uTargetNodeID = fn_710097EEE0(0);
    TUnk_A4CE90Scope scope;
    m_pTrack->fn_7100A4CE90(params, scope, &m_trackArg);
    if (!m_bStarted) {
        fn_710098EEE0();
        m_bStarted = true;
    }
}

void TUnk_E56BF8::fn_7100973B40() {
    while (TUnk_E56BF8Item* pItem = m_pFirstItem) {
        m_pFirstItem = pItem->m_pNext;
        pItem->m_pNext = 0;
        fn_710096C3B0(0, pItem);
    }
    m_rules.fn_710098CE80();
    TUnk_E53FC0::fn_7100973B40();
    parentCtx()->fn_710098C270(this);
    if (!m_bStopped) {
        m_bStopped = true;
        fn_7100973740();
    }
}

void TUnk_E56BF8::fn_710097B6B0() {
    TUnk_E53FC0::fn_710097B6B0();
}

void TUnk_E56BF8::fn_710098FE80(TUnk_E54098* in_pChild) {
    m_rules.fn_710098CFE0(in_pChild);
    TUnk_E56BF8Item* pPrev = 0;
    TUnk_E56BF8Item* pItem = m_pFirstItem;
    while (pItem) {
        TUnk_E56BF8Item* pNext = pItem->m_pNext;
        if (pItem->m_pVoice == in_pChild) {
            if (m_pFirstItem == pItem) {
                m_pFirstItem = pNext;
            } else {
                pPrev->m_pNext = pNext;
            }
            fn_710096C3B0(0, pItem);
        } else {
            pPrev = pItem;
        }
        pItem = pNext;
    }
}

void TUnk_E56BF8::fn_710097B7E0(void* in_pOwner, AkReal32 in_fValue) {
    TUnk_E53FC0::fn_710097B7E0(in_pOwner, in_fValue);
}

void TUnk_E56BF8::fn_710097BC80() {
    TUnk_9FA500Record params;
    params.m_pGameObj = parentCtx()->fn_710098BC20();
    params.m_playingID = parentCtx()->fn_710098CB20();
    params.m_eKind = 2;
    TUnk_A4CE90Scope scope;
    m_pTrack->fn_7100A4CE90(params, scope, &m_trackArg);
}

AkUInt32 TUnk_E56BF8::fn_710097EEE0(AkUInt32 in_uValue) {
    if (m_pParent) {
        return m_pParent->fn_710097EEE0(in_uValue);
    }
    return in_uValue;
}

AkUInt32 TUnk_E56CF0::fn_710098CCC0() {
    return 0;
}

AkUInt32 TUnk_E56D18::fn_710098CCC0() {
    return 3;
}

AkUInt32 TUnk_E56D40::fn_710098CCC0() {
    return 1;
}

TUnk_E56D68* TUnk_E56D68::fn_71009902D0(TUnk_E56738* in_pCtx, TUnk_E55D50* in_pTrack) {
    return AkNew(0, TUnk_E56D68(in_pCtx, in_pTrack));
}

void TUnk_E56D68::fn_7100990350(TUnk_E56D68* in_pWatcher) {
    if (in_pWatcher) {
        AkDelete(0, in_pWatcher);
    }
}

bool TUnk_E56D68::fn_71009903A0(AkUInt16 in_uIndex) {
    for (AkNodeGrowArray<AkUInt16>::Iterator it = m_indices.Begin(); it != m_indices.End(); ++it) {
        if (*it == in_uIndex) {
            return true;
        }
    }
    return false;
}

void TUnk_E56D68::fn_7100990400() {
    m_indices.term();
    TUnk_E55D50Info* pInfo = m_pTrack->info();
    if (!pInfo) {
        return;
    }
    AkUInt16 uIndex = 0;
    for (AkUInt32* it = pInfo->m_list.Begin(); it != pInfo->m_list.End(); ++it, ++uIndex) {
        if (m_uSwitch != *it) {
            continue;
        }
        AkUInt16* pIndex = m_indices.addLast();
        if (pIndex) {
            *pIndex = uIndex;
        }
    }
}

void TUnk_E56D68::fn_710097F0E0(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey* in_pKey, const AkUInt32* in_pOldValue,
                                 const AkUInt32* in_pValue) {
    m_uPrevSwitch = m_uSwitch;
    m_uSwitch = *in_pValue;
    fn_7100990400();
    m_pCtx->fn_710098C400(this);
}

IAkSoftwareCodec* fn_7100990860(TUnk_E5BE80* in_pCtx) {
    return AkNew(5, TUnk_E56E60(in_pCtx));
}

IAkFileCodec* fn_71009908A0() {
    return AkNew(5, TUnk_E56FC8);
}

IAkFileCodec* fn_7100990930() {
    return AkNew(5, TUnk_E56E18);
}

void* fn_7100990970(size_t size) {
    return fn_710096C370(5, size);
}

void* fn_7100990980(void* ptr, size_t size) {
    return fn_710096C390(5, ptr, size);
}

void fn_7100990990(void* ptr) {
    if (ptr)
        fn_710096C3B0(5, ptr);
}

