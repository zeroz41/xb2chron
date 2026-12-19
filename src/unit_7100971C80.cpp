#include "unit_7100971C80.h"
#include "unit_7100971350.h"

// Wwise (Audiokinetic) 2024.1 interactive music: the chain item's command split and music callbacks (TUnk_ChainItem;
// lead, inferred: the SDK's scheduled item) and the object a context tree shares (TUnk_971F40). No symbols, RTTI or
// donor: names are placeholders.

bool TUnk_ChainItem::fn_7100971D10() {
    return !m_pCtx && !m_bStopPending && !m_pFirstCmd;
}

void TUnk_ChainItem::fn_7100971D40() {
    AkDelete(0, this);
}

void TUnk_ChainItem::fn_7100971D80(AkInt32 in_iPosition, AkInt32 in_iRangeSize, AkUInt32 in_uFlags,
                                   AkUInt32 in_playingID, AkReal32 in_fSpeed) {
    if (!in_uFlags) {
        return;
    }
    TUnk_A56450::SegmentInfo info;
    fn_7100971620(in_iPosition, in_fSpeed, &info);
    if (in_uFlags & 0x2000) {
        m_pCtx->m_pNode->fn_710097D3E0(in_playingID, info, in_iPosition, in_iRangeSize);
    }
    AkInt32 iEnd = in_iPosition + in_iRangeSize;
    if (in_iPosition <= 0 && (in_uFlags & 0x400) && iEnd > 0) {
        g_pPlayingIdRegistry->fn_7100A574A0(in_playingID, 0x400, info);
    }
    AkUInt32 uNumBars;
    AkUInt32 uNumBeats;
    AkUInt32 uNumGrids;
    m_pCtx->m_pNode->fn_710097D4C0(in_iPosition, in_iRangeSize, uNumBars, uNumBeats, uNumGrids);
    if ((in_uFlags & 0x200) && uNumBars) {
        for (AkUInt32 i = 0; i < uNumBars; ++i) {
            g_pPlayingIdRegistry->fn_7100A574A0(in_playingID, 0x200, info);
        }
    }
    if ((in_uFlags & 0x100) && uNumBeats) {
        for (AkUInt32 i = 0; i < uNumBeats; ++i) {
            g_pPlayingIdRegistry->fn_7100A574A0(in_playingID, 0x100, info);
        }
    }
    if ((in_uFlags & 0x1000) && uNumGrids) {
        for (AkUInt32 i = 0; i < uNumGrids; ++i) {
            g_pPlayingIdRegistry->fn_7100A574A0(in_playingID, 0x1000, info);
        }
    }
    if (in_uFlags & 0x800) {
        AkInt32 iExit = m_pCtx->m_pNode->fn_710097D3C0();
        if (iExit >= in_iPosition && iExit < iEnd) {
            g_pPlayingIdRegistry->fn_7100A574A0(in_playingID, 0x800, info);
        }
    }
}

TUnk_971F40::TUnk_971F40(TUnk_E54930* in_pOwner, TUnk_E57C70Source& in_rParams, TUnk_A70410* in_pGameObj)
    : m_iTime(0), m_pOwner(in_pOwner), m_params(), m_pGameObj(0), m_uSharedValue(0), m_fSpeed(1.0f), m_uFlags(0),
      m_uFlags2(0) {
    // The parameters' copy gives the old block back first (not the record's operator=, which keeps it).
    m_params.m_uC = in_rParams.m_uC;
    m_params.m_uA = in_rParams.m_uA;
    m_params.m_uB = in_rParams.m_uB;
    TUnk_9D02E0* pData = in_rParams.m_pData;
    if (m_params.m_pData) {
        m_params.m_pData->fn_71009D02E0();
    }
    if (pData) {
        ++pData->m_iRef;
    }
    m_params.m_pData = pData;
    m_pGameObj = in_pGameObj;
    in_pGameObj->addRef();
    g_pStateMgr->fn_7100A8A790(this, m_pGameObj);
}

TUnk_971F40::~TUnk_971F40() {
    fn_71009723C0();
    g_pStateMgr->fn_7100A8A860(this);
    m_items.m_pFirst = 0;
    if (m_pGameObj) {
        m_pGameObj->release();
        m_pGameObj = 0;
    }
}

void TUnk_971F40::fn_71009723C0() {
    TUnk_SeqItem* pItem = m_items.m_pFirst;
    while (m_items.m_pFirst) {
        TUnk_SeqItem* pNext = pItem->m_pNext;
        m_items.RemoveItem(pItem, 0);
        pItem->release();
        pItem = pNext;
    }
}

void TUnk_971F40::fn_7100972460(AkInt64 in_iTime, AkUInt32 in_uFrames) {
    fn_71009724C0(in_iTime, in_uFrames);
    fn_71009726C0(in_iTime, in_uFrames);
}

void TUnk_971F40::fn_71009726C0(AkInt64 in_iTime, AkUInt32 in_uFrames) {
    TUnk_989F50 window(m_pOwner, false);
    if (window.m_iter.m_pItem) {
        AkUInt32 uFlags = m_pOwner->registeredNotif() & 0x7F00;
        do {
            window.fn_710098A860(in_iTime, in_uFrames, uFlags, m_params.m_uC, m_fSpeed);
            if (window.m_bUnbounded) {
                break;
            }
            AkInt64 iTime = window.m_iter.fn_710098AD40(in_iTime - window.fn_710098AC20(0));
            AkInt64 iLeft = window.m_iTimeLeft > iTime ? window.m_iTimeLeft - iTime : 0;
            if ((AkUInt64)iLeft >= in_uFrames) {
                break;
            }
            m_pOwner->fn_710098B2E0(&window, false);
        } while (window.m_iter.m_pItem);
    }
}

AkUInt32 TUnk_971F40::fn_7100972B70() {
    return m_pOwner->registeredNotif() & 0x7F00;
}

void TUnk_971F40::fn_7100972B80(AkUInt32 in_triggerID) {
    fn_71009728E0(in_triggerID, false);
}
