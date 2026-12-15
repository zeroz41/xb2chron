// Wwise (Audiokinetic) 2024.1 code with no symbols: TUnk_E5B8A0 (AkAudiolib/Common/TUnk_E5B198.h) and the device's
// plug-in context TUnk_E5BCB0 (unit_7100A3BD60.h). The names are not the original's.
#include "AkAudiolib/Common/TUnk_E5B198.h"
#include "unit_71009CF7B0.h"
#include "unit_71009DB180.h"
#include "unit_7100A3BD60.h"
#include "unit_7100ABA820.h"
#include "unit_7100A39CA0.h"
#include "unit_7100A31FE0.h"  // TUnk_E5B720
#include "unit_7100A06DD0.h"  // TUnk_A06E20
#include "unit_7100A54B80.h"  // TUnk_1CA640 (g_pTickedArray), TUnk_A54640

TUnk_A39CA0::TUnk_A39CA0() : m_pShared(0), m_iId(-1) {}

TUnk_A39CA0::~TUnk_A39CA0() {
    fn_7100A39D80();
}

void TUnk_A39CA0::fn_7100A39D80() {
    if (m_pShared) {
        for (TUnk_A39CA0List::ListItem* pItem = m_pShared->m_entries.m_pFirst; pItem; pItem = pItem->pNextItem) {
            TUnk_E5B720* pCtx = pItem->Item.m_pCtx;
            pCtx->m_bStopVoice = 0;
            pCtx->m_voices.term();
        }
        TUnk_A39CA0Shared* pShared = m_pShared;
        if (--pShared->m_iRefCount == 0) {
            pShared->~TUnk_A39CA0Shared();
            fn_710096C3B0(0, pShared);
        }
        m_pShared = 0;
    }
}

AKRESULT TUnk_A39CA0::fn_7100A39E40() {
    m_pShared = new (0) TUnk_A39CA0Shared();
    if (!m_pShared) {
        return AK_Fail;
    }
    m_pShared->m_entries.Init(4);
    return AK_Success;
}

TUnk_A39F00::TUnk_A39F00(TUnk_97A5F0Params& in_rParams, TUnk_E5B8A0* in_pNode) {
    if (in_rParams.m_eType != 0 && in_rParams.m_pContParams) {
        TUnk_A06E20* pList = in_rParams.m_pContParams->m_spContList.m_pList;
        if (pList) {
            m_spList = pList;
            in_pNode->RefList(m_spList.m_pList);
        }
    }
}

TUnk_E5B8A0::TUnk_E5B8A0() {}

TUnk_E5B8A0::~TUnk_E5B8A0() {
    m_playbacks.term();
}

TUnk_A3A390Params::TUnk_A3A390Params(TUnk_A3A390Params* in_pFrom)
    : m_pPlayStopTransition(in_pFrom->m_pPlayStopTransition),
      m_pPauseResumeTransition(in_pFrom->m_pPauseResumeTransition),
      m_pPathInfo(in_pFrom->m_pPathInfo),
      m_uFadeFlags(in_pFrom->m_uFadeFlags),
      m_pPath(0) {
    if (g_pTickedArray && m_pPathInfo && m_pPathInfo->m_pPath) {
        if (g_pTickedArray->fn_7100A55FA0(m_pPathInfo->m_pPath) == AK_Success) {
            m_pPath = m_pPathInfo->m_pPath;
        }
    }
}

TUnk_A3A390Params::~TUnk_A3A390Params() {
    if (m_pPath) {
        g_pTickedArray->fn_7100A56040(m_pPath);
    }
    m_ctxs.fn_7100A38C60();
}

inline void TUnk_E5B8A0::RefList(TUnk_A06E20* in_pList) {
    bool bFound;
    TUnk_E5B8A0Item* pItem = m_playbacks.Set(in_pList, bFound);
    if (pItem) {
        if (pItem->m_uRefCount == 0) {
            in_pList->fn_7100A06E10();
        }
        pItem->m_uRefCount++;
    }
}

// Not identical (2 instructions, 13 words: the original keeps its own "mov w0, #1" on the counted path, our build
// merges it into the shared return block). Kept: it is the only function that emits
// AkNodeArray<TUnk_A06E20Item>::GrowArray (fn_7100A3AC80) and AkNodeArray<TUnk_E5B8A0Item>::Insert (fn_7100A3AA00),
// both identical.
AKRESULT TUnk_E5B8A0::fn_7100A3A390(TUnk_A3A390Params& io_rContParams, TUnk_97A5F0Params& in_rParams,
                                    TUnk_A39F00& in_rSafeList) {
    TUnk_A06E20Item* pItem = io_rContParams.m_spContList.m_pList->m_items.AddLast();
    if (pItem) {
        if (!in_rParams.m_pContParams->m_spContList.m_pList) {
            in_rParams.m_pContParams->m_spContList.Attach(TUnk_A06E20::fn_7100A06DD0());
        }
        if (in_rParams.m_pContParams->m_spContList.m_pList) {
            pItem->m_pAltList = in_rSafeList.m_spList.m_pList;
            pItem->m_pNode.Assign(this);
            TUnk_A06E20* pPlayList = in_rParams.m_pContParams->m_spContList.m_pList;
            if (pPlayList->m_items.m_length) {
                pItem->m_loop = pPlayList->m_items.m_items[0].m_loop;
            } else {
                pItem->m_loop.m_bEnabled = false;
                pItem->m_loop.m_bInfinite = false;
                pItem->m_loop.m_iCount = 1;
            }
            if (pItem->m_pAltList) {
                RefList(pItem->m_pAltList);
            }
            return AK_Success;
        }
    }
    io_rContParams.m_spContList = 0;
    return AK_InsufficientMemory;
}

bool TUnk_E5B8A0::fn_7100A3A190() {
    return false;
}

AKRESULT TUnk_E5B8A0::fn_7100A3A2C0(TUnk_A06E20* in_pList) {
    TUnk_E5B8A0Item* pItem = m_playbacks.Exists(in_pList);
    if (pItem) {
        if (pItem->m_uRefCount <= 1) {
            pItem->m_pList->fn_7100A06E20();
            TUnk_E5B8A0Items::Iterator it;
            it.pItem = pItem;
            m_playbacks.Erase(it);
        } else {
            pItem->m_uRefCount--;
        }
    }
    return AK_Success;
}

void fn_7100A3AD80() {}

TUnk_E5BCB0::TUnk_E5BCB0(TUnk_A3FA40* in_pDevice) : TUnk_A3FA40PluginContext<AK::IAkEffectPluginContext>(in_pDevice) {}

AKRESULT TUnk_E5BCB0::fn_7100A3ADB0(void* in_pData, AkUInt32 in_uDataSize) {
    return AK_Fail;
}

AKRESULT TUnk_E5BCB0::fn_7100A3ADC0(const char* in_pszError, AkUInt32 in_eErrorLevel) {
    return AK_Fail;
}

bool TUnk_E5BCB0::fn_7100A3ADD0() {
    return m_pDevice->m_bPrimary;
}

AKRESULT TUnk_E5BCB0::fn_7100A3ADE0() {
    if (m_pDevice->m_bPrimary) {
        g_pAudioMgr->WakeupEventsConsumer();
        return AK_Success;
    }
    return AK_Fail;
}

AkUInt16 TUnk_E5BCB0::fn_7100A3AE30() {
    return g_platformInitSettings.uMaxBuffersPerPerform;
}

AkUInt8 TUnk_E5BCB0::fn_7100A3AE40() {
    return m_pDevice->m_panner.m_ePanningRule;
}
