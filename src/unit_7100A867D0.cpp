// Wwise (Audiokinetic) 2024.1 code of unit_7100A867D0 (no symbols, no RTTI): a source's media stream
// (TUnk_A867D0, unit_7100A867D0.h). The names are not the original's.
#include "unit_7100A867D0.h"

#include "AK/SoundEngine/Common/IAkStreamMgr.h"
#include "AK/SoundEngine/unit_7100B66060.h"
#include "unit_7100A48490.h"  // AkNodeArray
#include "unit_7100A89490.h"  // TUnk_E5E3D8, the state manager
#include "unit_7100A90F00.h"  // g_pTransitionManager
#include "unit_71009CF7B0.h"  // g_pStateMgr

void TUnk_A867D0::fn_7100A867D0() {
    if (m_pStream) {
        m_pStream->fn_7100B67BE0();
        m_pStream = 0;
    }
}

AKRESULT TUnk_A867D0::fn_7100A86BE0() {
    m_uStreamLoopCount = 1;
    if (m_bTwoBlocks && m_bMemoryStream) {
        if (m_pStream) {
            AkUInt64 uOffset = m_uLoopEndOffset;
            if (m_pStream->fn_7100B68860(uOffset, TUnk_MoveBegin) != AK_Success) {
                return AK_Fail;
            }
            m_uBlockOffset = uOffset;
            m_bEndReached = m_uLoopEndOffset == m_uDataEndOffset;
            m_bTwoBlocks = false;
        }
    }
    if (m_pStream) {
        TUnk_AutoStmHeuristics heuristics;
        m_pStream->fn_7100B67FE0(heuristics);
        heuristics.m_loopEnd = 0;
        m_pStream->fn_7100B68040(heuristics);
    }
    return AK_Success;
}

bool TUnk_A867D0::fn_7100A86E50() {
    return m_bMemoryStream || m_uStreamState == 1;
}

TUnk_E5E320::TUnk_E5E320() : m_bEnabled(true) {}

TUnk_E5E320::~TUnk_E5E320() {}

inline void TUnk_E5E3D8::FlushTransitions() {
    for (Value *it = m_values.m_items, *end = m_values.m_items + m_values.m_length; it != end; ++it) {
        if (it->m_pTransition) {
            g_pTransitionManager->fn_7100A91EC0(it->m_pTransition, this);
            it->m_pTransition = 0;
            m_pOwner->fn_7100A12E10();
        }
    }
}

void TUnk_E5E320::fn_7100A86F80() {
    fn_7100A870A0();
    TUnk_TargetBlock* pBlock = fn_7100A12E80();
    if (pBlock) {
        while (TUnk_E5E3D8* pChunk = pBlock->m_pTarget) {
            pBlock->m_pTarget = pChunk->m_pNextLightItem;
            pChunk->m_pNextLightItem = 0;
            g_pStateMgr->fn_7100A89EC0(pChunk->m_groupID, pChunk);
            pChunk->fn_7100A88540();
            fn_710096C3B0(2, pChunk);
        }
    }
}

void TUnk_E5E320::fn_7100A870A0() {
    TUnk_TargetBlock* pBlock = fn_7100A12E80();
    if (pBlock) {
        for (TUnk_E5E3D8* pChunk = pBlock->m_pTarget; pChunk; pChunk = pChunk->m_pNextLightItem) {
            pChunk->FlushTransitions();
        }
    }
}

bool TUnk_E5E320::fn_7100A87630(AkUInt8 in_id) {
    return fn_7100A87670(TUnk_StateKey(in_id));
}

bool TUnk_E5E320::fn_7100A87670(TUnk_StateKey in_key) {
    TUnk_TargetBlock* pBlock = fn_7100A12E70();
    if (!pBlock || !pBlock->m_pTarget) {
        return false;
    }
    return fn_7100A876F0(in_key);
}

bool TUnk_E5E320::fn_7100A876F0(TUnk_StateKey in_key) {
    return fn_7100A87700(in_key.Id());
}

bool TUnk_E5E320::fn_7100A87700(AkUInt32 in_id) {
    AkNodeArray<TUnk_A13410Entry>* pEntries = fn_7100A12E20();
    if (pEntries) {
        for (AkUInt32 i = 0; i < pEntries->m_length; ++i) {
            if (pEntries->m_items[i].m_id == (AkUInt16)in_id) {
                return true;
            }
        }
    }
    return false;
}

void TUnk_E5E320::fn_7100A87CF0(bool in_bFlag) {
    m_bEnabled = in_bFlag;
    fn_7100A135E0();
}

TUnk_E5E3D8* TUnk_E5E320::fn_7100A87780(AkUInt32 in_groupID, TUnk_E5E3D8Iterator& io_rIt) {
    if (!fn_7100A13410()) {
        return 0;
    }
    TUnk_E5E3D8* pChunk = AkNew(2, TUnk_E5E3D8(this, in_groupID));
    if (!pChunk) {
        return 0;
    }
    pChunk->m_actualState = g_pStateMgr->fn_7100A8A520(in_groupID);
    AKRESULT eResult = g_pStateMgr->fn_7100A89DC0(in_groupID, pChunk);
    if (eResult == AK_InvalidStateGroup) {
        g_pStateMgr->fn_7100A89A40(in_groupID);
        eResult = g_pStateMgr->fn_7100A89DC0(in_groupID, pChunk);
    }
    if (eResult != AK_Success) {
        pChunk->fn_7100A88540();
        fn_710096C3B0(2, pChunk);
        return 0;
    }
    TUnk_TargetBlock* pBlock = fn_7100A12E80();
    TUnk_E5E3D8* pNextItem = io_rIt.pItem;
    TUnk_E5E3D8* pPrevItem = io_rIt.pPrevItem;
    pChunk->m_pNextLightItem = pNextItem;
    if (pPrevItem) {
        pPrevItem->m_pNextLightItem = pChunk;
    } else {
        pBlock->m_pTarget = pChunk;
    }
    io_rIt.pItem = pChunk;
    return pChunk;
}

void TUnk_E5E3D8::fn_7100A88540() {
    FlushTransitions();
    m_values.term();
    m_states.term();
}
