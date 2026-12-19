#include "unit_710097EF80.h"
#include "unit_7100986600.h"
#include "unit_7100971350.h"  // SamplesToMs
#include "unit_7100971C80.h"  // TUnk_971F40

void TUnk_E55BC0::fn_71009785B0() {
    for (TUnk_97EF00* pItem = m_pFirstItem; pItem; pItem = pItem->m_pNext) {
        if (pItem->m_pCtx) {
            pItem->m_pCtx->fn_71009785B0();
        }
    }
}

bool TUnk_E55BC0::fn_710098B880() {
    if (!(m_uState & 1) && m_uState != 0) {
        return false;
    }
    return m_pLastItem->m_pCtx->fn_710098B880();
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
      m_pLastItem(0),
      m_iPendingTime(0) {
    m_bResolvePending = false;
    m_bStarted = false;
    m_pFirstItem = 0;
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
        m_pFirstItem->m_pCtx->m_uOffset = 0;
        TUnk_CtxFade fade;
        fade.m_iTime = 0;
        fade.m_eCurve = 4;
        fade.m_iOffset = 0;
        m_pFirstItem->m_pCtx->fn_7100973D70(&fade);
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
