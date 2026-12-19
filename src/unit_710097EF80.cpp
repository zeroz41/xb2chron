#include "unit_710097EF80.h"
#include "unit_7100986600.h"
#include "unit_7100971350.h"  // SamplesToMs
#include "unit_7100971C80.h"  // TUnk_971F40

void TUnk_E55BC0::fn_71009785B0() {
    for (TUnk_97EF00* pItem = m_chain.m_pFirst; pItem; pItem = pItem->m_pNext) {
        if (pItem->m_pCtx) {
            pItem->m_pCtx->fn_71009785B0();
        }
    }
}

bool TUnk_E55BC0::fn_710098B880() {
    if (!(m_uState & 1) && m_uState != 0) {
        return false;
    }
    return m_chain.m_pLast->m_pCtx->fn_710098B880();
}

TUnk_E54108* TUnk_E55BC0::fn_710097EED0() {
    return m_pSwitchNode;
}

AkUInt32 TUnk_E55BC0::fn_710097EEE0(AkUInt32 in_uValue) {
    if (m_pSwitchNode) {
        in_uValue = m_pSwitchNode->m_key;
    }
    if (m_pParent) {
        return m_pParent->fn_710097EEE0(in_uValue);
    }
    return in_uValue;
}

bool TUnk_E55BC0::fn_7100978830() {
    return true;
}

TUnk_SwitchRtpcKey* TUnk_E55D20::fn_710097F0C0() {
    return &m_rtpcKey;
}

bool TUnk_E55A28::fn_710098DCB0() {
    return true;
}

AKRESULT TUnk_E565A0::fn_7100982540(AkUInt32 in_uValue, TUnk_ChainRule* in_pRule, TUnk_ChainDest* in_pDest) {
    return AK_NotImplemented;
}

void TUnk_E565A0::fn_7100982550() {}

void TUnk_E565A0::fn_7100982560(TUnk_ChainItem* in_pItem) {}
TUnk_E55BC0::TUnk_E55BC0(TUnk_E55600* in_pNode, TUnk_E565A0* in_pParent)
    : TUnk_E54930(in_pParent),
      m_pSwitchNode(in_pNode),
      m_iPendingTime(0) {
    m_chain.m_pLast = 0;
    m_bResolvePending = false;
    m_bStarted = false;
    m_chain.m_pFirst = 0;
    m_pActiveItem = 0;
    if (in_pNode) {
        m_pSwitchNode->AddRef();
        m_pSwitchNode->fn_7100975C20();
    }
}

TUnk_E55BC0::~TUnk_E55BC0() {
    m_values.term();
    m_monitors.term();
    if (m_pSwitchNode) {
        m_pSwitchNode->fn_7100975C30();
        m_pSwitchNode->Release();
    }
}


bool TUnk_E55BC0::fn_7100978840(AkUInt32 in_key, AkUInt32 in_uA, AkUInt32 in_uB) {
    TUnk_E565A0* pParent = parentCtx();
    if (pParent && pParent->fn_7100978830()) {
        return pParent->fn_7100978840(in_key, in_uA, in_uB);
    }
    TUnk_CtxValue* pValue = setValue(in_key);
    if (!pValue) {
        return false;
    }
    pValue->m_uA = in_uA;
    pValue->m_uB = in_uB;
    return true;
}

TUnk_CtxValue* TUnk_E55BC0::fn_7100978860(AkUInt32 in_key) {
    TUnk_E565A0* pParent = parentCtx();
    if (pParent && pParent->fn_7100978830()) {
        return pParent->fn_7100978860(in_key);
    }
    return findValue(in_key);
}


void TUnk_E55BC0::fn_71009739F0() {
    if (m_uState == 0) {
        m_chain.m_pFirst->m_pCtx->m_uOffset = 0;
        TUnk_CtxFade fade;
        fade.m_iTime = 0;
        fade.m_eCurve = 4;
        fade.m_iOffset = 0;
        m_chain.m_pFirst->m_pCtx->fn_7100973D70(&fade);
    }
    TUnk_E53FC0::fn_71009739F0();
}

TUnk_CtxValue::~TUnk_CtxValue() {
    releaseBlock();
}

TUnk_CtxValue& TUnk_CtxValue::operator=(const TUnk_CtxValue& in_other) {
    m_uA = in_other.m_uA;
    m_uB = in_other.m_uB;
    setBlock(in_other.m_block);
    return *this;
}

void TUnk_E55BC0::fn_710098B430(TUnk_989F50* in_pWindow) {
    ++in_pWindow->m_uLevel;
    TUnk_97EF00* pItem = in_pWindow->fn_710098AAA0();
    pItem->m_pCtx->fn_710098B430(in_pWindow);
    if (pItem->m_pNext) {
        AkUInt64 uTimeLeft = pItem->m_pNext->m_pCtx->m_uOffset - in_pWindow->fn_710098AAE0();
        if (in_pWindow->m_bUnbounded || in_pWindow->m_iTimeLeft > uTimeLeft) {
            in_pWindow->fn_710098AAD0(uTimeLeft, false);
        }
    }
    --in_pWindow->m_uLevel;
}

void TUnk_E55BC0::fn_710098B8C0(AkInt64 in_iTime) {
    AddRef();
    if (state() == 0) {
        fn_7100973B40();
    } else if (state() & 1) {
        TUnk_CtxTransition trans;
        trans.m_iTime = SamplesToMs((AkInt32)(m_uOffset - in_iTime));
        trans.m_eCurve = 4;
        fn_7100973EC0(&trans, -1);
    }
    fn_7100973740();
}

AKRESULT TUnk_E55BC0::fn_7100978600(AkInt32& io_iSeekTime, bool in_bSnap) {
    TUnk_CtxSeek seekInfo;
    AkInt32 iSamples = (AkInt32)((AkInt64)io_iSeekTime * g_uSampleRate / 1000);
    seekInfo.m_iSeekSamples = iSamples > 0 ? iSamples : 0;
    seekInfo.m_bPercent = false;
    return seek(&seekInfo);
}

void TUnk_E55BC0::fn_710098B4D0() {
    if (!(state() & 1) && state() != 0) {
        return;
    }
    if (m_bResolvePending) {
        TUnk_CtxRequest request;
        request.m_pSeek = 0;
        request.m_bFlag = false;
        resolveSwitch(&request);
    }
    forwardToItems();
}

void TUnk_E55BC0::fn_7100981180(TUnk_97EF00* const& in_pItem) {
    m_pActiveItem = in_pItem;
    if (m_pShared->fn_7100972B70() & 0x4000) {
        TUnk_989F50 window(this, false);
        TUnk_ChainItem* pItem = window.m_iter.m_pItem;
        if (pItem) {
            TUnk_A56450::SegmentInfo info;
            AkInt64 iNow = m_pShared->m_iTime;
            AkInt64 iOffset = globalOffset();
            AkInt32 iPosition = 0;
            if (pItem->m_pCtx) {
                iPosition = window.m_iter.fn_710098AD40(iNow - window.fn_710098AC20(0) - iOffset);
            }
            pItem->fn_7100971620(iPosition, m_pShared->m_fSpeed, &info);
            g_pPlayingIdRegistry->fn_7100A574A0(m_pShared->m_params.m_uC, 0x4000, info);
        }
    }
    forwardToItems();
}

void TUnk_E55BC0::fn_710098B800(AkUInt64* out_uFirst, AkUInt64* out_uSecond) {
    TUnk_97EF00* pItem = m_chain.m_pFirst;
    if (!pItem) {
        *out_uFirst = 0;
        *out_uSecond = 0;
        return;
    }
    if (!m_pParent && pItem->m_pNext) {
        pItem = pItem->m_pNext;
    }
    AkUInt64 uFirst;
    AkUInt64 uSecond;
    pItem->m_pCtx->fn_710098B800(&uFirst, &uSecond);
    *out_uFirst = uFirst + pItem->m_pCtx->m_uOffset;
    *out_uSecond = uSecond + pItem->m_pCtx->m_uOffset;
    for (pItem = pItem->m_pNext; pItem; pItem = pItem->m_pNext) {
        pItem->m_pCtx->fn_710098B800(&uFirst, &uSecond);
        uFirst += pItem->m_pCtx->m_uOffset;
        if ((AkInt64)uFirst < (AkInt64)*out_uFirst) {
            *out_uFirst = uFirst;
        }
        uSecond += pItem->m_pCtx->m_uOffset;
        if ((AkInt64)uSecond < (AkInt64)*out_uSecond) {
            *out_uSecond = uSecond;
        }
    }
}

void TUnk_E55BC0::fn_7100973B40() {
    AddRef();
    m_pSwitchNode->fn_710097E280(this);
    m_monitors.term();
    AkListBareWithLast<TUnk_97EF00>::IteratorEx it = m_chain.BeginEx();
    while (it.pItem) {
        TUnk_97EF00* pItem = it.pItem;
        it = m_chain.Erase(it);
        pItem->~TUnk_97EF00();
        fn_710096C3B0(0, pItem);
    }
    m_pActiveItem = m_chain.m_pFirst;
    m_chain.RemoveAll();
    if (m_bStarted) {
        m_bStarted = false;
        fn_7100973740();
    }
    TUnk_E54930::fn_7100973B40();
    fn_7100973740();
}

void TUnk_97EF00::fn_710097EF80(AkInt64 in_iTime, AkUInt32 in_uFrames, TUnk_CtxCutoff& io_cutoff) {
    AkInt64 iEnd = in_iTime + in_uFrames;
    if (m_bFlag0 && m_iStartTime >= in_iTime && iEnd > m_iStartTime) {
        m_pCtx->fn_7100973D70(&m_fade);
        m_bFlag0 = false;
    }
    if (m_bFlag1 && iEnd > m_iStopTime && m_iStopTime >= in_iTime) {
        m_pCtx->fn_7100973EC0(&m_transition, (AkInt32)(m_iStopTime - in_iTime));
        m_bFlag1 = false;
    }
    if ((m_pCtx->state() & 3) && !m_pCtx->isPaused()) {
        if (m_bStarted) {
            io_cutoff.Set(m_iTime);
        }
        m_pCtx->fn_710098B140(in_iTime, in_uFrames, io_cutoff);
    }
}

void TUnk_E55D20::fn_710097F0E0(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey* in_pKey, const AkUInt32* in_pOldValue,
                                const AkUInt32* in_pValue) {
    m_uSwitch = *in_pValue;
    TUnk_E55BC0* pCtx = m_pCtx;
    for (TUnk_E55BC0* pParent = pCtx->parentSwitchCtx(); pParent; pParent = pParent->parentSwitchCtx()) {
        if (pParent->m_pActiveItem && pParent->m_pActiveItem->m_pNext) {
            pCtx->m_bResolvePending = true;
            return;
        }
    }
    TUnk_CtxRequest request;
    request.m_pSeek = 0;
    request.m_bFlag = false;
    pCtx->resolveSwitch(&request);
    m_pCtx->forwardToItems();
}

AKRESULT TUnk_E55BC0::fn_710097F470(TUnk_A70410* in_pGameObj, TUnk_E57C70Source& in_rParams) {
    AKRESULT eResult = fn_7100978530(in_pGameObj, in_rParams);
    if (eResult == AK_Success) {
        eResult = fn_710097F5A0();
    }
    if (eResult != AK_Success) {
        return eResult;
    }
    AddRef();
    m_bStarted = true;
    if (m_pParent) {
        return fn_710097F800(false);
    }
    if (fn_710097F800(true) != AK_Success) {
        return AK_Fail;
    }
    TUnk_CtxRequest request;
    request.m_pSeek = 0;
    request.m_bFlag = false;
    resolveSwitch(&request);
    return AK_Success;
}

const AkNodeTransitionRule* TUnk_E55BC0::fn_7100981A50(TUnk_989F50* in_pWindow, TUnk_E54930* in_pDestCtx,
                                                        AkUInt32* io_pDepth, TUnk_E54108** out_ppDestParent,
                                                        bool* out_pbDestFlag) {
    *out_ppDestParent = 0;
    TUnk_E54108* pSrcParent;
    TUnk_E551D8* pSrcNode = in_pWindow->fn_710098A000(&pSrcParent);
    AkUInt32 srcID = pSrcNode ? pSrcNode->m_key : 0;
    TUnk_989F50 window(in_pDestCtx, true);
    TUnk_E551D8* pDestNode = window.fn_710098A000(out_ppDestParent);
    AkUInt32 destID = pDestNode ? pDestNode->m_key : 0;
    const AkNodeTransitionRule* pRule;
    if (++*io_pDepth > 0x40) {
        pRule = TUnk_E56158::fn_7100985D80();
    } else {
        pRule = m_pSwitchNode->fn_7100985F40(m_pSwitchNode, srcID, pSrcParent, destID, *out_ppDestParent);
        bool bFlag = *out_ppDestParent && (*out_ppDestParent)->fn_7100A083D0() == 11;
        *out_pbDestFlag = pRule->m_destIDs.m_items[0] == destID ? false : bFlag;
    }
    return pRule;
}

bool TUnk_E55BC0::fn_7100978850(AkUInt32 in_key, const TUnk_CtxBlock* in_pBlock) {
    TUnk_E565A0* pParent = parentCtx();
    if (pParent && pParent->fn_7100978830()) {
        return pParent->fn_7100978850(in_key, in_pBlock);
    }
    TUnk_CtxValue* pValue = findOrAddValue(in_key);
    if (!pValue) {
        return false;
    }
    pValue->setBlock(*in_pBlock);
    return true;
}

AkUInt32 TUnk_E55BC0::fn_710097FB40() {
    AkUInt32 uDepth = m_monitors.m_length;
    AkUInt32* pPath = static_cast<AkUInt32*>(__builtin_alloca(uDepth * sizeof(AkUInt32)));
    for (AkUInt32 i = 0; i < uDepth; ++i) {
        pPath[i] = m_monitors.m_items[i].m_uSwitch;
    }
    return m_pSwitchNode->m_aux.fn_7100A07BB0(m_pSwitchNode->m_key, pPath, uDepth, 0, 0, 0);
}
